"""project_root() in scripts/gen_import_includes.py finds the checkout root.

The script writes layout/server.dll/import-includes.rsp under the root it
finds by walking up from its own file; a wrong root writes the INCLUDE
response into the wrong tree (or fails after partially resolving imports).
main() needs the live server.dll import table and stays covered by the
gate build, not unit-tested here.
"""

from __future__ import annotations

import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
import gen_import_includes as gen  # noqa: E402


def test_project_root_finds_marker(tmp_path: Path, monkeypatch: pytest.MonkeyPatch) -> None:
    # gen.__file__ is resolved inside project_root(); point it at a nested
    # file under a tmp root carrying the marker.
    script = tmp_path / "scripts" / "gen_import_includes.py"
    script.parent.mkdir()
    script.write_text("", encoding="utf-8")
    (tmp_path / "rebrew-project.toml").write_text('[project]\nname = "x"\n', encoding="utf-8")
    monkeypatch.setattr(gen, "__file__", str(script))
    assert gen.project_root() == tmp_path.resolve()


def test_project_root_skips_markerless_parents(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    deep = tmp_path / "a" / "b" / "c"
    deep.mkdir(parents=True)
    script = deep / "gen.py"
    script.write_text("", encoding="utf-8")
    (tmp_path / "rebrew-project.toml").write_text('[project]\nname = "x"\n', encoding="utf-8")
    monkeypatch.setattr(gen, "__file__", str(script))
    assert gen.project_root() == tmp_path.resolve()


def test_project_root_missing_marker_exits(tmp_path: Path, monkeypatch: pytest.MonkeyPatch) -> None:
    script = tmp_path / "gen.py"
    script.write_text("", encoding="utf-8")
    monkeypatch.setattr(gen, "__file__", str(script))
    with pytest.raises(SystemExit, match=r"rebrew-project\.toml not found"):
        gen.project_root()
