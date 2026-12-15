# p_stubble: head donor, a tired man of about 40: a slightly heavy square jaw, a fuller nose, dark stubble on jaw and
# upper lip and bags under the eyes (paint), short messy dark hair, on the shared plain body. Taken by compose as a
# face ("stubble"): the body's own hair and headwear go on it.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, head, short_hair, finish
from ps1kit import Kit
K = Kit('p_stubble', out('p_stubble'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR = '#c48e6a', '#2e2420'
body(K, skin=SKIN, top='#4e5a6a')
head(K, skin=SKIN, jaw=1.14, nose=1.2)
hp = K.parts['head']; cy = K._hp['c'].y; mz = K.marks['mouth'][2]
for v in hp.verts:  # a little weight under the jaw and in the cheeks: a man of 40, not a youth
    if v.z < mz and v.y < cy: v.x *= 1.04
short_hair(K, color=HAIR, front=.76, fringe=.14, side=.48, side_len=.06, back_len=.08, thick=.16, jitter=.8, clump=1.6, crop=.5, seed=5)
finish(K)
