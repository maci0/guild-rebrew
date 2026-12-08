"""Tests for scripts/drop_default_callconv.py."""

from __future__ import annotations

import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / "scripts/drop_default_callconv.py"


def _run_tool(args: list[str], cwd: Path = ROOT) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [sys.executable, str(SCRIPT), *args],
        cwd=cwd,
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )


def _run_apply(tmp_path: Path, name: str, source: str) -> tuple[int, str, str]:
    c_file = tmp_path / name
    c_file.write_text(source, encoding="utf-8")
    done = _run_tool(["--apply", str(c_file)])
    return done.returncode, c_file.read_text(encoding="utf-8"), done.stderr


def test_drop_cdecl_everywhere_except_comments_and_strings(tmp_path: Path) -> None:
    src = (
        "/* Keep __cdecl inside block comments */\n"
        "// Keep __cdecl inside line comments\n"
        "extern void __cdecl foo(int x);\n"
        "extern char* __cdecl bar(void);\n"
        "extern char *__cdecl baz(void);\n"
        "typedef void (__cdecl *callback_t)(int);\n"
        "typedef int(__cdecl* handler_t)(unsigned char*);\n"
        "#define CALL_RAW ((void (__cdecl *)(int))0x401000)\n"
        "#define CC_DEFAULT __cdecl\n"
        "\n"
        "int __cdecl main_fn(void)\n"
        "{\n"
        '    const char *msg = "do not touch __cdecl in strings";\n'
        "    void (__cdecl *fp)(int) = (void (__cdecl *)(int)) 0;\n"
        "    return msg[0] + (fp != 0);\n"
        "}\n"
    )
    expected = (
        "/* Keep __cdecl inside block comments */\n"
        "// Keep __cdecl inside line comments\n"
        "extern void foo(int x);\n"
        "extern char* bar(void);\n"
        "extern char *baz(void);\n"
        "typedef void (*callback_t)(int);\n"
        "typedef int(* handler_t)(unsigned char*);\n"
        "#define CALL_RAW ((void (*)(int))0x401000)\n"
        "#define CC_DEFAULT\n"
        "\n"
        "int main_fn(void)\n"
        "{\n"
        '    const char *msg = "do not touch __cdecl in strings";\n'
        "    void (*fp)(int) = (void (*)(int)) 0;\n"
        "    return msg[0] + (fp != 0);\n"
        "}\n"
    )

    # Dry run does not modify the file.
    c_file = tmp_path / "sample.c"
    c_file.write_text(src, encoding="utf-8")
    dry = _run_tool([str(c_file)])
    assert dry.returncode == 0, dry.stderr
    assert c_file.read_text(encoding="utf-8") == src

    # Check mode exits 1 when edits are needed.
    chk_before = _run_tool(["--check", str(c_file)])
    assert chk_before.returncode == 1

    # Apply rewrites cleanly.
    rc, out, err = _run_apply(tmp_path, "sample.c", src)
    assert rc == 0, err
    assert out == expected

    # Idempotent: second run makes no changes and --check exits 0.
    chk_after = _run_tool(["--check", str(c_file)])
    assert chk_after.returncode == 0, chk_after.stdout + chk_after.stderr
    dry2 = _run_tool(["--json", str(c_file)])
    assert dry2.returncode == 0
    payload = json.loads(dry2.stdout)
    assert payload["files_changed"] == 0
    assert payload["cdecl_before"] == 0


def test_stdcall_win32_callbacks_require_windows_h(tmp_path: Path) -> None:
    src_with_win = (
        "#include <windows.h>\n"
        "\n"
        "int __stdcall WinMain(HINSTANCE h, HINSTANCE p, LPSTR cmd, int show)\n"
        "{\n"
        "    return 0;\n"
        "}\n"
        "\n"
        "BOOL __stdcall MyDlgProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)\n"
        "{\n"
        "    return 0;\n"
        "}\n"
        "\n"
        "int __stdcall MyExceptionFilter(EXCEPTION_POINTERS *info)\n"
        "{\n"
        "    return 1;\n"
        "}\n"
        "\n"
        "DWORD __stdcall WorkerThread(LPVOID param)\n"
        "{\n"
        "    return 0;\n"
        "}\n"
        "\n"
        "int __stdcall GameStdcallHelper(int a, int b)\n"
        "{\n"
        "    CreateThread(0, 0, (LPTHREAD_START_ROUTINE) WorkerThread, 0, 0, 0);\n"
        "    return a + b;\n"
        "}\n"
    )
    expected_with_win = (
        "#include <windows.h>\n"
        "\n"
        "int WINAPI WinMain(HINSTANCE h, HINSTANCE p, LPSTR cmd, int show)\n"
        "{\n"
        "    return 0;\n"
        "}\n"
        "\n"
        "BOOL CALLBACK MyDlgProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)\n"
        "{\n"
        "    return 0;\n"
        "}\n"
        "\n"
        "int WINAPI MyExceptionFilter(EXCEPTION_POINTERS *info)\n"
        "{\n"
        "    return 1;\n"
        "}\n"
        "\n"
        "DWORD WINAPI WorkerThread(LPVOID param)\n"
        "{\n"
        "    return 0;\n"
        "}\n"
        "\n"
        "int __stdcall GameStdcallHelper(int a, int b)\n"
        "{\n"
        "    CreateThread(0, 0, (LPTHREAD_START_ROUTINE) WorkerThread, 0, 0, 0);\n"
        "    return a + b;\n"
        "}\n"
    )
    rc, out, err = _run_apply(tmp_path, "with_win.c", src_with_win)
    assert rc == 0, err
    assert out == expected_with_win

    # Without <windows.h>, __stdcall must remain untouched even for Win32-shaped callbacks.
    src_no_win = (
        "long __stdcall VideoWndProc(void *hwnd, unsigned int msg, unsigned int wp, long lp)\n"
        "{\n"
        "    return 0;\n"
        "}\n"
        "int __stdcall WinMain(void *h, void *p, char *cmd, int show)\n"
        "{\n"
        "    return 0;\n"
        "}\n"
    )
    rc2, out2, err2 = _run_apply(tmp_path, "no_win.c", src_no_win)
    assert rc2 == 0, err2
    assert out2 == src_no_win


def test_stdcall_before_windows_h_or_in_other_ifdef_branch_stays_stdcall(tmp_path: Path) -> None:
    src = (
        "int __stdcall EarlyWinMain(void *h, void *p, char *c, int s);\n"
        "#ifdef BRANCH_A\n"
        "#include <windows.h>\n"
        "int __stdcall DllMain(int a, int b, int c)\n"
        "{\n"
        "    return 1;\n"
        "}\n"
        "#else\n"
        "int __stdcall DllMain(int a, int b, int c)\n"
        "{\n"
        "    return 0;\n"
        "}\n"
        "#endif\n"
        "int __stdcall WinMain(void *h, void *p, char *c, int s)\n"
        "{\n"
        "    return 0;\n"
        "}\n"
    )
    expected = (
        "int __stdcall EarlyWinMain(void *h, void *p, char *c, int s);\n"
        "#ifdef BRANCH_A\n"
        "#include <windows.h>\n"
        "int WINAPI DllMain(int a, int b, int c)\n"
        "{\n"
        "    return 1;\n"
        "}\n"
        "#else\n"
        "int __stdcall DllMain(int a, int b, int c)\n"
        "{\n"
        "    return 0;\n"
        "}\n"
        "#endif\n"
        "int __stdcall WinMain(void *h, void *p, char *c, int s)\n"
        "{\n"
        "    return 0;\n"
        "}\n"
    )
    rc, out, err = _run_apply(tmp_path, "guarded.c", src)
    assert rc == 0, err
    assert out == expected


def test_transitive_header_and_thread_cc_macro(tmp_path: Path) -> None:
    hdr_win = tmp_path / "common.h"
    hdr_win.write_text(
        "#ifndef COMMON_H\n#define COMMON_H\n#include <windows.h>\n#endif\n",
        encoding="utf-8",
    )
    hdr_srv = tmp_path / "srv.h"
    hdr_srv.write_text(
        "#ifndef SRV_H\n"
        "#define SRV_H\n"
        '#include "common.h"\n'
        "#if defined(ALT)\n"
        "#define THREAD_CC __cdecl\n"
        "#else\n"
        "#define THREAD_CC __stdcall\n"
        "#endif\n"
        "extern int THREAD_CC MainThread(void *p);\n"
        "BOOL __stdcall DlgProc(HWND a, UINT b, WPARAM c, LPARAM d);\n"
        "#endif\n",
        encoding="utf-8",
    )
    c_file = tmp_path / "srv.c"
    c_file.write_text(
        '#include "srv.h"\n'
        "void __cdecl Start(void *p)\n"
        "{\n"
        "    CreateThread(0, 0, (LPTHREAD_START_ROUTINE) MainThread, p, 0, 0);\n"
        "}\n",
        encoding="utf-8",
    )

    done = _run_tool(["--apply", str(hdr_srv), str(c_file)])
    assert done.returncode == 0, done.stderr

    assert hdr_srv.read_text(encoding="utf-8") == (
        "#ifndef SRV_H\n"
        "#define SRV_H\n"
        '#include "common.h"\n'
        "#if defined(ALT)\n"
        "#define THREAD_CC\n"
        "#else\n"
        "#define THREAD_CC WINAPI\n"
        "#endif\n"
        "extern int THREAD_CC MainThread(void *p);\n"
        "BOOL CALLBACK DlgProc(HWND a, UINT b, WPARAM c, LPARAM d);\n"
        "#endif\n"
    )
    assert c_file.read_text(encoding="utf-8") == (
        '#include "srv.h"\n'
        "void Start(void *p)\n"
        "{\n"
        "    CreateThread(0, 0, (LPTHREAD_START_ROUTINE) MainThread, p, 0, 0);\n"
        "}\n"
    )


def test_dllimport_prototypes_and_fnptrs_keep_stdcall(tmp_path: Path) -> None:
    src = (
        "#include <windows.h>\n"
        "__declspec(dllimport) unsigned long __stdcall timeGetTime(void);\n"
        "typedef int (__stdcall *COM_FN)(void *);\n"
        "int __cdecl call_it(void *obj)\n"
        "{\n"
        "    return ((int (__stdcall *)(void *)) (*(void ***) obj)[0])(obj);\n"
        "}\n"
    )
    expected = (
        "#include <windows.h>\n"
        "__declspec(dllimport) unsigned long __stdcall timeGetTime(void);\n"
        "typedef int (__stdcall *COM_FN)(void *);\n"
        "int call_it(void *obj)\n"
        "{\n"
        "    return ((int (__stdcall *)(void *)) (*(void ***) obj)[0])(obj);\n"
        "}\n"
    )
    rc, out, err = _run_apply(tmp_path, "dllimport.c", src)
    assert rc == 0, err
    assert out == expected
