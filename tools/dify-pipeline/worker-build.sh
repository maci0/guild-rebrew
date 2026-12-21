#!/usr/bin/env bash
# Build the worker image and a read-only source snapshot.
# Env: REBREW_SR_REPO (git checkout), REBREW_SR_REV (pinned commit),
#      PIPELINE_BASE_REV (default origin/main), MSVC_IMAGE.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$here/../.." && pwd)
state=${PIPELINE_STATE:-"$here/.state"}
sr_repo=${REBREW_SR_REPO:?set REBREW_SR_REPO}
sr_rev=$(git -C "$sr_repo" rev-parse --verify "${REBREW_SR_REV:-HEAD}^{commit}")
base=$(git -C "$root" rev-parse --verify "${PIPELINE_BASE_REV:-origin/main}^{commit}")

ctx="$state/build"
rm -rf "$ctx" && mkdir -p "$ctx/rebrew-sr" "$ctx/gateway"
git -C "$sr_repo" archive "$sr_rev" | tar -x -C "$ctx/rebrew-sr"
cp "$here/worker/Dockerfile" "$ctx/"
cp "$here/gateway/server.py" "$ctx/gateway/"
tag="${base:0:12}-sr${sr_rev:0:12}"
docker build --network host --build-arg "MSVC_IMAGE=${MSVC_IMAGE:-rebrew/msvc:6.0-sp5-pp-win32}" \
  --label "org.guild-rebrew.base=$base" --label "org.guild-rebrew.rebrew-sr=$sr_rev" \
  -t "guild-rebrew/dify-worker:$tag" "$ctx"

snap="$state/snapshot-${base:0:12}"
if [[ ! -f $snap/SNAPSHOT_COMMIT ]]; then
  rm -rf "$snap.tmp" && mkdir -p "$snap.tmp"
  git -C "$root" archive "$base" src references rebrew-project.toml rebrew-functions.toml \
    rebrew-data.toml | tar -x -C "$snap.tmp"
  echo "$base" >"$snap.tmp/SNAPSHOT_COMMIT"
  chmod -R a+rX "$snap.tmp" && mv "$snap.tmp" "$snap"
fi
mkdir -p "$state/reports" && chmod 1777 "$state/reports"
printf 'WORKER_TAG=%s\nPIPELINE_SNAPSHOT=%s\n' "$tag" "$snap"
