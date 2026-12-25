"""
Name:        decompile.py
Description: runs the shared core's decompile.py (tools/core) for this game: the program's C from the ROM and symbols.txt
Version:     0.1.0
Created:     25-10-2026
Modified:    24-12-2026
Author:      Sebastian Toyos

The script is the core's (arcade-decomp, which tools/core holds); tools/game_profile.py tells it about this game.
Its usage is the core's, but for where it writes: build/decompiled, and never src/. The C of src/ came from here and was
finished by hand on 23/24-12-2026 (docs/history.md): it is kept by hand from then on.
"""
import runpy
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]
if not {"--out", "--check"} & set(sys.argv):
    sys.argv += ["--out", str(TOOLS.parent / "build" / "decompiled")]
elif "--out" in sys.argv and Path(sys.argv[sys.argv.index("--out") + 1]).resolve() == TOOLS.parent / "src":
    raise SystemExit("src/ is kept by hand: decompile.py writes elsewhere")
runpy.run_path(str(TOOLS / "core" / "decompile.py"), run_name="__main__")
