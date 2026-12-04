"""Tests for scripts/drop_dead_casts.py."""

from __future__ import annotations

import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / "scripts/drop_dead_casts.py"


def _run_tool(args: list[str]) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [sys.executable, str(SCRIPT), *args],
        cwd=ROOT,
        capture_output=True,
        text=True,
        check=False,
    )


def _run_apply(tmp_path: Path, name: str, source: bytes | str) -> tuple[int, bytes, str]:
    c_file = tmp_path / name
    if isinstance(source, str):
        c_file.write_text(source, encoding="utf-8")
    else:
        c_file.write_bytes(source)
    done = _run_tool(["--apply", "-j", "1", str(c_file)])
    return done.returncode, c_file.read_bytes(), done.stderr


def test_same_type_and_subscript(tmp_path: Path) -> None:
    src = (
        "int f(char *buf, unsigned char *ubuf, int *ip, int i) {\n"
        "    char a = *(char *) (buf + 0x1e);\n"
        "    unsigned char b = *(unsigned char *) (ubuf + 4);\n"
        "    int c = *(int *) (ip + 2);\n"
        "    char d = *(char *) buf;\n"
        "    char e = *(char *) (buf - 4);\n"
        "    char g = *(char *) (buf + i);\n"
        "    int h = *(int *) (buf + 8);\n"
        "    return a + b + c + d + e + g + h;\n"
        "}\n"
    )
    expected = (
        "int f(char *buf, unsigned char *ubuf, int *ip, int i) {\n"
        "    char a = buf[0x1e];\n"
        "    unsigned char b = ubuf[4];\n"
        "    int c = ip[2];\n"
        "    char d = *buf;\n"
        "    char e = *(buf - 4);\n"
        "    char g = *(buf + i);\n"
        "    int h = *(int *) (buf + 8);\n"
        "    return a + b + c + d + e + g + h;\n"
        "}\n"
    )
    rc, out, err = _run_apply(tmp_path, "same_type.c", src)
    assert rc == 0, err
    assert out.decode("utf-8") == expected
    chk = _run_tool(["--check", "-j", "1", str(tmp_path / "same_type.c")])
    assert chk.returncode == 0, chk.stdout + chk.stderr


def test_implicit_would_contexts(tmp_path: Path) -> None:
    src = (
        "void *get_ptr(void);\n"
        "void take_void(void *p);\n"
        "void take_char(char *p);\n"
        "void take_short(short s);\n"
        "void take_var(char *fmt, ...);\n"
        "void unproto();\n"
        "char *f(int x, double d, char *cp, void *vp) {\n"
        "    char *info = (char *) get_ptr();\n"
        "    unsigned char c = (unsigned char) x;\n"
        "    float fl;\n"
        "    info = (char *) get_ptr();\n"
        "    fl = (float) d;\n"
        "    c = (unsigned char) (c + 1);\n"
        "    take_void((void *) cp);\n"
        "    take_char((char *) vp);\n"
        "    take_short((short) x);\n"
        "    take_var((char *) vp, (int) fl, (short) x);\n"
        "    unproto((short) x);\n"
        "    return (char *) vp;\n"
        "}\n"
    )
    expected = (
        "void *get_ptr(void);\n"
        "void take_void(void *p);\n"
        "void take_char(char *p);\n"
        "void take_short(short s);\n"
        "void take_var(char *fmt, ...);\n"
        "void unproto();\n"
        "char *f(int x, double d, char *cp, void *vp) {\n"
        "    char *info = get_ptr();\n"
        "    unsigned char c = x;\n"
        "    float fl;\n"
        "    info = get_ptr();\n"
        "    fl = d;\n"
        "    c = (c + 1);\n"
        "    take_void(cp);\n"
        "    take_char(vp);\n"
        "    take_short(x);\n"
        "    take_var(vp, (int) fl, (short) x);\n"
        "    unproto((short) x);\n"
        "    return vp;\n"
        "}\n"
    )
    rc, out, err = _run_apply(tmp_path, "implicit.c", src)
    assert rc == 0, err
    assert out.decode("utf-8") == expected


def test_preserves_live_casts(tmp_path: Path) -> None:
    src = (
        "typedef void (*cb_t)(int);\n"
        "int f(const char *cs, volatile int *vi, void *vp, int n, float fl, cb_t cb) {\n"
        "    char arr[16];\n"
        "    char *m = (char *) cs;\n"
        "    int *nv = (int *) vi;\n"
        "    void *from_int = (void *) n;\n"
        "    void *nullp = (void *) 0;\n"
        "    int *addr = (int *) 0x6b8300;\n"
        "    int p2i = (int) vp;\n"
        "    int sz = (int) sizeof((char *) arr);\n"
        "    cb_t c2 = (void (*)(int)) cb;\n"
        "    int trunc = (int) (short) n;\n"
        "    (void) m;\n"
        "    (void) nv;\n"
        "    (void) from_int;\n"
        "    (void) nullp;\n"
        "    (void) addr;\n"
        "    (void) c2;\n"
        "    n += (int) fl;\n"
        "    return p2i + sz + trunc + n;\n"
        "}\n"
    )
    expected = (
        "typedef void (*cb_t)(int);\n"
        "int f(const char *cs, volatile int *vi, void *vp, int n, float fl, cb_t cb) {\n"
        "    char arr[16];\n"
        "    char *m = (char *) cs;\n"
        "    int *nv = (int *) vi;\n"
        "    void *from_int = (void *) n;\n"
        "    void *nullp = (void *) 0;\n"
        "    int *addr = (int *) 0x6b8300;\n"
        "    int p2i = (int) vp;\n"
        "    int sz = sizeof((char *) arr);\n"
        "    cb_t c2 = (void (*)(int)) cb;\n"
        "    int trunc = (short) n;\n"
        "    (void) m;\n"
        "    (void) nv;\n"
        "    (void) from_int;\n"
        "    (void) nullp;\n"
        "    (void) addr;\n"
        "    (void) c2;\n"
        "    n += (int) fl;\n"
        "    return p2i + sz + trunc + n;\n"
        "}\n"
    )
    rc, out, err = _run_apply(tmp_path, "live.c", src)
    assert rc == 0, err
    assert out.decode("utf-8") == expected


def test_macros_and_multiconfig(tmp_path: Path) -> None:
    src = (
        "#define CAST_INT(x) ((int)(x))\n"
        "#define OFF_K 0x10\n"
        "#define LIT_V 42\n"
        "int f(char *p, int x) {\n"
        "#if defined(REBREW_GOLD)\n"
        "    int *q = 0;\n"
        "#else\n"
        "    char *q = 0;\n"
        "#endif\n"
        "    char *r = (char *) q;\n"
        "    int a = CAST_INT(x);\n"
        "    int b = (int) LIT_V;\n"
        "    char c = *(char *) (p + OFF_K);\n"
        "#if defined(REBREW_SERVER)\n"
        "    int s = (int) x;\n"
        "#else\n"
        "    int s = x;\n"
        "#endif\n"
        "    return (r != 0) + a + b + c + s;\n"
        "}\n"
    )
    expected = (
        "#define CAST_INT(x) ((int)(x))\n"
        "#define OFF_K 0x10\n"
        "#define LIT_V 42\n"
        "int f(char *p, int x) {\n"
        "#if defined(REBREW_GOLD)\n"
        "    int *q = 0;\n"
        "#else\n"
        "    char *q = 0;\n"
        "#endif\n"
        "    char *r = (char *) q;\n"
        "    int a = CAST_INT(x);\n"
        "    int b = (int) LIT_V;\n"
        "    char c = *(p + OFF_K);\n"
        "#if defined(REBREW_SERVER)\n"
        "    int s = x;\n"
        "#else\n"
        "    int s = x;\n"
        "#endif\n"
        "    return (r != 0) + a + b + c + s;\n"
        "}\n"
    )
    rc, out, err = _run_apply(tmp_path, "multiconfig.c", src)
    assert rc == 0, err
    assert out.decode("utf-8") == expected


def test_token_safety_comments_nested_and_latin1(tmp_path: Path) -> None:
    src = (
        b"/* Geb\xe4ude: Umlaut bytes must survive */\n"
        b"int f(int x, int *p) {\n"
        b"    short s;\n"
        b"    int a = x/(int)*p;\n"
        b"    int b = -(int)-x;\n"
        b"    int c = (int) /* keep */ x;\n"
        b"    int total;\n"
        b"    s = (short) (short) x;\n"
        b"    total = a + b + c + s;\n"
        b"    return(int)total;\n"
        b"}\n"
    )
    expected = (
        b"/* Geb\xe4ude: Umlaut bytes must survive */\n"
        b"int f(int x, int *p) {\n"
        b"    short s;\n"
        b"    int a = x/ *p;\n"
        b"    int b = - -x;\n"
        b"    int c = /* keep */ x;\n"
        b"    int total;\n"
        b"    s = x;\n"
        b"    total = a + b + c + s;\n"
        b"    return total;\n"
        b"}\n"
    )
    rc, out, err = _run_apply(tmp_path, "edge.c", src)
    assert rc == 0, err
    assert out == expected
    done2 = _run_tool(["--apply", "-j", "1", str(tmp_path / "edge.c")])
    assert done2.returncode == 0, done2.stderr
    assert (tmp_path / "edge.c").read_bytes() == expected


def test_dry_run_and_check_modes(tmp_path: Path) -> None:
    c_file = tmp_path / "modes.c"
    original = "int f(int x) { return (int) x; }\n"
    c_file.write_text(original, encoding="utf-8")

    dry = _run_tool(["-j", "1", str(c_file)])
    assert dry.returncode == 0, dry.stderr
    assert c_file.read_text(encoding="utf-8") == original
    assert "same-type" in dry.stdout

    chk = _run_tool(["--check", "-j", "1", str(c_file)])
    assert chk.returncode == 1, chk.stderr
    assert c_file.read_text(encoding="utf-8") == original
    assert "modes.c:1:23" in chk.stdout

    app = _run_tool(["--apply", "-j", "1", str(c_file)])
    assert app.returncode == 0, app.stderr
    assert c_file.read_text(encoding="utf-8") == "int f(int x) { return x; }\n"

    chk2 = _run_tool(["--check", "-j", "1", str(c_file)])
    assert chk2.returncode == 0, chk2.stdout + chk2.stderr


def test_config_specific_macro_operand_not_deleted(tmp_path: Path) -> None:
    """When an operand is a macro in one target config and plain in others, do not delete."""
    src = (
        "extern char sym_a[];\n"
        "void sink(void *p, char *s);\n"
        "#if defined(REBREW_GOLD)\n"
        "#define sym_a ((char *) 0x5f28d8)\n"
        "#endif\n"
        "void f(int *o) {\n"
        "    sink((void *) o, (char *) sym_a);\n"
        "}\n"
    )
    expected = (
        "extern char sym_a[];\n"
        "void sink(void *p, char *s);\n"
        "#if defined(REBREW_GOLD)\n"
        "#define sym_a ((char *) 0x5f28d8)\n"
        "#endif\n"
        "void f(int *o) {\n"
        "    sink(o, (char *) sym_a);\n"
        "}\n"
    )
    rc, out, err = _run_apply(tmp_path, "cfg_macro.c", src)
    assert rc == 0, err
    assert out.decode("utf-8") == expected
    chk = _run_tool(["--check", "-j", "1", str(tmp_path / "cfg_macro.c")])
    assert chk.returncode == 0, chk.stdout + chk.stderr


def test_config_specific_function_like_macro_arg_not_deleted(tmp_path: Path) -> None:
    """When a cast sits inside a function-like macro argument in one config, do not delete."""
    src = (
        "void fmt(char *out, char *sel);\n"
        "#if defined(REBREW_GOLDDE)\n"
        "#define fmt(out, sel) fmt((out), (sel))\n"
        "#endif\n"
        "void f(char *buf, void *vp) {\n"
        "    fmt((char *) buf, (char *) vp);\n"
        "    buf = (char *) vp;\n"
        "}\n"
    )
    expected = (
        "void fmt(char *out, char *sel);\n"
        "#if defined(REBREW_GOLDDE)\n"
        "#define fmt(out, sel) fmt((out), (sel))\n"
        "#endif\n"
        "void f(char *buf, void *vp) {\n"
        "    fmt((char *) buf, (char *) vp);\n"
        "    buf = vp;\n"
        "}\n"
    )
    rc, out, err = _run_apply(tmp_path, "fn_macro.c", src)
    assert rc == 0, err
    assert out.decode("utf-8") == expected
    chk = _run_tool(["--check", "-j", "1", str(tmp_path / "fn_macro.c")])
    assert chk.returncode == 0, chk.stdout + chk.stderr
