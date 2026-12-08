"""The real CLI keeps packet kinds separate and leaves unknown tags alone.

Each packet kind in the fixture carries 12 int/float fields (f_58..f_84).
Asserting only f_58 passed if the rewriter emitted the first field and left
the other eleven as raw casts; assert every converted field and the header
field names instead.
"""

from __future__ import annotations

import shutil
import subprocess
import sys
from pathlib import Path

import pytest

# type_messages delegates to type_records, which resolves clang via PATH
# (falling back to /usr/bin/clang); the single CLI test below drives that
# parser end to end, so it skips where clang is absent.
CLANG_BIN = shutil.which("clang") or "/usr/bin/clang"
requires_clang = pytest.mark.skipif(
    not Path(CLANG_BIN).is_file(),
    reason="type_messages tests require clang on PATH or at /usr/bin/clang",
)

SCRIPT = Path(__file__).resolve().parents[1] / "scripts/type_messages.py"


@requires_clang
def test_type_selected_views_and_idempotence(tmp_path: Path) -> None:
    (tmp_path / "rebrew-project.toml").write_text('[project]\nname = "test"\n')
    source = tmp_path / "src/messages.c"
    source.parent.mkdir()
    original = "enum Types { TYPE_A = 0x141, TYPE_B };\n#define SECOND TYPE_B\nvoid cm_SendCopyEntityData(void *);\nvoid send(int kind) {\nchar msg[0xf8];\n"
    for tag, scalar, value in [("TYPE_A", "int", "7"), ("SECOND", "float", "1.5f")]:
        original += (
            f"msg[4] = {tag};\n" if tag == "TYPE_A" else f"*(unsigned char*)(msg + 4) = {tag};\n"
        )
        for index in range(12):
            original += f"*({scalar}*)(msg + {0x58 + index * 4:#x}) = {value};\n"
        original += "cm_SendCopyEntityData(msg);\n"
    original += "msg[4] = kind;\n*(int*)(msg + 0x58) = 99;\ncm_SendCopyEntityData(msg);\n}\n"
    conditional = "void conditional(int flag) { char other[0xf8]; if (flag) { other[4] = 0x43; }\n"
    conditional += "".join(f"*(int*)(other + {0x58 + i * 4:#x}) = 9;\n" for i in range(12))
    conditional += "cm_SendCopyEntityData(other);\n}\n"
    original += conditional
    guarded = "void guarded(int flag) { char other[0xf8]; flag && (other[4] = 0x44);\n"
    guarded += "".join(f"*(int*)(other + {0x58 + i * 4:#x}) = 9;\n" for i in range(12))
    guarded += "cm_SendCopyEntityData(other);\n}\n"
    original += guarded
    condition_send = "int srv_PutConnSCommand(void *, unsigned char *);\nvoid server(void *peer) { unsigned char packet[0x99]; packet[0] = 0x70;\n"
    condition_send += "".join(f"*(int*)(packet + {0x10 + i * 4:#x}) = 3;\n" for i in range(12))
    condition_send += "if (srv_PutConnSCommand(peer, packet) == -1) return;\n}\n"
    original += condition_send
    word_buffer = (
        "void words(void) { unsigned int packet[62]; *(unsigned char*)((char*)packet + 4) = 0x71;\n"
    )
    word_buffer += "".join(f"*(int*)((char*)packet + {0x58 + i * 4:#x}) = 4;\n" for i in range(12))
    word_buffer += "cm_SendCopyEntityData(packet);\n}\n"
    original += word_buffer
    source.write_text(original)
    args = [sys.executable, str(SCRIPT), "--jobs", "1", str(source)]
    result = subprocess.run(args, capture_output=True, text=True, check=False, timeout=60)
    assert result.returncode == 0, result.stdout + result.stderr
    assert source.read_text() == original
    assert not list((tmp_path / "src").rglob("*.h"))
    result = subprocess.run(
        [*args, "--apply"], capture_output=True, text=True, check=False, timeout=60
    )
    assert result.returncode == 0, result.stdout + result.stderr
    rewritten = source.read_text()
    for index in range(12):
        offset = 0x58 + index * 4
        assert f"((HE_MESSAGE_41*) msg)->f_{offset:x} = 7;" in rewritten
        assert f"((HE_MESSAGE_42*) msg)->f_{offset:x} = 1.5f;" in rewritten
        assert f"((SRV_WIRE_COMMAND_70*) packet)->f_{0x10 + index * 4:x} = 3;" in rewritten
        assert f"((HE_MESSAGE_71*) packet)->f_{offset:x} = 4;" in rewritten
    assert "*(int*)(msg + 0x58) = 99;" in rewritten
    assert conditional in rewritten
    assert guarded in rewritten
    headers = {p: p.read_bytes() for p in (tmp_path / "src").rglob("*.h")}
    assert len(headers) == 4
    header_text = "\n".join(h.read_text() for h in sorted(headers))
    for index in range(12):
        assert f"f_{0x58 + index * 4:x};" in header_text
    # @requires_clang already gated clang presence; never branch on it
    # here -- an `if clang:` guard silently drops the syntax check (and
    # its failure) on a host where clang vanished after collection,
    # letting an invalid rewrite pass on the text asserts alone.
    assert Path(CLANG_BIN).is_file(), "clang required by @requires_clang but missing"
    checked = subprocess.run(
        [
            CLANG_BIN,
            "--target=i686-pc-windows-msvc",
            "-fms-extensions",
            "-std=c89",
            "-fsyntax-only",
            "-I" + str(tmp_path / "src"),
            str(source),
        ],
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )
    assert checked.returncode == 0, checked.stderr
    result = subprocess.run(
        [*args, "--apply"], capture_output=True, text=True, check=False, timeout=60
    )
    assert result.returncode == 0, result.stdout + result.stderr
    assert source.read_text() == rewritten
    assert all(path.read_bytes() == content for path, content in headers.items())
