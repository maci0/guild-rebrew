"""Low-access-count command views use the existing record rewriter's real CLI."""

from __future__ import annotations

import shutil
import subprocess
import sys
import tomllib
from pathlib import Path

import pytest

# The CLI drives type_records' clang AST parser and fails with
# FileNotFoundError without clang. Like the sibling suites, skip loudly there
# and syntax-check the rewrite elsewhere.
CLANG_BIN = shutil.which("clang") or "/usr/bin/clang"
requires_clang = pytest.mark.skipif(
    not Path(CLANG_BIN).is_file(),
    reason="command-record CLI requires clang on PATH or at /usr/bin/clang",
)

ROOT = Path(__file__).resolve().parents[1]
CONFIG = ROOT / "scripts/records.toml"
RECORDS = tomllib.loads(CONFIG.read_text())["records"]
COMMANDS = [
    "cm_alloc_spieler_cmd",
    "cm_modify_health_cmd",
    "cm_set_entity_level_cmd",
    "cm_modify_entity_level_cmd",
    "cm_reduce_lifespan_cmd",
    "cm_update_residence_decor_cmd",
    "cm_assign_residence_cmd",
    "cm_clear_storage_slot_cmd",
    "cm_change_player_he_cmd",
    "cm_clear_evidence_link_cmd",
    "cm_link_evidence_cmd",
    "cm_block_character_cmd",
    "cm_cancel_character_actions_cmd",
]


@requires_clang
@pytest.mark.parametrize("record_id", COMMANDS)
def test_command_view_cli(tmp_path: Path, record_id: str) -> None:
    spec = RECORDS[record_id]
    handler, index = spec["seed_params"][0].split(":")
    assert index == "0"
    field_name = spec.get("field_names", {}).get("0x10", "f_10")
    (tmp_path / "rebrew-project.toml").write_text("[project]\nname = 'command-test'\n")
    # Real records.toml sets existing_header = true after consolidating command_packets.h;
    # test generation mode here by flipping existing_header off in a temp copy.
    cfg_path = tmp_path / "records.toml"
    cfg_path.write_text(
        CONFIG.read_text().replace("existing_header = true", "existing_header = false")
    )
    source = tmp_path / "src/command.c"
    source.parent.mkdir()
    original = (
        f"int __cdecl {handler}(char *cmd, char *result)\n"
        "{\n    return *(int *)(cmd + 0x10);\n}\n"
        "int unrelated(char *cmd) { return *(int *)(cmd + 0x10); }\n"
    )
    source.write_text(original)
    args = [
        sys.executable,
        str(ROOT / "scripts/type_records.py"),
        "--config",
        str(cfg_path),
        "--record",
        record_id,
        "--jobs",
        "1",
        str(source),
    ]

    def run(extra: list[str]) -> str:
        result = subprocess.run(
            args + extra, text=True, capture_output=True, check=False, timeout=60
        )
        assert result.returncode == 0, result.stdout + result.stderr
        return result.stdout

    run([])
    assert source.read_text() == original
    header = tmp_path / spec["header"]
    assert not header.exists()
    run(["--apply"])
    rewritten = source.read_text()
    # Exact seeded-parameter rewrite; a loose `struct*` substring also matched
    # a comment-only mention with the parameter left as char*.
    assert f'int __cdecl {handler}({spec["struct_name"]}* cmd' in rewritten or (
        f'int __cdecl {handler}({spec["struct_name"]} *cmd' in rewritten
    )
    assert f"return cmd->{field_name};" in rewritten
    assert "int unrelated(char *cmd) { return *(int *)(cmd + 0x10); }" in rewritten
    assert f"int {field_name}; /* +0x010 */" in header.read_text()
    header_bytes = header.read_bytes()
    run(["--apply"])
    assert source.read_text() == rewritten
    assert header.read_bytes() == header_bytes
    # Rewritten C must compile: text assertions miss an undeclared field type.
    chk = subprocess.run(
        [CLANG_BIN, "-fsyntax-only", "-std=c89", "-I", str(tmp_path / "src"), str(source)],
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )
    assert chk.returncode == 0, chk.stderr
    if field_name != "f_10":
        header.write_text(header.read_text().replace(field_name, "f_10"))
        run(["--apply"])
        assert header.read_bytes() == header_bytes
