# p_goatee: head donor (26 Nov 2026), a young man of about 22 with brown skin: a thin chinstrap beard line along the
# jaw joined to a small goatee and a thin moustache, large bright yellow eyes with dark rings, thick angled brows
# (all paint, assets/_build/actors/p_goatee/paint_texture.py), short dark hair, on the shared plain body. Taken by
# compose as a face ("chinstrap beard with goatee", "yellow eyes"): the body's own hair and headwear go on it.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, head, short_hair, finish
from ps1kit import Kit
K = Kit('p_goatee', out('p_goatee'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR = '#a8754f', '#3b2514'
body(K, skin=SKIN, top='#2a2a2e')
head(K, skin=SKIN, width=.24 * .8, jaw=1.1)  # try 2: a short wide face
short_hair(K, color=HAIR)
finish(K)
