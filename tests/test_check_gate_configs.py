"""Gate-read configs must fail validation when broken, not pass unselected."""

from __future__ import annotations

import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / "scripts/check_gate_configs.py"

GOOD_TIDY = "Checks: >\n  -*,\n  readability-redundant-inline-specifier\n"


def _fixture(root: Path) -> None:
    (root / "src").mkdir(parents=True)
    (root / "scripts").mkdir(parents=True)
    (root / ".githooks").mkdir(parents=True)
    (root / "src/probe.c").write_text("int x;\n", encoding="utf-8")
    (root / ".clang-format").write_text("BasedOnStyle: Microsoft\n", encoding="utf-8")
    (root / ".clang-tidy").write_text(GOOD_TIDY, encoding="utf-8")
    # compile_commands.json so clang-tidy --list-checks reaches the
    # check-name path; without it every run fails on DB auto-detect.
    (root / "compile_commands.json").write_text(
        '[{"directory": ".", "file": "src/probe.c", "command": "cc -c src/probe.c"}]\n',
        encoding="utf-8",
    )
    (root / ".cmake-format.json").write_text('{"format": {}}\n', encoding="utf-8")
    (root / ".pre-commit-config.yaml").write_text("repos: []\n", encoding="utf-8")
    (root / "pyproject.toml").write_text("x = 1\n", encoding="utf-8")
    (root / "Makefile").write_text("lint:\n\techo hi\n", encoding="utf-8")
    (root / "scripts/gate.sh").write_text("#!/bin/sh\nexit 0\n", encoding="utf-8")
    (root / ".githooks/pre-push").write_text("#!/bin/sh\nexit 0\n", encoding="utf-8")
    (root / ".python-version").write_text("3.15.2\n", encoding="utf-8")
    (root / ".gitignore").write_text("/build/\n*.log\n", encoding="utf-8")
    (root / ".gitattributes").write_text(
        "*.py text eol=lf\ndocs/provenance.md merge=union\n", encoding="utf-8"
    )
    (root / "docs").mkdir(parents=True)
    (root / "docs/checkpoint-exceptions.txt").write_text(
        "# MODULE 0xVA reason\nGOLD 0x00438f60 reason text\n", encoding="utf-8"
    )
    (root / "rebrew-types.toml").write_text("ok = 1\n", encoding="utf-8")
    (root / "uv.lock").write_text("lock = 1\n", encoding="utf-8")


def _run(root: Path) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [sys.executable, str(SCRIPT), "--root", str(root)],
        cwd=ROOT,
        capture_output=True,
        text=True,
        check=False,
    )


def test_good_fixture_passes(tmp_path: Path) -> None:
    _fixture(tmp_path)
    result = _run(tmp_path)
    assert result.returncode == 0, result.stdout + result.stderr
    # rc==0 alone also passes if validate() returns [] without checking
    # anything: pin the success banner printed only on empty errors.
    assert "gate configs parse" in result.stdout, result.stdout


def test_broken_toml_store_fails_closed(tmp_path: Path) -> None:
    _fixture(tmp_path)
    (tmp_path / "rebrew-types.toml").write_text("bad toml = [\n", encoding="utf-8")
    result = _run(tmp_path)
    assert result.returncode == 1, result.stdout
    # Filename alone also matches a missing-file rejection: dropping the
    # TOML parse from the store glob still exits 1 naming the file.
    assert "rebrew-types.toml unreadable as TOML" in result.stdout, result.stdout


def test_own_script_validates_everything(tmp_path: Path) -> None:
    _fixture(tmp_path)
    (tmp_path / "rebrew-types.toml").write_text("bad toml = [\n", encoding="utf-8")
    result = subprocess.run(
        [sys.executable, str(SCRIPT), "--root", str(tmp_path), "scripts/check_gate_configs.py"],
        cwd=ROOT,
        capture_output=True,
        text=True,
        check=False,
    )
    assert result.returncode == 1, result.stdout
    assert "rebrew-types.toml unreadable as TOML" in result.stdout, result.stdout


def test_tomldefect_classes_fail_closed(tmp_path: Path) -> None:
    # The managed-store parse uses rtoml when present (tomllib took ~21 s
    # on the 36 MB store). Both parsers must reject the same defect
    # classes this gate exists to catch, and accept clean shapes: a
    # parser swap that silently accepted an unclosed array or a duplicate
    # key would pass a broken store green.
    _fixture(tmp_path)
    store = tmp_path / "rebrew-types.toml"
    for broken in (
        "bad = [\n",
        "a = 1\na = 2\n",
        "[t]\nx = 1\n[t]\ny = 2\n",
        'a = "unterminated\n',
        "a = hello\n",
    ):
        store.write_text(broken, encoding="utf-8")
        result = subprocess.run(
            [sys.executable, str(SCRIPT), "--root", str(tmp_path), "rebrew-types.toml"],
            cwd=ROOT,
            capture_output=True,
            text=True,
            check=False,
        )
        assert result.returncode == 1, (broken, result.stdout)
        assert "rebrew-types.toml unreadable as TOML" in result.stdout, result.stdout
    store.write_text('ok = 1\n[t]\nx = "s"\n', encoding="utf-8")
    result = subprocess.run(
        [sys.executable, str(SCRIPT), "--root", str(tmp_path), "rebrew-types.toml"],
        cwd=ROOT,
        capture_output=True,
        text=True,
        check=False,
    )
    assert result.returncode == 0, result.stdout + result.stderr


def test_missing_wanted_path_fails_closed(tmp_path: Path) -> None:
    _fixture(tmp_path)
    result = subprocess.run(
        [sys.executable, str(SCRIPT), "--root", str(tmp_path), "rebrew-nope.toml"],
        cwd=ROOT,
        capture_output=True,
        text=True,
        check=False,
    )
    assert result.returncode == 1, result.stdout
    assert "rebrew-nope.toml wanted but missing" in result.stdout, result.stdout


def test_broken_uv_lock_fails_closed(tmp_path: Path) -> None:
    _fixture(tmp_path)
    (tmp_path / "uv.lock").write_text("bad toml = [\n", encoding="utf-8")
    result = subprocess.run(
        [sys.executable, str(SCRIPT), "--root", str(tmp_path), "uv.lock"],
        cwd=ROOT,
        capture_output=True,
        text=True,
        check=False,
    )
    assert result.returncode == 1, result.stdout
    assert "uv.lock unreadable as TOML" in result.stdout, result.stdout


def test_broken_precommit_config_fails_closed(tmp_path: Path) -> None:
    # The gate-configs hook selects .pre-commit-config.yaml itself; a
    # malformed one must fail here, not only in pre-commit's own parse.
    _fixture(tmp_path)
    (tmp_path / ".pre-commit-config.yaml").write_text("repos: [unclosed\n", encoding="utf-8")
    result = subprocess.run(
        [sys.executable, str(SCRIPT), "--root", str(tmp_path), ".pre-commit-config.yaml"],
        cwd=ROOT,
        capture_output=True,
        text=True,
        check=False,
    )
    assert result.returncode == 1, result.stdout
    assert ".pre-commit-config.yaml unreadable as YAML" in result.stdout, result.stdout


def test_bogus_tidy_check_fails_closed(tmp_path: Path) -> None:
    _fixture(tmp_path)
    (tmp_path / ".clang-tidy").write_text(
        "Checks: >\n  -*,\n  readability-redundant-inline-specifier,\n  bogus-check-name\n",
        encoding="utf-8",
    )
    result = _run(tmp_path)
    assert result.returncode == 1, result.stdout
    # Attribution: the rejection must name the unknown check. The fixture
    # has no compilation database, so clang-tidy ALSO fails this run with
    # "Could not auto-detect compilation database"; a bare returncode==1
    # passed on that alone, never reaching the check-name path.
    assert "bogus-check-name" in result.stdout, result.stdout
    assert "did not enable" in result.stdout, result.stdout


def test_broken_script_toml_fails_closed(tmp_path: Path) -> None:
    # scripts/*.toml are read by sibling loaders/tests; selecting one
    # must validate it, not only check it exists.
    _fixture(tmp_path)
    (tmp_path / "scripts/records.toml").write_text("bad toml = [\n", encoding="utf-8")
    result = subprocess.run(
        [sys.executable, str(SCRIPT), "--root", str(tmp_path), "scripts/records.toml"],
        cwd=ROOT,
        capture_output=True,
        text=True,
        check=False,
    )
    assert result.returncode == 1, result.stdout
    assert "records.toml unreadable as TOML" in result.stdout, result.stdout


def test_broken_inventory_and_layout_fail_closed(tmp_path: Path) -> None:
    _fixture(tmp_path)
    (tmp_path / "db").mkdir()
    (tmp_path / "db/inventory-x.json").write_text("{not json", encoding="utf-8")
    (tmp_path / "layout/server.dll").mkdir(parents=True)
    (tmp_path / "layout/server.dll/rebrew-layout.toml").write_text("bad = [\n", encoding="utf-8")
    for wanted in ("db/inventory-x.json", "layout/server.dll/rebrew-layout.toml"):
        result = subprocess.run(
            [sys.executable, str(SCRIPT), "--root", str(tmp_path), wanted],
            cwd=ROOT,
            capture_output=True,
            text=True,
            check=False,
        )
        assert result.returncode == 1, (wanted, result.stdout)
        # Attribution: bare rc==1 passed on any rejection cause. Pin
        # the per-file unreadable message so a dropped glob (different
        # message, same exit) cannot pass.
        assert Path(wanted).name in result.stdout, (wanted, result.stdout)
        assert "unreadable" in result.stdout, (wanted, result.stdout)


def test_inventory_shape_and_hex_files_fail_closed(tmp_path: Path) -> None:
    # Only malformed JSON was rejected above: a valid-JSON dict inventory
    # (dropping the isinstance-list check), a non-hex fingerprint/data
    # line, or a pristine row with a short/non-hex hash passed unseen.
    # Each shape below is the real file's format: inventory is a list of
    # {va, size, name}; fingerprint is one hex line; pristine is
    # "<sha256>  <path>" (two spaces).
    (tmp_path / "db").mkdir()
    (tmp_path / "layout/server.dll").mkdir(parents=True)
    (tmp_path / "references/vendor/zlib").mkdir(parents=True)

    def run(wanted: str, text: str) -> subprocess.CompletedProcess[str]:
        target = tmp_path / wanted
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_text(text, encoding="utf-8")
        return subprocess.run(
            [sys.executable, str(SCRIPT), "--root", str(tmp_path), wanted],
            cwd=ROOT,
            capture_output=True,
            text=True,
            check=False,
        )

    bad = run("db/inventory-x.json", '{"va": 1}')
    assert bad.returncode == 1, bad.stdout
    assert "must be a JSON list" in bad.stdout, bad.stdout
    # Valid shapes pass: empty list, one well-formed row, hex fingerprint,
    # and a pristine sha256 row.
    assert run("db/inventory-x.json", "[]").returncode == 0
    assert run("db/inventory-x.json", '[{"va": 1, "size": 2, "name": "f"}]').returncode == 0
    bad_fp = run("layout/server.dll/layout.fingerprint", "zz\n")
    assert bad_fp.returncode == 1, bad_fp.stdout
    assert "not a hex fingerprint" in bad_fp.stdout, bad_fp.stdout
    assert run("layout/server.dll/layout.fingerprint", "00ff\n").returncode == 0
    for bad_line in ("abc  path\n", "g" * 64 + "  path\n"):
        bad_pr = run("references/vendor/zlib/pristine.sha256", bad_line)
        assert bad_pr.returncode == 1, (bad_line, bad_pr.stdout)
        assert "pristine.sha256" in bad_pr.stdout, bad_pr.stdout
        assert "not '<sha256>  <path>'" in bad_pr.stdout, bad_pr.stdout
    # A shape-valid row passes the shape check but a vendor-hash wanted
    # path now also runs the vendor-tree check (CMake configure parity):
    # with no manifests in this fixture it fails closed naming that.
    good_sha = run("references/vendor/zlib/pristine.sha256", "a" * 64 + "  path\n")
    assert good_sha.returncode == 1, good_sha.stdout
    assert "vendor manifests missing" in good_sha.stdout, good_sha.stdout
    assert "not '<sha256>" not in good_sha.stdout, good_sha.stdout
    bad_hex = run("layout/server.dll/data.hex", "# comment\nzz\n")
    assert bad_hex.returncode == 1, bad_hex.stdout
    assert "not hex" in bad_hex.stdout, bad_hex.stdout


def test_stub_generator_inputs_fail_closed(tmp_path: Path) -> None:
    # SCAFFOLD.txt is the regen --footer and unresolved.txt its --log;
    # source-closure.json is a dict record. A truncated footer, a
    # malformed closure, or a non-object closure must fail here, not
    # at the next regeneration. An empty unresolved.txt is valid.
    (tmp_path / "stubs" / "gold").mkdir(parents=True)
    scaffold = tmp_path / "stubs" / "SCAFFOLD.txt"
    closure = tmp_path / "stubs" / "gold" / "source-closure.json"
    unresolved = tmp_path / "stubs" / "gold" / "unresolved.txt"

    def run(wanted: str) -> subprocess.CompletedProcess[str]:
        return subprocess.run(
            [sys.executable, str(SCRIPT), "--root", str(tmp_path), wanted],
            cwd=ROOT,
            capture_output=True,
            text=True,
            check=False,
        )

    scaffold.write_text("/* footer */\n")
    assert run("stubs/SCAFFOLD.txt").returncode == 0
    scaffold.write_text("  \n")
    bad = run("stubs/SCAFFOLD.txt")
    assert bad.returncode == 1 and "empty" in bad.stdout, bad.stdout
    closure.write_text('{"target": "Gold"}\n')
    assert run("stubs/gold/source-closure.json").returncode == 0
    closure.write_text("[1, 2]\n")
    bad = run("stubs/gold/source-closure.json")
    assert bad.returncode == 1 and "JSON object" in bad.stdout, bad.stdout
    closure.write_text("{not json")
    bad = run("stubs/gold/source-closure.json")
    assert bad.returncode == 1 and "unreadable as JSON" in bad.stdout, bad.stdout
    unresolved.write_text("")
    assert run("stubs/gold/unresolved.txt").returncode == 0


def test_gitignore_and_gitattributes_fail_closed(tmp_path: Path) -> None:
    # .gitignore gates the pre-push untracked refusal; .gitattributes
    # pins the provenance union merge. Neither ran any check before.
    def run(wanted: str, text: str) -> subprocess.CompletedProcess[str]:
        (tmp_path / wanted).write_text(text, encoding="utf-8")
        return subprocess.run(
            [sys.executable, str(SCRIPT), "--root", str(tmp_path), wanted],
            cwd=ROOT,
            capture_output=True,
            text=True,
            check=False,
        )

    assert run(".gitignore", "/build/\n").returncode == 0
    bad = run(".gitignore", "!\n")
    assert bad.returncode == 1 and "not a valid pattern" in bad.stdout, bad.stdout
    bad = run(".gitattributes", "*.py text eol=lf\n")
    assert bad.returncode == 1 and "merge=union" in bad.stdout, bad.stdout
    bad = run(".gitattributes", "docs/provenance.md\n")
    assert bad.returncode == 1 and "no attribute" in bad.stdout, bad.stdout
    good = run(".gitattributes", "docs/provenance.md merge=union\n")
    assert good.returncode == 0, good.stdout


def test_uncovered_toml_wanted_fails_closed(tmp_path: Path) -> None:
    _fixture(tmp_path)
    (tmp_path / "other.toml").write_text("ok = 1\n", encoding="utf-8")
    result = subprocess.run(
        [sys.executable, str(SCRIPT), "--root", str(tmp_path), "other.toml"],
        cwd=ROOT,
        capture_output=True,
        text=True,
        check=False,
    )
    assert result.returncode == 1, result.stdout
    assert "not validated" in result.stdout


def test_missing_clang_configs_fail_closed(tmp_path: Path) -> None:
    # A deleted .clang-tidy crashed with a traceback (FileNotFoundError)
    # and a deleted .clang-format passed green (clang-format falls back
    # to its default style). Both must reject cleanly, naming the file.
    _fixture(tmp_path)
    (tmp_path / ".clang-tidy").unlink()
    result = _run(tmp_path)
    assert result.returncode == 1, result.stdout + result.stderr
    assert ".clang-tidy missing" in result.stdout
    assert "Traceback" not in result.stdout + result.stderr

    (tmp_path / ".clang-format").write_text("BasedOnStyle: Microsoft\n", encoding="utf-8")
    (tmp_path / ".clang-tidy").write_text(GOOD_TIDY, encoding="utf-8")
    (tmp_path / ".clang-format").unlink()
    result = _run(tmp_path)
    assert result.returncode == 1, result.stdout + result.stderr
    assert ".clang-format missing" in result.stdout
    assert "Traceback" not in result.stdout + result.stderr


def test_broken_gate_shell_script_fails(tmp_path: Path) -> None:
    _fixture(tmp_path)
    (tmp_path / "scripts/gate.sh").write_text("if true; then\n", encoding="utf-8")
    result = _run(tmp_path)
    assert result.returncode == 1, result.stdout
    # Pin the bash -n verdict, not just the filename: a missing-script
    # rejection names gate.sh with the same exit 1 and passed here.
    assert "gate.sh fails `bash -n`" in result.stdout, result.stdout


def test_broken_build_inputs_fail_closed(tmp_path: Path) -> None:
    _fixture(tmp_path)
    (tmp_path / "layout/server.dll").mkdir(parents=True)
    (tmp_path / "layout/server.dll/data.hex").write_text("00ff\nzz\n", encoding="utf-8")
    (tmp_path / ".python-version").write_text("three.fifteen\n", encoding="utf-8")
    (tmp_path / "docs/checkpoint-exceptions.txt").write_text("GOLD only-two\n", encoding="utf-8")
    for wanted, needle in (
        ("layout/server.dll/data.hex", "not hex"),
        (".python-version", "one version line"),
        ("docs/checkpoint-exceptions.txt", "MODULE 0xVA reason"),
    ):
        result = subprocess.run(
            [sys.executable, str(SCRIPT), "--root", str(tmp_path), wanted],
            cwd=ROOT,
            capture_output=True,
            text=True,
            check=False,
        )
        assert result.returncode == 1, (wanted, result.stdout)
        assert needle in result.stdout, (wanted, result.stdout)


def test_repo_configs_pass() -> None:
    # Staged-style paths only: the all-files mode also parses the 35 MB
    # managed store, covered at fixture scale above.
    result = subprocess.run(
        [
            sys.executable,
            str(SCRIPT),
            ".clang-format",
            ".clang-tidy",
            ".cmake-format.json",
            "pyproject.toml",
            "scripts/gate.sh",
            ".githooks/pre-push",
        ],
        cwd=ROOT,
        capture_output=True,
        text=True,
        check=False,
    )
    assert result.returncode == 0, result.stdout + result.stderr
    assert "gate configs parse" in result.stdout, result.stdout


def test_vendored_tree_selects_vendor_check(tmp_path: Path) -> None:
    # CMake configure runs `rebrew library vendor` over references/zlib,
    # references/minizip and the pristine references/zlib-1.1.3 tree; a
    # commit touching only those trees ran no hook before, so output /
    # pristine drift committed clean. A fake pinned rebrew pins both
    # admission (rc 0 passes) and attribution (rc 1 names the drift).
    _fixture(tmp_path)
    for tree, name in (
        ("references/zlib", "inflate.c"),
        ("references/minizip", "unzip.c"),
        ("references/zlib-1.1.3/contrib/minizip", "unzip.c"),
    ):
        (tmp_path / tree).mkdir(parents=True, exist_ok=True)
        (tmp_path / tree / name).write_text("int x;\n", encoding="utf-8")
    (tmp_path / "references/vendor/zlib").mkdir(parents=True, exist_ok=True)
    (tmp_path / "references/vendor/zlib/vendor.toml").write_text("ok = 1\n", encoding="utf-8")
    venv = tmp_path / ".venv/bin"
    venv.mkdir(parents=True)
    fake = venv / "rebrew"
    fake.write_text("#!/bin/sh\necho ok\n", encoding="utf-8")
    fake.chmod(0o755)

    def run(wanted: str) -> subprocess.CompletedProcess[str]:
        return subprocess.run(
            [sys.executable, str(SCRIPT), "--root", str(tmp_path), wanted],
            cwd=ROOT,
            capture_output=True,
            text=True,
            check=False,
        )

    assert run("references/zlib/inflate.c").returncode == 0
    assert run("references/zlib-1.1.3/contrib/minizip/unzip.c").returncode == 0
    # An unrelated wanted path must not run the vendor check (fake would
    # pass anyway, so pin by making it fail: only vendor paths see it).
    fake.write_text("#!/bin/sh\necho drift >&2\nexit 1\n", encoding="utf-8")
    bad = run("references/minizip/unzip.c")
    assert bad.returncode == 1, bad.stdout
    assert "vendor trees differ" in bad.stdout, bad.stdout
    assert run("pyproject.toml").returncode == 0
