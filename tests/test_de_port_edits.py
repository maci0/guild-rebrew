"""Unit tests for scripts/de_port_edits.py port / refuse decisions.

The script ports function-level edits from an earlier edited ref onto the
current tree only when the current definition still equals the base ref;
a definition changed upstream must be reported for manual merge and left
byte-identical. A silently wrong port rewrites a live C body; a silently
skipped port loses the edit. Dry-run is pinned too: without --apply
nothing is written.
"""

from __future__ import annotations

import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / "scripts/de_port_edits.py"

BASE_BODY = "int __cdecl worker_fn(int x)\n{\n    return x + BASE_OFFSET;\n}\n"
EDITED_BODY = "int __cdecl worker_fn(int x)\n{\n    return x + EDITED_OFFSET;\n}\n"


def _repo(tmp_path: Path) -> tuple[Path, Path]:
    """Git repo with base/edited refs; returns (repo, current source file)."""

    def run(*args: str) -> None:
        subprocess.run(
            ["git", "-C", str(tmp_path), *args],
            check=True,
            capture_output=True,
            text=True,
            timeout=60,
        )

    run("init", "-q", "-b", "main")
    run("config", "user.email", "t@example.com")
    run("config", "user.name", "t")
    src = tmp_path / "src" / "worker.c"
    src.parent.mkdir(parents=True)
    src.write_text(
        "#define BASE_OFFSET 1\n#define EDITED_OFFSET 2\n\n" + BASE_BODY, encoding="utf-8"
    )
    run("add", ".")
    run("commit", "-q", "-m", "base")
    run("tag", "base")
    src.write_text(
        "#define BASE_OFFSET 1\n#define EDITED_OFFSET 2\n\n" + EDITED_BODY, encoding="utf-8"
    )
    run("add", ".")
    run("commit", "-q", "-m", "edited")
    run("tag", "edited")
    # Current tree: definition back at the base text (portable).
    src.write_text(
        "#define BASE_OFFSET 1\n#define EDITED_OFFSET 2\n\n" + BASE_BODY, encoding="utf-8"
    )
    listing = tmp_path / "files.txt"
    listing.write_text("src/worker.c\n", encoding="utf-8")
    return tmp_path, src


def _run(repo: Path, *extra: str) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [sys.executable, str(SCRIPT), "base", "edited", str(repo / "files.txt"), *extra],
        cwd=repo,
        capture_output=True,
        text=True,
        timeout=60,
        check=False,
    )


def test_port_edits_apply_rewrites_definition(tmp_path: Path) -> None:
    repo, src = _repo(tmp_path)
    dry = _run(repo)
    assert dry.returncode == 0, dry.stdout + dry.stderr
    assert "ported: 1" in dry.stdout
    # Dry-run writes nothing.
    assert "EDITED_OFFSET" not in src.read_text(encoding="utf-8").split("worker_fn")[1]

    applied = _run(repo, "--apply")
    assert applied.returncode == 0, applied.stdout + applied.stderr
    rewritten = src.read_text(encoding="utf-8")
    assert "return x + EDITED_OFFSET;" in rewritten
    assert "return x + BASE_OFFSET;" not in rewritten


def test_port_edits_refuses_definition_changed_upstream(tmp_path: Path) -> None:
    repo, src = _repo(tmp_path)
    upstream = (
        "#define BASE_OFFSET 1\n#define EDITED_OFFSET 2\n\n"
        "int __cdecl worker_fn(int x)\n{\n    return x * 3;\n}\n"
    )
    src.write_text(upstream, encoding="utf-8")
    result = _run(repo, "--apply")
    assert result.returncode == 0, result.stdout + result.stderr
    assert "changed upstream, merge by hand: 1" in result.stdout
    assert "ported" not in result.stdout.replace("ported: 0", "")
    # Refused port leaves the upstream body byte-identical.
    assert src.read_text(encoding="utf-8") == upstream


def test_port_edits_names_rename_ports_onto_renamed_definition(tmp_path: Path) -> None:
    # --names maps the old definition name to its current name: the port
    # must find the renamed definition, keep its new name, and take the
    # edited body. Without the rename lookup the definition is reported
    # not found and the edit is silently lost. Bug let through: dropping
    # RENAMED.get(name, name) in the port loop left every renamed
    # definition unported with rc 0.
    import json as _json

    repo, src = _repo(tmp_path)
    src.write_text(
        src.read_text(encoding="utf-8").replace("worker_fn", "renamed_fn"), encoding="utf-8"
    )
    (repo / "names.json").write_text(_json.dumps({"worker_fn": "renamed_fn"}), encoding="utf-8")
    result = _run(repo, "--names", str(repo / "names.json"), "--apply")
    assert result.returncode == 0, result.stdout + result.stderr
    assert "ported: 1" in result.stdout, result.stdout
    rewritten = src.read_text(encoding="utf-8")
    assert "int __cdecl renamed_fn(int x)" in rewritten
    assert "return x + EDITED_OFFSET;" in rewritten
    assert "worker_fn" not in rewritten


def test_port_edits_missing_args_exits_with_usage() -> None:
    # The len(sys.argv) < 4 guard: no args at all must exit 2 naming the
    # usage line, not IndexError on sys.argv[1]. The dangling---names
    # test below passes 5 argv elements, so deleting this guard left
    # that test green while a bare invocation crashed with a traceback.
    result = subprocess.run(
        [sys.executable, str(SCRIPT)],
        cwd=ROOT,
        capture_output=True,
        text=True,
        timeout=60,
        check=False,
    )
    assert result.returncode == 2, result.stdout + result.stderr
    assert "Traceback" not in result.stdout + result.stderr
    assert (
        "usage: uv run --frozen python scripts/de_port_edits.py "
        "<base-ref> <edited-ref> <files.txt> [--names names.json] [--apply]"
    ) in result.stderr, result.stderr


def test_port_edits_dangling_names_exits_cleanly() -> None:
    result = subprocess.run(
        [sys.executable, str(SCRIPT), "a", "b", "c", "--names"],
        cwd=ROOT,
        capture_output=True,
        text=True,
        timeout=60,
        check=False,
    )
    assert result.returncode == 2, result.stdout + result.stderr
    assert "Traceback" not in result.stdout + result.stderr
    # Pin the full usage line, not bare "usage:": any argparse/other
    # script accidentally exiting 2 also prints "usage:" and passed here
    # while de_port_edits' own argument guard could be deleted.
    assert (
        "usage: uv run --frozen python scripts/de_port_edits.py "
        "<base-ref> <edited-ref> <files.txt> [--names names.json] [--apply]"
    ) in result.stderr, result.stderr
