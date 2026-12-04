"""Exercise the real CLI against small clang-parsed C sources."""
from __future__ import annotations

import subprocess
import sys
from pathlib import Path

SCRIPT = Path(__file__).resolve().parents[1] / 'scripts/apply_enums.py'


def run(root: Path, *args: str) -> subprocess.CompletedProcess[str]:
    return subprocess.run([sys.executable, str(SCRIPT), *args], cwd=root,
                          capture_output=True, text=True, check=True)


def fixture(root: Path) -> Path:
    (root / 'rebrew-project.toml').write_text('[project]\nname="test"\n')
    (root / 'src').mkdir()
    source = root / 'src/sample.c'
    source.write_text('void send(char *buf) { buf[0] = 0x15; buf[1] = 0x15; }\n'
                      'int size(char *p) { switch (*p) { case 21: return 21; default: return 0; } }\n'
                      '#define CMD 21\nvoid macro(char *buf) { buf[0] = CMD; }\n')
    (root / 'enum.toml').write_text('''[[enums]]
type = "CMD_ID"
header = "src/ids.h"
evidence = "test handler"
files = ["src/sample.c"]
selectors = [
 {function="send", expression="buf[0]", operations=["="]},
 {function="size", expression="*p", operations=["case"]},
 {function="macro", expression="buf[0]", operations=["="]}
]
values = [{value=21, name="cmdt_ALLOC_OBJEKT"}]
''')
    return source


def test_cli_dry_run_apply_and_idempotence(tmp_path: Path) -> None:
    source = fixture(tmp_path)
    original = source.read_bytes()
    result = run(tmp_path, '--config', 'enum.toml')
    assert '2 literals' in result.stdout
    assert source.read_bytes() == original
    assert not (tmp_path / 'src/ids.h').exists()
    run(tmp_path, '--config', 'enum.toml', '--apply')
    output = source.read_text()
    assert 'buf[0] = cmdt_ALLOC_OBJEKT;' in output
    assert 'case cmdt_ALLOC_OBJEKT: return 21;' in output
    assert 'buf[1] = 0x15;' in output
    assert 'buf[0] = CMD;' in output
    assert 'typedef enum CMD_ID' in (tmp_path / 'src/ids.h').read_text()
    assert run(tmp_path, '--config', 'enum.toml', '--apply').stdout == ''
    assert source.read_text() == output


def test_census_groups_parameter_and_field_values(tmp_path: Path) -> None:
    fixture(tmp_path)
    (tmp_path / 'src/fields.c').write_text('struct S { int state; };\n'
        'int f(struct S *s, int kind) { s->state = 3; if (s->state == 4) return kind == 8; return kind & 16; }\n')
    result = run(tmp_path, '--census', 'src/fields.c')
    import json
    rows = json.loads(result.stdout)
    assert any(r['subject'].startswith('field:') and r['values'] == [3, 4] for r in rows)
    assert any(r['subject'] == 'ParmVarDecl:f:kind' and r['values'] == [8, 16] for r in rows)


def test_conflicting_header_leaves_sources_untouched(tmp_path: Path) -> None:
    source = fixture(tmp_path)
    original = source.read_bytes()
    (tmp_path / 'src/ids.h').write_text('/* someone else owns this header */\n')
    result = subprocess.run([sys.executable, str(SCRIPT), '--apply', '--config', 'enum.toml'],
                            cwd=tmp_path, capture_output=True, text=True)
    assert result.returncode != 0
    assert 'refusing to overwrite' in result.stderr
    assert source.read_bytes() == original


def test_rewrites_all_edition_branches(tmp_path: Path) -> None:
    source = fixture(tmp_path)
    source.write_text('#if defined(REBREW_GOLD)\nvoid send(char *buf) { buf[0] = 21; }\n'
                      '#else\nvoid send(char *buf) { buf[0] = 0x15; }\n#endif\n')
    run(tmp_path, '--config', 'enum.toml', '--apply')
    assert source.read_text().count('buf[0] = cmdt_ALLOC_OBJEKT;') == 2
    assert run(tmp_path, '--config', 'enum.toml', '--apply').stdout == ''


def test_flag_mask_and_complement(tmp_path: Path) -> None:
    source = fixture(tmp_path)
    source.write_text('void send(char *buf) { buf[0] |= 21; buf[0] &= ~21; }\n')
    config = tmp_path / 'enum.toml'
    config.write_text(config.read_text().replace('type = "CMD_ID"', 'type = "CMD_ID"\nkind = "flags"')
                      .replace('expression="buf[0]", operations=["="]', 'expression="buf[0]", operations=["|=", "&="]'))
    run(tmp_path, '--config', 'enum.toml', '--apply')
    assert 'buf[0] |= cmdt_ALLOC_OBJEKT;' in source.read_text()
    assert 'buf[0] &= ~cmdt_ALLOC_OBJEKT;' in source.read_text()
    assert '#define cmdt_ALLOC_OBJEKT 0x15' in (tmp_path / 'src/ids.h').read_text()
    assert run(tmp_path, '--config', 'enum.toml', '--apply').stdout == ''
