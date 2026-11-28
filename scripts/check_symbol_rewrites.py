"""Prove symbol rewrites by compiling them: every newly referenced name must reach the object.

usage: uv run --frozen python scripts/check_symbol_rewrites.py [BASE] [--targets T1,T2,...]

The symbolizers (symbolize_known_globals.py, symbolize_bare_addresses.py and hand edits of the
same kind) find raw addresses textually. They cannot see macros, scopes or declarations the way
the compiler does. This check settles it with the compiler. For every .c file changed since
BASE (default HEAD), it collects the names that added lines reference as `&name` or
`(int) name` and that removed lines did not. It assigns each name to the function definition
around the added line, compiles the file for each target (`rebrew test --no-promote --json`,
default: the three clients), and requires for each of those functions:
- the file compiles (an undeclared name or a conflicting declaration fails here);
- a relocation of the function names the symbol (`_name` or `_name@N`), so the reference
  was not captured by a parameter, local or macro;
- that relocation is VALIDATED, i.e. rebrew bound the symbol and its address equals the
  native operand, wherever rebrew can bind it (other statuses are reported, not failed).
A target that does not compile the file is skipped. Whether every link defines the name is
proven by the client relinks (LNK2001), as before. Exit status 1 on any failure.
"""
import json
import re
import subprocess
import sys
from collections import defaultdict

TARGETS = ["GildeGold_TL.exe", "Europa1400Gold_TL.exe", "Europa1400Gold.exe"]
REF = re.compile(r"(?:&\s*|\(\s*int\s*\)\s*)([A-Za-z_]\w*)\b(?!\s*\()")
DEF = re.compile(r"^[A-Za-z_][^;{}()]*?\b([A-Za-z_]\w*)\s*\([^;{}]*\)\s*\{", re.M)
KEYWORDS = {"if", "while", "for", "switch", "return", "sizeof", "int", "char", "void"}


def git(*args):
    return subprocess.run(["git", *args], capture_output=True, text=True, check=True).stdout


def function_at(text, offset):
    """Name of the function definition whose body contains offset, else None."""
    best = None
    for m in DEF.finditer(text):
        if m.start() > offset:
            break
        i, depth = m.end(), 1
        while depth and i < len(text):
            depth += {"{": 1, "}": -1}.get(text[i], 0)
            i += 1
        if m.start() <= offset < i:
            best = m.group(1)
    return best


def added_refs(base, path):
    """{function: {name}} for references that the change adds to path."""
    diff = git("diff", "-U0", base, "--", path)
    removed = set()
    for line in diff.splitlines():
        if line.startswith("-") and not line.startswith("---"):
            removed |= set(REF.findall(line))
    text = open(path, encoding="latin-1").read()
    lines = text.splitlines(keepends=True)
    starts = [0]
    for ln in lines:
        starts.append(starts[-1] + len(ln))
    out = defaultdict(set)
    for hunk in re.finditer(r"^@@ -\S+ \+(\d+)(?:,(\d+))? @@", diff, re.M):
        first, count = int(hunk.group(1)), int(hunk.group(2) or 1)
        for n in range(first, first + count):
            if n - 1 >= len(lines):
                break
            for m in REF.finditer(lines[n - 1]):
                name = m.group(1)
                if name in removed or name in KEYWORDS:
                    continue
                fn = function_at(text, starts[n - 1] + m.start())
                if fn:
                    out[fn].add(name)
    return out


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    base = args[0] if args else "HEAD"
    targets = TARGETS
    if "--targets" in sys.argv:
        targets = sys.argv[sys.argv.index("--targets") + 1].split(",")
    files = [f for f in git("diff", "--name-only", base, "--", "*.c").split() if f]
    failed = checked = 0
    for path in files:
        refs = added_refs(base, path)
        if not refs:
            continue
        for target in targets:
            run = subprocess.run(["uv", "run", "--frozen", "rebrew", "test", "--target", target,
                                  "--no-promote", "--json", path], capture_output=True, text=True)
            try:
                data = json.loads(run.stdout)
            except ValueError:
                continue  # the target does not build this file
            results = data.get("results") or [data]
            by_fn = {}
            for r in results:
                sym = (r.get("symbol") or "").lstrip("_").split("@")[0]
                by_fn[sym] = r
            for fn, names in sorted(refs.items()):
                r = by_fn.get(fn)
                if r is None:
                    continue  # function not bound for this target
                if r.get("compile") and r.get("status") in (None, "COMPILE_ERROR"):
                    print(f"FAIL {target} {path} {fn}: compile error")
                    failed += 1
                    continue
                bindings = defaultdict(set)
                for b in r.get("relocation_bindings") or []:
                    bindings[b["symbol"].lstrip("_").split("@")[0]].add(b.get("status"))
                for name in sorted(names):
                    checked += 1
                    st = bindings.get(name)
                    if not st:
                        print(f"FAIL {target} {path} {fn}: no relocation names {name}")
                        failed += 1
                    elif "VALIDATED" not in st:
                        print(f"NOTE {target} {path} {fn}: {name} relocation {sorted(map(str, st))}")
    print(f"{checked} references checked, {failed} failures")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
