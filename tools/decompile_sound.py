"""
Name:        decompile_sound.py
Description: runs the shared core's decompile_sound.py (tools/core) for this game: the sound program's C from the ROM and sound_symbols.txt
Version:     0.1.0
Created:     25-10-2026
Modified:    26-12-2026
Author:      Sebastian Toyos

The script is the core's (arcade-decomp, which tools/core holds); tools/game_profile.py tells it about this game.
Its usage is the core's, but for where it writes: build/decompiled/sound, and never src/sound, which came from here and was
finished by hand on 26-12-2026.
"""
import runpy
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]
if not {"--out", "--check"} & set(sys.argv):
    OUT = TOOLS.parent / "build" / "decompiled" / "sound"
    OUT.mkdir(parents=True, exist_ok=True)
    sys.argv += ["--out", str(OUT)]
elif "--out" in sys.argv and Path(sys.argv[sys.argv.index("--out") + 1]).resolve() == TOOLS.parent / "src" / "sound":
    raise SystemExit("src/sound is kept by hand: decompile_sound.py writes elsewhere")
runpy.run_path(str(TOOLS / "core" / "decompile_sound.py"), run_name="__main__")
