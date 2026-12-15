# p_lightstubble: head donor (26 Nov 2026), a young man of about 22 with medium-tan skin and LIGHT stubble on the chin,
# jaw and upper lip (paint), calm dark eyes under straight brows, short dark hair, on the shared plain body. Taken by
# compose as a face ("light stubble"): the body's own hair and headwear go on it.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, head, short_hair, finish
from ps1kit import Kit
K = Kit('p_lightstubble', out('p_lightstubble'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR = '#c99573', '#2a1a1e'
body(K, skin=SKIN, top='#2a2a2e')
head(K, skin=SKIN, width=.24 * .72, jaw=1.0)
short_hair(K, color=HAIR)
finish(K)
