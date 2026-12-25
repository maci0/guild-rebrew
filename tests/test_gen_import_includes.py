"""project_root() and main()'s ordering in scripts/gen_import_includes.py.

The script writes layout/server.dll/import-includes.rsp under the root it
finds by walking up from its own file; a wrong root writes into the wrong
tree (or fails after partially resolving imports).
main() orders KERNEL32[:20] + USER32 + reversed WS2_32 ordinals + WINMM by
hint/name RVA and decorates names from crt_imports.c. Stubs of load_config
and parse_imports with the real keys pin the ordering, ordinal spelling and
unsupported-ordinal exit without the live server.dll.
"""

from __future__ import annotations

import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
import gen_import_includes as gen  # noqa: E402 - needs the sys.path insert above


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


def _imp(dll: str, name: str | None, ordinal: int | None, rva: int) -> dict[str, object]:
    return {"dll": dll, "name": name, "ordinal": ordinal, "hint_name_rva": rva}


def _setup_main(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch, imports: list[dict[str, object]]
) -> Path:
    root = tmp_path
    (root / "rebrew-project.toml").write_text("[project]\n", encoding="utf-8")
    (root / "src/crt_region").mkdir(parents=True, exist_ok=True)
    (root / "src/crt_region/crt_imports.c").write_text(
        '"#pragma comment(linker, "/include:__imp__Kernel32Extra@4")"\n'
        '"#pragma comment(linker, "/include:__imp__UserThing@0")"\n'
        '"#pragma comment(linker, "/include:__imp__WSAStartup@8")"\n'
        '"#pragma comment(linker, "/include:__imp__accept@12")"\n'
        '"#pragma comment(linker, "/include:__imp__WinMmThing@4")"\n',
        encoding="utf-8",
    )
    (root / "layout/server.dll").mkdir(parents=True, exist_ok=True)
    monkeypatch.setattr(gen, "project_root", lambda: root)
    cfg = type("Cfg", (), {"target_binary": root / "server.dll"})()

    def fake_load_config(root_arg: Path, **kw: object) -> object:
        # Exact kwargs, not **_kw, which hides a wrong target such as
        # "Europa1400Gold_TL.exe".
        assert root_arg == root
        assert kw == {"target": "server.dll"}
        return cfg

    def fake_parse_imports(path: object) -> list[dict[str, object]]:
        assert path == root / "server.dll"
        return imports

    monkeypatch.setattr(gen, "load_config", fake_load_config)
    monkeypatch.setattr(gen, "parse_imports", fake_parse_imports)
    return root


def test_main_orders_imports_and_decorates(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch, capsys: pytest.CaptureFixture[str]
) -> None:
    # KERNEL32: 21 entries; only the first 20 by hint/name RVA are forced.
    # Supplied in DESCENDING RVA order on purpose: without `sorted()`, K20
    # enters [:20] and K0 drops out, while ascending input would still pass.
    # Likewise WS2_32 below (higher RVA first): without the sort its reversal
    # emits the wrong pair order.
    imports = [_imp("KERNEL32.DLL", f"K{i}", None, 0x1000 + i * 4) for i in range(20, -1, -1)] + [
        _imp("USER32.DLL", "UserThing", None, 0x1500),
        _imp("WS2_32.DLL", None, 1, 0x2004),  # accept
        _imp("WS2_32.DLL", None, 115, 0x2000),  # WSAStartup
        _imp("WINMM.DLL", "WinMmThing", None, 0x3000),
    ]
    # Decorated map needs K0..K19; extend the fixture source accordingly.
    root = _setup_main(tmp_path, monkeypatch, imports)
    src = root / "src/crt_region/crt_imports.c"
    src.write_text(
        src.read_text(encoding="utf-8")
        + "".join(f'"#pragma comment(linker, "/include:__imp__K{i}@4")"\n' for i in range(20)),
        encoding="utf-8",
    )
    # KERNEL32[:20] + USER32 + WS2 reversed + WINMM.
    gen.main()
    out = (root / "layout/server.dll/import-includes.rsp").read_text(encoding="utf-8")
    lines = out.splitlines()
    assert lines[0] == "/INCLUDE:__imp__K0@4"
    assert lines[19] == "/INCLUDE:__imp__K19@4"
    assert "/INCLUDE:__imp__K20@4" not in out
    assert lines[20] == "/INCLUDE:__imp__UserThing@0"
    # WS2_32 reversed IAT order: accept (ordinal 1) before WSAStartup (115).
    assert lines[21:23] == ["/INCLUDE:__imp__accept@12", "/INCLUDE:__imp__WSAStartup@8"]
    assert lines[23] == "/INCLUDE:__imp__WinMmThing@4"
    assert "24 imports" in capsys.readouterr().out


def test_main_unsupported_ordinal_exits(tmp_path: Path, monkeypatch: pytest.MonkeyPatch) -> None:
    root = _setup_main(
        tmp_path,
        monkeypatch,
        [_imp("WS2_32.DLL", None, 999, 0x2000)],
    )
    with pytest.raises(SystemExit, match="unsupported ordinal"):
        gen.main()
    assert not (root / "layout/server.dll/import-includes.rsp").exists()


def test_main_ordinal_on_non_ws2_exits(tmp_path: Path, monkeypatch: pytest.MonkeyPatch) -> None:
    # An ordinal import on a non-WS2 DLL is unsupported even if the number is
    # in the WS2 table (23=socket): checking only the ordinal map would emit a
    # bogus /INCLUDE.
    root = _setup_main(tmp_path, monkeypatch, [_imp("KERNEL32.DLL", None, 23, 0x2000)])
    with pytest.raises(SystemExit, match="unsupported ordinal"):
        gen.main()
    assert not (root / "layout/server.dll/import-includes.rsp").exists()


def test_main_empty_imports_exit(tmp_path: Path, monkeypatch: pytest.MonkeyPatch) -> None:
    root = _setup_main(tmp_path, monkeypatch, [])
    with pytest.raises(SystemExit, match="cannot read imports"):
        gen.main()
    # Like the sibling exit tests, pin that no .rsp is written: an
    # `if not imports` guard moved below the write, or dropped, could leave an
    # empty one.
    assert not (root / "layout/server.dll/import-includes.rsp").exists()


def test_main_missing_required_dll_exits(tmp_path: Path, monkeypatch: pytest.MonkeyPatch) -> None:
    # Only KERNEL32 present: USER32/WS2_32/WINMM lookups must fail closed
    # naming the missing DLL, not crash with a bare KeyError('USER32.DLL').
    root = _setup_main(tmp_path, monkeypatch, [_imp("KERNEL32.DLL", "K0", None, 0x1000)])
    with pytest.raises(SystemExit, match=r"cannot read USER32\.DLL imports"):
        gen.main()
    assert not (root / "layout/server.dll/import-includes.rsp").exists()
    # Each required DLL is individually required, not just the first
    # missing in concatenation order.
    for missing in ("WINMM.DLL", "WS2_32.DLL"):
        full = [
            _imp("KERNEL32.DLL", "K0", None, 0x1000),
            _imp("USER32.DLL", "UserThing", None, 0x1500),
            _imp("WS2_32.DLL", None, 1, 0x2000),
            _imp("WINMM.DLL", "WinMmThing", None, 0x3000),
        ]
        root = _setup_main(tmp_path, monkeypatch, [i for i in full if i["dll"] != missing])
        with pytest.raises(SystemExit, match=r"cannot read " + missing.replace(".", r"\.")):
            gen.main()
        assert not (root / "layout/server.dll/import-includes.rsp").exists()
