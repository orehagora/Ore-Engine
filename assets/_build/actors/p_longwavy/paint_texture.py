"""p_longwavy paint (tools/_paint_actor.py): only the hair matters on a donor; wavy locks with lit crests."""
import os, sys
sys.path.insert(0, r'tools')
from _paint_actor import paint, hair_strands
paint(os.path.dirname(os.path.abspath(__file__)), skin='#d09a74', hair='#5a3a22', face=dict(smile=.4),
      hair_style=lambda t, c: hair_strands(t, c, waves=3, seed=11, light=1.05))
