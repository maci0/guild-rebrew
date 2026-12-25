"""Remove unused local variables reported by MSVC C4101, verified by bytes.

Usage:
    uv run --frozen python scripts/drop_unused_locals.py LOG [LOG...]
        [--dry-run | --apply] [--skip-list FILE] [--json] [--timeout SECONDS]

LOG files are captured build output containing lines such as
``he_RunChildBirth.c(22) : warning C4101: '_dummy_15' : unreferenced local
variable``. By default the tool runs in ``--dry-run`` mode: it lists the
candidates and writes nothing.

With ``--apply`` it trials each file's candidates and keeps a removal only
when ``rebrew test <file> --source-targets --no-promote --json`` reports the
same status, similarity and match count for every row before and after. Rebrew's matcher
can inject unused locals to change the stack frame, so some unused locals are
load-bearing; those are reverted and reported as ``frame-affecting``. Each
trial restores ``rebrew-functions.toml`` to its pre-trial bytes.

Only the declaration line changes. The tool skips (and reports) candidates in
headers, ``static`` locals, initializers that may have side effects, and
declarations it cannot parse on one line. One ``rebrew test`` runs at a time.
"""

from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from dataclasses import dataclass, field
from pathlib import Path
from typing import Any

WARNING_RE = re.compile(
    r"^(?P<path>[^\s(][^(]*?\.(?:c|h|cpp))\((?P<line>\d+)\)\s*:\s*"
    r"warning C4101:\s*'(?P<name>[A-Za-z_][A-Za-z0-9_]*)'"
)
IDENT_RE = re.compile(r"[A-Za-z_][A-Za-z0-9_]*")
COMMENT_RE = re.compile(r"/\*.*?\*/")
STMT_END_RE = re.compile(r"[;{}]\s*$|^\s*#|^\s*$|\*/\s*$")
CALL_RE = re.compile(r"[A-Za-z_][A-Za-z0-9_]*\s*\(")
SIDE_EFFECT_RE = re.compile(r"\+\+|--|(?<![=!<>])=(?!=)|[-+*/%&|^]=|<<=|>>=")
QUALIFIERS = {"const", "volatile"}
DEFAULT_TIMEOUT = 900.0
METADATA = "rebrew-functions.toml"


@dataclass(frozen=True, order=True)
class Candidate:
    """One C4101 warning resolved to a repository-relative path."""

    path: str
    line: int
    name: str


@dataclass
class Report:
    """Per-run outcome lists, each sorted for stable output."""

    removed: list[Candidate] = field(default_factory=list)
    frame_affecting: list[Candidate] = field(default_factory=list)
    skipped: list[tuple[Candidate, str]] = field(default_factory=list)


def _relativize(raw: str, root: Path) -> str | None:
    r"""Map a compiler path (Wine ``Z:\\...``, POSIX or relative) into the repo."""
    path = raw.replace("\\", "/")
    if re.match(r"^[A-Za-z]:/", path):
        path = path[2:]
    root_s = str(root).rstrip("/") + "/"
    if path.startswith(root_s):
        return path[len(root_s) :]
    parts = path.split("/")
    for i in range(len(parts)):
        tail = "/".join(parts[i:])
        if tail and (root / tail).is_file():
            return tail
    return None


def parse_logs(texts: list[str], root: Path) -> tuple[list[Candidate], list[str]]:
    """Return unique candidates and the warning paths outside the repository."""
    found: set[Candidate] = set()
    unknown: set[str] = set()
    for text in texts:
        for line in text.splitlines():
            m = WARNING_RE.match(line.strip())
            if not m:
                continue
            rel = _relativize(m.group("path"), root)
            if rel is None:
                unknown.add(m.group("path"))
                continue
            found.add(Candidate(rel, int(m.group("line")), m.group("name")))
    return sorted(found), sorted(unknown)


def _split_top(text: str) -> list[tuple[int, int]]:
    """Spans of comma-separated parts outside brackets, strings and chars."""
    spans: list[tuple[int, int]] = []
    depth = 0
    start = 0
    i = 0
    while i < len(text):
        ch = text[i]
        if ch in "\"'":
            j = i + 1
            while j < len(text) and text[j] != ch:
                j += 2 if text[j] == "\\" else 1
            i = j + 1
            continue
        if ch in "([{":
            depth += 1
        elif ch in ")]}":
            depth -= 1
        elif ch == "," and depth == 0:
            spans.append((start, i))
            start = i + 1
        i += 1
    spans.append((start, len(text)))
    return spans


def _declared_name(part: str) -> str | None:
    """Return the declarator identifier: the last one before any initializer or array bound."""
    head = part.split("=", 1)[0]
    head = re.sub(r"\[[^\]]*\]", "", head)
    head = re.sub(r"\)\s*\([^()]*\)\s*$", ")", head)
    names = [n for n in IDENT_RE.findall(head) if n not in QUALIFIERS]
    return names[-1] if names else None


def _initializer_is_pure(init: str) -> bool:
    """Report whether an initializer is side-effect free (literals, names, casts, arithmetic)."""
    if SIDE_EFFECT_RE.search(init):
        return False
    return all(m.group(0).rstrip("(").strip() == "sizeof" for m in CALL_RE.finditer(init))


def remove_declarator(line: str, name: str) -> tuple[str | None, str | None]:
    """Remove ``name`` from a one-line declaration.

    Returns ``(new_line, None)`` where ``new_line`` is None when the whole line
    goes, or ``(line, reason)`` when the candidate must be skipped.
    """
    code = COMMENT_RE.sub(lambda m: " " * len(m.group(0)), line.rstrip("\n"))
    if "//" in code or "/*" in code or "{" in code or "}" in code:
        return line, "unparsed"
    stripped = code.strip()
    if not stripped.endswith(";") or stripped.count(";") != 1 or stripped.startswith("#"):
        return line, "unparsed"
    words = IDENT_RE.findall(stripped)
    if not words or words[0] in {"return", "for", "if", "while", "switch", "case", "goto"}:
        return line, "unparsed"
    if "static" in words or "extern" in words:
        return line, "static"
    semi = code.rindex(";")
    body_start = len(code) - len(code.lstrip())
    body = code[body_start:semi]
    spans = _split_top(body)
    names = [_declared_name(body[a:b]) for a, b in spans]
    if names.count(name) != 1:
        return line, "unparsed"
    idx = names.index(name)
    a, b = spans[idx]
    part = body[a:b]
    if "=" in part and not _initializer_is_pure(part.split("=", 1)[1]):
        return line, "side-effect initializer"
    if len(spans) == 1:
        tail = line.rstrip("\n")[semi + 1 :].strip()
        if tail and not re.fullmatch(r"(/\*.*?\*/\s*)+", tail):
            return line, "unparsed"
        return None, None
    abs_a, abs_b = body_start + a, body_start + b
    if idx > 0:
        prev_end = body_start + spans[idx - 1][1]
        new = line[:prev_end] + line[abs_b:]
    else:
        # First declarator: keep the shared specifiers, drop the declarator and its comma.
        m = re.search(rf"[\s*()]*\b{re.escape(name)}\b", part)
        if m is None:
            return line, "unparsed"
        decl_start = m.start()
        while decl_start > 0 and part[decl_start - 1] in " \t*(":
            decl_start -= 1
        specifiers = part[:decl_start]
        if not IDENT_RE.search(specifiers):
            return line, "unparsed"
        next_a = body_start + spans[1][0]
        rest = line[next_a:].lstrip(" \t")
        new = line[: abs_a + decl_start].rstrip(" \t") + " " + rest
    return new, None


def _preceded_by_statement_end(lines: list[str], idx: int) -> bool:
    """Report whether the line begins a statement rather than continuing one."""
    for j in range(idx - 1, -1, -1):
        prev = lines[j]
        if prev.strip():
            return bool(STMT_END_RE.search(prev.rstrip("\n")))
    return True


def edit_source(text: str, cands: list[Candidate]) -> tuple[str, list[tuple[Candidate, str]]]:
    """Apply candidate removals to ``text``; return the new text and skipped candidates."""
    lines = text.splitlines(keepends=True)
    skipped: list[tuple[Candidate, str]] = []
    drop: set[int] = set()
    for cand in sorted(cands, key=lambda c: (c.line, c.name)):
        idx = cand.line - 1
        if idx < 0 or idx >= len(lines) or idx in drop:
            skipped.append((cand, "line not found"))
            continue
        if not _preceded_by_statement_end(lines, idx):
            skipped.append((cand, "unparsed"))
            continue
        new, reason = remove_declarator(lines[idx], cand.name)
        if reason is not None:
            skipped.append((cand, reason))
        elif new is None:
            drop.add(idx)
        else:
            lines[idx] = new
    return "".join(line for i, line in enumerate(lines) if i not in drop), skipped


def _rows(root: Path, rel: str, timeout: float) -> dict[str, tuple[str, str, str]] | None:
    """Status and similarity per row from ``rebrew test --source-targets``; None on failure."""
    cmd = [
        "uv",
        "run",
        "--frozen",
        "rebrew",
        "test",
        rel,
        "--source-targets",
        "--no-promote",
        "--json",
    ]
    try:
        proc = subprocess.run(  # noqa: S603
            cmd, cwd=root, capture_output=True, text=True, check=False, timeout=timeout
        )
    except subprocess.TimeoutExpired:
        return None
    return parse_test_json(proc.stdout)


def parse_test_json(stdout: str) -> dict[str, tuple[str, str, str]] | None:
    """Map ``target:va:symbol`` to ``(status, similarity, match_count)``; None when unparsable."""
    try:
        doc = json.loads(stdout)
    except json.JSONDecodeError:
        return None
    targets = doc.get("targets") if isinstance(doc, dict) else None
    if not isinstance(targets, dict):
        return None
    rows: dict[str, tuple[str, str, str]] = {}
    for target, outcome in targets.items():
        if not isinstance(outcome, dict) or "skipped" in outcome:
            continue
        # A failed target keeps its rows under "result", beside "error".
        nested = outcome.get("result") if "error" in outcome else None
        entry = nested if isinstance(nested, dict) else outcome
        if "status" not in entry and "results" not in entry:
            return None
        results = entry.get("results", [entry])
        for row in results if isinstance(results, list) else []:
            if not isinstance(row, dict):
                continue
            key = f"{target}:{row.get('va')}:{row.get('symbol')}"
            rows[key] = (
                str(row.get("status")),
                str(row.get("similarity")),
                str(row.get("match_count")),
            )
        if not results:
            rows[f"{target}:none"] = ("no rows", "", "")
    return rows


def _restore(meta: Path, before: bytes) -> None:
    """Put the metadata store back; the gate leaves it read-only."""
    if meta.read_bytes() != before:
        meta.chmod(meta.stat().st_mode | 0o200)
        meta.write_bytes(before)


def _trial(
    root: Path,
    rel: str,
    original: str,
    cands: list[Candidate],
    baseline: dict[str, tuple[str, str, str]],
    timeout: float,
) -> bool:
    """Write the edited file, test it, and report whether every row is unchanged."""
    meta = root / METADATA
    before = meta.read_bytes()
    new_text, _ = edit_source(original, cands)
    (root / rel).write_text(new_text, encoding="utf-8", newline="")
    try:
        rows = _rows(root, rel, timeout)
    finally:
        _restore(meta, before)
    return rows is not None and rows == baseline


def process_file(
    root: Path, rel: str, cands: list[Candidate], report: Report, timeout: float
) -> None:
    """Trial the file's candidates: all at once, then one at a time on failure."""
    path = root / rel
    original = path.read_text(encoding="utf-8", newline="")
    _, skipped = edit_source(original, cands)
    report.skipped.extend(skipped)
    skipped_set = {c for c, _ in skipped}
    viable = [c for c in cands if c not in skipped_set]
    if not viable:
        return
    meta = root / METADATA
    before = meta.read_bytes()
    try:
        baseline = _rows(root, rel, timeout)
    finally:
        _restore(meta, before)
    if not baseline or any(row[0] == "COMPILE_ERROR" for row in baseline.values()):
        reason = "source does not compile" if baseline else "no rebrew test rows"
        report.skipped.extend((c, reason) for c in viable)
        return
    kept: list[Candidate] = []
    if _trial(root, rel, original, viable, baseline, timeout):
        kept = list(viable)
    elif len(viable) > 1:
        for cand in viable:
            if _trial(root, rel, original, [*kept, cand], baseline, timeout):
                kept.append(cand)
    final, _ = edit_source(original, kept)
    path.write_text(final, encoding="utf-8", newline="")
    report.removed.extend(kept)
    report.frame_affecting.extend(c for c in viable if c not in kept)


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Remove C4101 unused locals that do not change function bytes."
    )
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument(
        "--dry-run", action="store_true", help="List candidates without writing (default)."
    )
    mode.add_argument(
        "--apply",
        action="store_true",
        help="Trial each removal with rebrew test and keep the safe ones.",
    )
    parser.add_argument(
        "--skip-list", type=Path, help="File of repo-relative paths to leave alone, one per line."
    )
    parser.add_argument("--json", action="store_true", help="Emit the report as JSON.")
    parser.add_argument(
        "--timeout",
        type=float,
        default=DEFAULT_TIMEOUT,
        help=f"Seconds per rebrew test run (default {DEFAULT_TIMEOUT:g}).",
    )
    parser.add_argument("logs", nargs="+", type=Path, help="Build logs containing C4101 warnings.")
    args = parser.parse_args(argv)

    root = Path.cwd()
    texts = [p.read_text(encoding="utf-8", errors="replace") for p in args.logs]
    cands, unknown = parse_logs(texts, root)
    skip_paths: set[str] = set()
    if args.skip_list:
        skip_paths = {
            s.strip() for s in args.skip_list.read_text(encoding="utf-8").splitlines() if s.strip()
        }

    report = Report()
    by_file: dict[str, list[Candidate]] = {}
    for cand in cands:
        if cand.path in skip_paths:
            report.skipped.append((cand, "skip list"))
        elif not cand.path.endswith(".c"):
            report.skipped.append((cand, "not a .c file"))
        else:
            by_file.setdefault(cand.path, []).append(cand)

    for rel in sorted(by_file):
        if args.apply:
            process_file(root, rel, by_file[rel], report, args.timeout)
        else:
            _, skipped = edit_source((root / rel).read_text(encoding="utf-8"), by_file[rel])
            report.skipped.extend(skipped)
    report.removed.sort()
    report.frame_affecting.sort()
    report.skipped.sort()

    pending = (
        [c for c in cands if c not in {s for s, _ in report.skipped}] if not args.apply else []
    )
    if args.json:
        payload: dict[str, Any] = {
            "dry_run": not args.apply,
            "candidates": len(cands),
            "unknown_paths": unknown,
            "removable" if not args.apply else "removed": [
                vars(c) for c in (pending or report.removed)
            ],
            "frame_affecting": [vars(c) for c in report.frame_affecting],
            "skipped": [{**vars(c), "reason": r} for c, r in report.skipped],
        }
        print(json.dumps(payload, indent=2))
    else:
        print(f"{len(cands)} candidate(s)")
        label = "removed" if args.apply else "removable"
        for title, items in (
            (label, pending or report.removed),
            ("frame-affecting", report.frame_affecting),
        ):
            print(f"{title}: {len(items)}")
            for c in items:
                print(f"  {c.path}:{c.line}: {c.name}")
        print(f"skipped: {len(report.skipped)}")
        for c, reason in report.skipped:
            print(f"  {c.path}:{c.line}: {c.name} ({reason})")
        for raw in unknown:
            print(f"  unknown path: {raw}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
