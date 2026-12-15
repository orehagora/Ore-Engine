"""p_bigafro paint (tools/_paint_actor.py): only the hair matters on a donor; broad light and shade per lump (try 2: small painted blobs read as pebbles)."""
import os, sys
sys.path.insert(0, r'tools')
from _paint_actor import paint, hair_broad
paint(os.path.dirname(os.path.abspath(__file__)), skin='#c99573', hair='#3a2a2e', face=dict(smile=.2),
      hair_style=hair_broad)
