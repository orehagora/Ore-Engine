"""Writes library/titles/MECHANICS_LEFT.md: every id in library/mechanics.json still "not done" or "partial", with the games
that need it (library/titles/mechanics_all.json) and a class found by grepping its record keys and name (never by reading code).
Run from anywhere: python tools/mechanics_left.py"""
import glob, json, os, re
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
rd = lambda p: open(os.path.join(ROOT, p), encoding='utf-8').read()
mechs = json.loads(rd('library/mechanics.json'))['mechanics']
games = {}
for g in json.loads(rd('library/titles/mechanics_all.json')):
    for k in {g.get('id'), g.get('maps_to')} - {None}: games[k] = games.get(k, 0) + g.get('games', 0)
heads = '\n'.join(open(f, encoding='utf-8').read() for f in glob.glob(os.path.join(ROOT, 'engine/game/*.h')))
have = rd('library/titles/WHAT_WE_HAVE.md')
# set by hand from the merges: ids whose flip broke a check, and bases that only raise events (extras C)
FLIP_FAILED = {'cover', 'car-stealing'}
EVENTS_ONLY = {'spectator-camera', 'enchanting-brewing', 'voting-round', 'virtual-pet-care', 'overheat-lockout', 'quiz-questions',
               'light-beams-mirrors', 'power-up-suits', 'sit-on-seat', 'bribery', 'playable-instrument', 'dual-wield', 'maze-generator'}
LOGIC_ONLY = {'surface-grip', 'vehicle-tuning', 'blood-gore-effects', 'taunt-aggro', 'tag-mode'}

def keys(m):
    return {k for rec in (m.get('record') or {}).values() if isinstance(rec, dict) for k in rec}

def cls(m):
    i = m['id']
    if i in FLIP_FAILED: return 'in code, flip failed'
    if i in EVENTS_ONLY: return 'events only'
    found = any(f'"{k}"' in heads for k in keys(m) - {'ui', 'achievements', 'pack', 'combat', 'cursor', 'physics', 'vehicles'}) or \
        re.search(r'\b' + re.escape(i) + r'\b', have) or (len(m.get('name', '')) >= 10 and m['name'].lower() in heads.lower())
    if i in LOGIC_ONLY or found: return 'logic only'
    if any(re.match(r'(asset|creature|texture|model):', n) for n in m.get('needs', [])): return 'needs a model'
    return 'no code found'

left = [m for m in mechs if m.get('status') in ('not done', 'partial')]
rows = sorted(((games.get(m['id'], 0), m['id'], m.get('name', ''), m['status'], cls(m)) for m in left), key=lambda r: (-r[0], r[1]))
counts = {}
for r in rows: counts[r[4]] = counts.get(r[4], 0) + 1
out = ['# Mechanics left', '',
       f'{len(rows)} ids in library/mechanics.json are "not done" or "partial". Made by tools/mechanics_left.py; rerun after flips.', '',
       'Classes: "in code, flip failed" (its flip broke a check), "events only" (raises events, needs hooks), "logic only" (its record key',
       'or id is in engine/game/*.h or WHAT_WE_HAVE.md but nothing turns it on), "needs a model" (needs an asset, creature or texture and',
       'no code), "no code found".', '']
out += [f'- {k}: {v}' for k, v in sorted(counts.items(), key=lambda x: -x[1])] + ['', '| games | id | name | status | class |', '|---|---|---|---|---|']
out += [f'| {g or ""} | {i} | {n} | {s} | {c} |' for g, i, n, s, c in rows]
open(os.path.join(ROOT, 'library/titles/MECHANICS_LEFT.md'), 'w', encoding='utf-8', newline='\n').write('\n'.join(out) + '\n')
assert sum(counts.values()) == len(left)
print(len(rows), counts)
