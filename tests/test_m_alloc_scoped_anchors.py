"""Scoped m_alloc shared definitions carry stacked edition anchors.

Each file binds several edition rows in rebrew-functions.toml to one
shared definition. The source must stack an ADDRESS anchor for every
bound edition directly above the definition (GOLD, GOLDTL, GOLDDE,
SERVER, SERVERDE order), so TU tooling sees the shared TU and a
GOLDDE-only anchor cannot leave the English/server twins unanchored.
VA lists mirror the rebrew-functions.toml rows for these files.
"""

from __future__ import annotations

import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
M_ALLOC = ROOT / "src/Develop/Units/m_alloc"

EXPECTED = {
    "d3_SetEffectPosition.c": {
        "d3_SetEffectPosition": [
            ("GOLD", "0x00455a10"),
            ("GOLDTL", "0x004526d0"),
            ("GOLDDE", "0x00447f80"),
        ]
    },
    "d3_TriggerEmitter.c": {
        "d3_TriggerEmitter": [("GOLD", "0x0040f8a0")],
    },
    "d3s_AllocCache.c": {
        "d3s_AllocCache": [
            ("GOLDTL", "0x00456530"),
            ("GOLDDE", "0x0044bcf0"),
        ]
    },
    "d3sndw_Init.c": {
        "d3sndw_Init": [
            ("GOLD", "0x00417ec0"),
            ("GOLDTL", "0x00419480"),
            ("GOLDDE", "0x004171c0"),
        ]
    },
    "evt_SetEmitterFlags.c": {
        "evt_SetEmitterFlags": [("GOLD", "0x0040f5d0")],
    },
    "evt_SetEmitterSize.c": {
        "evt_SetEmitterSize": [
            ("GOLDTL", "0x004101d0"),
            ("GOLDDE", "0x0040efd0"),
        ]
    },
    "gm_AllocAmbientAnimals.c": {
        "gm_AllocAmbientAnimals": [
            ("GOLDTL", "0x004bbd20"),
            ("GOLDDE", "0x004a9c70"),
        ]
    },
    "hp_LookupProdEntry.c": {
        "hp_LookupProdEntry": [
            ("GOLD", "0x005a8620"),
            ("GOLDTL", "0x005b1aa0"),
            ("GOLDDE", "0x005964a0"),
        ]
    },
    "hp_prod_setting_lookup.c": {
        "hp_FindProdSettingNode": [
            ("GOLD", "0x005a8600"),
            ("GOLDTL", "0x005b1a80"),
            ("GOLDDE", "0x00596480"),
        ],
        "hp_SyncProdSetting": [
            ("GOLD", "0x005a89a0"),
            ("GOLDTL", "0x005b1e20"),
            ("GOLDDE", "0x00596820"),
        ],
        "hp_PickWeightedProdItem": [
            ("GOLD", "0x005a89c0"),
            ("GOLDTL", "0x005b1e40"),
            ("GOLDDE", "0x00596840"),
        ],
    },
    "ls_FreeListNodes.c": {
        "ls_FreeListNodes": [
            ("GOLD", "0x005a84e0"),
            ("GOLDTL", "0x005b1960"),
            ("GOLDDE", "0x00596360"),
        ]
    },
    "m_alloc.c": {
        "m_alloc": [
            ("GOLD", "0x004223c0"),
            ("GOLDTL", "0x0041db70"),
            ("GOLDDE", "0x0041b660"),
            ("SERVER", "0x10006580"),
            ("SERVERDE", "0x10006190"),
        ],
        "m_is_tracked": [
            ("GOLD", "0x004225e0"),
            ("GOLDTL", "0x0041dd90"),
            ("GOLDDE", "0x0041b880"),
        ],
        "m_FreeTracked": [
            ("GOLD", "0x00422620"),
            ("GOLDTL", "0x0041ddd0"),
            ("GOLDDE", "0x0041b8c0"),
            ("SERVER", "0x10006820"),
            ("SERVERDE", "0x100063b0"),
        ],
        "m_init": [
            ("GOLD", "0x004226a0"),
            ("GOLDTL", "0x0041de50"),
            ("GOLDDE", "0x0041b940"),
            ("SERVER", "0x100068e0"),
            ("SERVERDE", "0x10006430"),
        ],
        "m_ReportGroupInfo": [
            ("GOLD", "0x00422750"),
            ("GOLDTL", "0x0041df00"),
            ("GOLDDE", "0x0041b9f0"),
            ("SERVER", "0x10006990"),
            ("SERVERDE", "0x100064e0"),
        ],
        "m_ShutdownAllocator": [
            ("GOLD", "0x00422910"),
            ("GOLDTL", "0x0041e0c0"),
            ("GOLDDE", "0x0041bbb0"),
            ("SERVER", "0x10006c00"),
            ("SERVERDE", "0x100066a0"),
        ],
        "m_PoolAlloc": [
            ("GOLD", "0x00422a20"),
            ("GOLDTL", "0x0041e1d0"),
            ("GOLDDE", "0x0041bcc0"),
            ("SERVER", "0x10006d20"),
            ("SERVERDE", "0x100067b0"),
        ],
        "m_pool_free": [
            ("GOLD", "0x00422b30"),
            ("GOLDTL", "0x0041e2e0"),
            ("GOLDDE", "0x0041bdd0"),
            ("SERVER", "0x10006e30"),
            ("SERVERDE", "0x100068c0"),
        ],
        "m_pool_next": [
            ("GOLD", "0x00422ba0"),
            ("GOLDTL", "0x0041e350"),
            ("GOLDDE", "0x0041be40"),
        ],
        "m_pool_first": [
            ("GOLD", "0x00422c30"),
            ("GOLDTL", "0x0041e3e0"),
            ("GOLDDE", "0x0041bed0"),
        ],
        "m_pool_free_all": [
            ("GOLD", "0x00422c60"),
            ("GOLDTL", "0x0041e410"),
            ("GOLDDE", "0x0041bf00"),
        ],
        "m_pool_clear": [
            ("GOLDTL", "0x0041e440"),
            ("GOLDDE", "0x0041bf30"),
        ],
        "m_pool_info": [("GOLDTL", "0x0041e490")],
        "m_pool_stats": [("GOLDTL", "0x0041e4d0")],
    },
}

ANCHOR = re.compile(r"/\* ADDRESS: (\S+) (0x[0-9a-fA-F]+) \*/")


def _stack_lines(text: str, func: str) -> list[str]:
    lines = text.splitlines()
    # Definition: the func( line whose anchor stack sits directly above it
    # (prototypes/calls above a stack from another definition are skipped).
    for idx, line in enumerate(lines):
        if f"{func}(" not in line:
            continue
        stack = []
        j = idx - 1
        while j >= 0 and ANCHOR.fullmatch(lines[j].strip()):
            stack.append(lines[j].strip())
            j -= 1
        if stack:
            return list(reversed(stack))
    return []


def test_scoped_m_alloc_definitions_stack_edition_anchors() -> None:
    for name, funcs in EXPECTED.items():
        text = (M_ALLOC / name).read_text(encoding="latin-1")
        for func, editions in funcs.items():
            expected = [f"/* ADDRESS: {mod} {va} */" for mod, va in editions]
            assert _stack_lines(text, func) == expected, (name, func)
