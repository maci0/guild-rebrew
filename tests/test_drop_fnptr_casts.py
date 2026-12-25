"""Unit tests for scripts/drop_fnptr_casts.py."""

from __future__ import annotations

import json
import subprocess
import sys
from pathlib import Path
from typing import Any

import pytest

ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / "scripts/drop_fnptr_casts.py"
sys.path.insert(0, str(ROOT / "scripts"))

import drop_fnptr_casts as tool  # noqa: E402


def _run_tool(args: list[str], cwd: Path | None = None) -> subprocess.CompletedProcess[str]:
    cmd = [sys.executable, str(SCRIPT), *args]
    return subprocess.run(  # noqa: S603
        cmd,
        cwd=cwd or ROOT,
        capture_output=True,
        text=True,
        check=False,
        timeout=60,
    )


def _rewrite(src: str, path: str = "sample.c") -> str:
    cands = tool.find_candidates(src, path)
    return tool.apply_candidates(src, cands)


@pytest.mark.parametrize(
    ("src", "expected"),
    [
        (
            "x = ((int (*)(int, char*)) cm_SendSetHE)(a, b);\n",
            "x = cm_SendSetHE(a, b);\n",
        ),
        (
            "return ((int (*)(void)) d3_TraverseSceneNoop)();\n",
            "return d3_TraverseSceneNoop();\n",
        ),
        (
            "p = ((char* (*)()) gm_QueryEntities)(a, 1, 5);\n",
            "p = gm_QueryEntities(a, 1, 5);\n",
        ),
        (
            "((void (*)(int a, int b, void* d)) he_AssignActionSlot)(x, y, z);\n",
            "he_AssignActionSlot(x, y, z);\n",
        ),
        (
            "s = ((char* (*)(int, int, int, ...)) gm_QueryEntities)(1, 2, 3, 4);\n",
            "s = gm_QueryEntities(1, 2, 3, 4);\n",
        ),
        (
            "r = ((int (__cdecl *)(int)) foo)(1);\n",
            "r = foo(1);\n",
        ),
        (
            "id = ((unsigned int(__stdcall*)(unsigned int, void*)) timeSetEvent)(a, b);\n",
            "id = timeSetEvent(a, b);\n",
        ),
        (
            "ok = ((BOOL (WINAPI *)(HWND, int)) ShowWindow)(h, 1);\n",
            "ok = ShowWindow(h, 1);\n",
        ),
        (
            "res = ((LRESULT (CALLBACK *)(HWND, UINT, WPARAM, LPARAM)) wnd_proc)(h, m, w, l);\n",
            "res = wnd_proc(h, m, w, l);\n",
        ),
        (
            "r = ((int (APIENTRY *)(int)) fn_api)(1);\n",
            "r = fn_api(1);\n",
        ),
        (
            "r = ((int (__fastcall *)(int)) fn_fast)(1);\n",
            "r = fn_fast(1);\n",
        ),
        (
            "r = ((const unsigned char * (*)(struct Foo *, enum Bar)) lookup)(p, b);\n",
            "r = lookup(p, b);\n",
        ),
        # Nested parens in params (function pointer parameter and pointer-to-array).
        (
            "((void (*)(int, void (*cb)(int), int (*)(void*, int))) register_cb)(1, f, g);\n",
            "register_cb(1, f, g);\n",
        ),
        (
            "((void (*)(int (*)[4])) mat_fn)(m);\n",
            "mat_fn(m);\n",
        ),
        # Nested parens in return type (function returning function pointer).
        (
            "h = ((void (*(*)(int))(void)) get_handler)(3);\n",
            "h = get_handler(3);\n",
        ),
        (
            "h = ((int (__stdcall *(*)(int))(char*)) get_cb)(1);\n",
            "h = get_cb(1);\n",
        ),
        # Optional outer whitespace, multiline wrap, and space before call '('.
        (
            "q = (( char* (*)(int, int) )\n\t\t gm_QueryEntities) (a, b);\n",
            "q = gm_QueryEntities(a, b);\n",
        ),
        # Unambiguous extra wrapping parens around cast or callee ident.
        (
            "x = (((int (*)(int)) foo))(1);\n",
            "x = foo(1);\n",
        ),
        (
            "x = ((int (*)(int)) (foo))(1);\n",
            "x = foo(1);\n",
        ),
        (
            "x = (((int (*)(int)) (foo)))(1);\n",
            "x = foo(1);\n",
        ),
        # Surrounding parens wrapping whole call or comma expression stay intact.
        (
            "if ((((int (*)(int)) foo)(1), bar == 0)) {}\n",
            "if ((foo(1), bar == 0)) {}\n",
        ),
        (
            "if (!(((float (*)(void)) gm_RandomFloat01)() >= chance)) {}\n",
            "if (!(gm_RandomFloat01() >= chance)) {}\n",
        ),
        # Return keyword glued to '(' gets a separating space.
        (
            "return((int (*)(void)) foo)();\n",
            "return foo();\n",
        ),
        # Outer return-value cast and unary operators preserved.
        (
            "x = (unsigned short) ((int (*)(unsigned short)) gm_RandomMod)(4);\n",
            "x = (unsigned short) gm_RandomMod(4);\n",
        ),
        (
            "if (-((unsigned short (*)(unsigned short)) gm_RandomMod)(0x4a) < d) {}\n",
            "if (-gm_RandomMod(0x4a) < d) {}\n",
        ),
        # Nested call-site cast inside outer cast-call argument list.
        (
            "((void (*)(int)) outer_fn)(((int (*)(void)) inner_fn)());\n",
            "outer_fn(inner_fn());\n",
        ),
    ],
)
def test_rewrite_valid_call_casts(src: str, expected: str) -> None:
    assert _rewrite(src) == expected


@pytest.mark.parametrize(
    "src",
    [
        # Comments and literals.
        "/* ((int (*)(int)) foo)(1); */\n",
        "// ((int (*)(int)) foo)(1);\n",
        'const char* s = "((int (*)(int)) foo)(1)";\n',
        'const char* s = "\\"((int (*)(int)) foo)(1)\\"";\n',
        # Preprocessor directives (single-line and multiline).
        "#define foo ((void (*)(void)) foo)\n",
        "#define CALL(x) \\\n\t((void (*)(int)) foo)(x)\n",
        # Non-simple callee expressions.
        "((void (__stdcall *)(void*)) ctrl->vt->fn[9])(ctrl);\n",
        "((int (*)(int)) s.fn)(a);\n",
        "((int (*)(int*)) *pp)(*pp2);\n",
        "((int (*)(void)) * (void**) (cb + 0x44))();\n",
        "((int (*)(int)) table[i])(a);\n",
        "((void (*)(int)) &gm_InitCityAndTradeState)(x);\n",
        "((void (*)(void)) 0x00401234)();\n",
        "((int (*)(int)) (cond ? f1 : f2))(a);\n",
        "((int (*)(int)) get_fn())(a);\n",
        # Non-call casts and return-value casts.
        "fp = ((int (*)(int)) foo);\n",
        "return ((void (*)(void)) foo);\n",
        "register_cb(((void (*)(int)) my_cb));\n",
        "p = (int (*)(int)) foo(a);\n",
        # Inline comment inside cast span is preserved.
        "x = ((int (*)(int)) /* keep note */ foo)(a);\n",
    ],
)
def test_preserves_non_candidates(src: str) -> None:
    assert tool.find_candidates(src, "sample.c") == []
    assert _rewrite(src) == src


def test_dry_run_apply_check_callee_and_max_files(tmp_path: Path) -> None:
    a_file = tmp_path / "a.c"
    b_file = tmp_path / "b.c"
    clean_file = tmp_path / "0_clean.c"

    clean_src = "int clean(void) { return 0; }\n"
    a_src = (
        "int f(int x) {\n"
        "    int r = ((int (*)(int)) alpha)(x);\n"
        "    return r + ((int (*)(int)) beta)(x);\n"
        "}\n"
    )
    b_src = "void g(void) { ((void (*)(void)) alpha)(); }\n"

    clean_file.write_text(clean_src, encoding="utf-8")
    a_file.write_text(a_src, encoding="utf-8")
    b_file.write_text(b_src, encoding="utf-8")

    # Dry-run writes nothing and emits structured JSON.
    dry = _run_tool(["--dry-run", "--json", str(tmp_path)], cwd=tmp_path)
    assert dry.returncode == 0, dry.stderr
    assert a_file.read_text(encoding="utf-8") == a_src
    data = json.loads(dry.stdout)
    assert data["dry_run"] is True
    assert data["files_scanned"] == 3
    assert data["files_with_candidates"] == 2
    assert data["total_actionable"] == 3

    # --check exits 1 when candidates remain.
    chk = _run_tool(["--check", str(tmp_path)], cwd=tmp_path)
    assert chk.returncode == 1

    # --callee scopes to specific callees (repeatable).
    scoped = _run_tool(["--dry-run", "--json", "--callee", "beta", str(tmp_path)], cwd=tmp_path)
    assert scoped.returncode == 0, scoped.stderr
    scoped_data = json.loads(scoped.stdout)
    assert scoped_data["total_actionable"] == 1
    assert scoped_data["top_callees"] == [{"callee": "beta", "count": 1}]

    # --max-files 1 skips clean file and applies only to the first candidate-bearing file (a.c).
    max_app = _run_tool(
        ["--apply", "--max-files", "1", "--callee", "alpha", "--json", str(tmp_path)],
        cwd=tmp_path,
    )
    assert max_app.returncode == 0, max_app.stderr
    max_data = json.loads(max_app.stdout)
    assert max_data["files_changed"] == 1
    assert "alpha(x)" in a_file.read_text(encoding="utf-8")
    assert "((int (*)(int)) beta)(x)" in a_file.read_text(encoding="utf-8")
    assert b_file.read_text(encoding="utf-8") == b_src

    # Apply remaining candidates across all files, then --check passes.
    rest = _run_tool(["--apply", str(tmp_path)], cwd=tmp_path)
    assert rest.returncode == 0, rest.stderr
    assert "beta(x)" in a_file.read_text(encoding="utf-8")
    assert b_file.read_text(encoding="utf-8") == "void g(void) { alpha(); }\n"
    assert _run_tool(["--check", str(tmp_path)], cwd=tmp_path).returncode == 0


def test_skip_list_formats_and_check_exit(tmp_path: Path) -> None:
    src_dir = tmp_path / "src"
    src_dir.mkdir()
    f1 = src_dir / "one.c"
    f2 = src_dir / "two.c"
    f1.write_text(
        "void f(void) {\n"
        "    ((void (*)(int)) foo)(1);\n"
        "    ((void (*)(int)) foo)(2);\n"
        "    ((void (*)(int)) bar)(3);\n"
        "    ((void (*)(int)) baz)(4);\n"
        "}\n",
        encoding="utf-8",
    )
    f2.write_text("void g(void) { ((void (*)(void)) whole_file_fn)(); }\n", encoding="utf-8")

    # Discover exact skip_key for foo(1).
    cands = tool.find_candidates(f1.read_text(encoding="utf-8"), "src/one.c")
    foo1_key = cands[0].skip_key
    assert foo1_key == "src/one.c:foo:foo(1)"

    skip_file = tmp_path / "skip.txt"
    skip_file.write_text(
        "# Byte-sensitive call sites\n"
        "\n"
        f"{foo1_key}\n"  # path:callee:context (skips foo(1) only)
        "src/one.c:bar\n"  # path:callee
        "src/one.c:5\n"  # path:line (skips baz(4))
        "src/two.c\n",  # whole file
        encoding="utf-8",
    )

    res = _run_tool(
        ["--apply", "--skip-list", str(skip_file), "--json", str(src_dir)],
        cwd=tmp_path,
    )
    assert res.returncode == 0, res.stderr
    data = json.loads(res.stdout)
    assert data["total_applied"] == 1
    assert data["total_skipped"] == 4

    updated_f1 = f1.read_text(encoding="utf-8")
    assert "((void (*)(int)) foo)(1);" in updated_f1
    assert "    foo(2);\n" in updated_f1
    assert "((void (*)(int)) bar)(3);" in updated_f1
    assert "((void (*)(int)) baz)(4);" in updated_f1
    assert "((void (*)(void)) whole_file_fn)();" in f2.read_text(encoding="utf-8")

    # With all remaining sites covered by skip-list, --check exits 0.
    chk = _run_tool(["--check", "--skip-list", str(skip_file), str(src_dir)], cwd=tmp_path)
    assert chk.returncode == 0


def test_verify_requires_apply(tmp_path: Path) -> None:
    f = tmp_path / "a.c"
    f.write_text("void f(void) { ((void (*)(void)) g)(); }\n", encoding="utf-8")
    proc = _run_tool(["--dry-run", "--verify", str(f)], cwd=tmp_path)
    assert proc.returncode == 2
    assert "--verify requires --apply" in proc.stderr


def _make_row(
    status: str = "NEAR_MATCHING",
    graded_sim: float | None = 95.0,
    target_insns: int = 20,
    cand_insns: int = 20,
    exact_pairs: int = 18,
    symbol: str = "_f",
    va: str = "0x00401000",
) -> dict[str, Any]:
    row: dict[str, Any] = {
        "symbol": symbol,
        "va": va,
        "status": status,
        "similarity": 95.0,
        "match_count": 40,
        "target_instructions": target_insns,
        "candidate_instructions": cand_insns,
    }
    if graded_sim is not None:
        row["graded_similarity"] = graded_sim
        row["graded"] = {"level_pairs": [exact_pairs, 1, 0, 0, 1]}
    return row


def test_parse_test_json_and_matching_invariant() -> None:
    payload = {
        "targets": {
            "server.dll": {"skipped": "no binding"},
            "GoldTL.exe": _make_row(
                status="NEAR_MATCHING",
                graded_sim=92.5,
                target_insns=20,
                cand_insns=22,
                exact_pairs=18,
            ),
            "Gold.exe": {
                "error": "needs work",
                "result": {
                    "results": [
                        _make_row(
                            status="RELOC",
                            graded_sim=100.0,
                            target_insns=10,
                            cand_insns=10,
                            exact_pairs=10,
                            symbol="_g",
                            va="0x00402000",
                        )
                    ]
                },
            },
        }
    }
    base = tool.parse_test_json(json.dumps(payload))
    assert base is not None
    assert base["GoldTL.exe:0x00401000:_f"] == tool.RowMetrics(
        status="NEAR_MATCHING",
        graded_similarity=92.5,
        instr_diff=6,  # 20 + 22 - 2 * 18
        similarity=95.0,
        match_count=40,
    )
    assert base["Gold.exe:0x00402000:_g"].instr_diff == 0

    # Identical metrics pass.
    assert tool.is_acceptable_transition(base, dict(base)) is True

    # Improved graded_similarity and lower instr_diff pass.
    improved = dict(base)
    improved["GoldTL.exe:0x00401000:_f"] = tool.RowMetrics(
        status="RELOC", graded_similarity=100.0, instr_diff=0, similarity=100.0, match_count=42
    )
    assert tool.is_acceptable_transition(base, improved) is True

    # Lower status fails even if graded_similarity is equal.
    status_drop = dict(base)
    status_drop["Gold.exe:0x00402000:_g"] = tool.RowMetrics(
        status="NEAR_MATCHING", graded_similarity=100.0, instr_diff=0
    )
    assert tool.is_acceptable_transition(base, status_drop) is False

    # Lower graded_similarity fails.
    sim_drop = dict(base)
    sim_drop["GoldTL.exe:0x00401000:_f"] = tool.RowMetrics(
        status="NEAR_MATCHING", graded_similarity=92.0, instr_diff=6
    )
    assert tool.is_acceptable_transition(base, sim_drop) is False

    # Higher instr_diff fails even if graded_similarity and status hold.
    diff_rise = dict(base)
    diff_rise["GoldTL.exe:0x00401000:_f"] = tool.RowMetrics(
        status="NEAR_MATCHING", graded_similarity=92.5, instr_diff=7
    )
    assert tool.is_acceptable_transition(base, diff_rise) is False

    # COMPILE_ERROR or missing row fails.
    compile_err = dict(base)
    compile_err["GoldTL.exe:0x00401000:_f"] = tool.RowMetrics(
        status="COMPILE_ERROR", graded_similarity=None, instr_diff=None
    )
    assert tool.is_acceptable_transition(base, compile_err) is False
    partial = {"GoldTL.exe:0x00401000:_f": base["GoldTL.exe:0x00401000:_f"]}
    assert tool.is_acceptable_transition(base, partial) is False
    assert tool.parse_test_json("not json") is None


def test_verify_binary_search_isolates_bad_sites_and_restores_metadata(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    meta = tmp_path / tool.METADATA_FILE
    meta.write_text("format = 3\n", encoding="utf-8")

    # 8 sites: site 2 (bad_compile) breaks compile; site 5 (bad_bytes) raises instr_diff.
    names = ["ok0", "ok1", "bad_compile", "ok3", "ok4", "bad_bytes", "ok6", "ok7"]
    lines = ["void f(void) {", *(f"    ((void (*)(void)) {name})();" for name in names), "}\n"]
    orig_text = "\n".join(lines)
    orig_bytes = orig_text.encode("utf-8")
    c_file = tmp_path / "f.c"
    c_file.write_bytes(orig_bytes)

    baseline = {
        "T:0x1:_f": tool.RowMetrics(
            status="NEAR_MATCHING", graded_similarity=96.0, instr_diff=4, similarity=96.0
        )
    }
    calls = 0

    def fake_run(root: Path, rel: str, _timeout: float) -> dict[str, tool.RowMetrics]:
        nonlocal calls
        calls += 1
        # Simulate metadata churn during test run to verify restore.
        (root / tool.METADATA_FILE).write_text("format = 3\n# dirty\n", encoding="utf-8")
        text = (root / rel).read_text(encoding="utf-8")
        if "((void (*)(void)) bad_compile)()" not in text:
            return {
                "T:0x1:_f": tool.RowMetrics(
                    status="COMPILE_ERROR", graded_similarity=None, instr_diff=None
                )
            }
        if "((void (*)(void)) bad_bytes)()" not in text:
            return {
                "T:0x1:_f": tool.RowMetrics(
                    status="NEAR_MATCHING", graded_similarity=96.0, instr_diff=5
                )
            }
        return baseline

    monkeypatch.setattr(tool, "_run_rebrew_test", fake_run)
    cands = tool.find_candidates(orig_text, "f.c")
    assert len(cands) == 8

    kept, reverted, ok, err = tool.verify_and_apply_file(
        tmp_path, "f.c", orig_bytes, orig_text, cands, 10.0
    )
    assert ok is True
    assert err is None
    assert [c.callee for c in kept] == ["ok0", "ok1", "ok3", "ok4", "ok6", "ok7"]
    assert [c.callee for c in reverted] == ["bad_compile", "bad_bytes"]
    assert meta.read_text(encoding="utf-8") == "format = 3\n"

    final_text = c_file.read_text(encoding="utf-8")
    assert "((void (*)(void)) bad_compile)();" in final_text
    assert "((void (*)(void)) bad_bytes)();" in final_text
    for ok_name in ["ok0", "ok1", "ok3", "ok4", "ok6", "ok7"]:
        assert f"    {ok_name}();" in final_text
    assert calls >= 2


def test_verify_restores_exact_bytes_when_baseline_or_all_sites_fail(
    tmp_path: Path, monkeypatch: pytest.MonkeyPatch
) -> None:
    orig_bytes = b"void f(void) {\r\n    ((void (*)(void)) only_bad)();\r\n}\r\n"
    orig_text = orig_bytes.decode("utf-8")
    c_file = tmp_path / "crlf.c"
    c_file.write_bytes(orig_bytes)
    cands = tool.find_candidates(orig_text, "crlf.c")

    # Case 1: baseline fails to compile.
    monkeypatch.setattr(
        tool,
        "_run_rebrew_test",
        lambda *_a: {
            "T:0x1:_f": tool.RowMetrics(
                status="COMPILE_ERROR", graded_similarity=None, instr_diff=None
            )
        },
    )
    kept, reverted, ok, err = tool.verify_and_apply_file(
        tmp_path, "crlf.c", orig_bytes, orig_text, cands, 10.0
    )
    assert ok is False
    assert err == "source does not compile"
    assert kept == []
    assert len(reverted) == 1
    assert c_file.read_bytes() == orig_bytes

    # Case 2: baseline passes, single site regresses -> exact CRLF bytes restored.
    def fake_regress(root: Path, rel: str, _timeout: float) -> dict[str, tool.RowMetrics]:
        if "((void (*)(void)) only_bad)()" in (root / rel).read_text(encoding="utf-8"):
            return {
                "T:0x1:_f": tool.RowMetrics(status="EXACT", graded_similarity=100.0, instr_diff=0)
            }
        return {"T:0x1:_f": tool.RowMetrics(status="RELOC", graded_similarity=99.0, instr_diff=1)}

    monkeypatch.setattr(tool, "_run_rebrew_test", fake_regress)
    kept2, reverted2, ok2, err2 = tool.verify_and_apply_file(
        tmp_path, "crlf.c", orig_bytes, orig_text, cands, 10.0
    )
    assert ok2 is True
    assert err2 is None
    assert kept2 == []
    assert len(reverted2) == 1
    assert c_file.read_bytes() == orig_bytes
