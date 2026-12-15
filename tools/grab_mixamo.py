"""Copies the newest Mixamo download (the browser pane leaves it in Downloads as <id>.tmp) to assets/anims/mixamo_fbx/<name>.fbx.
python tools/grab_mixamo.py <clip name>"""
import glob, os, shutil, sys, time
dl = os.path.join(os.path.expanduser("~"), "Downloads")
fs = [f for f in glob.glob(os.path.join(dl, "*.tmp")) + glob.glob(os.path.join(dl, "*.fbx")) if open(f, "rb").read(11) == b"Kaydara FBX" and time.time() - os.path.getmtime(f) < 90]
if not fs: sys.exit("no fresh FBX download found")
src = max(fs, key=os.path.getmtime)
dst = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "assets", "anims", "mixamo_fbx", sys.argv[1] + ".fbx")
shutil.copy(src, dst); print("saved", sys.argv[1], os.path.getsize(dst), "bytes from", os.path.basename(src))
