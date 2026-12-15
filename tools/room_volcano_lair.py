"""Write library/pregen/rooms/volcano_lair.json (second pass, 8 Dec 2026).

Camera: level, centred view from in front of the seat, fitted with tools/room_fit_camera.py on the chair top, arm
rests, seat front and desk edges. Shell: scaled 1.39x and turned 3.57 degrees so the fence posts, lava and doorway land
where the reference shows them from that camera (random search over scale, x, z, yaw on projected landmarks); the
floor stays at y 0 (p.y = -0.3 * scale, the model's bottom is the lava bed 0.3 m under the floor).
    python tools/room_volcano_lair.py
"""
import json

S = 1.39
P = 'library/pregen/rooms/volcano_lair.json'
r = json.load(open(P, encoding='utf-8'))
r.update(seat=[0.0, 0.0, 0.0], cam={'p': [0.0, 1.45, 1.8], 'look': [0.0, 0.85, -0.1], 'fov': 56.0},
         ambient='#6a4c4a', keyboard=[0.0, 0.8, 0.6], mouse=[-0.52, 0.8, 0.6])
it = {i['glb'].split('/')[-1][:-4]: i for i in r['items']}
it['volcano_lair_shell'].update(p=[1.01, round(-0.3 * S, 3), -1.95], yaw=3.57, scale=S)
it['volcano_lair_shell']['c'].update(stone='#7e7478', rock_hot='#a83c22', floor='#3e3438')
it['volcano_lair_chair'].update(p=[0.0, 0.0, 0.0])
it['volcano_lair_chair']['c'].update(metal='#7a7074', cushion='#d8382a')
it['volcano_lair_desk'].update(p=[0.0, 0.0, 0.65], c={'stone': '#4e4448'})
it['keyboard'].update(p=[0.0, 0.74, 0.64], c={'plastic': '#5c5860', 'keys': '#4a4a50'})
it['volcano_lair_mouse'].update(p=[-0.52, 0.74, 0.62])
it['volcano_lair_mouse']['c'].update(plastic='#6a6268')
it['volcano_lair_mic'].update(p=[1.009, 0.564, 0.321])
it['volcano_lair_mic']['c'].update(mic='#221c1e', mesh='#6e6a6c')
json.dump(r, open(P, 'w', encoding='utf-8'), indent=1)
print('wrote', P)
