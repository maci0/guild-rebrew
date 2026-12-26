#!/bin/bash
# gate.sh - server and GOLDTL acceptance checks (prereqs/scope: docs/build.md#run-the-server-gate).
# Writes server and GOLDTL verdicts to metadata; run only on stable sources.
# Usage: uv run --frozen bash scripts/gate.sh  (exit 0 if all enabled checks pass, 1 otherwise)

set -uo pipefail
export LC_ALL=C TZ=UTC PYTHONHASHSEED=0
# Same default as CMakeLists.txt; native links override with reference PE timestamp.
export SOURCE_DATE_EPOCH="${SOURCE_DATE_EPOCH:-0}"
case "$SOURCE_DATE_EPOCH" in
    ''|*[!0-9]*) echo "SOURCE_DATE_EPOCH must be a non-negative integer, got '$SOURCE_DATE_EPOCH'" >&2; exit 1 ;;
esac
cd "$(dirname "$0")/.." || exit 1
# Follow the runner configured for this build.
build_runner=
if [ -f build/CMakeCache.txt ]; then
    build_runner=$(sed -n 's/^REBREW_PE_RUNNER:STRING=//p' build/CMakeCache.txt)
fi
export REBREW_RUNNER="${build_runner:-${REBREW_RUNNER:-wibo}}"
if [ "$REBREW_RUNNER" = "wibo" ]; then
    unset SOURCE_DATE_EPOCH
fi
mkdir -p .scratch
# Prefer pinned .venv Python (CPython 3.15.2) over host python3.
if [ -x .venv/bin/python ]; then
    PYTHON3="$PWD/.venv/bin/python"
elif [ -x .venv/bin/python3 ]; then
    PYTHON3="$PWD/.venv/bin/python3"
else
    PYTHON3="$(command -v python3 || echo python3)"
fi
export PYTHON3
PYTHON3="${PYTHON3:-python3}"

# Pinned rebrew only (REBREW_BIN > uv run > .venv/bin/rebrew); fail closed instead of using PATH.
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

# summary.passed = EXACT + RELOC (incl. library_passed); PROVEN is not a byte match.
BASELINE="${BASELINE:-316}"
rc=0
gate_started=${SECONDS:-0}
s_skipped=0
step_started=${SECONDS:-0}
step_done() { echo "[timing] $1: $((SECONDS - step_started))s mode=Release-parallel" | tee -a .scratch/gate-timings.log; step_started=${SECONDS:-0}; step_skipped=0; }
# Suppress phantom 0s completion line when an entire skippable step was skipped.
step_done_if_ran() { if [ "${step_skipped:-0}" -eq 0 ]; then step_done "$1"; else step_skipped=0; step_started=${SECONDS:-0}; fi; }
# Log sub-step duration ($2 = sub-start SECONDS) without resetting parent step clock.
step_sub() { echo "[timing] $1: $((SECONDS - $2))s mode=Release-parallel" >> .scratch/gate-timings.log 2>/dev/null || true; }
step_skip() { s_skipped=$((s_skipped + 1)); step_skipped=$((step_skipped + 1)); echo "SKIPPED: $1 -- $2"; echo "[timing] skipped $1: $((SECONDS - step_started))s mode=Release-parallel -- $2" >> .scratch/gate-timings.log 2>/dev/null || true; step_started=${SECONDS:-0}; }
# Log early aborts without double-counting completed runs (gate_done guards normal FAIL exits).
# shellcheck disable=SC2317,SC2329 # invoked via the EXIT trap string below, which shellcheck does not see as a call.
gate_exit() {
    local trap_rc=$1
    if [ "$trap_rc" -ne 0 ] && [ -z "${gate_done:-}" ]; then
        echo "[timing] gate aborted rc=$trap_rc elapsed=$((SECONDS - gate_started))s mode=Release-parallel" >> .scratch/gate-timings.log 2>/dev/null || true
    fi
}
trap 'gate_exit "$?"' EXIT
# Run boundary marker in gate-timings.log.
echo "[timing] gate run start mode=Release-parallel" >> .scratch/gate-timings.log 2>/dev/null || true
# Export absolute REBREW_EXECUTABLE so CMake re-configure inside `cmake --build` uses the pinned binary.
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

# Fail fast if original/Server/server.dll is missing (fresh clone).
echo "== reference inputs"
if [ ! -f original/Server/server.dll ]; then
    echo "REGRESSION: reference binary missing: original/Server/server.dll"
    echo "  supply your own game files per docs/build.md#reference-inputs (Server/server.dll, 286720 bytes), then re-run the gate"
    step_skip "build-tree integrity/rebrew lint/python lint/build/toolchain/verify/wine/lib-match/goldtl-gate" "reference binary missing, gate aborted"
    rc=1
    echo "GATE: FAIL (${s_skipped} skipped)"
    echo "[timing] total: $((SECONDS - gate_started))s mode=Release-parallel" | tee -a .scratch/gate-timings.log
    gate_done=1
    exit "$rc"
fi
step_done "reference inputs"

# Detect hand-edited gitignored build.make drift (`rebrew build check` exits 1 on drift).
echo "== build-tree integrity"
if [ -f build/CMakeFiles/server_dll.dir/flags.make ]; then
    if ! bc=$(rebrew build check 2>&1); then
        echo "$bc"
        echo "REGRESSION: build.make has been hand-edited -- the tree no longer"
        echo "  describes a reproducible build.  Restore with:"
        # Use -DCMAKE_TOOLCHAIN_FILE (CMake 3.21+ server recipe in docs/build.md).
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

# Whole-tree static checks matching pre-commit (ruff incl. I rules, black, ty, shellcheck,
# c89-hygiene, gate-configs, cmake-lint). clang-format, clang-tidy and no-library-code stay hook-only
# (see Makefile `check`). Any new hook must join this set or record why it cannot.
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
    # Shell syntax + required shellcheck (absent shellcheck fails the gate).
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
    # Skip sub-timing if shellcheck was skipped above.
    if [ "${step_skipped:-0}" -eq 0 ]; then step_sub "python lint/bash-n+shellcheck" "$sub_started"; fi
    step_skipped=0; sub_started=${SECONDS:-0}
    if ! uv run --no-sync --frozen python scripts/check_c89_hygiene.py --check; then
        echo "REGRESSION: c89 hygiene check failed"
        rc=1
    fi
    step_sub "python lint/c89-hygiene" "$sub_started"; sub_started=${SECONDS:-0}
    # Validate all gate-read configs (matches pre-commit gate-configs hook).
    if ! uv run --no-sync --frozen python scripts/check_gate_configs.py; then
        echo "REGRESSION: gate configs parse check failed (gate configs check failed)"
        rc=1
    fi
    step_sub "python lint/gate-configs" "$sub_started"; sub_started=${SECONDS:-0}
    # cmake-lint over tracked listfiles, excluding upstream-generated toolchain files.
    if command -v uvx >/dev/null 2>&1; then
        cmake_files="CMakeLists.txt $(find cmake stubs -name '*.cmake' ! -name 'rules-rebrew-msvc.cmake' ! -name 'toolchain-rebrew-msvc.cmake' | sort)"
        # shellcheck disable=SC2086 # intentional word-splitting of space-separated path list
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
# Force fresh link and check build exit code + MSVC error count.
rm -f build/server.dll
build_rc=0
jobs_count=$(nproc) || jobs_count=1
cmake --build build --config Release --parallel "$jobs_count" > .scratch/gate-build.log 2>&1 || build_rc=$?
# Anchor at line start so warnings mentioning error codes mid-line do not inflate count.
errs=$(grep -cE "^[^:]*\([0-9]+\) ?: (fatal )?error (C[0-9]+|LNK[0-9]+)|^(fatal )?error (C[0-9]+|LNK[0-9]+)" .scratch/gate-build.log || true)
echo "compile/link errors: $errs   cmake exit: $build_rc  (full log: .scratch/gate-build.log)"
if [ "$build_rc" -ne 0 ]; then
    echo "REGRESSION: cmake --build failed (exit $build_rc) with $errs compiler/linker error line(s)"
    grep -iE "error" .scratch/gate-build.log | head -3 || true
    rc=1
elif [ "$errs" != "0" ]; then
    echo "REGRESSION: build log holds $errs compiler/linker error line(s) despite exit 0"
    grep -iE "error" .scratch/gate-build.log | head -3 || true
    rc=1
fi
step_done "build raw server.dll"

echo "== toolchain images"
# Verify pinned server image exists before running verify.
if ! rebrew toolchain status msvc-6.0-sp5 --unshare --json |
    "$PYTHON3" -c 'import json, sys; sys.exit(not json.load(sys.stdin).get("image_pulled"))'; then
    echo "REGRESSION: toolchain image missing: rebrew/msvc:6.0-sp5-win32"
    echo "  import: make setup-toolchains"
    echo "  Every function will report COMPILE_ERROR until then; that is not a"
    echo "  source break.  Not running verify, because its result would be noise."
    step_skip "verify/wine/lib-match/toolchain alignment/pins/deliverable/objective/goldtl-gate" "toolchain image missing, gate aborted"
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
# Single upstream report checks functions, data, and PE structure (host cores for gate).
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

step_done "verify"
echo "== wine load + exports"
step_started=${SECONDS:-0}
if [ "$REBREW_RUNNER" != wine ]; then
    step_skip "wine load + exports" "configured runner is $REBREW_RUNNER"
else
    if WINEPREFIX="${WINEPREFIX:-$PWD/.scratch/wine-rebrew}" rebrew build wine-load build/server.dll Init Exit > .scratch/gate-wine.log 2>&1; then
        tail -1 .scratch/gate-wine.log
    else
        echo "REGRESSION: wine load check failed --"
        cat .scratch/gate-wine.log
        rc=1
    fi
    step_done "wine load + exports"
fi

# Screen T&L clients against d3dx8.lib when present (docs/directx-inputs.md); skipped if absent.
echo "== lib-match d3dx8 (GOLDTL, GOLDDETL)"
step_started=${SECONDS:-0}
if [ -f references/dxsdk8/lib/d3dx8.lib ]; then
    for d3dx_spec in "Europa1400Gold_TL.exe:GOLDTL" "GildeGold_TL.exe:GOLDDETL"; do
        d3dx_target="${d3dx_spec%%:*}"
        d3dx_module="${d3dx_spec##*:}"
        lm=$(rebrew library match --lib references/dxsdk8/lib/d3dx8.lib --target "$d3dx_target" --allow scripts/library-match-allow.txt --json 2>&1)
        lmrc=$?
        cnt=$(echo "$lm" | "${PYTHON3:-python3}" -c 'import json,sys
try:
    d = json.load(sys.stdin)
    if "error" in d or "findings" not in d: print("ERR")
    else: print(len(d["findings"]))
except Exception: print("ERR")' 2>/dev/null)
        if [ "$cnt" = "ERR" ]; then echo "d3dx8 lib-match findings ($d3dx_module): ERR (rc=$lmrc)"; else echo "d3dx8 lib-match findings ($d3dx_module): $cnt"; fi
        if [ "$cnt" != "0" ] && [ "$cnt" != "ERR" ]; then
            echo "REGRESSION: $cnt $d3dx_module function(s) are D3DX8 library code"
            echo "$lm" | head -40
            rc=1
        elif [ "$cnt" = "ERR" ] || [ "$lmrc" -ne 0 ]; then
            echo "REGRESSION: rebrew library match d3dx8 failed on $d3dx_module"
            echo "$lm" | head -40
            rc=1
        fi
    done
else
    step_skip "d3dx8 lib-match" "references/dxsdk8/lib/d3dx8.lib absent (ignored SDK inputs; see docs/directx-inputs.md)"
fi

# Verify each target's configured compiler profile matches game-code x87 compare idioms (docs/general-knowledge.md).
step_done_if_ran "d3dx8 lib-match"

echo "== toolchain alignment (code generator)"
step_started=${SECONDS:-0}
step_ran=0
for spec in "server.dll:original/Server/server.dll" \
            "Europa1400Gold_TL.exe:original/Europa1400Gold_TL.exe" \
            "Europa1400Gold.exe:original/Europa1400Gold.exe" \
            "GildeGold.exe:original/de/GildeGold.exe"; do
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

# Reject per-file pins from another codegen family (e.g. *-pp on plain-VC6 server); same-family pins allowed.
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

echo "== Europa1400Gold_TL.exe raw-link gate"
step_started=${SECONDS:-0}
goldtl_ref=original/Europa1400Gold_TL.exe
goldtl_build_dir="${GOLDTL_BUILD_DIR:-build/consolidation-baseline-pp}"
goldtl_built="$goldtl_build_dir/Europa1400Gold_TL.exe"
goldtl_map="$goldtl_build_dir/Europa1400Gold_TL.map"
if [ ! -f "$goldtl_ref" ]; then
    step_skip "Europa1400Gold_TL.exe gate" "$goldtl_ref absent (gitignored reference binary; see docs/build.md#reference-inputs)"
elif [ ! -f references/dxsdk8/lib/d3dx8.lib ]; then
    step_skip "Europa1400Gold_TL.exe gate" "references/dxsdk8/lib/d3dx8.lib absent (ignored SDK inputs; see docs/directx-inputs.md)"
elif [ ! -f "$goldtl_build_dir/CMakeFiles/europa1400gold_tl.dir/flags.make" ]; then
    echo "REGRESSION: GOLDTL build tree not configured ($goldtl_build_dir/CMakeFiles/europa1400gold_tl.dir/flags.make missing)"
    echo "  configure: cmake -G \"Unix Makefiles\" -S . -B $goldtl_build_dir -DCMAKE_TOOLCHAIN_FILE=\$PWD/cmake/toolchain-msvc-6.0-sp5-pp-docker.cmake -DCMAKE_BUILD_TYPE=Release -DREBREW_BUILD_SERVER=OFF -DREBREW_BUILD_GOLD=ON -DREBREW_BUILD_GOLDTL=ON -DREBREW_DEBUG_INFO=OFF"
    rc=1
elif ! rebrew toolchain status msvc-6.0-sp5-pp --unshare --json |
    "${PYTHON3:-python3}" -c 'import json, sys; sys.exit(not json.load(sys.stdin).get("image_pulled"))'; then
    echo "REGRESSION: toolchain image missing: rebrew/msvc:6.0-sp5-pp-win32"
    echo "  import: make setup-toolchains EDITION=goldtl"
    rc=1
else
    sub_started=${SECONDS:-0}
    rm -f "$goldtl_built"
    goldtl_build_rc=0
    jobs_count=$(nproc) || jobs_count=1
    cmake --build "$goldtl_build_dir" --config Release --target europa1400gold_tl --parallel "$jobs_count" > .scratch/gate-goldtl-build.log 2>&1 || goldtl_build_rc=$?
    errs=$(grep -cE "^[^:]*\([0-9]+\) ?: (fatal )?error (C[0-9]+|LNK[0-9]+)|^(fatal )?error (C[0-9]+|LNK[0-9]+)" .scratch/gate-goldtl-build.log || true)
    echo "GOLDTL compile/link errors: $errs   cmake exit: $goldtl_build_rc  (full log: .scratch/gate-goldtl-build.log)"
    if [ "$goldtl_build_rc" -ne 0 ]; then
        echo "REGRESSION: GOLDTL cmake --build failed (exit $goldtl_build_rc) with $errs compiler/linker error line(s)"
        grep -iE "error" .scratch/gate-goldtl-build.log | head -3 || true
        rc=1
    elif [ "$errs" != "0" ]; then
        echo "REGRESSION: GOLDTL build log holds $errs compiler/linker error line(s) despite exit 0"
        grep -iE "error" .scratch/gate-goldtl-build.log | head -3 || true
        rc=1
    fi
    step_sub "Europa1400Gold_TL.exe gate/build" "$sub_started"; sub_started=${SECONDS:-0}

    if cmp -s "$goldtl_ref" "$goldtl_built"; then
        built_size=$(stat -c %s "$goldtl_built") || built_size=unknown
        echo "GOLDTL raw link is byte-identical to the reference ($built_size bytes)"
    elif [ ! -f "$goldtl_built" ]; then
        echo "REGRESSION: missing GOLDTL deliverable for byte comparison: $goldtl_built"
        rc=1
    else
        echo "REGRESSION: GOLDTL deliverable differs from the reference"
        cmp "$goldtl_ref" "$goldtl_built" | head -3
        ref_size=$(stat -c %s "$goldtl_ref") || ref_size=unknown
        built_size=$(stat -c %s "$goldtl_built") || built_size=unknown
        echo "  size: reference $ref_size, built $built_size"
        rc=1
    fi
    step_sub "Europa1400Gold_TL.exe gate/byte-compare" "$sub_started"; sub_started=${SECONDS:-0}

    if [ ! -f "$goldtl_map" ]; then
        echo "REGRESSION: missing GOLDTL link map: $goldtl_map"
        rc=1
    else
        tu_rc=0
        rebrew build check-tu-data --target Europa1400Gold_TL.exe --link-map "$goldtl_map" --json > .scratch/gate-goldtl-tu-data.json 2>&1 || tu_rc=$?
        tu_summary=$("${PYTHON3:-python3}" -c '
import json, sys
try:
    with open(sys.argv[1]) as handle:
        d = json.load(handle)
    print("%d|%d" % (d["checked"], d["flagged"]))
except Exception:
    print("ERR")
' .scratch/gate-goldtl-tu-data.json 2>/dev/null) || tu_summary=ERR
        if [ "$tu_summary" = "ERR" ] || [ -z "$tu_summary" ]; then
            echo "REGRESSION: rebrew build check-tu-data failed on GOLDTL (rc=$tu_rc)"
            head -20 .scratch/gate-goldtl-tu-data.json
            rc=1
        else
            tu_checked="${tu_summary%%|*}"
            tu_flagged="${tu_summary##*|}"
            echo "GOLDTL check-tu-data: checked $tu_checked object section(s), $tu_flagged flagged"
            if [ "$tu_rc" -ne 0 ] || [ "$tu_flagged" != "0" ]; then
                echo "REGRESSION: GOLDTL TU data check flagged $tu_flagged object section(s) (see .scratch/gate-goldtl-tu-data.json)"
                rc=1
            fi
        fi
        step_sub "Europa1400Gold_TL.exe gate/check-tu-data" "$sub_started"; sub_started=${SECONDS:-0}

        if [ -f stubs/goldtl/data-layout.s ]; then
            if "${PYTHON3:-python3}" scripts/client_data_layout.py check goldtl --map "$goldtl_map" > .scratch/gate-goldtl-data-layout.log 2>&1; then
                cat .scratch/gate-goldtl-data-layout.log
            else
                echo "REGRESSION: GOLDTL client_data_layout check failed (see .scratch/gate-goldtl-data-layout.log)"
                cat .scratch/gate-goldtl-data-layout.log
                rc=1
            fi
        else
            echo "goldtl: stubs/goldtl/data-layout.s absent (pure-C COMMON layout)"
        fi
        step_sub "Europa1400Gold_TL.exe gate/data-layout" "$sub_started"; sub_started=${SECONDS:-0}
    fi

    if [ -f "$goldtl_built" ]; then
        if ! rebrew verify --target Europa1400Gold_TL.exe --jobs "$jobs_count" --text --raw-link \
                --built "$goldtl_built" --json > .scratch/gate-goldtl-verify.json; then
            echo "REGRESSION: GOLDTL verify --text failed (see .scratch/gate-goldtl-verify.json)"
            rc=1
        fi
        if ! "${PYTHON3:-python3}" -c '
import json, sys
try:
    with open(sys.argv[1]) as handle:
        report = json.load(handle)
    summary = report["summary"]
    text = report["text"]
    print(
        "GOLDTL verify: %d/%d passed, text: %d/%d correct-VA (misplaced=%d, missing=%d)"
        % (
            summary["passed"],
            summary["total"],
            text["correct"],
            text["functions"],
            text["misplaced"],
            text["missing"],
        )
    )
    ok = summary["failed"] == 0 and text["misplaced"] == 0 and text["missing"] == 0
except (OSError, ValueError, KeyError, TypeError) as exc:
    print("GOLDTL verification report unreadable/incomplete: %r" % (exc,))
    raise SystemExit(1)
raise SystemExit(not ok)
' .scratch/gate-goldtl-verify.json; then
            echo "REGRESSION: GOLDTL verification report does not meet project criteria"
            rc=1
        fi
    else
        echo "REGRESSION: GOLDTL verify --text skipped because $goldtl_built was not produced"
        rc=1
    fi
    step_sub "Europa1400Gold_TL.exe gate/verify-text" "$sub_started"
fi
step_done_if_ran "Europa1400Gold_TL.exe gate"
echo "[timing] total: $((SECONDS - gate_started))s mode=Release-parallel" | tee -a .scratch/gate-timings.log
gate_done=1
if [ "$s_skipped" -ne 0 ]; then echo "SKIPPED: $s_skipped check(s) -- see SKIPPED lines above"; fi
[ "$rc" -eq 0 ] && echo "GATE: pass (${s_skipped} skipped)" || echo "GATE: FAIL (${s_skipped} skipped)"
exit "$rc"
