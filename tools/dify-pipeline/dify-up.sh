#!/usr/bin/env bash
# Fetch Dify at a pinned commit and start it with Docker Compose.
# Usage: tools/dify-pipeline/dify-up.sh [up|down|ps|logs]
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
DIFY_TAG=1.21.0
DIFY_SHA=2f409bc90a333987e460be51f9a14b4953d8cb43
dir=${DIFY_DIR:-"$here/.dify"}
gateway_ip=${PIPELINE_HOST:-172.17.0.1}

if [[ ! -d $dir/.git ]]; then
  git init -q "$dir"
  git -C "$dir" remote add origin https://github.com/langgenius/dify
fi
if [[ $(git -C "$dir" rev-parse -q --verify HEAD || true) != "$DIFY_SHA" ]]; then
  git -C "$dir" fetch -q --depth 1 origin "refs/tags/$DIFY_TAG"
  test "$(git -C "$dir" rev-parse FETCH_HEAD)" = "$DIFY_SHA"
  git -C "$dir" checkout -q --detach "$DIFY_SHA"
fi
cd "$dir/docker"
if [[ ! -f .env ]]; then
  cp .env.example .env
  sed -i "s/^DIFY_AGENT_LOCAL_SANDBOX_AUTH_TOKEN=.*/DIFY_AGENT_LOCAL_SANDBOX_AUTH_TOKEN=$(openssl rand -hex 32)/" .env
  cat >>.env <<EOF
# guild-rebrew pipeline: loopback console, gateway reachable through the SSRF proxy.
EXPOSE_NGINX_PORT=127.0.0.1:8088
EXPOSE_NGINX_SSL_PORT=127.0.0.1:8448
# Bare port: Dify validates it as an int; compose.override.yaml binds it to loopback.
EXPOSE_PLUGIN_DEBUGGING_PORT=5003
# Containerized worker (worker/compose.yaml) and optional host gateway.
SSRF_PROXY_ALLOW_PRIVATE_DOMAINS=rebrew-worker
SSRF_PROXY_ALLOW_PRIVATE_IPS=$gateway_ip/32
SSRF_DEFAULT_READ_TIME_OUT=960
HTTP_REQUEST_MAX_READ_TIMEOUT=960
EOF
fi
args=(-f docker-compose.yaml -f "$here/compose.override.yaml")
case ${1:-up} in
  up) exec docker compose "${args[@]}" up -d ;;
  *) exec docker compose "${args[@]}" "$@" ;;
esac
