#!/usr/bin/env bash
# Start the typed gateway on the host from the pinned project environment.
# Set PIPELINE_TOKEN_FILE or PIPELINE_TOKEN.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$here/../.." && pwd)
state=${PIPELINE_STATE:-"$here/.state"}
export PIPELINE_PROJECT=${PIPELINE_PROJECT:-$root}
export PIPELINE_WORK_ROOT=${PIPELINE_WORK_ROOT:-$state/worktrees}
export PIPELINE_REPORT_ROOT=${PIPELINE_REPORT_ROOT:-$state/reports}
export UV_PROJECT_ENVIRONMENT=${UV_PROJECT_ENVIRONMENT:-$root/.venv}
# Docker's bridge gateway so Dify containers can connect; still not public.
export PIPELINE_HOST=${PIPELINE_HOST:-172.17.0.1}
export PIPELINE_PUBLIC_URL=${PIPELINE_PUBLIC_URL:-http://host.docker.internal:8765}
cd "$root"
exec uv run --frozen python "$here/gateway/server.py"
