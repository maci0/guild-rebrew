"""Expose the primary checkout's local reference binaries in a linked worktree.

usage: uv run --frozen python scripts/link_worktree_original.py

Takes no arguments. Symlinks this worktree's `original/` to the primary
checkout's `original/`; a no-op when `original/` already exists, and fails
when the primary checkout has no `original/` or the path is occupied by a
non-directory.
"""

import os
import subprocess
from pathlib import Path


def main() -> None:
    checkout = Path(
        subprocess.check_output(["git", "rev-parse", "--show-toplevel"], text=True).rstrip("\n")
    )
    original = checkout / "original"
    if original.is_dir():
        return

    worktrees = subprocess.check_output(["git", "worktree", "list", "--porcelain", "-z"])
    primary = Path(os.fsdecode(worktrees.split(b"\0", 1)[0].removeprefix(b"worktree ")))
    source = primary / "original"
    if not source.is_dir():
        msg = f"Reference directory missing: {source}"
        raise SystemExit(msg)

    try:
        original.symlink_to(os.path.relpath(source, checkout), target_is_directory=True)
    except FileExistsError:
        if not original.is_dir():
            msg = f"Reference path is occupied: {original}"
            raise SystemExit(msg) from None
    print(f"Reference binaries available at {original}")


if __name__ == "__main__":
    main()
