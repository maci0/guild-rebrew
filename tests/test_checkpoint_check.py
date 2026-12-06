"""Drive scripts/checkpoint_check.py on a two-target fixture project with a faked verify."""

import json
import os
import subprocess
import sys
from pathlib import Path

SCRIPT = Path(__file__).resolve().parents[1] / "scripts/checkpoint_check.py"

PROJECT = """[project]
name = "mini"
default_target = "a.dll"

[targets."a.dll"]
binary = "a.dll"
module = "AAA"
format = "pe"
arch = "x86_32"

[targets."b.dll"]
binary = "b.dll"
module = "BBB"
format = "pe"
arch = "x86_32"
"""

FAKE_REBREW = """import json, os, sys
assert sys.argv[1:4] == ["verify", "--no-promote", "--json"], sys.argv
target = sys.argv[sys.argv.index("--target") + 1]
with open(os.path.join(os.environ["FAKE_VERIFY_DIR"], target + ".json")) as handle:
    print(handle.read())
"""


def row(module: str, va: int, status: str, name: str, linked: bool = False) -> str:
    text = (
        f'["{module}.0x{va:08x}"]\nsize = 16\nstatus = "{status}"\nfile = "src/{name}.c"\n'
        f'symbol = "_{name}"\nkind = "FUNCTION"\nname = "{name}"\n\n'
    )
    if linked:
        text += f'["{module}.0x{va:08x}".verification]\nlinked_image = "build/a.dll"\n'
        text += 'linked_image_hash = "00"\n\n'
    return text


def result(module: str, va: int, status: str, obj_size: int = 16) -> dict[str, object]:
    return {
        "module": module,
        "va": f"0x{va:08x}",
        "status": status,
        "size": 16,
        "obj_size": obj_size,
    }


def run_check(
    tmp_path: Path,
    base: list[str],
    current: list[str],
    measured: dict[str, list[dict[str, object]]],
    exceptions: str = "",
) -> subprocess.CompletedProcess[str]:
    root = tmp_path / "project"
    (root / "scripts").mkdir(parents=True)
    (root / "rebrew-project.toml").write_text(PROJECT)
    (root / "scripts/checkpoint_exceptions.txt").write_text(exceptions)
    store = root / "rebrew-functions.toml"
    store.write_text("format = 3\n\n" + "".join(base))
    git = ["git", "-c", "user.name=t", "-c", "user.email=t@t", "-c", "commit.gpgsign=false"]
    subprocess.run(["git", "init", "-q"], cwd=root, check=True)
    subprocess.run(["git", "add", "-A"], cwd=root, check=True)
    subprocess.run([*git, "commit", "-q", "-m", "base"], cwd=root, check=True)
    store.write_text("format = 3\n\n" + "".join(current))

    verify = tmp_path / "verify"
    verify.mkdir()
    for target in ("a.dll", "b.dll"):
        (verify / f"{target}.json").write_text(json.dumps({"results": measured.get(target, [])}))
    bin_dir = tmp_path / "bin"
    bin_dir.mkdir()
    fake = bin_dir / "rebrew"
    fake.write_text(f"#!{sys.executable}\n{FAKE_REBREW}")
    fake.chmod(0o755)
    env = {**os.environ, "FAKE_VERIFY_DIR": str(verify)}
    env["PATH"] = f"{bin_dir}{os.pathsep}{env['PATH']}"
    return subprocess.run(
        [sys.executable, str(SCRIPT)], cwd=root, env=env, capture_output=True, text=True
    )


def test_unchanged_measured_rows_pass(tmp_path: Path) -> None:
    rows = [row("AAA", 0x1000, "EXACT", "alpha"), row("BBB", 0x2000, "STUB", "beta")]
    measured = {
        "a.dll": [result("AAA", 0x1000, "EXACT")],
        "b.dll": [result("BBB", 0x2000, "STUB", 12)],
    }
    proc = run_check(tmp_path, rows, rows, measured)
    assert proc.returncode == 0, proc.stdout + proc.stderr
    assert "checkpoint vs HEAD: 0 finding(s)" in proc.stdout


def test_fall_and_lost_row_fail(tmp_path: Path) -> None:
    base = [row("AAA", 0x1000, "EXACT", "alpha"), row("BBB", 0x2000, "RELOC", "beta")]
    current = [row("AAA", 0x1000, "RELOC", "alpha")]
    measured = {"a.dll": [result("AAA", 0x1000, "RELOC")]}
    proc = run_check(tmp_path, base, current, measured)
    assert proc.returncode == 1, proc.stdout + proc.stderr
    assert "fall      AAA 0x00001000 alpha: EXACT -> RELOC" in proc.stdout
    assert "fall      BBB 0x00002000 beta: RELOC -> none (unbound)" in proc.stdout
    assert "checkpoint vs HEAD: 2 finding(s)" in proc.stdout


def test_overclaim_fails(tmp_path: Path) -> None:
    rows = [row("BBB", 0x2000, "RELOC", "beta")]
    proc = run_check(tmp_path, rows, rows, {"b.dll": [result("BBB", 0x2000, "NEAR_MATCHING")]})
    assert proc.returncode == 1, proc.stdout + proc.stderr
    assert "overclaim BBB 0x00002000 beta: RELOC -> NEAR_MATCHING" in proc.stdout


def test_linked_exact_measured_reloc_passes(tmp_path: Path) -> None:
    rows = [row("AAA", 0x1000, "EXACT", "alpha", linked=True)]
    proc = run_check(tmp_path, rows, rows, {"a.dll": [result("AAA", 0x1000, "RELOC")]})
    assert proc.returncode == 0, proc.stdout + proc.stderr
    assert "0 finding(s)" in proc.stdout


def test_object_exact_measured_reloc_is_overclaim(tmp_path: Path) -> None:
    rows = [row("AAA", 0x1000, "EXACT", "alpha")]
    proc = run_check(tmp_path, rows, rows, {"a.dll": [result("AAA", 0x1000, "RELOC")]})
    assert proc.returncode == 1, proc.stdout + proc.stderr
    assert "overclaim AAA 0x00001000 alpha: EXACT -> RELOC" in proc.stdout


def test_stub_with_target_size_fails(tmp_path: Path) -> None:
    rows = [row("BBB", 0x2000, "STUB", "beta")]
    proc = run_check(tmp_path, rows, rows, {"b.dll": [result("BBB", 0x2000, "STUB")]})
    assert proc.returncode == 1, proc.stdout + proc.stderr
    assert "stub      BBB 0x00002000 beta: STUB -> STUB size 16" in proc.stdout


def test_listed_exception_passes(tmp_path: Path) -> None:
    base = [row("AAA", 0x1000, "EXACT", "alpha")]
    current = [row("AAA", 0x1000, "RELOC", "alpha")]
    measured = {"a.dll": [result("AAA", 0x1000, "RELOC")]}
    exceptions = "# reviewed\nAAA 0x1000 operand now names the import thunk\n"
    proc = run_check(tmp_path, base, current, measured, exceptions)
    assert proc.returncode == 0, proc.stdout + proc.stderr
    assert "[excepted: operand now names the import thunk]" in proc.stdout
    assert "0 finding(s)" in proc.stdout
