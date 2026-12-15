"""p_flattop paint (tools/_paint_actor.py): only the hair matters on a donor; a close-cropped dark cap."""
import os, sys
sys.path.insert(0, r'tools')
from _paint_actor import paint, hair_crop
paint(os.path.dirname(os.path.abspath(__file__)), skin='#a8754f', hair='#3b2514', hair_style=hair_crop)
