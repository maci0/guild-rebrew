# Dify reconstruction pipeline

Dify runs bounded jobs through typed HTTP services. Neither exposes a shell
or caller-chosen commands.

```
Dify (Compose) ──HTTP via ssrf_proxy──▶ rebrew-worker (container, Dify network only)
                                         ├─ rebrew-sr lift-fn
                                         ├─ rebrew-sr unblock (wibo + CL.EXE, pinned MSVC image)
                                         └─ /reports/<id>/{report.json,candidate.patch}
host (loopback, not network-facing) ── verify.py <report>
                                         ├─ git worktree at the snapshot commit + git apply
                                         └─ rebrew test --no-promote, lint → verification.json
```

The worker needs no model provider, Docker socket, git or rebrew: it copies a
read-only source snapshot per job, runs the deterministic rebrew-sr search, and
returns a patch. Patches stay unverified (`IMPROVED`) until `verify.py` passes
them through rebrew on the host, where the configured compile backend runs.

## Guarantees

- `POST /v1/jobs` takes `action`, `target` (from `rebrew-project.toml`) and
  `va` (`0x` + 1–8 hex digits); unknown fields are rejected. Worker actions:
  `lift`, `unblock` (GOLDTL, GOLD, GOLDDETL). Host-gateway actions: `lift`,
  `test`, `diff`, `candidate` (`source_path` under `src/**.c`, ≤ 64 KiB).
- Fixed argv lists without a shell; `PIPELINE_*` secrets are stripped from
  child environments; stdin is closed. One job at a time with a deadline.
- Worker container: no published ports, read-only root, tmpfs `/work`, all
  capabilities dropped, `no-new-privileges`, pid/memory/CPU limits; snapshot and
  reference binaries mounted read-only.
- No metadata writes (`--no-promote`), no commits, no pushes.
- Verdicts: worker `LIFTED`/`NOT_LIFTED`, `IMPROVED`/`NO_CHANGE`; gates
  `ACCEPTED` (EXACT/RELOC and lint clean), `REJECTED`, `BLOCKED` (toolchain did
  not run); `ERROR`.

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
`SSRF_PROXY_ALLOW_PRIVATE_DOMAINS=rebrew-worker` (and the host gateway IP for
the optional host gateway); an existing deployment needs the same setting.
It also binds the console and plugin-debug port to loopback and pins Dify's
floating `nginx`/`squid` images ([compose.override.yaml](compose.override.yaml)).

Import a workflow in the console and set its token secret:

- [`guild-rebrew-unblock.yml`](dify/guild-rebrew-unblock.yml): deterministic
  lift + unblock; no model provider needed.
- [`guild-rebrew-workflow.yml`](dify/guild-rebrew-workflow.yml): model-drafted
  candidate gated by the host gateway (`gateway-up.sh`); needs a provider.

Verify a worker patch on the host:

```sh
REBREW_EXECUTION_BACKEND=docker PIPELINE_ORIGINALS=/path/to/original \
  uv run --frozen python tools/dify-pipeline/gateway/verify.py tools/dify-pipeline/.state/reports/<id>
```

## Tests

```sh
uv run --frozen python tools/dify-pipeline/gateway/test_server.py
docker run --rm --network none -v "$PWD/tools/dify-pipeline/dify:/dsl:ro" \
  --entrypoint /app/api/.venv/bin/python langgenius/dify-api:1.21.0 /dsl/validate_dsl.py
```
