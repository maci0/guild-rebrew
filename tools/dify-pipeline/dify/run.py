"""Run a published Dify reconstruction workflow and print its receipt."""

import argparse
import json
import sys
from pathlib import Path
from typing import Any
from urllib.error import HTTPError, URLError
from urllib.parse import urlsplit
from urllib.request import Request, urlopen


def build_request(url: str, key_file: Path, target: str, va: str) -> Request:
    """Build the blocking workflow-run request; reject empty keys and non-HTTP URLs."""
    if urlsplit(url).scheme not in ("http", "https"):
        msg = f"--url must use http or https: {url}"
        raise ValueError(msg)
    key = key_file.read_text().strip()
    if not key:
        msg = "workflow API key is empty"
        raise ValueError(msg)
    payload = {
        "inputs": {"target": target, "va": va},
        "response_mode": "blocking",
        "user": "rebrew-pipeline",
    }
    return Request(  # noqa: S310 - scheme checked above
        url.rstrip("/") + "/v1/workflows/run",
        data=json.dumps(payload).encode(),
        headers={"Authorization": f"Bearer {key}", "Content-Type": "application/json"},
    )


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("target")
    parser.add_argument("va")
    parser.add_argument(
        "--key-file", type=Path, required=True, help="File containing the workflow API key"
    )
    parser.add_argument("--url", default="http://127.0.0.1:8088", help="Dify console origin")
    parser.add_argument("--timeout", type=int, default=1200)
    args = parser.parse_args()
    try:
        request = build_request(args.url, args.key_file, args.target, args.va)
        with urlopen(request, timeout=args.timeout) as response:  # noqa: S310 - http(s) only
            receipt: dict[str, Any] = json.load(response)
        print(json.dumps(receipt, indent=2))
        run = receipt.get("data", {})
        outputs = run.get("outputs") or {}
        status_code = outputs.get("status_code", 200)
        return 0 if run.get("status") == "succeeded" and 200 <= int(status_code) < 300 else 1
    except HTTPError as exc:
        print(
            f"Dify returned HTTP {exc.code}: {exc.read().decode(errors='replace')}", file=sys.stderr
        )
    except (OSError, URLError, ValueError) as exc:
        print(str(exc), file=sys.stderr)
    return 1


if __name__ == "__main__":
    raise SystemExit(main())
