"""Add one saved streamer preset: python tools/add_streamer_record.py "<prompt>" <actor> <pitch> <speed>
Inserts text right after the top-level "streamer" key, so the rest of prompts.json keeps its bytes."""
import json, sys, shutil
p, actor, pitch, speed = sys.argv[1], sys.argv[2], float(sys.argv[3]), float(sys.argv[4])
f = 'library/prompts.json'
raw = open(f, 'rb').read()
key = ' '.join(p.lower().split())
assert key not in json.loads(raw.decode('utf-8'))['streamer'], key + ' already saved'
mark = b'\r\n\t"streamer": {\r\n'
assert raw.count(mark) == 1, 'top-level streamer key not found exactly once'
rec = {"actor": "res://assets/actors/%s/%s.glb" % (actor, actor), "by": "claude", "missed": [],
       "persona": "cosy", "prompt": p, "swap": {}, "tints": {}, "voice": [pitch, speed]}
line = ('\t\t%s: %s,\r\n' % (json.dumps(key), json.dumps(rec, ensure_ascii=False))).encode('utf-8')
shutil.copy(f, f + '.bak')
new = raw.replace(mark, mark + line)
assert json.loads(new.decode('utf-8'))['streamer'][key] == rec   # still parses, record is there
open(f, 'wb').write(new)
print('saved', key)
