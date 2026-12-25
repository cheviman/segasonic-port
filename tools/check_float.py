"""Lists the float instructions in a build's objects of the game's C, which has no float: each is one MSVC 14.50 put in
place of an integer sum of a place's step (addss over registers nothing loads).   py tools/check_float.py BUILD_DIR (the folder of cmake/)"""
import re, subprocess, sys, glob
from concurrent.futures import ThreadPoolExecutor
D = sorted(glob.glob(r'C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Tools\MSVC\*\bin\Hostx64\x64\dumpbin.exe'))[-1]
BAD = re.compile(r'\b(add|sub|mul|div|min|max|sqrt|cvt\w*|comi|ucomi)(ss|sd|ps|pd|2ss|2sd|2si)?\b')
FLOAT = re.compile(r'\b(v?(add|sub|mul|div|sqrt)(ss|sd|ps|pd)|cvt\w+|u?comis[sd])\b')
def one(o):
    t = subprocess.run([D, '/disasm:nobytes', o], capture_output=True, text=True, errors='replace').stdout
    return o, [l.strip() for l in t.splitlines() if FLOAT.search(l)]
objs = sorted(glob.glob(sys.argv[1] + r'\cmake\sonic_game.dir\Release\*.obj'))
with ThreadPoolExecutor(12) as p: r = list(p.map(one, objs))
n = 0
for o, l in r:
    if l: n += len(l); print(f"{o.rsplit(chr(92),1)[-1]:28} {len(l):4}  {l[0]}")
print(f"{len(objs)} objects, {n} float instructions")
