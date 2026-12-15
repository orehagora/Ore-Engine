import json
import math
import random
import sys
import time
from pathlib import Path

import numpy as np
import torch
import torch.nn.functional as F

sys.path.insert(0, str(Path(__file__).resolve().parent))
from model import OreMatcher, batch_features, features, weighted
import prepare

ROOT = prepare.ROOT
OUT = prepare.OUT
HOLD_KEYS = ["tetris", "hollow_knight", "valorant"]
DESCRIBED = {"tetris": "falling block puzzle", "hollow_knight": "metroidvania with a bug knight", "valorant": "tactical hero shooter"}
GOLD_BOOST = 5.0
EPOCHS = int(sys.argv[sys.argv.index("--epochs") + 1]) if "--epochs" in sys.argv else 150
DEV = "cuda" if torch.cuda.is_available() else "cpu"


def eval_text(r):
    return " ".join(r["names"][:4] + r["tags"] + [r["world"]])


def full_text(r):
    return " ".join(r["names"][:2] + r["tags"] + [r["world"]] + [t for _, t in r["purposes"][:60]])


def view(r, rng):
    name = rng.choice(r["names"])
    tags = rng.sample(r["tags"], k=rng.randint(1, len(r["tags"]))) if r["tags"] else []
    ps = [t for _, t in r["purposes"]]
    pick = rng.sample(ps, k=min(len(ps), rng.randint(1, 8))) if ps else []
    modes = [[name], [name] + tags, tags + [r["world"]], pick, [name] + pick, tags[:4] + pick[:3]]
    choice = rng.choice([m for m in modes if any(m)])
    return " ".join(choice)


def targets(r, lab_ix, grp_ix, label_group):
    t = np.zeros(len(lab_ix), np.float32)
    g = np.zeros(len(grp_ix), np.float32)
    for i, w in (r["gold"] or r["targets"]).items():
        if i in lab_ix:
            t[lab_ix[i]] = w
            g[grp_ix[label_group[i]]] = 1.0
    return t, g


def embed(model, texts, bs=256):
    model.eval()
    outs = [[], [], []]
    with torch.no_grad():
        for s in range(0, len(texts), bs):
            for o, x in zip(outs, model(*batch_features(texts[s:s + bs], DEV))):
                o.append(x)
    return [torch.cat(o) for o in outs]


def fit(data, train_titles, train_atoms, seed=0, epochs=EPOCHS):
    rng = random.Random(seed)
    torch.manual_seed(seed)
    labels, groups = data["labels"], data["groups"]
    lab_ix = {l: i for i, l in enumerate(labels)}
    grp_ix = {g: i for i, g in enumerate(groups)}
    model = OreMatcher(len(labels), len(groups)).to(DEV)
    opt = torch.optim.AdamW(model.parameters(), lr=2e-3, weight_decay=1e-4)
    T = [targets(r, lab_ix, grp_ix, data["label_group"]) for r in train_titles]
    W = torch.tensor([GOLD_BOOST if r["gold"] else 1.0 for r in train_titles], device=DEV)
    TT = torch.tensor(np.stack([t for t, _ in T]), device=DEV)
    TG = torch.tensor(np.stack([g for _, g in T]), device=DEV)
    model.mech.bias.data = torch.logit((TT > 0).float().mean(0).clamp(1e-4, 0.9))
    model.group.bias.data = torch.logit(TG.mean(0).clamp(1e-4, 0.9))
    atom_y = torch.tensor([lab_ix[a[1]] for a in train_atoms], device=DEV)
    atom_g = torch.tensor([grp_ix[data["label_group"][a[1]]] for a in train_atoms], device=DEV)
    atom_texts = [a[0] for a in train_atoms]
    bs = 64
    steps = epochs * math.ceil(len(train_titles) / bs)
    sched = torch.optim.lr_scheduler.OneCycleLR(opt, max_lr=2e-3, total_steps=steps)
    t0, step = time.time(), 0
    for ep in range(epochs):
        model.train()
        order = list(range(len(train_titles)))
        rng.shuffle(order)
        tot = 0.0
        for s in range(0, len(order), bs):
            ix = order[s:s + bs]
            ixt = torch.tensor(ix, device=DEV)
            va = [view(train_titles[i], rng) for i in ix]
            vb = [view(train_titles[i], rng) for i in ix]
            ea, ma, ga = model(*batch_features(va, DEV))
            eb, mb, gb = model(*batch_features(vb, DEV))
            w = W[ixt]
            y, yg = TT[ixt], TG[ixt]
            bce = lambda lg, tg: F.binary_cross_entropy_with_logits(lg, tg, reduction="none").sum(1)
            lt = ((bce(ma, y) + bce(mb, y) + 0.3 * (bce(ga, yg) + bce(gb, yg))) * w).sum() / w.sum()
            sim = ea @ eb.T / 0.1
            ar = torch.arange(len(ix), device=DEV)
            lc = (F.cross_entropy(sim, ar) + F.cross_entropy(sim.T, ar)) / 2
            aix = rng.sample(range(len(atom_texts)), k=min(512, len(atom_texts)))
            _, am, ag = model(*batch_features([atom_texts[i] for i in aix], DEV))
            ay = F.one_hot(atom_y[aix], len(labels)).float()
            agy = F.one_hot(atom_g[aix], len(groups)).float()
            la = (bce(am, ay) + 0.3 * bce(ag, agy)).mean()
            loss = lt + lc + 0.5 * la
            opt.zero_grad()
            loss.backward()
            opt.step()
            sched.step()
            step += 1
            tot += loss.item()
        if ep % 50 == 0 or ep == epochs - 1:
            print(f"epoch {ep} loss {tot / math.ceil(len(order) / bs):.2f} {time.time() - t0:.0f}s", flush=True)
    return model, time.time() - t0


def build_index(model, titles):
    texts = [[eval_text(r), r["names"][0], full_text(r)] for r in titles]
    flat = [t for ts in texts for t in ts]
    e = embed(model, flat)[0].view(len(titles), 3, -1).mean(1)
    return F.normalize(e, dim=-1).cpu()


def save(model, data, titles, path, train_seconds):
    torch.save({"cfg": model.cfg, "state": model.state_dict(), "labels": data["labels"], "label_catalogue": data["label_catalogue"],
                "groups": data["groups"], "index": build_index(model, titles), "index_slugs": [r["slug"] for r in titles],
                "index_names": [r["names"][-1] if r["key"] else r["names"][0] for r in titles],
                "index_keys": [bool(r["key"]) for r in titles], "train_seconds": train_seconds}, path)


def mech_score(key, mechanics):
    sys.path.insert(0, str(ROOT / "library" / "matching"))
    from score import vec_score
    same = key.get("mechanics_same", {})
    got = {same.get(m["id"], m["id"]): m["weight"] for m in mechanics}
    return vec_score(key["mechanics"], got, set(key["mechanics_forbidden"]), [], "mechanics", allowed=key.get("mechanics_allowed", []))


def old_tool(prompt):
    import os
    sys.path.insert(0, str(ROOT / "tools"))
    os.chdir(ROOT)
    import mechanic_vectors as mv
    ranked = mv.rank(prompt, mv.catalogue())
    out = []
    for s, _, x in ranked[:40]:
        w = 3 if s >= 90 else 2 if s >= 75 else 1 if s >= 60 else 0
        if w:
            out.append({"id": x["id"], "weight": w})
    return out


def split(data):
    rng = random.Random(7)
    pool = [r for r in data["titles"] if not r["gold"]]
    rng.shuffle(pool)
    held = {r["slug"] for r in pool[:round(0.1 * len(data["titles"]))]} | set(HOLD_KEYS)
    tr = [r for r in data["titles"] if r["slug"] not in held]
    te = [r for r in data["titles"] if r["slug"] in held and not r["gold"]]
    return held, tr, te


def holdout(data):
    held, tr, te = split(data)
    model, secs = fit(data, tr, [a for a in data["atoms"] if a[2] not in held], epochs=EPOCHS)
    save(model, data, tr, OUT / "model_holdout.pt", secs)


def evaluate(data):
    held, tr, te = split(data)
    ck = torch.load(OUT / "model_holdout.pt", map_location=DEV, weights_only=False)
    model = OreMatcher(**ck["cfg"]).to(DEV)
    model.load_state_dict(ck["state"])
    labels, is_cat = data["labels"], data["label_catalogue"]
    lab_ix = {l: i for i, l in enumerate(labels)}
    freq = np.zeros(len(labels), np.float32)
    for r in tr:
        for i in r["targets"]:
            freq[lab_ix[i]] += 1
    prior = freq / len(tr)
    res = {"train_seconds": round(ck["train_seconds"]), "train_titles": len(tr), "heldout_titles": len(te), "heldout_keys": HOLD_KEYS}
    runs = (("text", eval_text, None), ("name_only", lambda r: r["names"][0], None), ("frequency_prior", eval_text, prior))
    for name, fn, fixed in runs:
        probs = torch.sigmoid(embed(model, [fn(r) for r in te])[1]).cpu().numpy()
        for k in (10, 20, 40):
            rec, prec = [], []
            for r, p in zip(te, probs):
                p = p if fixed is None else fixed
                pos = {lab_ix[i] for i in r["targets"] if i in lab_ix}
                top = set(np.argsort(-p)[:k].tolist())
                rec.append(len(top & pos) / max(1, min(k, len(pos))))
                prec.append(len(top & pos) / k)
            res[f"{name}_recall@{k}"] = round(float(np.mean(rec)), 3)
            res[f"{name}_precision@{k}"] = round(float(np.mean(prec)), 3)
    keys = {r["slug"]: r for r in data["titles"] if r["key"]}
    res["keys"] = {}
    idx = ck["index"].cpu()
    for slug in HOLD_KEYS:
        key = prepare.load(ROOT / "library" / "matching" / "keys" / f"{slug}.json")
        r = keys[slug]
        row = {"key_size": len(key["mechanics"]), "frequency_prior": round(mech_score(key, weighted(prior, labels, is_cat)), 1)}
        for name, text in (("title", key["title"]), ("text", eval_text(r)), ("described", DESCRIBED[slug])):
            e, m, _ = embed(model, [text])
            mech = weighted(torch.sigmoid(m)[0].cpu().numpy(), labels, is_cat)
            near = (idx @ e[0].cpu()).topk(3).indices.tolist()
            row[name] = {"prompt": text[:120], "ore_matcher": round(mech_score(key, mech), 1),
                         "old_tfidf": round(mech_score(key, old_tool(text)), 1),
                         "n_out": sum(1 for x in mech if not x["id"].startswith("new:")),
                         "hits": sum(1 for x in mech if x["id"] in key["mechanics"]),
                         "closest_train_titles": [ck["index_slugs"][i] for i in near]}
        res["keys"][slug] = row
    print(json.dumps(res, indent=1))
    (OUT / "eval.json").write_text(json.dumps(res, indent=1), encoding="utf-8")


def main(argv):
    if "--retrain" in argv:
        prepare.main()
    data = prepare.load(OUT / "data.json")
    if "--holdout" in argv:
        holdout(data)
    if "--holdout" in argv or "--eval" in argv:
        evaluate(data)
        return
    model, secs = fit(data, data["titles"], data["atoms"])
    save(model, data, data["titles"], OUT / "model.pt", secs)
    print(f"saved {OUT / 'model.pt'} params {sum(p.numel() for p in model.parameters())} train {secs:.0f}s")


if __name__ == "__main__":
    main(sys.argv[1:])
