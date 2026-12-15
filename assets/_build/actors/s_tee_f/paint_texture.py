"""s_tee_f paint (tools/_paint_actor.py): plain cream tee, jeans, white trainers, bare arms, a soft young face."""
import os, sys
sys.path.insert(0, r'tools')
from _paint_actor import paint, hair_strands
paint(os.path.dirname(os.path.abspath(__file__)), skin='#d7a07c', hair='#4a3224', iris='#6a3816',
      face=dict(smile=.9, lash=1.3, brow_weight=1.5, eye_open=1.15, lips='#b8484a', blush=.5), hair_style=lambda t, c: hair_strands(t, c, seed=3),
      bare=('uparm_L', 'forearm_L'))
