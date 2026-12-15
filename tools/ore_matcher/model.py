import re
import zlib
from functools import lru_cache

import torch
import torch.nn as nn
import torch.nn.functional as F

BUCKETS = 1 << 16


def tokens(text):
    return re.findall(r"[^\W_]+", str(text).lower())


@lru_cache(maxsize=None)
def features(text):
    ws = tokens(text)
    feats = ["w:" + w for w in ws] + ["b:" + a + " " + b for a, b in zip(ws, ws[1:])]
    for w in ws:
        p = "<" + w + ">"
        feats += ["c:" + p[i:i + n] for n in (3, 4, 5) for i in range(len(p) - n + 1)]
    return tuple(zlib.crc32(f.encode("utf-8")) % BUCKETS for f in feats) or (0,)


def batch_features(texts, device):
    ids, offsets = [], []
    for t in texts:
        offsets.append(len(ids))
        ids += features(t)
    return torch.tensor(ids, device=device), torch.tensor(offsets, device=device)


BANDS = ((0.5, 3), (0.25, 2), (0.1, 1))
MIN_OUT = 28
RANK_BANDS = ((10, 3), (20, 2), (MIN_OUT, 1))


def weighted(probs, labels, is_cat, cap=40, new_cap=15):
    out, new = [], []
    for i in sorted(range(len(labels)), key=lambda j: -probs[j]):
        p = float(probs[i])
        w = max(next((w for t, w in BANDS if p >= t), 0), next((w for r, w in RANK_BANDS if len(out) < r), 0) if is_cat[i] else 0)
        if not w:
            if len(out) >= MIN_OUT:
                break
            continue
        row = {"id": labels[i] if is_cat[i] else "new:" + labels[i], "weight": w, "p": round(p, 3)}
        if is_cat[i] and len(out) < cap:
            out.append(row)
        elif not is_cat[i] and len(new) < new_cap:
            new.append(row)
    return out + new


class OreMatcher(nn.Module):
    def __init__(self, n_labels, n_groups, dim=192, hidden=512, emb=256, dropout=0.2):
        super().__init__()
        self.cfg = dict(n_labels=n_labels, n_groups=n_groups, dim=dim, hidden=hidden, emb=emb, dropout=dropout)
        self.bag = nn.EmbeddingBag(BUCKETS, dim, mode="mean")
        self.encoder = nn.Sequential(nn.LayerNorm(dim), nn.Dropout(dropout), nn.Linear(dim, hidden), nn.GELU(),
                                     nn.Dropout(dropout), nn.Linear(hidden, emb), nn.LayerNorm(emb))
        self.mech = nn.Linear(emb, n_labels)
        self.group = nn.Linear(emb, n_groups)
        nn.init.normal_(self.bag.weight, std=0.1)

    def forward(self, ids, offsets):
        e = self.encoder(self.bag(ids, offsets))
        return F.normalize(e, dim=-1), self.mech(e), self.group(e)
