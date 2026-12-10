import contextlib
import runpy
import sys
from pathlib import Path

n = int(sys.argv[1])
out_dir = Path(sys.argv[2])

generate = Path(__file__).with_name("generate.py")

sys.path.insert(0, str(generate.parent.resolve()))

out_dir.mkdir(parents=True, exist_ok=True)

for i in range(1, n + 1):
    with open(out_dir / f"{i}.in", "w") as f:
        with contextlib.redirect_stdout(f):
            runpy.run_path(str(generate), run_name="__main__")
