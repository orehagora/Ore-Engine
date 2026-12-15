"""s_tee_m paint (tools/_paint_actor.py): plain grey tee, dark trousers, trainers, bare arms, a young man's face."""
import os, sys
sys.path.insert(0, r'tools')
from _paint_actor import paint, hair_crop
paint(os.path.dirname(os.path.abspath(__file__)), skin='#c89270', hair='#3a2a1e', iris='#4a3020',
      face=dict(smile=.2, brow_weight=1.3), hair_style=hair_crop, bare=('uparm_L', 'forearm_L'))
