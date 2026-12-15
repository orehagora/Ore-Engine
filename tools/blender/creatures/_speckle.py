# Fine pixel speckle for the beast and nature sets (judge, try 1: "everything reads as untextured clay"): after the
# shared painter (props/_rebuild_paint.py, not changed) writes texture.png, every texel gets one of three close tones
# (2-4 px clumps mixed with single pixels), so hide, wool, leaves, bark and rock read as PS1 pixel noise.
#   import _speckle; _speckle.hook(amp=.13)      # before P.finish()
import os, subprocess, random
_run = subprocess.run


def speckle(png, amp=.13, seed=1):
    import numpy as np
    from PIL import Image
    a = np.asarray(Image.open(png).convert('L')).astype(float); H, W = a.shape; r = np.random.default_rng(seed)
    tones = np.array([-amp, 0.0, amp * .85])
    one = tones[r.integers(0, 3, (H, W))]                                                  # single pixels
    two = np.kron(tones[r.integers(0, 3, ((H + 1) // 2, (W + 1) // 2))], np.ones((2, 2)))[:H, :W]   # 2 px clumps
    m = 1 + .55 * one + .6 * two
    g = np.clip(a * m, 70, 250).astype(np.uint8)
    Image.merge('RGB', (Image.fromarray(g),) * 3).save(png)


def hook(amp=.13):
    """speckle the texture right after the painter subprocess, before the model is written with it"""
    def run(cmd, *a, **k):
        res = _run(cmd, *a, **k)
        if isinstance(cmd, list) and any(str(c).endswith('_rebuild_paint.py') for c in cmd):
            _run(['python', os.path.abspath(__file__), os.path.join(cmd[-1], 'texture.png'), str(amp), str(random.Random(cmd[-1]).randint(0, 9999))], check=True)   # system python has PIL
        return res
    subprocess.run = run


if __name__ == '__main__':
    import sys; speckle(sys.argv[1], float(sys.argv[2]), int(sys.argv[3]))
