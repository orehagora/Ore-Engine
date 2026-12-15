"""python tools/room_seated_sheet.py <out.png> <room prompt> [<room prompt> ...]
One webcam picture per room prompt with the current streamer seated, on one sheet (4x, labelled).
Each picture is OreEngine --shot on a scratch library whose current room is that prompt: silent, hidden, the real
library is only read."""
import json, os, subprocess, sys, tempfile, shutil
from PIL import Image, ImageDraw

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE = os.path.join(ROOT, "engine", "build", "bin", "RelWithDebInfo", "OreEngine.exe")
out, rooms = sys.argv[1], sys.argv[2:]
lib = json.load(open(os.path.join(ROOT, "library", "prompts.json"), encoding="utf-8"))
cells = []
for room in rooms:
    assert room in lib["room"], "no room record: " + room
    work = tempfile.mkdtemp(prefix="seated_")
    for f in ("requests.json", "words_learned.json", "tune.json"):
        shutil.copy(os.path.join(ROOT, "library", f), work)
    lib["current"]["room"] = room
    json.dump(lib, open(os.path.join(work, "prompts.json"), "w", encoding="utf-8"))
    shots = os.path.join(work, "shots")
    subprocess.run([EXE, "--shot", shots], cwd=os.path.join(ROOT, "engine"), env=dict(os.environ, STREAM_LIBRARY=work),
                   capture_output=True, timeout=300)
    pic = os.path.join(shots, "room.png")
    cell = Image.open(pic).convert("RGB") if os.path.exists(pic) else Image.new("RGB", (120, 82), "red")  # red = no picture
    cells.append((room, cell.resize((480, 328), Image.NEAREST)))
    shutil.rmtree(work, ignore_errors=True)
cols = 4
sheet = Image.new("RGB", (480 * cols, 348 * -(-len(cells) // cols)), "black")
draw = ImageDraw.Draw(sheet)
for i, (room, cell) in enumerate(cells):
    x, y = (i % cols) * 480, (i // cols) * 348
    sheet.paste(cell, (x, y + 20))
    draw.text((x + 4, y + 4), room, fill="white")
sheet.save(out)
print("wrote", out, len(cells), "rooms")
