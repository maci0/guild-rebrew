#!/usr/bin/env bash
# Start the typed gateway on the host from the pinned project environment.
# Required: PIPELINE_TOKEN (>=24 chars). Optional: PIPELINE_REBREW_SR, PIPELINE_BASE_REV.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$here/../.." && pwd)
state=${PIPELINE_STATE:-"$here/.state"}
export PIPELINE_PROJECT=${PIPELINE_PROJECT:-$root}
export PIPELINE_WORK_ROOT=${PIPELINE_WORK_ROOT:-$state/worktrees}
export PIPELINE_REPORT_ROOT=${PIPELINE_REPORT_ROOT:-$state/reports}
# Docker's bridge gateway so Dify containers can connect; still not public.
export PIPELINE_HOST=${PIPELINE_HOST:-172.17.0.1}
export PIPELINE_PUBLIC_URL=${PIPELINE_PUBLIC_URL:-http://host.docker.internal:8765}
cd "$root"
exec uv run --frozen python "$here/gateway/server.py"
