"""Port function-level source edits of an earlier branch onto the current tree.

usage: uv run --frozen python scripts/de_port_edits.py <base-ref> <edited-ref> <files.txt> [--names names.json] [--apply]

For every file listed (paths as of <base-ref>), the functions whose text differs between
<base-ref> and <edited-ref> (ADDRESS anchor lines ignored) are located in the current tree by
their definition name. If the current definition still equals the <base-ref> one (whitespace and
anchors ignored), it is replaced by the <edited-ref> definition; otherwise it is reported for a
manual merge. Lines added outside function bodies (declarations, includes, macros) are inserted at
the top of the current file unless already present. Prints a report; nothing is written without
--apply.
"""

import json
import re
import subprocess
import sys
from collections import defaultdict
from pathlib import Path

if len(sys.argv) < 4:
    print(__doc__.splitlines()[2], file=sys.stderr)
    raise SystemExit(2)
base, edited, listing = sys.argv[1], sys.argv[2], sys.argv[3]
apply = "--apply" in sys.argv
if "--names" in sys.argv and sys.argv.index("--names") + 1 >= len(sys.argv):
    print(__doc__.splitlines()[2], file=sys.stderr)
    raise SystemExit(2)
RENAMED: dict[str, str] = (
    json.loads(Path(sys.argv[sys.argv.index("--names") + 1]).read_text())
    if "--names" in sys.argv
    else {}
)


def renamed(text: str) -> str:
    """Old definition and callee names rewritten to their current names (whole identifiers)."""
    if not RENAMED:
        return text
    return re.sub(r"\b[A-Za-z_]\w*\b", lambda m: RENAMED.get(m.group(0), m.group(0)), text)


ANCHOR = re.compile(r"^/\* ADDRESS: \w+ 0x[0-9a-f]+ \*/\n", re.MULTILINE)
DEF = re.compile(
    r"^[A-Za-z_][\w \t\*\(\)]*?\b([A-Za-z_]\w*)\s*\(([^;{}]|\n)*?\)\s*\{", re.MULTILINE
)


def show(ref: str, path: str) -> str | None:
    r = subprocess.run(
        ["git", "show", f"{ref}:{path}"],
        capture_output=True,
        text=True,
        encoding="latin-1",
        check=False,
    )
    return r.stdout if r.returncode == 0 else None


def defs(text: str) -> dict[str, list[tuple[int, int]]]:
    """Name -> (start, end) of each definition (signature through closing brace); duplicates keep a list."""
    out = defaultdict(list)
    for m in DEF.finditer(text):
        name = m.group(1)
        if name in ("if", "while", "for", "switch", "return", "sizeof"):
            continue
        i, d = m.end(), 1
        while d and i < len(text):
            d += {"{": 1, "}": -1}.get(text[i], 0)
            i += 1
        out[name].append((m.start(), i))
    return out


def norm(s: str) -> str:
    return re.sub(r"\s+", " ", ANCHOR.sub("", s)).strip()


def find_current(name: str, hint_paths: list[Path]) -> Path | None:
    for p in hint_paths:
        if p.exists():
            d = defs(p.read_text(encoding="latin-1")).get(name)
            if d:
                return p
    r = subprocess.run(
        ["git", "grep", "-l", "-E", rf"\b{name}\s*\(", "--", "src"],
        capture_output=True,
        text=True,
        check=False,
    )
    for f in r.stdout.split():
        if f.endswith(".c") and defs(Path(f).read_text(encoding="latin-1")).get(name):
            return Path(f)
    return None


report = defaultdict(list)
writes: dict[Path, str] = {}
for old_path in [line.strip() for line in Path(listing).read_text().splitlines() if line.strip()]:
    b, e = show(base, old_path), show(edited, old_path)
    if b is None or e is None:
        report["missing in refs"].append(old_path)
        continue
    bd, ed = defs(b), defs(e)
    changed = [
        n
        for n in ed
        if n in bd
        and len(ed[n]) == len(bd[n])
        and any(
            norm(b[s:t_end]) != norm(e[s2:t2_end])
            for (s, t_end), (s2, t2_end) in zip(bd[n], ed[n], strict=True)
        )
    ]

    # text outside definitions
    def outside(text: str, d: dict[str, list[tuple[int, int]]]) -> str:
        spans = sorted(x for v in d.values() for x in v)
        out, last = [], 0
        for s, span_end in spans:
            out.append(text[last:s])
            last = span_end
        out.append(text[last:])
        return "".join(out)

    added_top = [
        line
        for line in ANCHOR.sub("", outside(e, ed)).splitlines()
        if line.strip() and line not in ANCHOR.sub("", outside(b, bd)).splitlines()
    ]
    for name in changed:
        cur = find_current(RENAMED.get(name, name), [Path(old_path)])
        if cur is None:
            report["definition not found"].append(f"{old_path}:{name}")
            continue
        t = writes.get(cur) or cur.read_text(encoding="latin-1")
        cd = defs(t)[RENAMED.get(name, name)]
        bi = [norm(renamed(b[s:x])) for s, x in bd[name]]
        ei = [renamed(e[s:x]) for s, x in ed[name]]
        done = False
        # every alternative definition (#if copies), back to front
        for s, x in sorted(cd, reverse=True):
            cur_norm = norm(t[s:x])
            for j, bn in enumerate(bi):
                if cur_norm == bn and norm(ei[j]) != bn:
                    t = t[:s] + ANCHOR.sub("", ei[j]) + t[x:]
                    done = True
                    break
        if done:
            writes[cur] = t
            report["ported"].append(f"{cur}:{name}")
        else:
            report["changed upstream, merge by hand"].append(f"{old_path}:{name} -> {cur}")
    if added_top:
        cur = (
            find_current(RENAMED.get(changed[0], changed[0]), [Path(old_path)])
            if changed
            else (Path(old_path) if Path(old_path).exists() else None)
        )
        if cur is None:
            report["top-level lines without target"].append(old_path)
            continue
        t = writes.get(cur) or cur.read_text(encoding="latin-1")
        decl = re.compile(
            r"^\s*(extern\s|__declspec\(dllimport\)|typedef\s|[A-Za-z_][\w\s\*]*\([^;{]*\)\s*;\s*$)"
        )
        other = [line for line in added_top if not decl.match(line)]
        if other:
            report["non-declaration top-level lines, merge by hand"].append(
                f"{old_path}: {other[:3]}"
            )
        new = [
            renamed(line)
            for line in added_top
            if decl.match(line) and renamed(line) not in t.splitlines()
        ]
        if new:
            t = "\n".join(new) + "\n" + t
            writes[cur] = t
            report["top lines added"].append(f"{cur}: {len(new)}")
for k, v in report.items():
    print(f"{k}: {len(v)}")
    if k not in {"ported", "top lines added"}:
        for item in v[:40]:
            print("   ", item)
if apply:
    for p, text_out in writes.items():
        p.write_text(text_out, encoding="latin-1", newline="")
    print("written", len(writes))
