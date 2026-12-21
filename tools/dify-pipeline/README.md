# Dify reconstruction pipeline

Dify runs bounded jobs through typed HTTP services. Neither exposes a shell
or caller-chosen commands.

```
Dify (Compose) ──HTTP via ssrf_proxy──▶ rebrew-worker (container, Dify network only)
                                         ├─ rebrew-sr lift-fn
                                         ├─ rebrew-sr unblock (wibo + CL.EXE, pinned MSVC image)
                                         └─ /reports/<id>/{report.json,candidate.patch}
Dify ──HTTP via ssrf_proxy (exact IP:port)──▶ host gateway, PIPELINE_MODE=host
                                         POST /v1/verify {report_id}  (shared report dir)
                                         ├─ git worktree at the report's base commit
                                         ├─ rebrew test FILE --source-targets: base, then patch
                                         └─ lint → verification.json
```

The worker needs no model provider, Docker socket, git or rebrew: it copies a
read-only source snapshot per job, runs the deterministic rebrew-sr search, and
returns a patch (`UNVERIFIED_PATCH`). The workflow then calls the host
gateway's `/v1/verify`, which runs rebrew with the configured compile backend.

## Guarantees

- `POST /v1/jobs` takes `action`, `target` (from `rebrew-project.toml`) and
  `va` (`0x` + 1–8 hex digits); unknown fields are rejected. Worker actions:
  `lift`, `unblock` (GOLDTL, GOLD, GOLDDETL). Host actions: `lift`,
  `candidate` (`source_path` must be the file bound to MODULE.VA, ≤ 64 KiB).
  Host `POST /v1/verify` takes only `report_id`; the report's target and VA
  are revalidated and its base commit must be an ancestor of `PIPELINE_BASE_REV`.
- Gate: nonempty patch naming only the bound file (no renames or modes);
  `rebrew test FILE --source-targets --no-promote --json` on base and patch;
  every row must complete with a byte status, row sets must match, no row may
  fall, the requested row must rise and end EXACT or RELOC, and lint must pass
  with warnings as errors. Any missing check is `BLOCKED`, never `ACCEPTED`.
  Body equivalence of other functions in the file is covered only by their
  rows not falling.
- Fixed argv lists without a shell; `PIPELINE_*` secrets are stripped from
  child environments; stdin is closed. One job at a time with a deadline.
- Worker container: no published ports, read-only root, tmpfs `/work`, all
  capabilities dropped, `no-new-privileges`, pid/memory/CPU limits; snapshot and
  reference binaries mounted read-only.
- No metadata writes (`--no-promote`), no commits, no pushes.
- Verdicts: worker `LIFTED`/`NOT_LIFTED`, `UNVERIFIED_PATCH`/`NO_CHANGE`;
  verify `NO_PATCH` (smoke no-op), `ACCEPTED`, `REJECTED`, `BLOCKED`; `ERROR`.

## Run

```sh
export PIPELINE_TOKEN=$(openssl rand -hex 16)
tools/dify-pipeline/dify-up.sh                       # Dify 1.21.0, pinned commit
REBREW_SR_REPO=../rebrew-sr-bench REBREW_SR_REV=<commit> \
  tools/dify-pipeline/worker-build.sh                # prints WORKER_TAG, PIPELINE_SNAPSHOT
WORKER_TAG=... PIPELINE_SNAPSHOT=... PIPELINE_ORIGINALS=/path/to/original \
PIPELINE_REPORTS=tools/dify-pipeline/.state/reports DIFY_NETWORK=docker_default \
  docker compose -f tools/dify-pipeline/worker/compose.yaml up -d
```

`worker-build.sh` builds rebrew-sr from a pinned commit (`rust:1.95-slim-bookworm`)
on top of `rebrew/msvc:6.0-sp5-pp-win32` (load it first, e.g. `docker import`
of the rebrew image cache), and exports `git archive` of `PIPELINE_BASE_REV`
as the snapshot. `DIFY_NETWORK` is `<compose project>_default`.

Dify's SSRF proxy denies private addresses. `dify-up.sh` sets
`SSRF_PROXY_ALLOW_PRIVATE_DOMAINS=rebrew-worker` and
`SSRF_PROXY_ALLOW_PRIVATE_IPS=<gateway>/32`; the latter admits every port on
that IP, so prefer an exact `dst` + `port` rule in the Squid template.
Host gateway: `PIPELINE_MODE=host PIPELINE_HOST=<bridge IP>
PIPELINE_TOKEN_FILE=<0600 file> PIPELINE_REPORT_ROOT=<dir the worker mounts at
/reports> REBREW_EXECUTION_BACKEND=docker tools/dify-pipeline/gateway-up.sh`.
It also binds the console and plugin-debug port to loopback and pins Dify's
floating `nginx`/`squid` images ([compose.override.yaml](compose.override.yaml)).

Import a workflow in the console and set its token secret:

- [`guild-rebrew-unblock.yml`](dify/guild-rebrew-unblock.yml): deterministic
  lift → unblock → host verify; no model provider needed. Secrets:
  `worker_token`, `gateway_token`; `gateway_url` defaults to
  `http://172.19.0.1:8765`.
- [`guild-rebrew-workflow.yml`](dify/guild-rebrew-workflow.yml): model-drafted
  candidate gated by the host gateway (`gateway-up.sh`); needs a provider.

Re-run a verification by hand (same gate as `/v1/verify`):

```sh
REBREW_EXECUTION_BACKEND=docker PIPELINE_ORIGINALS=/path/to/original \
  uv run --frozen python tools/dify-pipeline/gateway/verify.py <report-id>
```

## Tests

```sh
uv run --frozen python tools/dify-pipeline/gateway/test_server.py
docker run --rm --network none -v "$PWD/tools/dify-pipeline/dify:/dsl:ro" \
  --entrypoint /app/api/.venv/bin/python langgenius/dify-api:1.21.0 /dsl/validate_dsl.py
```
