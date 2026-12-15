import os, sys
sys.path.insert(0, r'tools')
from _paint_actor import paint, hair_crop
paint(os.path.dirname(os.path.abspath(__file__)), skin='#a8754f', hair='#2a1a12', hair_style=hair_crop)
