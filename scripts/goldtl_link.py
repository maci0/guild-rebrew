r"""Run the GoldTL two-pass link inside a dedicated Rebrew warm session.

The original Europa1400Gold_TL.exe carries an NB10 debug record with signature
0x3ffd22bc, age 2, and path D:\develop\DieGildeAddOnVc\Release\Europa1400Exp_TL.pdb
while the PE timestamp is 0x3ffed232. Linking twice against a private D: drive
mapping in the Wine sandbox reproduces both timestamps, the age, and the exact
72-byte NB10 record purely through LINK.EXE without post-link patching.
"""

import os
import subprocess
import sys
from dataclasses import replace
from pathlib import Path
from typing import NoReturn

from rebrew.compiler.toolchain import get_toolchain, run_toolchain, unshare_image_id

PDB_REL = "develop/DieGildeAddOnVc/Release/Europa1400Exp_TL.pdb"
PROFILE = "msvc-6.0-sp5-crt"
SEED_EPOCH = "1073554108"
FINAL_EPOCH = "1073664562"
SESSION = ["/usr/local/bin/rebrew-clock", "/usr/bin/wineserver", "-p"]
SETUP_DRIVE = """
set -eu
mkdir -p "$WINEPREFIX/dosdevices" "$WINEPREFIX/drive_c/windows/system32"
cd "$WINEPREFIX/dosdevices"
ln -sfn ../drive_c c:
ln -sfn / z:
ln -sfn "$1" d:
"""


def fail(message: str) -> NoReturn:
    """Print an error message to stderr and exit non-zero."""
    sys.stderr.write(f"{message}\n")
    raise SystemExit(1)


def map_drive(root: Path, drive: Path) -> None:
    """Map D: inside the current epoch's private Wine sandbox."""
    spec = get_toolchain(PROFILE)
    if not spec.image:
        fail(f"Toolchain profile {PROFILE} has no configured image")
    result = run_toolchain(
        replace(spec, image_entrypoint="/bin/sh"),
        ["-c", SETUP_DRIVE, "sh", str(drive)],
        workdir=root,
        project_cwd=Path.cwd(),
        execution_backend="unshare",
        image_id=unshare_image_id(spec.image),
        session=SESSION,
    )
    if result.returncode:
        fail(result.stderr or "Drive mapping failed")


def main() -> None:
    """Seed the PDB at SEED_EPOCH, then perform the final link at FINAL_EPOCH."""
    root = Path(sys.argv[1]).resolve()
    command = sys.argv[2:]
    if command[1:5] != ["build", "driver", "link", "--"]:
        fail("Expected rebrew build driver link")
    if not os.environ.get("REBREW_UNSHARE_SESSIONS"):
        fail("Use rebrew build warm-sessions --workers 1")
    if os.environ.get("SOURCE_DATE_EPOCH") != FINAL_EPOCH:
        fail("Expected the native GoldTL PE timestamp")

    drive = Path.cwd() / "goldtl-drive"
    pdb = drive / PDB_REL
    pdb.parent.mkdir(parents=True, exist_ok=True)
    pdb.unlink(missing_ok=True)

    command = [arg for arg in command if not arg.lower().startswith(("/pdb:", "-pdb:"))]
    command.append("/PDB:D:/" + PDB_REL)

    for epoch in (SEED_EPOCH, FINAL_EPOCH):
        os.environ["SOURCE_DATE_EPOCH"] = epoch
        map_drive(root, drive)
        args = command.copy()
        if epoch == SEED_EPOCH:
            for i, arg in enumerate(args):
                if arg.lower().startswith("/out:"):
                    args[i] = "/out:goldtl-drive/seed.exe"
                elif arg.lower().startswith("/map:"):
                    args[i] = "/map:goldtl-drive/seed.map"
        subprocess.run(args, check=True)  # noqa: S603
        if not pdb.is_file():
            fail("The sandbox did not persist the expected PDB")


if __name__ == "__main__":
    main()
