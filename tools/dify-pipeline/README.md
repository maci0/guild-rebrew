# Dify reconstruction pipeline

Dify runs one bounded job at a time through a typed host gateway. The gateway
exposes no shell and no caller-chosen commands.

```
Dify workflow ──HTTP(bearer)──▶ gateway (host, pinned uv env)
                                 ├─ git worktree add --detach <base_rev>
                                 ├─ rebrew-sr lift-fn --json
                                 ├─ rebrew test VA --no-promote --json
                                 ├─ rebrew diff VA --json
                                 ├─ candidate: write src/**.c → test + lint gates
                                 └─ .state/reports/<id>/{report.json,candidate.patch}
```

## Guarantees

- Request schema `POST /v1/jobs`: `action` ∈ {lift, test, diff, candidate},
  `target` ∈ targets in `rebrew-project.toml`, `va` = `0x` + 1–8 hex digits.
  Only `candidate` takes `source_path` (`src/**.c`, no dot segments) and
  `source` (≤ 64 KiB). Unknown fields are rejected.
- Fixed argv lists through `subprocess.run` (no shell); `PIPELINE_*` secrets
  are stripped from child environments; stdin is closed.
- Each job gets a fresh detached worktree at `PIPELINE_BASE_REV`, removed
  afterwards; reference binaries are symlinked in from `PIPELINE_ORIGINALS`.
- `--no-promote`: no metadata writes; nothing is committed or pushed.
- Per-job deadline (`PIPELINE_TIMEOUT`, default 900 s); one job at a time.
- Verdicts: `ACCEPTED` (EXACT/RELOC and lint clean), `REJECTED`, `BLOCKED`
  (toolchain did not run), `ERROR`. Patches are review input, not merges.

## Run

```sh
export PIPELINE_TOKEN=$(openssl rand -hex 16)
PIPELINE_ORIGINALS=/path/to/original \
PIPELINE_REBREW_SR=/path/to/rebrew-sr \
tools/dify-pipeline/gateway-up.sh          # binds 172.17.0.1:8765 by default
tools/dify-pipeline/dify-up.sh             # Dify 1.21.0 at a pinned commit
```

Open `http://127.0.0.1:8088`, configure a model provider, import
[`dify/guild-rebrew-workflow.yml`](dify/guild-rebrew-workflow.yml), set the
`gateway_token` secret, and select a model in the *Draft C89 candidate* node.
`GET /openapi.json` also serves the schema for a Dify custom tool.

`dify-up.sh` admits only the gateway IP through Dify's SSRF proxy
(`SSRF_PROXY_ALLOW_PRIVATE_IPS`), binds the console to loopback, and
[`compose.override.yaml`](compose.override.yaml) pins Dify's floating
`nginx`/`squid` images. The compile backend follows `rebrew-project.toml`;
set `REBREW_EXECUTION_BACKEND=docker` where unshare is unavailable.

## Tests

```sh
uv run --frozen python tools/dify-pipeline/gateway/test_server.py
```
