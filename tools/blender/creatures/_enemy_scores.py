# python _enemy_scores.py : copy the scores in _enemy_scores.json into the enemy sidecars
import json, os
H = os.path.dirname(os.path.abspath(__file__)); E = os.path.join(H, '..', '..', '..', 'assets', 'enemies')
for n, sc in json.load(open(os.path.join(H, '_enemy_scores.json'))).items():
    f = os.path.join(E, n, n + '.json')
    if os.path.exists(f): d = json.load(open(f)); d['score'] = sc; json.dump(d, open(f, 'w'), indent=1); print(n, sc)
