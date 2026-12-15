import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, head, short_hair, finish
from ps1kit import Kit
K = Kit('p_widegoatee', out('p_widegoatee'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR = '#a8643a', '#2e1c12'
body(K, skin=SKIN, top='#2a2a2e')
head(K, skin=SKIN, style='anime', width=.24 * .96, depth=.24 * .88, jaw=1.3, nose=.7, mouth_w=.85)
hp = K.parts['head']
chin = min(v.z for v in hp.verts)
for v in hp.verts:
    if v.z < chin + .013: v.z = chin + .013
    k = max(0.0, 1 - (v.z - chin) / .045)
    v.x *= 1 + .3 * k
m = K.marks['mouth']; K.marks['mouth'] = (m[0], m[1] - .004, m[2] + .016)
short_hair(K, color=HAIR)
finish(K)
