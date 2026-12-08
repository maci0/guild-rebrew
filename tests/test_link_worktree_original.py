"""Unit tests for scripts/link_worktree_original.py worktree parsing.

The script symlinks the primary checkout's gitignored `original/` into a
linked worktree so reference binaries resolve there. It parses
`git worktree list --porcelain -z` by taking the first NUL field and
stripping the `worktree ` prefix; a parse shift would symlink the wrong
tree (or fail on a worktree path that itself looks like a record). These
tests pin that parse against synthetic porcelain output, plus the
occupied-path and missing-source exits. Subprocess is stubbed at the
module boundary: the parse is the logic under test, not git.
"""

from __future__ import annotations

import sys
from pathlib import Path
from typing import TYPE_CHECKING

import pytest

if TYPE_CHECKING:
    from _pytest.monkeypatch import MonkeyPatch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
import link_worktree_original as link_mod  # noqa: E402


def _fake_git(monkeypatch: MonkeyPatch, *, top: Path, porcelain: bytes) -> list[list[str]]:
    calls: list[list[str]] = []

    def fake(argv: list[str], **_kwargs: object) -> bytes | str:
        calls.append(list(argv))
        if argv[1:3] == ["rev-parse", "--show-toplevel"]:
            return str(top)
        assert argv[1:3] == ["worktree", "list"], argv
        return porcelain

    monkeypatch.setattr("subprocess.check_output", fake)
    return calls


def _porcelain(*paths: Path) -> bytes:
    records = []
    for path in paths:
        records.append(f"worktree {path}\x00HEAD {'0' * 40}\x00branch refs/heads/main\x00\x00")
    return "".join(records).encode()


def test_links_primary_original_into_worktree(tmp_path: Path, monkeypatch: MonkeyPatch) -> None:
    primary = tmp_path / "primary"
    linked = tmp_path / "linked"
    (primary / "original").mkdir(parents=True)
    linked.mkdir()
    _fake_git(monkeypatch, top=linked, porcelain=_porcelain(primary, linked))
    link_mod.main()
    target = linked / "original"
    assert target.is_symlink()
    assert target.resolve() == (primary / "original").resolve()


def test_already_present_original_is_noop(tmp_path: Path, monkeypatch: MonkeyPatch) -> None:
    linked = tmp_path / "linked"
    (linked / "original").mkdir(parents=True)
    calls = _fake_git(monkeypatch, top=linked, porcelain=b"")
    link_mod.main()
    # Early return: the worktree list is never even queried.
    assert calls == [["git", "rev-parse", "--show-toplevel"]]
    assert (linked / "original").is_symlink() is False


def test_missing_primary_original_exits(tmp_path: Path, monkeypatch: MonkeyPatch) -> None:
    primary = tmp_path / "primary"
    linked = tmp_path / "linked"
    primary.mkdir()
    linked.mkdir()
    _fake_git(monkeypatch, top=linked, porcelain=_porcelain(primary, linked))
    with pytest.raises(SystemExit, match="Reference directory missing"):
        link_mod.main()
    assert not (linked / "original").exists()


def test_occupied_original_path_exits(tmp_path: Path, monkeypatch: MonkeyPatch) -> None:
    primary = tmp_path / "primary"
    linked = tmp_path / "linked"
    (primary / "original").mkdir(parents=True)
    linked.mkdir()
    # A regular file where the symlink belongs: symlink_to raises
    # FileExistsError and the guard must refuse, not overwrite.
    (linked / "original").write_text("occupied\n", encoding="utf-8")
    _fake_git(monkeypatch, top=linked, porcelain=_porcelain(primary, linked))
    with pytest.raises(SystemExit, match="Reference path is occupied"):
        link_mod.main()
    assert (linked / "original").read_text(encoding="utf-8") == "occupied\n"


def test_occupied_via_dangling_symlink_exits(tmp_path: Path, monkeypatch: MonkeyPatch) -> None:
    primary = tmp_path / "primary"
    linked = tmp_path / "linked"
    (primary / "original").mkdir(parents=True)
    linked.mkdir()
    (linked / "original").symlink_to(tmp_path / "gone")
    _fake_git(monkeypatch, top=linked, porcelain=_porcelain(primary, linked))
    with pytest.raises(SystemExit, match="Reference path is occupied"):
        link_mod.main()
    assert (linked / "original").is_symlink()
    assert (linked / "original").resolve() == (tmp_path / "gone").resolve()
