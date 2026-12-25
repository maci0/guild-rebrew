"""Idempotently reapply top-level German replay edits flagged by `scripts/de_port_edits.py`.

usage: uv run --frozen python scripts/de_replay_fixups.py [--names names.json --data-from REF]

Writes in place on import (no dry-run):
- Adds `#include "d2_capacity.h"` (relative in `d2.v1/`, full path elsewhere) where `d2_ELEMENT_CAPACITY` is used.
- Replaces client `d2_GUI_ID_LIMIT 0x400` in `d2_SetElementValue.c` (preserving `REBREW_GOLD` `0x300`).
- Guards legacy `void __cdecl LogMessageInternal(...)` in `Error.c` with `#if !defined(REBREW_SERVERDE)` (no-op on current `/Gd` tree where `serverde_build.h` compiles out logging).
- With `--names` and `--data-from`, appends data-global renames from `rebrew-data.toml` since `REF`.
"""

import json
import re
import subprocess
import sys
import tomllib
from pathlib import Path

INC = re.compile(r'^\s*#\s*include\s*"[^"]*d2_capacity\.h"', re.MULTILINE)
for f in subprocess.run(
    ["git", "grep", "-l", "d2_ELEMENT_CAPACITY", "--", "src/*.c"],
    capture_output=True,
    text=True,
    check=False,
).stdout.split():
    p = Path(f)
    t = p.read_text(encoding="latin-1")
    if INC.search(t):
        continue
    inc = (
        '#include "d2_capacity.h"'
        if f.startswith("src/Develop/Units/d2.v1/")
        else '#include "Develop/Units/d2.v1/d2_capacity.h"'
    )
    p.write_text(inc + "\n" + t, encoding="latin-1", newline="")
    print("include", f)
for p in sorted(Path("src").rglob("d2_SetElementValue.c")):
    t = p.read_text(encoding="latin-1")
    t2 = t
    if not INC.search(t2):
        t2 = t2.replace(
            '#include "d2_gui.h"\n', '#include "d2_gui.h"\n#include "d2_capacity.h"\n', 1
        )
    t2 = re.sub(
        r"(#else\n#define d2_GUI_POOL [^\n]*\n)#define d2_GUI_ID_LIMIT 0x400\n",
        r"\1#define d2_GUI_ID_LIMIT d2_ELEMENT_CAPACITY\n",
        t2,
    )
    if t2 != t:
        p.write_text(t2, encoding="latin-1", newline="")
        print("limit", p)
for p in sorted(Path("src").rglob("Error.c")):
    t = p.read_text(encoding="latin-1")
    sig = "void __cdecl LogMessageInternal(char* module, unsigned int line, char* msg, int severity)\n{"
    if sig not in t or "the German server has no LogMessageInternal" in t:
        continue
    start = t.rfind("\n\n", 0, t.index(sig)) + 2
    while t[start:].startswith("/*") and not t[start:].startswith("/* ADDRESS"):
        start = t.index("*/", start) + 3
    end = t.index("\n}\n", t.index(sig)) + 3
    t = (
        t[:start]
        + "#if !defined(REBREW_SERVERDE) /* the German server has no LogMessageInternal (serverde_build.h) */\n"
        + t[start:end]
        + "#endif\n"
        + t[end:]
    )
    p.write_text(t, encoding="latin-1", newline="")
    print("guard", p)
if "--names" in sys.argv and "--data-from" not in sys.argv:
    print(__doc__.splitlines()[2], file=sys.stderr)
    raise SystemExit(2)
if "--names" in sys.argv:
    names_path = sys.argv[sys.argv.index("--names") + 1]
    ref = sys.argv[sys.argv.index("--data-from") + 1]
    names = json.loads(Path(names_path).read_text())
    old = tomllib.loads(
        subprocess.run(
            ["git", "show", f"{ref}:rebrew-data.toml"], capture_output=True, text=True, check=True
        ).stdout
    )
    new = tomllib.loads(Path("rebrew-data.toml").read_text())
    n = 0
    for k, v in old.items():
        if (
            isinstance(v, dict)
            and v.get("name")
            and isinstance(new.get(k), dict)
            and new[k].get("name")
            and new[k]["name"] != v["name"]
        ):
            names.setdefault(v["name"], new[k]["name"])
            n += 1
    Path(names_path).write_text(json.dumps(names))
    print("data renames", n)
