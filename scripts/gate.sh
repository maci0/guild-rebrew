#!/bin/bash
# gate.sh - server acceptance checks. Each check is named by its == heading below.
# Prerequisites and scope: docs/build.md#run-the-server-gate. This script
# records server verdicts in managed metadata; run it only while sources
# are stable (see docs/build.md).
# Usage: uv run --frozen bash scripts/gate.sh
# Exit status: 0 when all enabled checks pass, 1 otherwise.

set -uo pipefail
export LC_ALL=C TZ=UTC PYTHONHASHSEED=0
# Same default as CMakeLists.txt; native link steps override per-target with
# the reference PE timestamp so direct `rebrew verify` compiles stay reproducible.
export SOURCE_DATE_EPOCH="${SOURCE_DATE_EPOCH:-0}"
case "$SOURCE_DATE_EPOCH" in
    ''|*[!0-9]*) echo "SOURCE_DATE_EPOCH must be a non-negative integer, got '$SOURCE_DATE_EPOCH'" >&2; exit 1 ;;
esac
# Pin the compile runner clock for `rebrew verify` below: unset, the driver
# follows the host backend (wine/host clock) and object stamps depend on
# which backend the caller inherited, not on the tree. wibo matches the
# CMake compiler launcher and the documented `rebrew test` lane. Pinned
# rebrew rejects SOURCE_DATE_EPOCH with wibo (only the wine clock honours
# it), so the wibo verify lane must run with it unset; the gate's own
# wine link steps set their reference epoch explicitly.
export REBREW_RUNNER="${REBREW_RUNNER:-wibo}"
if [ "$REBREW_RUNNER" = "wibo" ]; then
    unset SOURCE_DATE_EPOCH
fi
cd "$(dirname "$0")/.." || exit 1
mkdir -p .scratch
# Pinned interpreter for JSON adapters below: bare `python3` may be an
# unrelated system Python; gate runs under the pinned `.venv` (CPython 3.15.2).
# Tests pin `python3` on PATH to the test interpreter; venv python wins when present.
if [ -x .venv/bin/python ]; then
    PYTHON3="$PWD/.venv/bin/python"
elif [ -x .venv/bin/python3 ]; then
    PYTHON3="$PWD/.venv/bin/python3"
else
    PYTHON3="$(command -v python3 || echo python3)"
fi
export PYTHON3
PYTHON3="${PYTHON3:-python3}"

# Pinned entry point: bare `rebrew` on PATH may be a different version whose
# CLI rejects options the pinned build accepts (e.g. lint --warnings-as-errors)
# and whose metadata schema differs. Prefer `uv run --frozen rebrew`, then
# .venv/bin/rebrew; refuse the PATH fallback like CMake does, so a missing
# environment fails closed instead of silently gating with a foreign tool.
# REBREW_BIN overrides for tests.
if [ -n "${REBREW_BIN:-}" ]; then
    rebrew() { "$REBREW_BIN" "$@"; }
elif command -v uv >/dev/null 2>&1 && [ -f pyproject.toml ]; then
    rebrew() { uv run --no-sync --frozen rebrew "$@"; }
elif [ -x .venv/bin/rebrew ]; then
    rebrew() { .venv/bin/rebrew "$@"; }
else
    rebrew() {
        echo "REGRESSION: pinned rebrew not found (no REBREW_BIN, uv, or .venv/bin/rebrew); run 'make setup' first" >&2
        return 127
    }
fi

# `summary.passed` includes EXACT and RELOC rows, including library rows;
# `library_passed` is that library subset. PROVEN is not a byte match.
BASELINE="${BASELINE:-316}"
rc=0
gate_started=${SECONDS:-0}
s_skipped=0
step_started=${SECONDS:-0}
step_done() { echo "[timing] $1: $((SECONDS - step_started))s mode=Release-parallel" | tee -a .scratch/gate-timings.log; step_started=${SECONDS:-0}; step_skipped=0; }
# step_skip resets the clock, so a following step_done would log a phantom
# 0s completion beside the skipped line and the step's history would claim
# a run that never happened. step_done_if_ran suppresses it: use it for
# steps whose whole body can skip (d3dx8 lib-match, toolchain alignment).
step_done_if_ran() { if [ "${step_skipped:-0}" -eq 0 ]; then step_done "$1"; else step_skipped=0; step_started=${SECONDS:-0}; fi; }
# Sub-timing inside one step (python lint): kept log line without resetting
# the parent step start, so a grown sub-check is named in history while
# the parent step total still covers the whole block. $2 = sub-start SECONDS.
step_sub() { echo "[timing] $1: $((SECONDS - $2))s mode=Release-parallel" >> .scratch/gate-timings.log 2>/dev/null || true; }
step_skip() { s_skipped=$((s_skipped + 1)); step_skipped=$((step_skipped + 1)); echo "SKIPPED: $1 -- $2"; echo "[timing] skipped $1: $((SECONDS - step_started))s mode=Release-parallel -- $2" >> .scratch/gate-timings.log 2>/dev/null || true; step_started=${SECONDS:-0}; }
# Log early failures without duplicating the normal total.
# shellcheck disable=SC2317,SC2329 # invoked via the EXIT trap string below, which shellcheck does not see as a call.
gate_exit() {
    local trap_rc=$1
    # Paths that already printed `[timing] total:` set gate_done; the trap
    # must not append a second `aborted` total for an ordinary FAIL exit,
    # or readers summing timing lines double-count the failing run.
    if [ "$trap_rc" -ne 0 ] && [ -z "${gate_done:-}" ]; then
        echo "[timing] gate aborted rc=$trap_rc elapsed=$((SECONDS - gate_started))s mode=Release-parallel" >> .scratch/gate-timings.log 2>/dev/null || true
    fi
}
trap 'gate_exit "$?"' EXIT
# Run boundary in the kept timings log: without it, step lines from
# successive runs read as one run and a slow step's history cannot be
# split per run (the existing log held partial runs back to back).
echo "[timing] gate run start mode=Release-parallel" >> .scratch/gate-timings.log 2>/dev/null || true
# cmake re-runs configure inside `cmake --build`, where the shell function
# above is invisible: toolchain-rebrew-msvc.cmake needs a real executable on
# PATH or REBREW_EXECUTABLE (absolute). Export the resolved one so a bare
# `bash scripts/gate.sh` reaches the same rebrew as the wrapper above.
if [ -z "${REBREW_EXECUTABLE:-}" ]; then
    if [ -n "${REBREW_BIN:-}" ]; then
        case "$REBREW_BIN" in
            /*) ;;
            *) REBREW_BIN="$(pwd)/$REBREW_BIN" ;;
        esac
        REBREW_EXECUTABLE="$REBREW_BIN"
    elif [ -x .venv/bin/rebrew ]; then
        REBREW_EXECUTABLE="$(pwd)/.venv/bin/rebrew"
    fi
    if [ -n "${REBREW_EXECUTABLE:-}" ]; then
        export REBREW_EXECUTABLE
    fi
fi

# Reference-input preflight. A fresh clone has no original/, and every
# later rebrew stage then logs "target binary not found" and burns minutes
# before the cmp/wine steps name the real problem. Fail fast naming the
# remedy (docs/build.md#reference-inputs) instead.
echo "== reference inputs"
if [ ! -f original/Server/server.dll ]; then
    echo "REGRESSION: reference binary missing: original/Server/server.dll"
    echo "  supply your own game files per docs/build.md#reference-inputs (Server/server.dll, 286720 bytes), then re-run the gate"
    step_skip "build-tree integrity/rebrew lint/python lint/build/toolchain/verify/wine/lib-match" "reference binary missing, gate aborted"
    rc=1
    echo "GATE: FAIL (${s_skipped} skipped)"
    echo "[timing] total: $((SECONDS - gate_started))s mode=Release-parallel" | tee -a .scratch/gate-timings.log
    gate_done=1
    exit "$rc"
fi
step_done "reference inputs"

# Build-tree integrity.  build/ is gitignored, so no other check here can see it:
# a hand-edited build.make leaves git status clean, lint clean, verify unchanged,
# and `cmake --build` still "succeeding" -- while every measurement taken from the
# tree describes a build no fresh clone reproduces.  Round 1051 hit this sweeping
# toolchain pins: 58% residue and a 290,816-byte deliverable vs 286,720 / 8628.
# The check lives in rebrew (round 1055 moved it there from a project script) so
# every rebrew project gets it; `rebrew build check` exits 1 on drift.
echo "== build-tree integrity"
if [ -f build/CMakeFiles/server_dll.dir/flags.make ]; then
    if ! bc=$(rebrew build check 2>&1); then
        echo "$bc"
        echo "REGRESSION: build.make has been hand-edited -- the tree no longer"
        echo "  describes a reproducible build.  Restore with:"
        # -DCMAKE_TOOLCHAIN_FILE, not --toolchain: docs/build.md and
        # CMakeLists.txt require CMake 3.21+. Same flags as the server
        # recipe there, so the restore builds the gated tree, not defaults.
        echo "    rm -rf build && cmake -G \"Unix Makefiles\" -S . -B build \\"
        echo "      -DCMAKE_TOOLCHAIN_FILE=\$PWD/cmake/toolchain-msvc-6.0-sp5-docker.cmake \\"
        echo "      -DCMAKE_BUILD_TYPE=Release \\"
        echo "      -DREBREW_BUILD_SERVER=ON \\"
        echo "      -DREBREW_BUILD_GOLD=OFF -DREBREW_BUILD_GOLDTL=OFF \\"
        echo "      -DREBREW_DEBUG_INFO=OFF"
        rc=1
    else
        echo "$bc"
    fi
else
    echo "REGRESSION: build tree not configured (build/CMakeFiles/server_dll.dir/flags.make missing) -- build-tree integrity not checked"
    echo "  configure: cmake -G \"Unix Makefiles\" -S . -B build -DCMAKE_TOOLCHAIN_FILE=\$PWD/cmake/toolchain-msvc-6.0-sp5-docker.cmake -DCMAKE_BUILD_TYPE=Release -DREBREW_BUILD_SERVER=ON -DREBREW_BUILD_GOLD=OFF -DREBREW_BUILD_GOLDTL=OFF -DREBREW_DEBUG_INFO=OFF"
    rc=1
fi
step_done "build-tree integrity"

echo "== rebrew lint"
step_started=${SECONDS:-0}
if ! rebrew lint --warnings-as-errors --json --target server.dll > .scratch/gate-lint.json; then
    echo "REGRESSION: lint errors or warnings (see .scratch/gate-lint.json)"
    rc=1
fi
step_done "rebrew lint"

# Python analysis (ruff/black/ty on scripts+tests; ruff I rules cover import order). These ran only in
# pre-commit until now, so a broken config or a red run merged unseen
# whenever hooks were not installed; the gate now blocks on them like
# every other check. Skipped only when uv is absent; print says so.
# The blocking set must also cover the pre-commit hooks that select by
# path but run no tool here: gate-configs (below), c89-hygiene (below),
# cmake-lint (below) and shellcheck (below) are in; clang-format,
# clang-tidy and no-library-code stay hook-only because host clang
# cannot parse most MSVC TUs and the library screen needs original/ +
# toolchain images (see Makefile `check` comment). Any new hook must
# join this set or record why it cannot -- hook-only analysis merged
# unseen on the hook-less gate path before.
echo "== python lint (ruff/black/ty)"
if command -v uv >/dev/null 2>&1; then
    sub_started=${SECONDS:-0}
    if ! uv run --no-sync --frozen --extra dev ruff check scripts tests > .scratch/gate-ruff.log 2>&1; then
        echo "REGRESSION: ruff failed (see .scratch/gate-ruff.log)"
        cat .scratch/gate-ruff.log
        rc=1
    fi
    step_sub "python lint/ruff" "$sub_started"; sub_started=${SECONDS:-0}
    if ! uv run --no-sync --frozen --extra dev black --check scripts tests > .scratch/gate-black.log 2>&1; then
        echo "REGRESSION: black check failed (see .scratch/gate-black.log)"
        cat .scratch/gate-black.log
        rc=1
    fi
    step_sub "python lint/black" "$sub_started"; sub_started=${SECONDS:-0}
    if ! uv run --no-sync --frozen --extra dev ty check scripts tests --error-on-warning > .scratch/gate-ty.log 2>&1; then
        echo "REGRESSION: ty failed (see .scratch/gate-ty.log)"
        cat .scratch/gate-ty.log
        rc=1
    fi
    step_sub "python lint/ty" "$sub_started"; sub_started=${SECONDS:-0}
    # bash -n takes one file; loop so both are checked. shellcheck is
    # required: absent tool fails the gate (rc=1) like make lint; bash -n
    # alone is not shellcheck, so coverage must not vanish silently.
    for sh in scripts/gate.sh .githooks/pre-push; do
        if ! bash -n "$sh"; then
            echo "REGRESSION: shell syntax check failed: $sh"
            rc=1
        fi
    done
    if command -v shellcheck >/dev/null 2>&1; then
        if ! { shellcheck --shell=bash --enable=check-extra-masked-returns scripts/gate.sh && shellcheck --shell=sh --enable=check-extra-masked-returns .githooks/pre-push; } > .scratch/gate-shellcheck.log 2>&1; then
            echo "REGRESSION: shellcheck failed (see .scratch/gate-shellcheck.log)"
            cat .scratch/gate-shellcheck.log
            rc=1
        fi
    else
        echo "REGRESSION: shellcheck not found -- shell lint cannot run (apt-get install shellcheck); bash -n alone is not shellcheck"
        step_skip "shellcheck" "shellcheck not found -- bash -n above still ran; install shellcheck for full shell lint"
        rc=1
    fi
    # step_skip above reset the sub clock; a step_sub now would log ~0s
    # for a shellcheck that never ran. Log the sub-time only when it ran
    # (bash -n always runs, so the sub-block itself is never fully skipped).
    if [ "${step_skipped:-0}" -eq 0 ]; then step_sub "python lint/bash-n+shellcheck" "$sub_started"; fi
    step_skipped=0; sub_started=${SECONDS:-0}
    if ! uv run --no-sync --frozen python scripts/check_c89_hygiene.py --check; then
        echo "REGRESSION: c89 hygiene check failed"
        rc=1
    fi
    step_sub "python lint/c89-hygiene" "$sub_started"; sub_started=${SECONDS:-0}
    # Gate-read configs that no tool hook selects (the gate-configs pre-commit
    # hook's set: linter configs, TOML stores, Makefile, gate scripts) parse
    # under the tool that reads them. A broken .clang-format/.clang-tidy/
    # pyproject/Makefile or TOML store must fail the gate too, not only the
    # commit hook: only the pre-commit hook ran this until now, so a gate
    # run without hooks installed passed a broken config unseen.
    if ! uv run --no-sync --frozen python scripts/check_gate_configs.py; then
        echo "REGRESSION: gate configs parse check failed (gate configs check failed)"
        rc=1
    fi
    step_sub "python lint/gate-configs" "$sub_started"; sub_started=${SECONDS:-0}
    # cmake-lint (same .cmake-format.json + pinned cmakelang as the
    # pre-commit hook) blocks the gate too; previously only `make lint`
    # ran it, so a hook-less gate run passed a broken CMake file unseen.
    # The file set matches the hook's: every CMakeLists.txt/.cmake except
    # the two files generated by `rebrew build cmake-toolchain`
    # (cmake/rules-rebrew-msvc.cmake, cmake/toolchain-rebrew-msvc.cmake),
    # whose long lines are generator output owned upstream. Built from
    # find (not a hand-maintained list) so a new .cmake file is linted
    # without a gate.sh edit; cmake-lint does not expand quoted globs.
    if command -v uvx >/dev/null 2>&1; then
        cmake_files="CMakeLists.txt $(find cmake stubs -name '*.cmake' ! -name 'rules-rebrew-msvc.cmake' ! -name 'toolchain-rebrew-msvc.cmake' | sort)"
        # shellcheck disable=SC2086 # word-splitting is the point:
        # cmake_files is a space-separated path list built above.
        if ! uvx --offline --python 3.14.10 --from cmakelang==0.6.13 cmake-lint --config-files=.cmake-format.json $cmake_files > .scratch/gate-cmake-lint.log 2>&1; then
            echo "REGRESSION: cmake-lint failed (see .scratch/gate-cmake-lint.log)"
            cat .scratch/gate-cmake-lint.log
            rc=1
        fi
    else
        echo "REGRESSION: uvx not found -- cmake-lint cannot run"
        step_skip "cmake-lint" "uvx not found -- cmake-lint did not run"
        rc=1
    fi
    if [ "${step_skipped:-0}" -eq 0 ]; then step_sub "python lint/cmake-lint" "$sub_started"; fi
    step_skipped=0
else
    echo "REGRESSION: uv not found -- python analysis cannot run"
    step_skip "python lint" "uv not found -- ruff/black/ty/bash -n/shellcheck/c89 hygiene/gate-configs parse/cmake-lint did not run"
    rc=1
fi
step_done_if_ran "python lint"

echo "== build raw server.dll"
step_started=${SECONDS:-0}
# Delete the output so this run must link it; check the build exit status too.
rm -f build/server.dll
build_rc=0
jobs_count=$(nproc) || jobs_count=1
cmake --build build --config Release --parallel "$jobs_count" > .scratch/gate-build.log 2>&1 || build_rc=$?
# Count from the failure class, not MSVC printed wording: MSVC wording is the
# exit code's job; this line only names how many errors the log holds.
# Anchored at line start (after an optional `file(line) : ` prefix) so a
# warning or echo naming "error C1000"/"error LNK..." mid-line cannot inflate
# the count, while a renamed message after the code still counts.
# `grep -c` exits 1 on no match, so `|| true` keeps the count without masking
# a real cmake failure (build_rc above still governs).
errs=$(grep -cE "^[^:]*\([0-9]+\) ?: (fatal )?error (C[0-9]+|LNK[0-9]+)|^(fatal )?error (C[0-9]+|LNK[0-9]+)" .scratch/gate-build.log || true)
echo "compile/link errors: $errs   cmake exit: $build_rc  (full log: .scratch/gate-build.log)"
if [ "$build_rc" -ne 0 ]; then
    # Wording-independent failure: the exit code is the verdict. A grep miss
    # (renamed error line) must not turn a failed build into a pass, and a
    # grep hit must not be the only path to rc=1.
    echo "REGRESSION: cmake --build failed (exit $build_rc) with $errs compiler/linker error line(s)"
    grep -iE "error" .scratch/gate-build.log | head -3 || true
    rc=1
elif [ "$errs" != "0" ]; then
    # Build succeeded by exit code but log holds error lines (e.g. retried
    # TU): surface them instead of silently passing.
    echo "REGRESSION: build log holds $errs compiler/linker error line(s) despite exit 0"
    grep -iE "error" .scratch/gate-build.log | head -3 || true
    rc=1
fi
step_done "build raw server.dll"

echo "== toolchain images"
# Check the pinned server image before interpreting compile failures.
if ! rebrew toolchain status msvc-6.0-sp5 --unshare --json |
    "$PYTHON3" -c 'import json, sys; sys.exit(not json.load(sys.stdin).get("image_pulled"))'; then
    echo "REGRESSION: toolchain image missing: rebrew/msvc:6.0-sp5-win32"
    echo "  import: make setup-toolchains"
    echo "  Every function will report COMPILE_ERROR until then; that is not a"
    echo "  source break.  Not running verify, because its result would be noise."
    step_skip "verify/wine/lib-match/toolchain alignment/pins/deliverable/objective" "toolchain image missing, gate aborted"
    rc=1
    echo "GATE: FAIL (${s_skipped} skipped)"
    echo "[timing] total: $((SECONDS - gate_started))s mode=Release-parallel" | tee -a .scratch/gate-timings.log
    gate_done=1
    exit "$rc"
fi
echo "toolchain images present"

step_done "toolchain images"
echo "== rebrew function, data and whole-binary verification"
step_started=${SECONDS:-0}
# One upstream report supplies function/data verdicts and all structural checks.
# Whole-file equality also checks the physical order of import slots and names.
# Parallelism: host cores for the gate's own build/verify; rebrew-project.toml
# jobs=8 governs direct `rebrew test/verify` compiles. Matching the two would
# oversubscribe an 8-core host set for the project default; the gate owns its
# lanes and names them here so the split is visible, not accidental.
jobs_count=$(nproc) || jobs_count=1
if ! rebrew verify --no-cache --functions --jobs "$jobs_count" --text --raw-link --data --whole-binary \
        --built build/server.dll --json --target server.dll > .scratch/gate-verify.json; then
    echo "REGRESSION: upstream verification failed (see .scratch/gate-verify.json)"
    rc=1
fi
if ! "${PYTHON3:-python3}" - .scratch/gate-verify.json "$BASELINE" <<'PYEOF'
import json, sys
try:
    with open(sys.argv[1]) as handle:
        report = json.load(handle)
except (OSError, ValueError) as exc:
    print("verification report unreadable: %s" % exc)
    raise SystemExit(1)
if not isinstance(report, dict) or "summary" not in report:
    print("verification report incomplete: %s" % str(report)[:200])
    raise SystemExit(1)
try:
    summary = report["summary"]
    print("Verification: %d/%d passed" % (summary["passed"], summary["total"]))
    print("baseline %s: %d passed" % (sys.argv[2], summary["passed"]))
    data = report["data"]
    print("data: %d/%d matched" % (data["matched"], data["compared"]))
    whole = report["whole_binary"]
    for name in ("file", "sections", "exports", "imports", "relocations", "rsrc", "headers", "layout"):
        print("whole-binary %s: %s" % (name, whole[name]["match"]))
    print("missing %d, extra %d -- baseline 0/0" %
          (len(whole["relocations"]["missing"]), len(whole["relocations"]["added"])))
    checks_ok = (
        report.get("functions_checked") is True
        and summary["passed"] >= int(sys.argv[2])
        and summary["failed"] == 0
        and not data["mismatched"]
        and not data["missing"]
        and whole["match"]
        and whole["layout"]["match"]
        and whole["relocations"]["match"]
        and not whole["relocations"]["missing"]
        and not whole["relocations"]["added"]
        and all(whole[name]["match"] for name in
                ("file", "sections", "exports", "imports", "rsrc", "headers"))
    )
except (KeyError, TypeError, ValueError) as exc:
    print("verification report incomplete: %r" % (exc,))
    raise SystemExit(1)
if whole["file"]["match"] and whole["imports"]["match"]:
    print("raw link imports match the reference (whole-file bytes identical)")
raise SystemExit(not checks_ok)
PYEOF
then
    echo "REGRESSION: verification report does not meet project criteria"
    rc=1
fi

# Load the DLL and resolve Init/Exit. Missing Wine or the cross-compiler fails
# this check; successful linking alone does not establish that the DLL loads.
step_done "verify"

echo "== wine load + exports"
step_started=${SECONDS:-0}
# Prefix under .scratch (gitignored, tree-local): $HOME state is a
# developer-local file the verdict reads, so a fresh machine/CI runner
# silently loads a different prefix than this tree does. Explicit
# WINEPREFIX still wins for a prepared prefix.
if WINEPREFIX="${WINEPREFIX:-$PWD/.scratch/wine-rebrew}" rebrew build wine-load build/server.dll Init Exit > .scratch/gate-wine.log 2>&1; then
    tail -1 .scratch/gate-wine.log
else
    echo "REGRESSION: wine load check failed --"
    cat .scratch/gate-wine.log
    rc=1
fi

# DirectX lib-match: the English and German clients statically link
# d3dx8.lib (DX8.1 SDK). Its bodies sit in .text like game code; this check
# vetoes them so the linker-supplied bytes are not reversed by mistake (the
# 0x63e931 case: D3DX8 _jpeg_calc_output_dimensions was reversed as
# m_AllocTracked before this). Library-attributed rows are separate from
# game recovery. This screen is skipped when the ignored SDK archive is
# absent; supply it as documented in docs/directx-inputs.md to run it.
step_done "wine load + exports"

echo "== lib-match d3dx8 (GOLDTL, GOLDDE)"
step_started=${SECONDS:-0}
if [ -f references/dxsdk8/lib/d3dx8.lib ]; then
    for d3dx_spec in "Europa1400Gold_TL.exe:GOLDTL" "GildeGold_TL.exe:GOLDDE"; do
        d3dx_target="${d3dx_spec%%:*}"
        d3dx_module="${d3dx_spec##*:}"
        lm=$(rebrew library match --lib references/dxsdk8/lib/d3dx8.lib --target "$d3dx_target" --json 2>&1)
        lmrc=$?
        cnt=$(echo "$lm" | "${PYTHON3:-python3}" -c 'import json,sys
try: print(len(json.load(sys.stdin).get("findings", [])))
except Exception: print("ERR")' 2>/dev/null)
        echo "d3dx8 lib-match findings ($d3dx_module): $cnt"
        if [ "$cnt" != "0" ] && [ "$cnt" != "ERR" ]; then
            echo "REGRESSION: $cnt $d3dx_module function(s) are D3DX8 library code"
            echo "$lm" | head -40
            rc=1
        elif [ "$cnt" = "ERR" ] || [ "$lmrc" -ge 2 ]; then
            echo "REGRESSION: rebrew library match d3dx8 failed on $d3dx_module"
            echo "$lm" | head -40
            rc=1
        fi
    done
else
    step_skip "d3dx8 lib-match" "references/dxsdk8/lib/d3dx8.lib absent (ignored SDK inputs; see docs/directx-inputs.md)"
fi

# Code-generator lock: the gated binaries do not share a code generator.
# The English clients are Processor-Pack builds (Rich c2 build 9044); the
# English server is a plain one (Rich c2 build 8966).  The cl.exe front-end version
# alone does not distinguish them (the Processor Pack profile records
# cl.exe 12.00.8804 with c2.dll 13.00.9044; see docs/de/decisions.md O19), so
# this check reads the x87 compare idiom from GAME code (library bands
# excluded) and refuses the mismatch.  Configure the wrong family and every
# FP-comparing function silently stops matching.  Measured evidence:
# docs/general-knowledge.md.
step_done_if_ran "d3dx8 lib-match"

echo "== toolchain alignment (code generator)"
step_started=${SECONDS:-0}
step_ran=0
for spec in "server.dll:original/Server/server.dll" \
            "Europa1400Gold_TL.exe:original/Europa1400Gold_TL.exe" \
            "Europa1400Gold.exe:original/Europa1400Gold.exe"; do
    tgt="${spec%%:*}"; bin="${spec#*:}"
    if [ ! -f "$bin" ]; then
        step_skip "toolchain alignment $tgt" "$bin absent (gitignored reference binary)"
        continue
    fi
    step_ran=$((step_ran + 1))
    det=$(rebrew toolchain detect "$bin" --target "$tgt" --json 2>&1)
    line=$(echo "$det" | "${PYTHON3:-python3}" -c '
import json, sys
try:
    d = json.load(sys.stdin)
except Exception:
    print("ERR"); raise SystemExit
print("%s|%s|%s" % (d.get("codegen") or "-", d.get("aligned"), (d.get("explanation") or "")[:120]))
' 2>/dev/null)
    if [ "$line" = "ERR" ] || [ -z "$line" ]; then
        echo "REGRESSION: toolchain detect failed for $tgt"
        echo "$det" | head -20
        rc=1
        continue
    fi
    codegen="${line%%|*}"; rest="${line#*|}"; aligned="${rest%%|*}"; why="${rest#*|}"
    echo "$tgt: code generator=$codegen aligned=$aligned"
    if [ "$codegen" = "mixed" ]; then
        echo "REGRESSION: $tgt shows BOTH x87 code generators in game code;"
        echo "  the profile cannot be locked -- see docs/general-knowledge.md"
        rc=1
    elif [ "$aligned" != "True" ]; then
        echo "REGRESSION: $tgt profile does not match its code generator -- $why"
        rc=1
    fi
done

# Single-toolchain convergence: no source file may be pinned to a compiler of a
# DIFFERENT code-generator family than the target it is built into.  The server
# is a plain-VC6 binary, so an msvc-6.0-sp5-pp pin there would be a
# wrong-compiler coincidence, not the original build (round 1379f removed
# three such pins).  Pins of the same family (e.g. sp5 on an sp6 target) are
# fine: their output is byte-identical here.
# Partial run (server present, clients absent): completion line stands, the
# per-target skipped lines name what did not run. Fully skipped: no phantom.
if [ "${step_ran:-0}" -gt 0 ]; then step_done "toolchain alignment"; else step_skipped=0; step_started=${SECONDS:-0}; fi

echo "== per-file toolchain pins"
step_started=${SECONDS:-0}
pin_dir=build/CMakeFiles/server_dll.dir
pin_scan_rc=0
pins=""
for pin_file in "$pin_dir/flags.make" "$pin_dir/build.make" "$pin_dir/link.txt"; do
    if [ ! -f "$pin_file" ] || [ ! -r "$pin_file" ]; then
        echo "REGRESSION: missing or unreadable pin input: $pin_file"
        pin_scan_rc=2
    fi
done
if [ "$pin_scan_rc" -eq 0 ]; then
    pins=$(grep -h -oE '/REBREW_TOOLCHAIN:[A-Za-z0-9._-]+' \
        "$pin_dir/flags.make" "$pin_dir/build.make" "$pin_dir/link.txt" | sort -u)
    pin_scan_rc=$?
fi
if [ "$pin_scan_rc" -gt 1 ]; then
    echo "REGRESSION: cannot check per-file toolchain pins"
    rc=1
elif [ -z "$pins" ]; then
    echo "no per-file toolchain pins"
else
    srv_codegen=$(rebrew toolchain detect original/Server/server.dll --target server.dll --json 2>/dev/null |
        "${PYTHON3:-python3}" -c 'import json,sys
try: print(json.load(sys.stdin).get("codegen") or "")
except Exception: print("")')
    # Unreadable codegen must fail closed: empty/mixed would pass every pin.
    if [ -z "$srv_codegen" ] || [ "$srv_codegen" = "mixed" ]; then
        echo "REGRESSION: cannot determine server code generator for pin check (got '${srv_codegen:-empty}')"
        rc=1
        pins=""
    fi
    while read -r pin; do
        [ -z "$pin" ] && continue
        prof="${pin#/REBREW_TOOLCHAIN:}"
        case "$prof" in
            *-pp) pin_family="processor-pack" ;;
            *)    pin_family="plain" ;;
        esac
        if [ "$srv_codegen" = "plain" ] && [ "$pin_family" = "processor-pack" ]; then
            echo "REGRESSION: $prof pin on the server target, whose code generator is plain"
            rc=1
        else
            echo "$prof pin: family=$pin_family, server codegen=$srv_codegen -- ok"
        fi
    done <<< "$pins"
fi

# Require complete raw-file equality; any code, data, header or length difference
# fails, even if the structural diagnostics pass.
step_done "per-file toolchain pins"

echo "== deliverable vs reference, byte for byte"
step_started=${SECONDS:-0}
if cmp -s original/Server/server.dll build/server.dll; then
    built_size=$(stat -c %s build/server.dll) || built_size=unknown
    echo "raw link is byte-identical to the reference ($built_size bytes)"
    echo "residue 0, baseline 0 held"
    echo "raw-link .data 0, baseline 0 held"
    echo "OBJECTIVE GAP: 0 bytes between the raw link and the reference"
    echo "  of which: 0 differing bytes in the common prefix, 0 bytes of size shortfall"
elif [ ! -f original/Server/server.dll ] || [ ! -f build/server.dll ]; then
    echo "REGRESSION: missing deliverable or reference for byte comparison"
    stat -c '%n: %s bytes' original/Server/server.dll build/server.dll 2>&1 | head -3
    rc=1
else
    echo "REGRESSION: the deliverable differs from the reference"
    cmp original/Server/server.dll build/server.dll | head -3
    ref_size=$(stat -c %s original/Server/server.dll) || ref_size=unknown
    built_size=$(stat -c %s build/server.dll) || built_size=unknown
    echo "  size: reference $ref_size, built $built_size"
    rc=1
fi

step_done "deliverable byte compare"

echo "== objective PE geometry"
step_started=${SECONDS:-0}
if ! rebrew binary pe build/server.dll --json > .scratch/gate-objective.json || ! "${PYTHON3:-python3}" - .scratch/gate-objective.json <<'PYEOF'
import json
import sys

try:
    with open(sys.argv[1]) as handle:
        report = json.load(handle)
    text_sizes = [section["virtual_size"] for section in report["sections"] if section["name"] == ".text"]
    imports = report["counts"]["imports"]
except (OSError, ValueError, KeyError, TypeError) as exc:
    print("PE report unreadable: %s" % exc)
    raise SystemExit(1)
print(f".text VirtualSize: {text_sizes}, imported symbols: {imports}")
raise SystemExit(not (text_sizes == [0x22846] and imports == 100))
PYEOF
then
    echo "OBJECTIVE NOT MET: expected .text VirtualSize 0x22846 and 100 imports"
    rc=1
fi

step_done "objective PE geometry"
echo "[timing] total: $((SECONDS - gate_started))s mode=Release-parallel" | tee -a .scratch/gate-timings.log
gate_done=1
if [ "$s_skipped" -ne 0 ]; then echo "SKIPPED: $s_skipped check(s) -- see SKIPPED lines above"; fi
[ "$rc" -eq 0 ] && echo "GATE: pass (${s_skipped} skipped)" || echo "GATE: FAIL (${s_skipped} skipped)"
exit "$rc"
