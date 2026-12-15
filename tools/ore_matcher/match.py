import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from prepare import OUT, norm

_cache = {}


def within_one(a, b):
    if abs(len(a) - len(b)) > 1 or len(a) < 4:
        return a == b
    if len(a) == len(b):
        diff = [i for i in range(len(a)) if a[i] != b[i]]
        return len(diff) <= 1 or (len(diff) == 2 and diff[1] == diff[0] + 1 and a[diff[0]] == b[diff[1]] and a[diff[1]] == b[diff[0]])
    s, l = (a, b) if len(a) < len(b) else (b, a)
    i = next((i for i in range(len(s)) if s[i] != l[i]), len(s))
    return s[i:] == l[i + 1:]


def load(path=None):
    import torch
    from model import OreMatcher
    path = Path(path or OUT / "model.pt")
    if path not in _cache:
        ck = torch.load(path, map_location="cpu", weights_only=False)
        model = OreMatcher(**ck["cfg"])
        model.load_state_dict(ck["state"])
        model.eval()
        known = json.loads((OUT / "data.json").read_text(encoding="utf-8"))["known"]
        _cache[path] = (model, ck, known)
    return _cache[path]


def lookup(prompt, known):
    p = norm(prompt)
    if p in known:
        return p, known[p]
    for n, slug in known.items():
        if within_one(p, n):
            return n, slug
    return None, None


def match(prompt, path=None):
    import torch
    from model import batch_features, weighted
    model, ck, known = load(path)
    name, slug = lookup(prompt, known)
    with torch.no_grad():
        e, m, g = model(*batch_features([prompt], "cpu"))
    sims = (ck["index"] @ e[0]).tolist()
    order = sorted(range(len(sims)), key=lambda i: -sims[i])
    row = lambda i: {"title": ck["index_slugs"][i], "name": ck["index_names"][i], "score": round(sims[i], 3)}
    gp = torch.sigmoid(g[0])
    return {
        "prompt": prompt,
        "known": name is not None,
        "known_as": name,
        "known_title": slug,
        "route": "known" if name is not None else "unseen",
        "closest_keys": [row(i) for i in order if ck["index_keys"][i]][:3],
        "mechanics": weighted(torch.sigmoid(m[0]).numpy(), ck["labels"], ck["label_catalogue"]),
        "groups": [{"group": ck["groups"][i], "p": round(float(gp[i]), 3)} for i in gp.argsort(descending=True)[:8].tolist()],
        "closest_titles": [row(i) for i in order[:5]],
    }


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    print(json.dumps(match(" ".join(sys.argv[1:])), indent=1, ensure_ascii=False))
