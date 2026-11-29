"""Prove symbol rewrites with the compiler: new uses of global names must reach the object.

usage: uv run --frozen python scripts/check_symbol_rewrites.py [--base REV] [--files F.c ...]
           [--targets T1,T2] [--allow-unvalidated]

The symbolizers (symbolize_known_globals.py, symbolize_bare_addresses.py) and hand edits of the
same kind replace raw addresses by names. A name can be captured by a parameter, local, macro or
private `static` of the same spelling, or it can fail to compile. This check lets the compiler
decide. It is conservative: what it cannot prove is UNVALIDATED (review by hand), never a pass.

Inputs: every .c file changed since --base (default HEAD) and every untracked .c file under
src/, or the --files given (paths are normalised to the project root). A changed header is
always UNVALIDATED, whatever --files says; list its users and review them.

Targets: those whose source selection (`collect_target_sources(...).own`) contains the file,
or --targets. A file that no target compiles is UNVALIDATED.

Per target, both revisions are preprocessed by the real compiler (`/P`, the target's flags;
the base revision in a temporary worktree of BASE, so its own headers apply) and compiled to
objects the same way. Functions are compared in the preprocessed text, so macros, headers,
forced includes and every #if count exactly as the compiler sees them. A function whose
preprocessed body changed is checked when a *global name* (a data or function name in the
managed metadata, or a `g_<hex>` placeholder) has more tokens in the new body than in the base
body:
  1. the new revision must compile (a compile error fails);
  2. the function's object code must gain at least one relocation to `_name` (or `_name@N`)
     over the base object, so the new use is not captured by a local or parameter;
  3. the symbol must be EXTERNAL (a private `static` of the same name fails);
  4. for a function with a row in that target, `rebrew test --json` must return a result with
     at least one binding for the name, and none may be CONFLICT (rebrew bound the symbol and
     its address differs from the native operand). UNRESOLVED bindings are NOTEs (data identity
     then rests on the link, D12); any other non-VALIDATED status is UNVALIDATED. Missing or failed results are UNVALIDATED.
     A changed function with no row in any target is UNVALIDATED (no native evidence).
Whether every link defines the name is proven by the client relinks (LNK2001), not here.
Known residual: the check is per name and function, so one correct new use can hide a second,
captured one of the same name; rebrew's per-relocation binding check and the verdict gate
cover that case for bound functions.
Exit status 1 on any FAIL, or on UNVALIDATED unless --allow-unvalidated.
"""
import argparse
import json
import re
import shutil
import subprocess
import sys
import tempfile
from collections import Counter
from pathlib import Path

ROOT = Path.cwd().resolve()
IDENT = re.compile(r"\b[A-Za-z_]\w*\b")
NOT_NAMES = {"if", "while", "for", "switch", "return", "sizeof", "do", "else", "case", "goto",
             "__cdecl", "__stdcall", "__fastcall", "_cdecl", "_stdcall", "__inline", "__declspec",
             "dllimport", "dllexport", "static", "extern", "const", "volatile", "struct", "union",
             "enum", "unsigned", "signed", "char", "short", "int", "long", "float", "double",
             "void", "register"}


def git(*args, check=True, cwd=None):
    return subprocess.run(["git", *args], capture_output=True, text=True, check=check, cwd=cwd).stdout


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


def blank_directives(text):
    return re.sub(r"^[ \t]*#.*$", lambda m: " " * len(m.group(0)), text, flags=re.M)


def functions(text):
    """({name: body text, or None when a name is defined twice}, count of unnamed definitions)
    for the top-level brace bodies of preprocessed text that have a parameter list."""
    code = blank_directives(strip_code(text))
    out, unnamed = {}, 0
    depth, head_start, block_end, i = 0, 0, 0, 0
    while i < len(code):
        c = code[i]
        if c == "{" and depth == 0:
            head = code[head_start:i]
            if "(" not in head and re.search(r"\)\s*[^{}]*;\s*$", code[block_end:i]):
                head = code[block_end:i]  # K&R: parameter declarations follow the list
            j, d = i + 1, 1
            while d and j < len(code):
                d += {"{": 1, "}": -1}.get(code[j], 0)
                j += 1
            st = head.strip()
            if "(" in st and not re.search(r"=\s*$", st) and not st.startswith("typedef") \
                    and re.search(r"\)\s*([^;{}()]*;\s*)*$", st):
                clean = re.sub(r"\b(__cdecl|__stdcall|__fastcall|_cdecl|_stdcall|__inline|static|extern)\b|\*", " ", head)
                m = re.search(r"\b([A-Za-z_]\w*)\s*\)*\s*\(", clean)
                name = m.group(1) if m and m.group(1) not in NOT_NAMES else None
                if name is None:
                    unnamed += 1
                elif name in out:
                    out[name] = None  # two definitions of one name in one TU: ambiguous
                else:
                    out[name] = code[i:j]
            i, head_start, block_end = j, j, j
            continue
        if c in ";}" and depth == 0:
            head_start = i + 1
        depth += {"{": 1, "}": -1}.get(c, 0)
        i += 1
    return out, unnamed


def active_source(src_text, i_text, src_name):
    """src_text with every line the preprocessed output does not take from src_name blanked
    (inactive #if branches, directives); macros stay unexpanded. Uses the #line markers."""
    active, cur, n = set(), None, 0
    for line in i_text.splitlines():
        m = re.match(r'\s*#\s*line\s+(\d+)\s+"([^"]*)"', line)
        if m:
            n, cur = int(m.group(1)), m.group(2).replace("\\\\", "/").replace("\\", "/")
            continue
        if cur is not None and cur.rsplit("/", 1)[-1].lower() == src_name.lower() and line.strip():
            active.add(n)
        n += 1
    out = []
    for k, l in enumerate(src_text.splitlines(keepends=True), 1):
        out.append(l if k in active else re.sub(r"[^\n]", " ", l))
    return "".join(out)


def sym_base(name):
    return re.sub(r"^[_@]", "", name).split("@")[0]


def obj_functions(obj_path):
    """{function name: (relocation symbol Counter, {symbol: storage class})}."""
    import lief
    b = lief.COFF.parse(str(obj_path))
    out = {}
    if b is None:
        return out
    by_section = {}
    for s in b.symbols:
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
                    names[r.symbol.name] += 1
                    classes[r.symbol.name] = str(r.symbol.storage_class).split(".")[-1]
            out[sym_base(s.name)] = (names, classes)
    return out


def worker(args):
    """Inside a project root: preprocess (/P) and compile one file for one target.
    Prints JSON {i, obj, err}."""
    from rebrew.cli import require_config
    from rebrew.compiler.compile import compile_to_obj
    from rebrew.compiler.overrides import resolve_compile_overrides
    from rebrew.metadata.functions import load_metadata
    target, module, rel, out = args
    res = {"i": None, "obj": None, "err": ""}
    src = Path(rel).resolve()
    if not src.exists():
        print(json.dumps(res))
        return
    cfg = require_config(target=target, json_mode=True)
    rows = [r for (m, v), r in load_metadata(cfg.metadata_dir).items() if m == module and r.get("file") == rel] or [{}]
    toolchain, cflags = resolve_compile_overrides(cfg, src.parent, rows[0].get("toolchain"), rows[0].get("cflags"), module)
    wd = Path(out)
    pre = wd / "pre"
    pre.mkdir(parents=True, exist_ok=True)
    compile_to_obj(cfg, src, cflags.split() + ["/P"], pre, use_cache=False, toolchain=toolchain)
    ii = list(pre.glob("*.i"))
    res["i"] = str(ii[0]) if ii else None
    obj, err = compile_to_obj(cfg, src, cflags.split(), wd, use_cache=True, toolchain=toolchain, obj_name="out.obj")
    res["obj"], res["err"] = obj, (err or "")[-600:]
    print(json.dumps(res))


def build(root, target, module, rel, out):
    run = subprocess.run([sys.executable, str(ROOT / "scripts/check_symbol_rewrites.py"), "--worker",
                          target, module, rel, out], capture_output=True, text=True, cwd=root)
    try:
        return json.loads(run.stdout.strip().splitlines()[-1])
    except (ValueError, IndexError):
        return {"i": None, "obj": None, "err": (run.stderr or run.stdout)[-600:]}


def main():
    if len(sys.argv) > 1 and sys.argv[1] == "--worker":
        worker(sys.argv[2:])
        return 0
    ap = argparse.ArgumentParser()
    ap.add_argument("--base", default="HEAD")
    ap.add_argument("--files", nargs="*")
    ap.add_argument("--targets")
    ap.add_argument("--allow-unvalidated", action="store_true")
    ap.add_argument("-j", "--jobs", type=int, default=8, help="parallel builds (rebrew test calls use half)")
    a = ap.parse_args()

    import tomllib
    from rebrew.cli import require_config
    from rebrew.metadata.data import load_data_metadata
    from rebrew.metadata.functions import load_metadata
    from rebrew.source.selection import collect_target_sources

    def norm(f):
        return Path(f).resolve().relative_to(ROOT).as_posix()

    changed = [norm(f) for f in git("diff", "--name-only", a.base).split() if f and Path(f).exists()]
    changed += [norm(f) for f in git("ls-files", "--others", "--exclude-standard", "src").split() if f]
    unvalidated = []
    for h in sorted({f for f in changed if f.endswith((".h", ".inc"))}):
        print(f"UNVALIDATED {h}: header change; review the files that include it")
        unvalidated.append(h)
    files = sorted({norm(f) for f in a.files} if a.files else {f for f in changed if f.endswith(".c")})

    module_target = {t["module"]: n for n, t in tomllib.loads((ROOT / "rebrew-project.toml").read_text())
                     .get("targets", {}).items() if isinstance(t, dict) and t.get("module")}
    project = require_config(json_mode=True)
    meta = load_metadata(project.metadata_dir)
    data = load_data_metadata(project.metadata_dir)
    global_names = {r["name"] for r in data.values() if r.get("name")} | {r["name"] for r in meta.values() if r.get("name")}
    rows = {}
    for (m, va), r in meta.items():
        if r.get("file") and r.get("name"):
            rows.setdefault((r["file"], m), set()).add(r["name"])
    own = {}
    if not a.targets:
        for m, t in module_target.items():
            cfg = require_config(target=t, json_mode=True)
            own[t] = {norm(p) for p in collect_target_sources(cfg, m)[0] if Path(p).resolve().is_relative_to(ROOT)}

    work = Path(tempfile.mkdtemp(prefix="chk_", dir=ROOT / ".rebrew"))
    base_root = work / "base"
    git("worktree", "add", "--detach", "-q", str(base_root), a.base)
    for link in ("original", ".venv"):
        if (ROOT / link).exists() and not (base_root / link).exists():
            (base_root / link).symlink_to(ROOT / link)
    fails = notes = compared = checked = 0
    from concurrent.futures import ThreadPoolExecutor
    pool = ThreadPoolExecutor(max_workers=max(1, a.jobs))
    test_pool = ThreadPoolExecutor(max_workers=max(1, a.jobs // 2))
    def targets_of(rel):
        return a.targets.split(",") if a.targets else sorted(t for t, s in own.items() if rel in s)
    builds = {}
    for n_file, rel in enumerate(files):  # every build is independent: submit them all first
        for target in targets_of(rel):
            module = next(m for m, t in module_target.items() if t == target)
            for side, root in (("new", ROOT), ("base", base_root)):
                builds[(rel, target, side)] = pool.submit(build, root, target, module, rel,
                                                          str(work / f"{n_file}" / target / side))
    def run_test(target, rel):
        return subprocess.run(["uv", "run", "--frozen", "rebrew", "test", "--target", target,
                               "--no-promote", "--json", rel], capture_output=True, text=True)
    deferred = []
    try:
        for n_file, rel in enumerate(files):
            targets = targets_of(rel)
            if not targets:
                print(f"UNVALIDATED {rel}: no target compiles it")
                unvalidated.append(rel)
                continue
            def has_row(fname):
                return any(fname in rows.get((rel, m), set()) for m in module_target)
            for target in targets:
                module = next(m for m, t in module_target.items() if t == target)
                new = builds[(rel, target, "new")].result()
                old = builds[(rel, target, "base")].result()
                if not new["i"]:
                    print(f"UNVALIDATED {target} {rel}: preprocessing failed: {new['err'].strip()[:200]}")
                    unvalidated.append(rel)
                    continue
                base_exists = bool(git("ls-tree", a.base, "--", rel, check=False).strip())
                if base_exists and not old["i"]:
                    print(f"UNVALIDATED {target} {rel}: base revision could not be preprocessed: {old['err'].strip()[:200]}")
                    unvalidated.append(rel)
                    continue
                # 2: a new compile failure counts whatever the candidates are
                if not new["obj"] and (old["obj"] or not base_exists):
                    print(f"FAIL {target} {rel}: new revision does not compile: {new['err'].strip()[:300]}")
                    fails += 1
                    continue
                if not new["obj"]:
                    print(f"UNVALIDATED {target} {rel}: neither revision compiles: {new['err'].strip()[:200]}")
                    unvalidated.append(rel)
                    continue
                new_f, new_unnamed = functions(Path(new["i"]).read_text(encoding="latin-1"))
                old_f = functions(Path(old["i"]).read_text(encoding="latin-1"))[0] if old["i"] else {}
                if new_unnamed:
                    print(f"UNVALIDATED {target} {rel}: {new_unnamed} definitions whose name could not be read")
                    unvalidated.append(rel)
                src_name = Path(rel).name
                raw_new = functions(active_source(Path(rel).read_text(encoding="latin-1"),
                                                  Path(new["i"]).read_text(encoding="latin-1"), src_name))[0]
                shown = subprocess.run(["git", "show", f"{a.base}:{rel}"], capture_output=True)
                raw_old = functions(active_source(shown.stdout.decode("latin-1"),
                                                  Path(old["i"]).read_text(encoding="latin-1"), src_name))[0] \
                    if shown.returncode == 0 and old["i"] else {}
                cand = {}
                for name, body in new_f.items():
                    if body is None:
                        print(f"UNVALIDATED {target} {rel} {name}: several definitions in one TU")
                        unvalidated.append(rel)
                        continue
                    ob = old_f.get(name)
                    compared += 1
                    if ob is not None and re.sub(r"\s+", "", ob) == re.sub(r"\s+", "", body):
                        continue
                    nc, oc = Counter(IDENT.findall(body)), Counter(IDENT.findall(ob or ""))
                    rn = Counter(IDENT.findall(raw_new.get(name) or ""))
                    ro = Counter(IDENT.findall(raw_old.get(name) or ""))
                    hidden = {t for t, n in rn.items() if n > ro.get(t, 0) and nc.get(t, 0) <= oc.get(t, 0)
                              and (t in global_names or re.fullmatch(r"g_[0-9a-f]{5,8}", t))}
                    if hidden or (raw_new.get(name) is None and name in raw_new):
                        print(f"UNVALIDATED {target} {rel} {name}: new use of {', '.join(sorted(hidden)) or 'a name'} "
                              f"does not survive preprocessing (macro) or the source definition is ambiguous; review it")
                        unvalidated.append(rel)
                    grown = {t for t, n in nc.items() if n > oc.get(t, 0) and t != name
                             and (t in global_names or re.fullmatch(r"g_[0-9a-f]{5,8}", t))}
                    if not grown:
                        continue
                    if not has_row(name):
                        print(f"UNVALIDATED {target} {rel} {name}: changed function with no native row in any target")
                        unvalidated.append(rel)
                        continue
                    cand[name] = grown
                if not cand:
                    continue
                if not new["obj"]:
                    print(f"UNVALIDATED {target} {rel}: neither revision compiles: {new['err'].strip()[:200]}")
                    unvalidated.append(rel)
                    continue
                if old["i"] and not old["obj"]:
                    print(f"UNVALIDATED {target} {rel}: base revision does not compile")
                    unvalidated.append(rel)
                    continue
                fn_new = obj_functions(new["obj"])
                fn_old = obj_functions(old["obj"]) if old["obj"] else {}
                deferred.append((target, rel, module, cand, fn_new, fn_old, test_pool.submit(run_test, target, rel)))
        for target, rel, module, cand, fn_new, fn_old, fut in deferred:
                run = fut.result()
                results = {}
                try:
                    res = json.loads(run.stdout)
                    for r in res.get("results") or [res]:
                        results[sym_base(r.get("symbol") or "")] = r
                except ValueError:
                    pass
                for fname, names in sorted(cand.items()):
                    if fname not in fn_new:
                        print(f"UNVALIDATED {target} {rel} {fname}: no such function in the object")
                        unvalidated.append(rel)
                        continue
                    rel_new, classes = fn_new[fname]
                    rel_old = fn_old.get(fname, (Counter(), {}))[0]
                    bound = fname in rows.get((rel, module), set())
                    r = results.get(fname)
                    if bound and (r is None or r.get("status") in (None, "COMPILE_ERROR", "ERROR")):
                        print(f"UNVALIDATED {target} {rel} {fname}: rebrew test gave no usable result (exit {run.returncode})")
                        unvalidated.append(rel)
                        continue
                    for nm in sorted(names):
                        checked += 1
                        keys = [k for k in rel_new if sym_base(k) == nm]
                        gained = sum(rel_new[k] for k in keys) - sum(c for k, c in rel_old.items() if sym_base(k) == nm)
                        if gained <= 0:
                            print(f"FAIL {target} {rel} {fname}: new use of {nm} adds no relocation to it")
                            fails += 1
                            continue
                        bad = [k for k in keys if classes.get(k) != "EXTERNAL"]
                        if bad:
                            print(f"FAIL {target} {rel} {fname}: {nm} resolves to a {classes[bad[0]]} symbol")
                            fails += 1
                            continue
                        if not bound:
                            continue  # compiled here; its native row is in another target
                        st = [b.get("status") for b in r.get("relocation_bindings") or []
                              if sym_base(b.get("symbol", "")) == nm]
                        if not st:
                            print(f"UNVALIDATED {target} {rel} {fname}: no binding record for {nm}")
                            unvalidated.append(rel)
                        elif "CONFLICT" in st:
                            print(f"FAIL {target} {rel} {fname}: {nm} binding CONFLICT with the native operand")
                            fails += 1
                        elif any(x not in ("VALIDATED", "UNRESOLVED") for x in st):
                            print(f"UNVALIDATED {target} {rel} {fname}: {nm} binding {sorted(set(map(str, st)))}")
                            unvalidated.append(rel)
                        elif "UNRESOLVED" in st:
                            print(f"NOTE {target} {rel} {fname}: {nm} {sorted(set(map(str, st)))}")
                            notes += 1
    finally:
        pool.shutdown(wait=True, cancel_futures=True)
        test_pool.shutdown(wait=True, cancel_futures=True)
        git("worktree", "remove", "--force", str(base_root), check=False)
        shutil.rmtree(work, ignore_errors=True)
    bad = fails + (0 if a.allow_unvalidated else len(set(unvalidated)))
    print(f"{compared} function contexts compared, {checked} new name uses checked; "
          f"{fails} failures, {len(set(unvalidated))} unvalidated, {notes} notes")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
