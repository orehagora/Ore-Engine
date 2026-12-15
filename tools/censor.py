"""The slur filter for text that reaches a tool from outside the game: the same rule as stream/library.gd censor(),
from the same list (library/censor.json). censor(text) -> text with each listed word as asterisks of the same length."""
import json
import os
import re

_RULES = json.load(open(os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "library", "censor.json"), encoding="utf-8"))
_FOLD = {ch: letter for letter, chars in _RULES.get("fold", {}).items() for ch in chars}
_FOLD.update({ch: "" for ch in _RULES.get("joiners", "")})
_stems = lambda key: "|".join("".join(l + "+" for l in w) for w in _RULES.get(key, [])) or "(?!)"
_SLUR = re.compile("^(?:%s)[szh]*$" % _stems("words"))
_ANYWHERE = re.compile(_stems("anywhere"))  # also inside a longer run, unless the run is an "allow" word
_ALLOW = set(_RULES.get("allow", []))


def censor(text):
    canon = []  # per character: its letter, "" for a joiner, " " for a word break
    for ch in text:
        ch = ch.lower()[:1]
        canon.append(_FOLD.get(ch, ch if "a" <= ch <= "z" else " "))
    runs, i, n = [], 0, len(text)  # [start, end, letters, made of single letters]
    while i < n:
        s = i
        while i < n and canon[i] != " ":
            i += 1
        letters = "".join(canon[s:i])
        if len(letters) == 1 and runs and runs[-1][3]:
            runs[-1][1], runs[-1][2] = i, runs[-1][2] + letters
        elif letters:
            runs.append([s, i, letters, len(letters) == 1])
        i = max(i, s + 1)
    out = list(text)
    for s, e, letters, _ in runs:
        a, b = s, e  # the run without look-alike symbols at its ends ("word!" is the word)
        while a < b and not text[a].isalpha():
            a += 1
        while b > a and not text[b - 1].isalpha():
            b -= 1
        core = "".join(canon[a:b])
        if _SLUR.match(letters) or _SLUR.match(core) or (_ANYWHERE.search(letters) and letters not in _ALLOW and core not in _ALLOW):
            out[s:e] = "*" * (e - s)
    return "".join(out)
