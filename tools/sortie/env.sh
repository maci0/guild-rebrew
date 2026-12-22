# shellcheck shell=bash
# Environment for every build, sweep and gate command on a guild-rebrew worker.
# Values match .githooks/pre-push so VM and host builds agree.
export LC_ALL=C TZ=UTC PYTHONHASHSEED=0 SOURCE_DATE_EPOCH=0
export PATH="$HOME/.local/bin:$PATH"
# The VM's c++ is clang without libstdc++; angr's native parts need GCC.
export CC=gcc CXX=g++
export UV_FROZEN=1 UV_NO_PROGRESS=1
export DEBIAN_FRONTEND=noninteractive
