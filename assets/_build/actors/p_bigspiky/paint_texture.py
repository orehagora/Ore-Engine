"""p_bigspiky paint (tools/_paint_actor.py): only the hair matters on a donor; flat spikes with a lit middle plane."""
import os, sys
sys.path.insert(0, r'tools')
from _paint_actor import paint, blade_shade
paint(os.path.dirname(os.path.abspath(__file__)), skin='#e2b48c', hair='#9ab8c0', hair_style=blade_shade)
