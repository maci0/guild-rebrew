"""Host-side verification of a worker report from the command line.

Usage: uv run --frozen python tools/dify-pipeline/gateway/verify.py REPORT_ID

Same gate as `POST /v1/verify` on a host-mode gateway (see server.py); uses the
PIPELINE_* environment of gateway-up.sh. Writes verification.json; never commits.
"""

from __future__ import annotations

import json
import os
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).parent))
import server


def main() -> int:
    here = Path(__file__).resolve().parent
    root = here.parents[2]
    os.environ.setdefault("PIPELINE_PROJECT", str(root))
    os.environ.setdefault("PIPELINE_WORK_ROOT", str(here.parent / ".state/worktrees"))
    os.environ.setdefault("PIPELINE_REPORT_ROOT", str(here.parent / ".state/reports"))
    os.environ.setdefault("PIPELINE_TOKEN", "x" * 24)  # no listener; token unused
    os.environ["PIPELINE_MODE"] = "host"
    cfg = server.Config.from_env()
    out = server.Pipeline(cfg).verify(server.parse_verify({"report_id": sys.argv[1]}))
    print(json.dumps({k: out.get(k) for k in ("id", "verdict", "status", "gates", "error")}))
    return 0 if out.get("verdict") in ("ACCEPTED", "NO_PATCH") else 1


if __name__ == "__main__":
    sys.exit(main())
