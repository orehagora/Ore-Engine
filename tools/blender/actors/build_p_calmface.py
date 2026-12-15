# p_calmface: head donor (26 Nov 2026), a slim young man of about 20: a narrow face with a POINTED chin, light tan
# skin, calm half-lidded blue eyes with dark upper lids, a small flat closed mouth (paint), short hair, on the shared
# plain body. Taken by compose as a face ("calm half-lidded young face"): the body's own hair and headwear go on it.
import sys, os, math; HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from _p_body import out, body, head, short_hair, finish
from ps1kit import Kit
K = Kit('p_calmface', out('p_calmface'), tex=(256, 128), tri_budget=(700, 1000))
SKIN, HAIR = '#e2b48c', '#4a3a2a'
body(K, skin=SKIN, top='#c8c0cc')
# try 2 vs the owner's picture (head judged 68: 'a long adult face, frowning'): the kit's anime head - shorter, rounder,
# big eyes set low and wide, tiny nose and mouth - kept as deep as the real head so grafted hair still covers the skull
head(K, skin=SKIN, style='anime', width=.24 * .72, depth=.24 * .84, jaw=.95, nose=.8)
# try 3 (head judged 76, 'a small child/doll'): the lower face narrows to a soft pointed chin, and the eyes stay as
# wide but a third flatter (almond; the lid line is paint)
hp = K.parts['head']; mz = K.marks['mouth'][2]; chin = min(v.z for v in hp.verts)
for v in hp.verts:
    if v.z < mz + .02: k = (mz + .02 - v.z) / (mz + .02 - chin); v.x *= 1 - .3 * k
K._eye = (K._eye[0], K._eye[1] * .68)
# the anime mouth sits on the chin's lowest ring, which the tall roll neck hides on pvstelblu: raise it 1.8 cm (the
# mouth is texture only, so this moves the painted mouth and its animation target together)
m = K.marks['mouth']; K.marks['mouth'] = (m[0], m[1] - .004, m[2] + .018)
short_hair(K, color=HAIR)
finish(K)
