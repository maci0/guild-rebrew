"""Scoped shared definitions carry stacked edition anchors.

Each file binds several edition rows in rebrew-functions.toml to one
shared definition. The source must stack an ADDRESS anchor for every
bound edition directly above the definition (GOLD, GOLDTL, GOLDDETL,
SERVER, SERVERDE, GOLDDE order), so TU tooling sees the shared TU and a
GOLDDETL-only anchor cannot leave the English/server twins unanchored.
VA lists mirror the rebrew-functions.toml rows for these files.
"""

from __future__ import annotations

import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEVELOP = ROOT / "src/Develop"

EXPECTED = {
    "Units/d3/d3_scene_helpers.c": {
        "d3_SetEffectPosition": [
            ("GOLD", "0x00455a10"),
            ("GOLDTL", "0x004526d0"),
            ("GOLDDETL", "0x00447f80"),
            ("GOLDDE", "0x00455a20"),
        ]
    },
    "Units/m_alloc/d3_TriggerEmitter.c": {
        "d3_TriggerEmitter": [
            ("GOLD", "0x0040f8a0"),
            ("GOLDDE", "0x0040f8a0"),
        ],
    },
    "Units/d3/d3s_AllocCache.c": {
        "d3s_AllocCache": [
            ("GOLDTL", "0x00456530"),
            ("GOLDDETL", "0x0044bcf0"),
        ]
    },
    "Units/d3/d3sndw_Init.c": {
        "d3sndw_Init": [
            ("GOLD", "0x00417ec0"),
            ("GOLDTL", "0x00419480"),
            ("GOLDDETL", "0x004171c0"),
            ("GOLDDE", "0x00417ec0"),
        ]
    },
    "Units/d3/d3_RemoveDisplayAdapter.c": {
        "d3_RemoveDisplayAdapter": [
            ("GOLDTL", "0x0041a2c0"),
            ("GOLDDETL", "0x00418000"),
        ]
    },
    "Units/d3_tools/d3_tools.c": {
        "d3_SetSnowEffectOptions": [
            ("GOLD", "0x00414c60"),
            ("GOLDTL", "0x00416300"),
            ("GOLDDETL", "0x00414700"),
            ("GOLDDE", "0x00414c60"),
        ]
    },
    "Units/d3/d3e_RegisterSceneEvent.c": {
        "d3e_RegisterSceneEvent": [
            ("GOLD", "0x0043e820"),
            ("GOLDTL", "0x0043b660"),
            ("GOLDDETL", "0x00434410"),
            ("GOLDDE", "0x0043e820"),
        ]
    },
    "Units/d3/d3sm_CreateMap.c": {
        "d3sm_CreateMap": [
            ("GOLDTL", "0x0045b700"),
            ("GOLDDETL", "0x004507c0"),
        ]
    },
    "DieGildeAddOn/game/d3snd_StopTrackedVoices.c": {
        "d3snd_StopTrackedVoices": [
            ("GOLD", "0x004c01b0"),
            ("GOLDTL", "0x004c09b0"),
            ("GOLDDETL", "0x004ae530"),
            ("GOLDDE", "0x004c01b0"),
        ]
    },
    "DieGildeAddOn/game/evt_AllocVariable.c": {
        "evt_AllocVariable": [
            ("GOLD", "0x00428eb0"),
            ("GOLDTL", "0x00427740"),
            ("GOLDDETL", "0x004221a0"),
            ("GOLDDE", "0x00428eb0"),
        ]
    },
    "DieGildeAddOn/game/evt_SetEmitterFlags.c": {
        "evt_SetEmitterFlags": [
            ("GOLD", "0x0040f5d0"),
            ("GOLDDE", "0x0040f5d0"),
        ],
    },
    "DieGildeAddOn/game/evt_SetEmitterSize.c": {
        "evt_SetEmitterSize": [
            ("GOLDTL", "0x004101d0"),
            ("GOLDDETL", "0x0040efd0"),
        ]
    },
    "DieGildeAddOn/game/gm_AllocAmbientAnimals.c": {
        "gm_AllocAmbientAnimals": [
            ("GOLDTL", "0x004bbd20"),
            ("GOLDDETL", "0x004a9c70"),
            ("GOLDDE", "0x004bb810"),
        ]
    },
    "DieGildeAddOn/game/hp_UpdateProdSetting.c": {
        "ls_FreeProdNodes": [
            ("GOLD", "0x005a84e0"),
            ("GOLDTL", "0x005b1960"),
            ("GOLDDETL", "0x00596360"),
            ("GOLDDE", "0x005a8390"),
        ],
        "hp_UpdateProdSetting": [
            ("GOLD", "0x005a8500"),
            ("GOLDTL", "0x005b1980"),
            ("GOLDDETL", "0x00596380"),
            ("GOLDDE", "0x005a83b0"),
        ],
        "hp_LookupProdEntry": [
            ("GOLD", "0x005a8620"),
            ("GOLDTL", "0x005b1aa0"),
            ("GOLDDETL", "0x005964a0"),
            ("GOLDDE", "0x005a84d0"),
        ],
    },
    "DieGildeAddOn/game/hp_prod_setting_lookup.c": {
        "hp_FindProdSettingNode": [
            ("GOLD", "0x005a8600"),
            ("GOLDTL", "0x005b1a80"),
            ("GOLDDETL", "0x00596480"),
            ("GOLDDE", "0x005a84b0"),
        ],
        "hp_SyncProdSetting": [
            ("GOLD", "0x005a89a0"),
            ("GOLDTL", "0x005b1e20"),
            ("GOLDDETL", "0x00596820"),
            ("GOLDDE", "0x005a8850"),
        ],
        "hp_PickWeightedProdItem": [
            ("GOLD", "0x005a89c0"),
            ("GOLDTL", "0x005b1e40"),
            ("GOLDDETL", "0x00596840"),
            ("GOLDDE", "0x005a8870"),
        ],
    },
    "DieGildeAddOn/game/main_InitRuntime.c": {
        "main_InitRuntime": [
            ("GOLD", "0x00531c00"),
            ("GOLDTL", "0x00538710"),
            ("GOLDDETL", "0x0051ff10"),
            ("GOLDDE", "0x00531ba0"),
        ]
    },
    "DieGildeAddOn/game/hmt_CreateBinaryFile.c": {
        "hmt_CreateBinaryFile": [
            ("GOLD", "0x004ac440"),
            ("GOLDTL", "0x004ac560"),
            ("GOLDDETL", "0x0049a8a0"),
            ("GOLDDE", "0x004ac440"),
        ]
    },
    "Units/Msx/msx_OpenDigOutput.c": {
        "msx_OpenDigOutput": [
            ("GOLDTL", "0x0042a120"),
            ("GOLDDETL", "0x00424ab0"),
            ("GOLDDE", "0x0042b7c0"),
        ]
    },
    "Units/Msx/msx_ReleaseWaveDriver.c": {
        "msx_ReleaseWaveDriver": [
            ("GOLD", "0x0042b970"),
            ("GOLDTL", "0x0042a2d0"),
            ("GOLDDETL", "0x00424c60"),
            ("GOLDDE", "0x0042b970"),
        ]
    },
    "Units/Msx/sb_Init.c": {
        "sb_Init": [
            ("GOLD", "0x00425bc0"),
            ("GOLDTL", "0x00421fe0"),
            ("GOLDDETL", "0x0041eeb0"),
            ("GOLDDE", "0x00425bc0"),
        ]
    },
    "Units/d3/d3_UpdateParticleTimeAndAlpha.c": {
        "d3_UpdateParticleTimeAndAlpha": [
            ("GOLD", "0x0040f4f0"),
            ("GOLDDE", "0x0040f4f0"),
        ]
    },
    "DieGildeAddOn/game/hp_SetProdSettingScale.c": {
        "hp_SetProdSettingScale": [
            ("GOLD", "0x005a8a50"),
            ("GOLDTL", "0x005b1ed0"),
            ("GOLDDETL", "0x005968d0"),
            ("GOLDDE", "0x005a8900"),
        ]
    },
    "DieGildeAddOn/loadsave/ls_CaptureSavePreview.c": {
        "ls_CaptureSavePreview": [
            ("GOLD", "0x005d72b0"),
            ("GOLDDE", "0x005d7160"),
            ("GOLDTL", "0x005e3d20"),
            ("GOLDDETL", "0x005c5270"),
        ]
    },
    "Units/Msx/sb_LoadSampleBank.c": {
        "sb_LoadSampleBank": [
            ("GOLD", "0x00426950"),
            ("GOLDTL", "0x00422dc0"),
            ("GOLDDETL", "0x0041fc40"),
            ("GOLDDE", "0x00426950"),
        ]
    },
    "Units/Msx/sbs_AddSampleToSet.c": {
        "sbs_AddSampleToSet": [
            ("GOLDTL", "0x00424270"),
        ]
    },
    "DieGildeAddOn/game/rt_AllocRoutePoint.c": {
        "rt_AllocRoutePoint": [
            ("GOLD", "0x004bd950"),
            ("GOLDTL", "0x004be1f0"),
            ("GOLDDETL", "0x004abd70"),
            ("GOLDDE", "0x004bd950"),
        ]
    },
    "Units/m_alloc/m_alloc.c": {
        "m_alloc": [
            ("GOLD", "0x004223c0"),
            ("GOLDTL", "0x0041db70"),
            ("GOLDDETL", "0x0041b660"),
            ("SERVER", "0x10006580"),
            ("SERVERDE", "0x10006190"),
            ("GOLDDE", "0x004223c0"),
        ],
        "m_is_tracked": [
            ("GOLD", "0x004225e0"),
            ("GOLDTL", "0x0041dd90"),
            ("GOLDDETL", "0x0041b880"),
            ("GOLDDE", "0x004225e0"),
        ],
        "m_FreeTracked": [
            ("GOLD", "0x00422620"),
            ("GOLDTL", "0x0041ddd0"),
            ("GOLDDETL", "0x0041b8c0"),
            ("SERVER", "0x10006820"),
            ("SERVERDE", "0x100063b0"),
            ("GOLDDE", "0x00422620"),
        ],
        "m_init": [
            ("GOLD", "0x004226a0"),
            ("GOLDTL", "0x0041de50"),
            ("GOLDDETL", "0x0041b940"),
            ("SERVER", "0x100068e0"),
            ("SERVERDE", "0x10006430"),
            ("GOLDDE", "0x004226a0"),
        ],
        "m_ReportGroupInfo": [
            ("GOLD", "0x00422750"),
            ("GOLDTL", "0x0041df00"),
            ("GOLDDETL", "0x0041b9f0"),
            ("SERVER", "0x10006990"),
            ("SERVERDE", "0x100064e0"),
            ("GOLDDE", "0x00422750"),
        ],
        "m_ShutdownAllocator": [
            ("GOLD", "0x00422910"),
            ("GOLDTL", "0x0041e0c0"),
            ("GOLDDETL", "0x0041bbb0"),
            ("SERVER", "0x10006c00"),
            ("SERVERDE", "0x100066a0"),
            ("GOLDDE", "0x00422910"),
        ],
        "m_PoolAlloc": [
            ("GOLD", "0x00422a20"),
            ("GOLDTL", "0x0041e1d0"),
            ("GOLDDETL", "0x0041bcc0"),
            ("SERVER", "0x10006d20"),
            ("SERVERDE", "0x100067b0"),
            ("GOLDDE", "0x00422a20"),
        ],
        "m_pool_free": [
            ("GOLD", "0x00422b30"),
            ("GOLDTL", "0x0041e2e0"),
            ("GOLDDETL", "0x0041bdd0"),
            ("SERVER", "0x10006e30"),
            ("SERVERDE", "0x100068c0"),
            ("GOLDDE", "0x00422b30"),
        ],
        "m_pool_next": [
            ("GOLD", "0x00422ba0"),
            ("GOLDTL", "0x0041e350"),
            ("GOLDDETL", "0x0041be40"),
            ("GOLDDE", "0x00422ba0"),
        ],
        "m_pool_first": [
            ("GOLD", "0x00422c30"),
            ("GOLDTL", "0x0041e3e0"),
            ("GOLDDETL", "0x0041bed0"),
            ("GOLDDE", "0x00422c30"),
        ],
        "m_pool_free_all": [
            ("GOLD", "0x00422c60"),
            ("GOLDTL", "0x0041e410"),
            ("GOLDDETL", "0x0041bf00"),
            ("GOLDDE", "0x00422c60"),
        ],
        "m_pool_clear": [
            ("GOLDTL", "0x0041e440"),
            ("GOLDDETL", "0x0041bf30"),
        ],
        "m_pool_info": [("GOLDTL", "0x0041e490")],
        "m_pool_stats": [("GOLDTL", "0x0041e4d0")],
    },
}

ANCHOR = re.compile(r"/\* ADDRESS: (\S+) (0x[0-9a-fA-F]+) \*/")


def _stack_lines(text: str, func: str) -> list[list[str]]:
    """Anchor stacks directly above each `func(` line (one per edition-specific definition)."""
    lines = text.splitlines()
    stacks = []
    for idx, line in enumerate(lines):
        if f"{func}(" not in line:
            continue
        stack = []
        j = idx - 1
        while j >= 0 and ANCHOR.fullmatch(lines[j].strip()):
            stack.append(lines[j].strip())
            j -= 1
        if stack:
            stacks.append(list(reversed(stack)))
    return stacks


def test_scoped_definitions_stack_edition_anchors() -> None:
    for name, funcs in EXPECTED.items():
        text = (DEVELOP / name).read_text(encoding="latin-1")
        for func, editions in funcs.items():
            expected = [f"/* ADDRESS: {mod} {va} */" for mod, va in editions]
            assert expected in _stack_lines(text, func), (name, func)


def test_scoped_library_imports_use_sdk_declarations() -> None:
    init = (DEVELOP / "DieGildeAddOn/game/main_InitRuntime.c").read_text(encoding="latin-1")
    assert "#include <windows.h>" in init
    assert "__declspec(dllimport) int __stdcall CreateDirectoryA" not in init
    assert "typedef void* HWND;" not in init

    dig = (DEVELOP / "Units/Msx/msx_OpenDigOutput.c").read_text(encoding="latin-1")
    assert "__declspec(dllimport) unsigned int __stdcall AIL_waveOutOpen" in dig
    assert "__declspec(dllimport) int __stdcall AIL_get_preference" in dig
    assert "#include <string.h>" not in dig


def test_scoped_game_bodies_call_not_copy_crt_or_miles() -> None:
    # Scoped VAs are game FUNCTION rows below the D3DX8 band; native bodies
    # call CRT (rand/memcpy/memmove/strncpy/atoi/sprintf) and Miles imports
    # through IAT slots. Sources must include CRT/SDK headers and must not
    # define those library symbols or cast raw library-band addresses.
    expectations = {
        "Units/d3/d3_RemoveDisplayAdapter.c": ("#include <string.h>", "memmove("),
        "Units/d3_tools/d3_tools.c": ("#include <stdlib.h>", "rand()"),
        "Units/d3/d3e_RegisterSceneEvent.c": ("#include <string.h>", "strncpy("),
        "Units/d3/d3sm_CreateMap.c": ("#include <stdlib.h>", "abs(n)"),
        "DieGildeAddOn/game/evt_AllocVariable.c": ("#include <string.h>", "memset("),
        "DieGildeAddOn/game/hmt_CreateBinaryFile.c": (
            "#include <windows.h>",
            "GetPrivateProfileStringA(",
        ),
        "DieGildeAddOn/game/main_InitRuntime.c": ("#include <stdio.h>", "CreateDirectoryA("),
        "DieGildeAddOn/game/rt_AllocRoutePoint.c": ("#include <string.h>", "memset("),
    }
    for name, (include, call) in expectations.items():
        text = (DEVELOP / name).read_text(encoding="latin-1")
        assert include in text, name
        assert call in text, name
    snow = (DEVELOP / "Units/d3_tools/d3_tools.c").read_text(encoding="latin-1")
    assert "#include <string.h>" in snow
    assert "memcpy(" in snow
    dig = (DEVELOP / "Units/Msx/msx_OpenDigOutput.c").read_text(encoding="latin-1")
    assert "#pragma optimize" in dig
    wave = (DEVELOP / "Units/Msx/msx_ReleaseWaveDriver.c").read_text(encoding="latin-1")
    assert "__declspec(dllimport) unsigned int __stdcall AIL_waveOutClose(int);" in wave
    assert "AIL_waveOutClose(((MSX_DIG_DRIVER*) wave_driver)->driver_handle);" in wave
    assert "0x6623a8" not in wave
    init_sb = (DEVELOP / "Units/Msx/sb_Init.c").read_text(encoding="latin-1")
    assert "#include <stdlib.h>" in init_sb
    assert "#include <time.h>" in init_sb
    assert "srand(time(0));" in init_sb
    assert "sprintf(sb_LogBuffer" in init_sb
    bank = (DEVELOP / "Units/Msx/sb_LoadSampleBank.c").read_text(encoding="latin-1")
    assert "#include <string.h>" in bank
    assert "strcpy(bank_path" in bank
    assert "strncpy(bank->bank_name" in bank
    assert "fread(&file_header" in bank
    add = (DEVELOP / "Units/Msx/sbs_AddSampleToSet.c").read_text(encoding="latin-1")
    assert "#include <string.h>" in add
    assert "strncpy(" in add
    for name in EXPECTED:
        text = (DEVELOP / name).read_text(encoding="latin-1")
        assert "0x5eaa" not in text, name
        assert "0x64d" not in text, name
