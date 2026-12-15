"""p_softfluff paint (tools/_paint_actor.py): only the hair matters on a donor. Soft fluffy layered hair: fine strands
with lit ridges and cool shade between the layers, value only so the record's pale cyan tint recolours it."""
import os, sys
sys.path.insert(0, r'tools')
from _paint_actor import paint, hair_strands
paint(os.path.dirname(os.path.abspath(__file__)), skin='#e2b48c', hair='#c8eef2',
      hair_style=lambda tile, hair: hair_strands(tile, hair, seed=11, light=.95))
