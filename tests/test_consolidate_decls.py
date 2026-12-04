"""Tests for scripts/consolidate_decls.py and prelint-check.py."""

from __future__ import annotations

import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / "scripts/consolidate_decls.py"
CONFIG = ROOT / "scripts/consolidate_decls.toml"


def _setup_fixture(tmp_path: Path) -> Path:
    """Create a minimal rebrew project fixture with scripts/consolidate_decls.*."""
    (tmp_path / "scripts").mkdir(parents=True)
    shutil.copy2(SCRIPT, tmp_path / "scripts/consolidate_decls.py")
    shutil.copy2(CONFIG, tmp_path / "scripts/consolidate_decls.toml")
    (tmp_path / "rebrew-project.toml").write_text(
        '[project]\nname = "test"\nshared_dir = "src"\n\n'
        '[targets."a.exe"]\nmodule = "GOLDTL"\nreversed_dir = "src"\n\n'
        '[targets."b.exe"]\nmodule = "GOLD"\nreversed_dir = "src"\ndefines = ["REBREW_GOLD"]\n\n'
        '[targets."s.dll"]\nmodule = "SERVER"\nreversed_dir = "src"\ndefines = ["REBREW_SERVER"]\n',
        encoding="utf-8",
    )
    (tmp_path / "rebrew-data.toml").write_text("format = 2\n", encoding="utf-8")
    return tmp_path


def _run(proj: Path, args: list[str]) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [sys.executable, str(proj / "scripts/consolidate_decls.py"), *args],
        cwd=proj,
        capture_output=True,
        text=True,
        check=False,
    )


def test_dry_run_apply_and_idempotency(tmp_path: Path) -> None:
    proj = _setup_fixture(tmp_path)
    d2_dir = proj / "src/Develop/Units/d2.v1"
    d2_dir.mkdir(parents=True)
    (d2_dir / "d2_gui.h").write_text(
        "#ifndef D2_GUI_H\n#define D2_GUI_H\nextern int d2_Existing;\n#endif\n",
        encoding="utf-8",
    )
    (d2_dir / "d2_Def.c").write_text(
        "int d2_MyFlag;\n"
        "/* ADDRESS: GOLDTL 0x00401000 */\n"
        "void __cdecl d2_Helper(int *p, unsigned x)\n{\n    *p = x;\n}\n",
        encoding="utf-8",
    )
    caller = d2_dir / "d2_Caller.c"
    caller_orig = (
        "extern int d2_Existing;\n"
        "extern int d2_MyFlag;\n"
        "void d2_Helper(int *val, unsigned int y);\n"
        "/* ADDRESS: GOLDTL 0x00402000 */\n"
        "void __cdecl d2_Caller(void)\n{\n    d2_Helper(&d2_MyFlag, d2_Existing);\n}\n"
    )
    caller.write_text(caller_orig, encoding="utf-8")

    # Dry-run writes nothing
    dry = _run(proj, [])
    assert dry.returncode == 0, dry.stderr
    assert caller.read_text(encoding="utf-8") == caller_orig

    # Apply rewrites caller and updates d2_gui.h
    app = _run(proj, ["--apply"])
    assert app.returncode == 0, app.stderr
    rewritten = caller.read_text(encoding="utf-8")
    assert rewritten == (
        '#include "Develop/Units/d2.v1/d2_gui.h"\n'
        "/* ADDRESS: GOLDTL 0x00402000 */\n"
        "void __cdecl d2_Caller(void)\n{\n    d2_Helper(&d2_MyFlag, d2_Existing);\n}\n"
    )
    hdr_text = (d2_dir / "d2_gui.h").read_text(encoding="utf-8")
    assert "extern int d2_MyFlag;" in hdr_text
    assert "void __cdecl d2_Helper(int *p, unsigned x);" in hdr_text
    assert "#ifndef REBREW_SERVER" in hdr_text

    # Second run is a no-op
    chk = _run(proj, ["--check"])
    assert chk.returncode == 0, chk.stdout


def test_keeps_differing_types_address_anchors_and_unagreed_ifdefs(tmp_path: Path) -> None:
    proj = _setup_fixture(tmp_path)
    dd_dir = proj / "src/Develop/Units/dd_vesa"
    dd_dir.mkdir(parents=True)
    (dd_dir / "dd_Def.c").write_text(
        "/* ADDRESS: GOLDTL 0x00410000 */\n"
        "int __cdecl dd_Func(char *p)\n{\n    return *p;\n}\n",
        encoding="utf-8",
    )
    use = dd_dir / "dd_Use.c"
    use.write_text(
        "/* ADDRESS: GOLDTL 0x00411000 */\n"
        "extern int dd_AnchoredVar;\n"
        "void __cdecl dd_Func(void *p);\n"
        "#ifdef REBREW_GOLD\n"
        "int __cdecl dd_Func(char *p);\n"
        "#endif\n"
        "/* ADDRESS: GOLDTL 0x00410100 */\n"
        "void __cdecl dd_Use(char *p)\n{\n    dd_Func(p);\n}\n",
        encoding="utf-8",
    )

    app = _run(proj, ["--apply"])
    assert app.returncode == 0, app.stderr
    text = use.read_text(encoding="utf-8")
    # dd_AnchoredVar has ADDRESS above it -> kept; differing void* -> kept;
    # single-branch #ifdef REBREW_GOLD -> kept; dd_vesa.h not added because nothing removed.
    assert "extern int dd_AnchoredVar;" in text
    assert "void __cdecl dd_Func(void *p);" in text
    assert "#ifdef REBREW_GOLD" in text
    assert "dd_vesa.h" not in text


def test_agreed_ifdef_branches_and_comma_extern_and_conflicts_decisions(tmp_path: Path) -> None:
    proj = _setup_fixture(tmp_path)
    game_dir = proj / "src/Develop/DieGildeAddOn/game"
    game_dir.mkdir(parents=True)
    (game_dir / "game_data.h").write_text(
        "#ifndef GAME_DATA_H\n#define GAME_DATA_H\nextern int gm_Alpha;\n#endif\n",
        encoding="utf-8",
    )
    (proj / ".scratch/fleet/202").mkdir(parents=True)
    (proj / ".scratch/fleet/202/conflicts.tsv").write_text(
        "gm_Conflict\tint\t10\tsrc/a.c\ngm_Decided\tshort\t5\tsrc/b.c\n",
        encoding="utf-8",
    )
    # Run once before decisions.tsv: gm_Conflict and gm_Decided stay local
    use = game_dir / "gm_User.c"
    use.write_text(
        '#include "Develop/DieGildeAddOn/game/game_data.h"\n'
        "extern int gm_Alpha, gm_Conflict, gm_Decided;\n"
        "#ifdef REBREW_GOLD\n"
        "extern int gm_Alpha;\n"
        "#else\n"
        "extern int gm_Alpha;\n"
        "#endif\n"
        "int __cdecl gm_User(void) { return gm_Alpha + gm_Conflict + gm_Decided; }\n",
        encoding="utf-8",
    )
    app1 = _run(proj, ["--apply"])
    assert app1.returncode == 0, app1.stderr
    t1 = use.read_text(encoding="utf-8")
    assert "extern int gm_Conflict, gm_Decided;" in t1
    assert "gm_Alpha" not in t1.split("gm_User")[0]
    assert "#ifdef REBREW_GOLD" not in t1

    # Now add a decision for gm_Decided
    dec = proj / ".scratch/fleet/202/decisions.tsv"
    dec.write_text(
        "gm_Decided\tint\t4\tshort: keep-view\tevidence\n",
        encoding="utf-8",
    )
    app2 = _run(proj, ["--apply", "--decisions", str(dec)])
    assert app2.returncode == 0, app2.stderr
    t2 = use.read_text(encoding="utf-8")
    assert "extern int gm_Conflict;" in t2
    assert "gm_Decided" not in t2.split("gm_User")[0]
    assert "extern int gm_Decided;" in (game_dir / "game_data.h").read_text(encoding="utf-8")


def test_rebrew_data_and_prefix_ownership_and_type_collision(tmp_path: Path) -> None:
    proj = _setup_fixture(tmp_path)
    vfs_dir = proj / "src/Develop/Units/vfs"
    vfs_dir.mkdir(parents=True)
    (vfs_dir / "vfs.h").write_text(
        "#ifndef VFS_H\n#define VFS_H\ntypedef struct { int fd; } VFS_STREAM;\n#endif\n",
        encoding="utf-8",
    )
    (proj / "rebrew-data.toml").write_text(
        'format = 2\n\n'
        '["GOLDTL.0x00500000"]\n'
        'name = "g_vfs_handle"\n'
        'type = "int"\n'
        'file = "src/Develop/Units/vfs/vfs_open.c"\n',
        encoding="utf-8",
    )
    # Use prefix fallback for vfs_PrefixOnly
    (vfs_dir / "vfs_open.c").write_text(
        "/* ADDRESS: GOLDTL 0x00405000 */\n"
        "int __cdecl vfs_Close(int h)\n{\n    return h;\n}\n",
        encoding="utf-8",
    )
    # File without collision gets vfs.h included and deletes g_vfs_handle & vfs_PrefixOnly & vfs_Close
    clean_caller = proj / "src/Develop/Units/vfs/clean_caller.c"
    clean_caller.write_text(
        "extern int g_vfs_handle;\n"
        "extern int vfs_PrefixOnly;\n"
        "int __cdecl vfs_Close(int handle);\n"
        "/* ADDRESS: GOLDTL 0x00406000 */\n"
        "int __cdecl caller_ok(void)\n{\n    return vfs_Close(g_vfs_handle + vfs_PrefixOnly);\n}\n",
        encoding="utf-8",
    )
    # File defining VFS_STREAM locally must NOT have vfs.h added
    colliding_caller = proj / "src/Develop/Units/vfs/colliding_caller.c"
    colliding_caller.write_text(
        "typedef struct { int x; } VFS_STREAM;\n"
        "extern int g_vfs_handle;\n"
        "int __cdecl caller_collide(void)\n{\n    return g_vfs_handle;\n}\n",
        encoding="utf-8",
    )

    app = _run(proj, ["--apply"])
    assert app.returncode == 0, app.stderr
    assert '#include "Develop/Units/vfs/vfs.h"' in clean_caller.read_text(encoding="utf-8")
    assert "extern int g_vfs_handle;" not in clean_caller.read_text(encoding="utf-8")
    assert "vfs_Close" not in clean_caller.read_text(encoding="utf-8").split("caller_ok")[0]
    # Colliding file kept intact
    assert '#include "Develop/Units/vfs/vfs.h"' not in colliding_caller.read_text(encoding="utf-8")
    assert "extern int g_vfs_handle;" in colliding_caller.read_text(encoding="utf-8")

    # Also test prelint-check.py on colliding_caller.c (flags g_vfs_handle) vs clean_caller.c (clean)
    prelint = Path("/home/maci/Projects/guild-rebrew/.scratch/fleet/201/prelint-check.py")
    if prelint.is_file():
        res_clean = subprocess.run(
            [sys.executable, str(prelint), str(clean_caller)],
            cwd=proj,
            capture_output=True,
            text=True,
            check=False,
        )
        assert res_clean.returncode == 0, res_clean.stdout
        res_bad = subprocess.run(
            [sys.executable, str(prelint), str(colliding_caller)],
            cwd=proj,
            capture_output=True,
            text=True,
            check=False,
        )
        assert res_bad.returncode == 1
        assert "g_vfs_handle" in res_bad.stdout


def test_multiline_define_ignored(tmp_path: Path) -> None:
    proj = _setup_fixture(tmp_path)
    un_dir = proj / "src/Develop/Unassigned"
    un_dir.mkdir(parents=True)
    (un_dir / "macro_file.c").write_text(
        "#define ASSIGN_PAIR(a, b) \\\n"
        "    tx = (a); \\\n"
        "    ty = (b);\n"
        "/* ADDRESS: GOLDTL 0x00409000 */\n"
        "void __cdecl helper_fn(int x)\n{\n    int tx, ty;\n    ASSIGN_PAIR(x, x)\n}\n",
        encoding="utf-8",
    )
    app = _run(proj, ["--apply"])
    assert app.returncode == 0, app.stderr
    assert not (un_dir / "unassigned.h").exists()


def test_respects_metadata_target_bindings_for_ifdef_headers(tmp_path: Path) -> None:
    proj = _setup_fixture(tmp_path)
    game_dir = proj / "src/Develop/DieGildeAddOn/game"
    game_dir.mkdir(parents=True)
    (game_dir / "game_data.h").write_text(
        "#ifndef GAME_DATA_H\n#define GAME_DATA_H\n"
        "#if !defined(REBREW_GOLD)\nextern char gm_TlOnly;\n#endif\n"
        "#endif\n",
        encoding="utf-8",
    )
    # File has only GOLDTL ADDRESS comment in source, but rebrew-functions.toml also binds GOLD!
    (proj / "rebrew-functions.toml").write_text(
        'format = 3\n\n["GOLD.0x00450000"]\nfile = "src/Develop/DieGildeAddOn/game/gm_Dual.c"\nname = "gm_Dual"\n',
        encoding="utf-8",
    )
    dual = game_dir / "gm_Dual.c"
    dual.write_text(
        '#include "Develop/DieGildeAddOn/game/game_data.h"\n'
        "extern char gm_TlOnly;\n"
        "/* ADDRESS: GOLDTL 0x00460000 */\n"
        "int __cdecl gm_Dual(void) { return gm_TlOnly; }\n",
        encoding="utf-8",
    )
    app = _run(proj, ["--apply"])
    assert app.returncode == 0, app.stderr
    # Must NOT delete extern char gm_TlOnly because GOLD also compiles gm_Dual.c
    assert "extern char gm_TlOnly;" in dual.read_text(encoding="utf-8")


def test_safety_guards_unswitched_decisions_windows_and_overlap(tmp_path: Path) -> None:
    proj = _setup_fixture(tmp_path)
    game_dir = proj / "src/Develop/DieGildeAddOn/game"
    game_dir.mkdir(parents=True)
    m_dir = proj / "src/Develop/Units/m_alloc"
    m_dir.mkdir(parents=True)

    # Header that pulls <windows.h> and declares m_Flag
    (m_dir / "m_alloc.h").write_text(
        "#ifndef M_ALLOC_H\n#define M_ALLOC_H\n#include <windows.h>\nvoid __cdecl m_free(void *p);\nextern int m_Flag;\n#endif\n",
        encoding="utf-8",
    )
    (game_dir / "game_data.h").write_text(
        "#ifndef GAME_DATA_H\n#define GAME_DATA_H\nextern int gm_A;\nextern int gm_D;\n#endif\n",
        encoding="utf-8",
    )
    cfile = proj / ".scratch/fleet/202/conflicts.tsv"
    cfile.parent.mkdir(parents=True, exist_ok=True)
    cfile.write_text("gm_UnSwitched\tint\n", encoding="utf-8")
    dec = proj / ".scratch/fleet/202/decisions.tsv"
    dec.write_text(
        "gm_UnSwitched\tchar *\t4\tint (1): switch -> char * (src/Develop/DieGildeAddOn/game/gm_Use.c)\tevid\n",
        encoding="utf-8",
    )

    # File with:
    # 1) unswitched decision symbol gm_UnSwitched kept local
    # 2) overlapping multi-statement lines not clobbering local_Keep/local_B/local_C/gm_D
    # 3) late #include below first function not deleting earlier prototype
    use = game_dir / "gm_Use.c"
    orig_use = (
        "__declspec(dllimport) void __stdcall Sleep(unsigned long);\n"
        "extern int gm_UnSwitched;\n"
        "extern int gm_A, local_Keep; extern int local_B,\n"
        "    local_C; extern int gm_D;\n"
        "void __cdecl m_free(void *p);\n"
        "/* ADDRESS: GOLDTL 0x00470000 */\n"
        "void __cdecl gm_First(void) { m_free(0); Sleep(gm_UnSwitched + gm_Local_use(gm_D)); }\n"
        '#include "Develop/Units/m_alloc/m_alloc.h"\n'
        "int __cdecl gm_Local_use(int x) { return x + local_Keep + local_B + local_C; }\n"
    )
    use.write_text(orig_use, encoding="utf-8")

    # Separate file with __declspec(dllimport) must NOT get m_alloc.h (<windows.h>) added
    win_cli = game_dir / "gm_WinCli.c"
    win_cli.write_text(
        "__declspec(dllimport) void __stdcall Sleep(unsigned long);\n"
        "extern int m_Flag;\n"
        "int __cdecl gm_Cli(void) { Sleep(m_Flag); return m_Flag; }\n",
        encoding="utf-8",
    )

    app = _run(proj, ["--apply", "--decisions", str(dec)])
    assert app.returncode == 0, app.stderr
    after = use.read_text(encoding="utf-8")
    # Unswitched decision NOT added to game_data.h
    assert "gm_UnSwitched" not in (game_dir / "game_data.h").read_text(encoding="utf-8")
    # Late m_alloc.h does NOT delete early forward prototype of m_free
    assert "void __cdecl m_free(void *p);" in after
    # Overlapping lines kept intact (neither local_Keep, local_B, local_C nor gm_D got clobbered)
    assert "extern int gm_D;" in after, after
    assert "local_Keep" in after, after
    # <windows.h>-pulling header not added when file has __declspec(dllimport)
    assert "m_alloc.h" not in win_cli.read_text(encoding="utf-8")
    assert "extern int m_Flag;" in win_cli.read_text(encoding="utf-8")


def test_packed_record_table_decision_and_int64(tmp_path: Path) -> None:
    proj = _setup_fixture(tmp_path)
    game_dir = proj / "src/Develop/DieGildeAddOn/game"
    game_dir.mkdir(parents=True)
    (game_dir / "game_data.h").write_text(
        "#ifndef GAME_DATA_H\n#define GAME_DATA_H\n#endif\n",
        encoding="utf-8",
    )
    (game_dir / "entity_slot.h").write_text(
        "#ifndef ENTITY_SLOT_H\n#define ENTITY_SLOT_H\n"
        "typedef struct ENTITY_SLOT { short entity_index; int entity_id; } ENTITY_SLOT;\n"
        "#endif\n",
        encoding="utf-8",
    )
    (proj / "scripts/records.toml").write_text(
        '[records.entity_slot]\nstruct_name = "ENTITY_SLOT"\n'
        'header = "src/Develop/DieGildeAddOn/game/entity_slot.h"\nstride = 8\n'
        'tables = ["gm_EntitySlotTable"]\n',
        encoding="utf-8",
    )
    (proj / ".scratch/fleet/202").mkdir(parents=True)
    (proj / ".scratch/fleet/202/conflicts.tsv").write_text(
        "gm_EntitySlotTable\tchar[]\t5\tsrc/a.c\n"
        "gm_EntityIdField\tchar[]\t5\tsrc/a.c\n"
        "gm_Mask64\t__int64\t5\tsrc/a.c\n",
        encoding="utf-8",
    )
    dec = proj / ".scratch/fleet/202/decisions.tsv"
    dec.write_text(
        "name\theader type\tsize\tper other type\tevidence\n"
        "gm_EntitySlotTable\tENTITY_SLOT[768]\t6144\tchar[]: switch to ENTITY_SLOT field accesses\ttest\n"
        "gm_EntityIdField\tfield view of ENTITY_SLOT gm_EntitySlotTable[768] (&gm_EntitySlotTable[0].entity_id)\t6140\tchar[]: replace\ttest\n"
        "gm_Mask64\t__int64\t8\tint: keep-view *(int*)&gm_Mask64\ttest\n",
        encoding="utf-8",
    )
    a_c = game_dir / "gm_SlotUseA.c"
    b_c = game_dir / "gm_SlotUseB.c"
    a_c.write_text(
        '#include "Develop/DieGildeAddOn/game/entity_slot.h"\n'
        "extern ENTITY_SLOT gm_EntitySlotTable[768];\n"
        "extern __int64 gm_Mask64;\n"
        "/* ADDRESS: GOLDTL 0x00480000 */\n"
        "int __cdecl gm_SlotUseA(void) { return gm_EntitySlotTable[0].entity_id + (int)gm_Mask64; }\n",
        encoding="utf-8",
    )
    b_c.write_text(
        "extern char gm_EntitySlotTable[];\n"
        "/* ADDRESS: GOLDTL 0x00480100 */\n"
        "int __cdecl gm_SlotUseB(void) { return gm_EntitySlotTable[4]; }\n",
        encoding="utf-8",
    )

    # While unswitched char[] still exists in gm_SlotUseB.c, ENTITY_SLOT[768] is NOT pushed to game_data.h,
    # while __int64 gm_Mask64 IS consolidated cleanly and interior view gm_EntityIdField is ignored.
    first = _run(proj, ["--apply", "--decisions", str(dec)])
    assert first.returncode == 0, first.stderr
    gd1 = (game_dir / "game_data.h").read_text(encoding="utf-8")
    assert "gm_EntitySlotTable" not in gd1
    assert "gm_EntityIdField" not in gd1
    assert "extern __int64 gm_Mask64;" in gd1

    # Once gm_SlotUseB.c switches to ENTITY_SLOT[768], consolidate_decls auto-includes entity_slot.h,
    # emits ENTITY_SLOT gm_EntitySlotTable[768], removes both local externs (including in file already including entity_slot.h), and stays idempotent.
    b_c.write_text(
        '#include "Develop/DieGildeAddOn/game/entity_slot.h"\n'
        "extern ENTITY_SLOT gm_EntitySlotTable[768];\n"
        "/* ADDRESS: GOLDTL 0x00480100 */\n"
        "int __cdecl gm_SlotUseB(void) { return gm_EntitySlotTable[0].entity_id; }\n",
        encoding="utf-8",
    )
    second = _run(proj, ["--apply", "--decisions", str(dec)])
    assert second.returncode == 0, second.stderr
    gd2 = (game_dir / "game_data.h").read_text(encoding="utf-8")
    assert '#include "Develop/DieGildeAddOn/game/entity_slot.h"' in gd2
    assert "extern ENTITY_SLOT gm_EntitySlotTable[768];" in gd2
    assert "extern ENTITY_SLOT gm_EntitySlotTable" not in a_c.read_text(encoding="utf-8")
    assert "extern ENTITY_SLOT gm_EntitySlotTable" not in b_c.read_text(encoding="utf-8")
    assert '#include "Develop/DieGildeAddOn/game/game_data.h"' in a_c.read_text(encoding="utf-8")
    assert '#include "Develop/DieGildeAddOn/game/game_data.h"' in b_c.read_text(encoding="utf-8")

    # Idempotent third check
    chk = _run(proj, ["--check", "--decisions", str(dec)])
    assert chk.returncode == 0, chk.stdout


def test_conditional_include_conflict_prevents_header_promotion(tmp_path: Path) -> None:
    proj = _setup_fixture(tmp_path)
    d2_dir = proj / "src/Develop/Units/d2.v1"
    d2_dir.mkdir(parents=True)
    (d2_dir / "d2_gui.h").write_text("#ifndef D2_GUI_H\n#define D2_GUI_H\nextern int d2_Existing;\n#endif\n", encoding="utf-8")
    (d2_dir / "d2_Helper.c").write_text(
        "/* ADDRESS: GOLDTL 0x00470000 */\n"
        "void __cdecl d2_Helper(int x) { (void)x; }\n",
        encoding="utf-8",
    )
    (d2_dir / "d2_GoodCaller.c").write_text(
        "void __cdecl d2_Helper(int x);\n"
        "/* ADDRESS: GOLDTL 0x00470020 */\n"
        "void __cdecl d2_GoodCaller(void) { d2_Helper(1); }\n",
        encoding="utf-8",
    )
    # File includes d2_gui.h inside #if !defined(REBREW_SERVER) and has a conflicting local prototype
    (d2_dir / "d2_CondCaller.c").write_text(
        "#if !defined(REBREW_SERVER)\n"
        '#include "Develop/Units/d2.v1/d2_gui.h"\n'
        "int __cdecl d2_Helper(int x);\n"
        "#endif\n"
        "/* ADDRESS: GOLDTL 0x00470040 */\n"
        "void __cdecl d2_CondCaller(void) { d2_Helper(2); }\n",
        encoding="utf-8",
    )

    res = _run(proj, ["--apply"])
    assert res.returncode == 0, res.stderr
    assert "d2_Helper" not in (d2_dir / "d2_gui.h").read_text(encoding="utf-8")

