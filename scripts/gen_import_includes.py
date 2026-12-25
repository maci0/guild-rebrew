"""Write `layout/server.dll/import-includes.rsp` (`/INCLUDE`s reproducing reference import order).

Usage: uv run --frozen python scripts/gen_import_includes.py

LINK sorts loaded imports by DLL name via CRT `qsort`, making IAT slot order a function of load
order (recorded in the reference hint/name table). Forces the initial KERNEL32 pass and other
named DLLs in hint/name order (objects/LIBCMT load the rest) plus ordinal-only WS2_32 in reverse
IAT order (matching all 16 WinSock slots under Microsoft's runtime).
"""

import re
from pathlib import Path
from typing import Any

from rebrew.config import load_config
from rebrew.formats.import_table import parse_imports

SOURCE = "src/crt_region/crt_imports.c"
# Error.c's 20 initial KERNEL32 imports (objects load the rest; /INCLUDE retains past /OPT:REF).
GAME_KERNEL32_IMPORTS = 20


def project_root() -> Path:
    here = Path(__file__).resolve()
    for parent in here.parents:
        if (parent / "rebrew-project.toml").exists():
            return parent
    raise SystemExit("rebrew-project.toml not found above " + str(here))


def main() -> None:
    root = project_root()
    decorated = {
        m[1].split("@")[0]: m[1]
        for m in re.finditer(r'/include:__imp__([^"]+)"', (root / SOURCE).read_text())
    }
    cfg = load_config(root, target="server.dll")
    imports = parse_imports(cfg.target_binary)
    if not imports:
        msg = f"cannot read imports from {cfg.target_binary}"
        raise SystemExit(msg)
    # Proven WinSock ordinal spellings in this server's import recipe.
    ordinals = {
        1: "accept",
        2: "bind",
        3: "closesocket",
        8: "htonl",
        9: "htons",
        10: "ioctlsocket",
        13: "listen",
        16: "recv",
        19: "send",
        20: "sendto",
        21: "setsockopt",
        22: "shutdown",
        23: "socket",
        111: "WSAGetLastError",
        115: "WSAStartup",
        116: "WSACleanup",
    }
    by_dll: dict[str, list[dict[str, Any]]] = {}
    for imp in imports:
        by_dll.setdefault(imp["dll"].upper(), []).append(imp)
    load_order: dict[str, list[str]] = {}
    for dll, entries in by_dll.items():
        rows = sorted(entries, key=lambda imp: imp["hint_name_rva"] or 0)
        names = []
        for imp in rows:
            if imp["ordinal"] is not None:
                if dll != "WS2_32.DLL" or imp["ordinal"] not in ordinals:
                    msg = f"unsupported ordinal {dll}!{imp['ordinal']}"
                    raise SystemExit(msg)
                names.append(ordinals[imp["ordinal"]])
            else:
                names.append(imp["name"])
        load_order[dll] = names
    for dll in ("KERNEL32.DLL", "USER32.DLL", "WS2_32.DLL", "WINMM.DLL"):
        if dll not in load_order:
            msg = f"cannot read {dll} imports from {cfg.target_binary}"
            raise SystemExit(msg)
    ordered = (
        load_order["KERNEL32.DLL"][:GAME_KERNEL32_IMPORTS]
        + load_order["USER32.DLL"]
        + load_order["WS2_32.DLL"][::-1]
        + load_order["WINMM.DLL"]
    )
    out = root / "layout/server.dll/import-includes.rsp"
    out.write_text("".join(f"/INCLUDE:__imp__{decorated[n]}\n" for n in ordered))
    print(f"{len(ordered)} imports -> {out.relative_to(root)}")


if __name__ == "__main__":
    main()
