#!/bin/sh
# Builds build/launcher/Guild Launcher.exe with the compiler, resource compiler and linker of the game.
# The compiler starts in a container, so each start compiles several files.
set -eu
cd "$(dirname "$0")/.."
out=build/launcher
s=launcher/src
tools=/REBREW_TOOLCHAIN:msvc-6.0-sp5-pp
mkdir -p "$out"

# For the clang-tidy hook. The SSE2 headers of VC6 declare types that only VC6 knows, so those of Clang replace them.
if command -v clang >/dev/null; then
    sse2=$(clang -print-resource-dir)/include
    flags="$tools /DWIN32 /DWINVER=0x0400 /D_WIN32_WINNT=0x0400"
    flags="$flags /D_MMINTRIN_H_INCLUDED /D_INCLUDED_MM2 /D_INCLUDED_EMM"
    flags="$flags /FI$sse2/mmintrin.h /FI$sse2/xmmintrin.h /FI$sse2/emmintrin.h"
    separator='['
    for source in launcher/src/*.c launcher/src/win32/*.c launcher/tools/*.c launcher/tests/*.c; do
        printf '%s{"directory": "%s", "file": "%s", "command": "cl %s"}\n' "$separator" "$PWD" "$source" "$flags"
        separator=,
    done >"$out/compile_commands.json"
    echo ']' >>"$out/compile_commands.json"
fi

run() {
    tool=$1
    log=$out/$2.txt
    shift 2
    uv run --frozen rebrew build driver "$tool" -- "$tools" "$@" >"$log" 2>&1 ||
        { grep -v '^wine:' "$log" >&2; return 1; }
}

# compile GROUP WARNING_LEVEL FILE...
compile() {
    name=$1
    level=$2
    shift 2
    for file; do
        set -- "$@" "$s/$file.c"
        shift
    done
    run cl "$name" /nologo /c "$level" /WX /O2 /Ob2 /G6 /GF /Gy /MT /TC \
        /DWIN32 /DWINVER=0x0400 /D_WIN32_WINNT=0x0400 "/Fo$out/" "$@"
}

jobs=
# /W4 rejects the nameless unions in the headers of Windows.
compile win32 /W3 win32/launcher win32/errands win32/display win32/pool win32/desktop win32/benchmark win32/games win32/config \
    win32/patch win32/speaker win32/win win32/ftol & jobs="$jobs $!"
compile pages /W4 ui ui_controls ui_input ui_paint ui_sheet ui_tick page_play page_fixes page_settings page_games & jobs="$jobs $!"
compile charter /W4 charter vine initial candle seal seal_shadow arms arms_shapes arms_paint arms_relief strings fix_table & jobs="$jobs $!"
compile town /W4 scene passes town town_map daylight cloud_shadows cards heavens dragon black_hole fall sky & jobs="$jobs $!"
compile life /W4 life people cart procession birds house_windows street ship waterfowl ferry fish rings bank & jobs="$jobs $!"
compile effects /W4 effects light sparks fireworks river ripples weather fog aurora celestial & jobs="$jobs $!"
compile base /W4 gfx coverage fill picture image numbers text font art art_light jpeg sound & jobs="$jobs $!"
# RC.EXE aborts under wibo, the other runner.
REBREW_RUNNER=wine run rc resources /i launcher/res /fo "$out/launcher.res" $s/launcher.rc & jobs="$jobs $!"
failed=0
for job in $jobs; do
    wait "$job" || failed=1
done
[ "$failed" = 0 ] || exit 1

set -- "$out/launcher.res"
for source in "$s"/*.c "$s"/win32/*.c; do
    set -- "$@" "$out/$(basename "$source" .c).obj"
done
run link linked /nologo /MACHINE:IX86 /SUBSYSTEM:WINDOWS,4.0 /OPT:REF /OPT:ICF /RELEASE "/OUT:$out/launcher.exe" "$@" \
    kernel32.lib user32.lib gdi32.lib advapi32.lib shell32.lib comctl32.lib ole32.lib winmm.lib
mv "$out/launcher.exe" "$out/Guild Launcher.exe"
ls -l "$out/Guild Launcher.exe"
