"""Prove symbol rewrites with the compiler: new uses of global names must reach the object.

usage: uv run --frozen python scripts/check_symbol_rewrites.py [--base REV] [--files F.c ...]
           [--targets T1,T2] [--allow-unvalidated]

The symbolizers (symbolize_known_globals.py, symbolize_bare_addresses.py) and hand edits of the
same kind replace raw addresses by names. A name can be captured by a parameter, local, macro or
private `static` of the same spelling, or it can fail to compile. This check uses the compiler and
the object file to decide.

Inputs: every .c file changed since --base (default HEAD), plus untracked .c files under src/,
or the --files given. A changed header is reported as UNVALIDATED: pass the .c files that
include it with --files.

Targets: each module named by an `ADDRESS:` anchor of the file (base or new), or --targets.

Per target, the file is compiled at the base revision and at the new revision with that target's
flags (`compile_to_obj`: project base_cflags, the per-function cflags of the file's rows, target
defines). Functions are found by brace structure. A function whose name cannot be read, or a
changed line outside any function, is UNVALIDATED. For each function, a *global name* is a
GoldTL/Gold/German data or function name in the managed metadata, or a `g_<hex>` placeholder.
Every global name whose token count in the function body (comments and strings stripped)
grows from base to new must
  1. compile (a compile error of the new revision fails);
  2. gain at least one relocation to `_name` (or `_name@N`) in that function's object code
     compared with the base object, so the new use is not captured by a local, parameter or
     macro, and an old surviving relocation does not hide it;
  3. resolve to an EXTERNAL COFF symbol (a private `static` of the same name fails);
  4. have no relocation binding with status CONFLICT in `rebrew test --json` for that target
     (rebrew bound the symbol and its address differs from the native operand). UNRESOLVED
     bindings are listed as NOTE. Data identity then rests on the link, as D12 says.
Whether every link defines the name is proven by the client relinks (LNK2001), not here.
Exit status 1 on any FAIL, or on UNVALIDATED unless --allow-unvalidated.
"""
import argparse
import json
import re
import subprocess
import sys
import tempfile
from collections import Counter
from pathlib import Path

import lief

from rebrew.cli import require_config
from rebrew.compiler.compile import compile_to_obj
from rebrew.compiler.overrides import resolve_compile_overrides
from rebrew.metadata.data import load_data_metadata
from rebrew.metadata.functions import load_metadata

ROOT = Path.cwd()
ANCHOR = re.compile(r"ADDRESS:\s*([A-Z0-9_]+)\s+0x[0-9a-fA-F]+")
IDENT = re.compile(r"\b[A-Za-z_]\w*\b")
NOT_NAMES = {"if", "while", "for", "switch", "return", "sizeof", "do", "else", "case", "goto",
             "__cdecl", "__stdcall", "__fastcall", "_cdecl", "_stdcall", "__inline", "__declspec",
             "dllimport", "dllexport", "static", "extern", "const", "volatile", "struct", "union",
             "enum", "unsigned", "signed", "char", "short", "int", "long", "float", "double",
             "void", "register"}


def git(*args, check=True):
    return subprocess.run(["git", *args], capture_output=True, text=True, check=check).stdout


def strip_code(text):
    """Comments, string and char literals blanked (same length), so offsets stay valid."""
    out, i, n = list(text), 0, len(text)
    while i < n:
        c = text[i]
        if text.startswith("/*", i):
            j = text.find("*/", i + 2)
            j = n if j < 0 else j + 2
        elif text.startswith("//", i):
            j = text.find("\n", i)
            j = n if j < 0 else j
        elif c in "\"'":
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == "\\" else 1
            j = min(j + 1, n)
        else:
            i += 1
            continue
        for k in range(i, j):
            if out[k] != "\n":
                out[k] = " "
        i = j
    return "".join(out)


def blank_preprocessor(text):
    return re.sub(r"^[ \t]*#.*?(?<!\\)$", lambda m: " " * len(m.group(0)), text, flags=re.M | re.S)


def functions(text):
    """[(name or None, start, end)] for top-level brace bodies whose head has a parameter list."""
    code = blank_preprocessor(strip_code(text))
    out, depth, head_start, i = [], 0, 0, 0
    while i < len(code):
        c = code[i]
        if c == "{" and depth == 0:
            head = code[head_start:i]
            j, d = i + 1, 1
            while d and j < len(code):
                d += {"{": 1, "}": -1}.get(code[j], 0)
                j += 1
            stripped = head.strip()
            is_func = "(" in head and not re.match(r"(typedef|struct|union|enum)\b", stripped) \
                and not re.search(r"=\s*$", stripped)
            if is_func:
                clean = re.sub(r"\b(__cdecl|__stdcall|__fastcall|_cdecl|_stdcall|__inline|static|extern)\b|\*", " ", head)
                m = re.search(r"\b([A-Za-z_]\w*)\s*\)*\s*\(", clean)
                name = m.group(1) if m and m.group(1) not in NOT_NAMES else None
                out.append((name, head_start + len(head) - len(head.lstrip()), j))
            i, head_start = j, j
            continue
        if c in ";}" and depth == 0:
            head_start = i + 1
        depth += {"{": 1, "}": -1}.get(c, 0)
        i += 1
    return out


def token_counts(text, start, end):
    return Counter(IDENT.findall(blank_preprocessor(strip_code(text))[start:end]))


def changed_lines(base, path):
    diff = git("diff", "-U0", base, "--", path, check=False)
    lines = set()
    for h in re.finditer(r"^@@ -\S+ \+(\d+)(?:,(\d+))? @@", diff, re.M):
        first, count = int(h.group(1)), int(h.group(2) if h.group(2) is not None else 1)
        lines |= set(range(first, first + max(count, 1)))
    return lines


def obj_functions(obj_path):
    """{function name: (relocation symbol names Counter, {symbol: storage class})}."""
    b = lief.COFF.parse(str(obj_path))
    out = {}
    if b is None:
        return out
    syms = list(b.symbols)
    by_section = {}
    for s in syms:
        if s.complex_type == lief.COFF.Symbol.COMPLEX_TYPE.FUNCTION and s.section_idx > 0:
            by_section.setdefault(s.section_idx, []).append(s)
    sections = list(b.sections)
    for idx, fsyms in by_section.items():
        sec = sections[idx - 1]
        fsyms.sort(key=lambda s: s.value)
        relocs = list(sec.relocations)
        for k, s in enumerate(fsyms):
            lo = s.value
            hi = fsyms[k + 1].value if k + 1 < len(fsyms) else sec.size
            names, classes = Counter(), {}
            for r in relocs:
                if lo <= r.address < hi and r.symbol is not None:
                    nm = r.symbol.name
                    names[nm] += 1
                    classes[nm] = str(r.symbol.storage_class).split(".")[-1]
            fname = re.sub(r"^[_@]", "", s.name).split("@")[0]
            out[fname] = (names, classes)
    return out


def sym_base(name):
    return re.sub(r"^[_@]", "", name).split("@")[0]


def compile_text(cfg, text, original, flags, toolchain, workdir, tag):
    """Compile text as if it were original (same directory, so relative includes resolve)."""
    tmp = original.with_name(f".chk_{tag}_{original.name}")
    tmp.write_text(text, encoding="latin-1", newline="")
    try:
        obj, err = compile_to_obj(cfg, tmp, flags, workdir, use_cache=True, toolchain=toolchain,
                                  obj_name=f"{tag}.obj")
    finally:
        tmp.unlink(missing_ok=True)
    return obj, err


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--base", default="HEAD")
    ap.add_argument("--files", nargs="*")
    ap.add_argument("--targets")
    ap.add_argument("--allow-unvalidated", action="store_true")
    a = ap.parse_args()

    if a.files:
        files = a.files
    else:
        files = [f for f in git("diff", "--name-only", a.base).split() if f]
        files += [f for f in git("ls-files", "--others", "--exclude-standard", "src").split() if f]
    unvalidated = [f for f in files if f.endswith((".h", ".inc"))]
    files = sorted({f for f in files if f.endswith(".c") and Path(f).exists()})

    project = require_config(json_mode=True)
    module_target = {}
    import tomllib
    for tname, t in tomllib.loads(Path("rebrew-project.toml").read_text()).get("targets", {}).items():
        if isinstance(t, dict) and t.get("module"):
            module_target[t["module"]] = tname

    meta = load_metadata(project.metadata_dir)
    data = load_data_metadata(project.metadata_dir)
    global_names = {r["name"] for r in data.values() if r.get("name")}
    global_names |= {r["name"] for r in meta.values() if r.get("name")}
    rows_by_file = {}
    for (m, va), r in meta.items():
        if r.get("file"):
            rows_by_file.setdefault((r["file"], m), []).append(r)

    fails = notes = 0
    work = Path(tempfile.mkdtemp(prefix="chk_", dir=ROOT / ".rebrew"))
    for path in files:
        new_text = Path(path).read_text(encoding="latin-1")
        shown = subprocess.run(["git", "show", f"{a.base}:{path}"], capture_output=True)
        base_text = shown.stdout.decode("latin-1") if shown.returncode == 0 else ""
        modules = set(ANCHOR.findall(new_text)) | set(ANCHOR.findall(base_text))
        targets = a.targets.split(",") if a.targets else sorted(module_target[m] for m in modules if m in module_target)
        new_funcs = functions(new_text)
        base_funcs = functions(base_text)
        line_starts = [0] + [m.end() for m in re.finditer("\n", new_text)]
        touched = set()
        for ln in sorted(changed_lines(a.base, path)):
            if ln - 1 >= len(line_starts):
                continue
            off = line_starts[ln - 1]
            for k, f in enumerate(new_funcs):
                if f[1] <= off < f[2]:
                    if f[0] is None:
                        print(f"UNVALIDATED {path}:{ln}: function name not recognised")
                        unvalidated.append(path)
                    else:
                        touched.add(k)
        cand = {}  # index of the changed definition in new_funcs -> grown global names
        for k in sorted(touched):
            name, s0, e0 = new_funcs[k]
            nth = sum(1 for f in new_funcs[:k] if f[0] == name)
            same = [f for f in base_funcs if f[0] == name]
            base_c = token_counts(base_text, same[nth][1], same[nth][2]) if nth < len(same) else Counter()
            new_c = token_counts(new_text, s0, e0)
            grown = {t for t, n in new_c.items() if n > base_c.get(t, 0)
                     and (t in global_names or re.fullmatch(r"g_[0-9a-f]{5,8}", t)) and t != name}
            if grown:
                cand[k] = grown
        if not cand:
            continue
        # probe: a static local pointing at a unique external marker shows which definition
        # (of several #if alternatives) a target compiles
        probe = new_text
        for k in sorted(cand, key=lambda k: -new_funcs[k][1]):
            name, s0, e0 = new_funcs[k]
            brace = blank_preprocessor(strip_code(new_text)).index("{", s0)
            probe = probe[:brace + 1] + f" extern int chk_marker_{k}; static int* chk_probe_{k} = &chk_marker_{k};" + probe[brace + 1:]
        for target in targets:
            cfg = require_config(target=target, json_mode=True)
            module = next((m for m, t in module_target.items() if t == target), "")
            rows = rows_by_file.get((path, module)) or [{}]
            toolchain, cflags = resolve_compile_overrides(cfg, Path(path).resolve().parent,
                                                          rows[0].get("toolchain"), rows[0].get("cflags"), module)
            wd = work / target
            wd.mkdir(exist_ok=True)
            obj_new, err = compile_text(cfg, new_text, Path(path).resolve(), cflags.split(), toolchain, wd, "new")
            if obj_new is None:
                print(f"FAIL {target} {path}: new revision does not compile: {(err or '').strip()[:300]}")
                fails += 1
                continue
            obj_probe, err = compile_text(cfg, probe, Path(path).resolve(), cflags.split(), toolchain, wd, "probe")
            if obj_probe is None:
                print(f"UNVALIDATED {target} {path}: probe compile failed: {(err or '').strip()[:200]}")
                unvalidated.append(path)
                continue
            pb = lief.COFF.parse(str(obj_probe))
            active = {int(m.group(1)) for x in pb.symbols for m in [re.fullmatch(r"_chk_marker_(\d+)", x.name)] if m}
            obj_base, _ = compile_text(cfg, base_text, Path(path).resolve(), cflags.split(), toolchain, wd, "base") \
                if base_text else (None, None)
            fn_new = obj_functions(obj_new)
            fn_base = obj_functions(obj_base) if obj_base else {}
            bindings = {}
            run = subprocess.run(["uv", "run", "--frozen", "rebrew", "test", "--target", target,
                                  "--no-promote", "--json", path], capture_output=True, text=True)
            try:
                res = json.loads(run.stdout)
                for r in res.get("results") or [res]:
                    for b in r.get("relocation_bindings") or []:
                        bindings.setdefault(sym_base(r.get("symbol") or ""), []).append(b)
            except ValueError:
                pass
            for k, names in sorted(cand.items()):
                if k not in active:
                    continue  # this #if alternative is not compiled for the target
                fname = new_funcs[k][0]
                if fname not in fn_new:
                    print(f"UNVALIDATED {target} {path} {fname}: no such function symbol in the object")
                    unvalidated.append(path)
                    continue
                rel_new, classes = fn_new[fname]
                rel_base = fn_base.get(fname, (Counter(), {}))[0]
                for nm in sorted(names):
                    keys = [k for k in rel_new if sym_base(k) == nm]
                    gained = sum(rel_new[k] for k in keys) - sum(rel_base[k] for k in rel_base if sym_base(k) == nm)
                    if gained <= 0:
                        print(f"FAIL {target} {path} {fname}: new use of {nm} adds no relocation to it")
                        fails += 1
                        continue
                    bad = [k for k in keys if classes.get(k) != "EXTERNAL"]
                    if bad:
                        print(f"FAIL {target} {path} {fname}: {nm} resolves to a {classes[bad[0]]} symbol")
                        fails += 1
                        continue
                    st = [b.get("status") for b in bindings.get(fname, []) if sym_base(b.get("symbol", "")) == nm]
                    if "CONFLICT" in st:
                        print(f"FAIL {target} {path} {fname}: {nm} binding CONFLICT with the native operand")
                        fails += 1
                    elif st and "VALIDATED" not in st:
                        print(f"NOTE {target} {path} {fname}: {nm} {sorted(set(map(str, st)))}")
                        notes += 1
    for f in sorted(set(unvalidated)):
        if f.endswith((".h", ".inc")):
            print(f"UNVALIDATED {f}: header change, pass its .c files with --files")
    bad = fails + (0 if a.allow_unvalidated else len(set(unvalidated)))
    print(f"{fails} failures, {len(set(unvalidated))} unvalidated, {notes} notes")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
