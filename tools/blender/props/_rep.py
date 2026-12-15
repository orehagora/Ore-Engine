# python _rep.py file old new [old new ...] : exact text replacements in a build script (each old text must exist)
import sys
f = sys.argv[1]; s = open(f, encoding='utf8').read(); a = sys.argv[2:]
for o, n in zip(a[::2], a[1::2]):
    assert o in s, (f, o); s = s.replace(o, n)
open(f, 'w', encoding='utf8').write(s)
