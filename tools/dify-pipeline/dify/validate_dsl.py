"""Static check of the workflow DSL files against Dify's own node models.

Run inside the pinned dify-api image (no network, no database):
  docker run --rm --network none -v "$PWD/tools/dify-pipeline/dify:/dsl:ro" \
    --entrypoint /app/api/.venv/bin/python langgenius/dify-api:1.21.0 /dsl/validate_dsl.py
"""

import importlib
import re
import sys
from pathlib import Path
from typing import Any

import yaml

sys.path.insert(0, "/app/api")
from constants.dsl_version import CURRENT_APP_DSL_VERSION

MODELS = {
    "start": "graphon.nodes.start.entities:StartNodeData",
    "end": "graphon.nodes.end.entities:EndNodeData",
    "http-request": "graphon.nodes.http_request.entities:HttpRequestNodeData",
    "llm": "graphon.nodes.llm.entities:LLMNodeData",
    "code": "graphon.nodes.code.entities:CodeNodeData",
}
REF = re.compile(r"\{\{#([A-Za-z0-9_]+)\.([A-Za-z0-9_]+)#\}\}")


def model(kind: str) -> type[Any]:
    mod, cls = MODELS[kind].split(":")
    return getattr(importlib.import_module(mod), cls)


def check(path: Path) -> list[str]:
    errors = []
    doc = yaml.safe_load(path.read_text())
    if doc.get("version") != CURRENT_APP_DSL_VERSION:
        errors.append(f"version {doc.get('version')} != {CURRENT_APP_DSL_VERSION}")
    wf = doc["workflow"]
    nodes = {n["id"]: n for n in wf["graph"]["nodes"]}
    env = {v["name"] for v in wf.get("environment_variables", [])}
    errors.extend(
        f"edge {e['id']}: unknown {end} {e[end]}"
        for e in wf["graph"]["edges"]
        for end in ("source", "target")
        if e[end] not in nodes
    )
    for nid, n in nodes.items():
        data = n["data"]
        try:
            model(data["type"]).model_validate(data)
        except Exception as exc:  # noqa: BLE001 - report every model failure
            errors.append(f"node {nid}: {exc}")
        for owner, _var in REF.findall(yaml.safe_dump(data)):
            if owner not in nodes and not (owner == "env" and _var in env):
                errors.append(f"node {nid}: dangling reference {owner}.{_var}")
    return errors


def main() -> int:
    bad = 0
    for path in sorted(Path(__file__).parent.glob("*.yml")):
        errs = check(path)
        bad += bool(errs)
        print(f"{path.name}: {'OK' if not errs else 'FAIL'}")
        for e in errs:
            print(f"  {e}")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
