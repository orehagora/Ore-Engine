"""Blender wrapper: rebuild a ps1kit character UNPOSED (identity joint rotations, ready to animate) into another folder.
blender -b --factory-startup --python export_actor.py -- <build script> <out folder>
The kit's own out folder is never touched."""
import sys, os, runpy
src, out = sys.argv[sys.argv.index('--') + 1:][:2]
os.environ['PS1KIT_NOPOSE'] = '1'
sys.path.insert(0, __import__('os').environ.get('PS1KIT_DIR', 'ps1kit'))
import ps1kit
_init, _finish = ps1kit.Kit.__init__, ps1kit.Kit.finish
ps1kit.Kit.__init__ = lambda s, name, o, *a, **k: _init(s, name, out, *a, **k)
ps1kit.Kit.finish = lambda s, render=True: _finish(s, render=False)
runpy.run_path(src, run_name='__main__')
