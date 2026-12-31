"""Refresh README statistics and graphs from the pinned Rebrew environment."""

import json
import os
import re
import subprocess
from collections import Counter
from pathlib import Path
from typing import Any
from unittest.mock import patch

import readme_figures as figures
from readme_figures import Edition
from rebrew.c_syntax.parser import (
    declares_function,
    find_declarator_identifier,
    iter_c_nodes,
    mask_msvc_syntax,
    parse_c_structure,
)
from rebrew.config import load_config
from rebrew.coverage import progress_svg
from rebrew.metadata.functions import load_metadata
from rebrew.naming import external_vas, inside_annotated_vas, load_data, scope_to_target
from rebrew.workspace.names import is_placeholder_name

ASSETS = Path("docs/assets")

VARIABLE_PLACEHOLDER = re.compile(
    r"(?:local_[0-9a-fA-F]+|param_?\d+|(?:[a-z]{1,3}Var|[av])\d+"
    r"|(?:in_stack|unaff|extraout|extraout_var)_.+|(?:DAT|UNK|PTR_DAT)_.+)"
)

# The clients' title strings read "Gold Edition - 2.06"; the servers carry no version
# string. The English server ships with the English 2.06 clients; the German one was
# linked 11 minutes before German 2.06 GildeGold.exe. Both groups list the same kinds in
# the same order, so the function map can set them side by side.
EDITIONS = {
    "server.dll": Edition("English 2.06", "Server"),
    "Europa1400Gold_TL.exe": Edition("English 2.06", "T&L client, Direct3D 8"),
    "Europa1400Gold.exe": Edition("English 2.06", "DirectDraw client"),
    "server_de.dll": Edition("German 2.06", "Server"),
    "GildeGold_TL.exe": Edition("German 2.06", "T&L client, Direct3D 8"),
    "GildeGold.exe": Edition("German 2.06", "DirectDraw client"),
}


def edition_label(name: str) -> str:
    """Return the spoken label for target *name*: file name plus language, version and kind."""
    group, kind = EDITIONS[name]
    return f"{name} ({group}, {kind})"


def capture(*args: str) -> str:
    # Same pins as pre-push/Makefile/gate.sh: in a direct run, ambient
    # LC_ALL/TZ/hash seed or a foreign rebrew must not change the SVGs.
    env = {
        **os.environ,
        "LC_ALL": "C",
        "TZ": "UTC",
        "PYTHONHASHSEED": "0",
        "SOURCE_DATE_EPOCH": "0",
    }
    # `rebrew` resolves to the checkout's pinned .venv like gate.sh/CMake
    # (bare PATH rebrew is unpinned: missing here, foreign version elsewhere).
    # `git` stays on PATH (host tool, no pinned alternative in-tree).
    if args and args[0] == "rebrew":
        # Anchor to this script's checkout: a cwd-relative
        # ".venv/bin/rebrew" fails in a subdir and picks up a foreign .venv
        # elsewhere.
        venv_rebrew = Path(__file__).resolve().parent.parent / ".venv/bin/rebrew"
        if not venv_rebrew.exists():
            msg = "pinned rebrew not found at .venv/bin/rebrew; run 'make setup' first"
            raise SystemExit(msg)
        args = (str(venv_rebrew), *args[1:])
    return subprocess.check_output(args, text=True, env=env)


def is_generated_name(label: str) -> bool:
    """Return whether *label* came from a tool: an address name or a switch case fragment."""
    return is_placeholder_name(label) or label.startswith("case.")


def function_names(name: str, total: int) -> Counter[str]:
    cfg = load_config(target=name)
    functions, existing, _ = load_data(cfg)
    libraries = external_vas(existing, cfg.external_libs)
    existing = scope_to_target(existing, cfg)
    inventory = {function.va: function.name for function in functions}
    addresses = (
        set(existing) | (inventory.keys() - inside_annotated_vas(functions, existing))
    ) - libraries
    if len(addresses) != total:
        msg = f"{name}: naming and function totals disagree"
        raise ValueError(msg)
    metadata = load_metadata(cfg.metadata_dir, deepcopy=False)
    counts: Counter[str] = Counter()
    for va in addresses:
        row = metadata.get((cfg.module, va), {})
        label = row.get("name") or existing.get(va, {}).get("symbol") or inventory.get(va) or ""
        if not label:
            counts["unnamed"] += 1
        elif is_generated_name(label):
            counts["generated"] += 1
        else:
            counts["named"] += 1
    return counts


def source_name_counts() -> tuple[dict[str, Counter[str]], tuple[int, int, int]]:
    counts: dict[str, Counter[str]] = {
        scope: Counter() for scope in ("File-scope variables", "Local variables", "Parameters")
    }
    extern_names: Counter[str] = Counter()
    definitions: set[str] = set()
    for path in map(Path, filter(None, capture("git", "ls-files", "-z", "--", "src").split("\0"))):
        if path.suffix not in {".c", ".h"}:
            continue
        source = path.read_text(encoding="utf-8", errors="surrogateescape")
        tree, raw, _ = parse_c_structure(mask_msvc_syntax(source))
        for node in iter_c_nodes(tree.root_node):
            if node.type not in {"declaration", "parameter_declaration", "function_definition"}:
                continue
            storage = {
                child.text
                for child in node.named_children
                if child.type == "storage_class_specifier"
            }
            if node.type == "function_definition":
                if b"static" not in storage and (
                    name := find_declarator_identifier(node.child_by_field_name("declarator"), raw)
                ):
                    definitions.add(name)
                continue
            if node.has_error:
                continue
            parents = set()
            parent = node.parent
            while parent is not None:
                parents.add(parent.type)
                parent = parent.parent
            if node.type == "parameter_declaration":
                if "function_definition" not in parents or parents & {
                    "compound_statement",
                    "declaration",
                    "parameter_declaration",
                }:
                    continue
                scope = "Parameters"
            else:
                scope = (
                    "Local variables"
                    if "function_definition" in parents
                    else "File-scope variables"
                )
            for declarator in node.children_by_field_name("declarator"):
                name = find_declarator_identifier(declarator, raw)
                if not name:
                    continue
                if b"extern" in storage and declarator.type != "init_declarator":
                    extern_names[name] += 1
                    continue
                if declares_function(declarator):
                    continue
                if scope == "File-scope variables" and b"static" not in storage:
                    definitions.add(name)
                placeholder = is_placeholder_name(name) or VARIABLE_PLACEHOLDER.fullmatch(name)
                counts[scope]["placeholder" if placeholder else "named"] += 1
    return counts, (
        sum(extern_names.values()),
        len(extern_names),
        len(extern_names.keys() - definitions),
    )


def spoken(svg: str) -> str:
    """Rebrew's title and description of its own graph; rendering it also checks the counts."""
    head = re.search(r'<title id="title">.*</desc>', svg, re.DOTALL)
    if head is None:
        msg = "Rebrew's graph has no title and description"
        raise ValueError(msg)
    # The map here tells relocated functions apart by colour alone.
    return head[0].replace(" Reloc C blocks are hollow.", "")


def status_figures(targets: dict[str, Any], date: str) -> dict[str, str]:
    """Draw the figures that come from `rebrew status`."""
    labeled = {"targets": {edition_label(name): target for name, target in targets.items()}}
    matched = {
        name: sum(target["status"].get(key, 0) for key in ("EXACT", "RELOC"))
        - target["naked_matched"]
        for name, target in targets.items()
    }
    # Cache selection must use the same epoch as the status subprocess.
    with patch.dict(os.environ, {"SOURCE_DATE_EPOCH": "0"}):
        functions = progress_svg.collect_map({"targets": targets})
    data = {}
    for name, target in targets.items():
        counts = target["data"]
        data[name] = (
            [counts["bytes"].get(k, 0) for k in ("verified", "drift", "unchecked", "untracked")],
            [
                counts["exact"],
                counts["verified"] - counts["exact"],
                counts["drift"],
                counts["unchecked"],
            ],
        )
    return {
        "code-accounting-badge.svg": figures.progress_badge(
            "Code accounted",
            sum(target["accounted_text_bytes"] for target in targets.values()),
            sum(target["total_text_bytes"] for target in targets.values()),
            102,
        ),
        "c-function-matches-badge.svg": figures.progress_badge(
            "C functions matched",
            sum(matched.values()),
            sum(target["functions"]["total"] for target in targets.values()),
            132,
        ),
        "reconstruction-status.svg": figures.metrics(
            EDITIONS,
            {
                name: (
                    (target["accounted_text_bytes"], target["total_text_bytes"]),
                    (matched[name], target["functions"]["total"]),
                    (target["file"]["matched_bytes"], target["file"]["total_bytes"]),
                )
                for name, target in targets.items()
            },
            sum(target["naked_matched"] for target in targets.values()),
            date,
            spoken(progress_svg.render(labeled, date)),
        ),
        "function-map.svg": figures.function_map(
            EDITIONS,
            {name: [state for _, state in sorted(rows)] for name, rows in functions.items()},
            date,
            spoken(
                progress_svg.render_map(
                    {edition_label(name): rows for name, rows in functions.items()}, date
                )
            ),
        ),
        "data-verification.svg": figures.data_verification(
            EDITIONS, data, date, spoken(progress_svg.render(labeled, date, data=True))
        ),
    }


def open_work(target: dict[str, Any]) -> dict[str, int]:
    functions, data, status = target["functions"], target["data"], target["status"]
    return {
        "Without source": functions["total"] - functions["covered"],
        "Stubs": status.get("STUB", 0),
        "Near matches": status.get("NEAR_MATCHING", 0),
        "Size mismatches": status.get("SIZE_MISMATCH", 0),
        "Proven only": status.get("PROVEN", 0),
        "Matched assembly": target["naked_matched"],
        "Compile errors": status.get("COMPILE_ERROR", 0),
        "Unchecked data": data["unchecked"],
        "Displaced data": data["displaced"],
        "Other data drift": data["drift"] - data["displaced"],
    }


def main() -> None:
    snapshot = capture("rebrew", "status", "--all-targets", "--json")
    measured = json.loads(snapshot)["targets"]
    data_names = json.loads(capture("rebrew", "data", "status", "--all-targets", "--json"))[
        "targets"
    ]
    if measured.keys() != EDITIONS.keys():
        msg = f"EDITIONS and the configured targets disagree: {measured.keys() ^ EDITIONS.keys()}"
        raise ValueError(msg)
    targets = {name: measured[name] for name in EDITIONS}
    date = capture(
        "git", "log", "-1", "--format=%cs", "--", "src", "db", "layout", "rebrew-*.toml"
    ).strip()
    names = {}
    for name, target in targets.items():
        functions, data = function_names(name, target["functions"]["total"]), data_names[name]
        names[name] = (
            [functions[key] for key in ("named", "generated", "unnamed")],
            [data[key] for key in ("meaningful", "generated", "unnamed")],
        )
    source_counts, extern_counts = source_name_counts()
    outputs = {
        **status_figures(targets, date),
        "outstanding-work.svg": figures.outstanding(
            EDITIONS,
            {name: open_work(target) for name, target in targets.items()},
            list(
                zip(
                    ("Declaration sites", "Distinct names", "No definition in src"),
                    extern_counts,
                    strict=True,
                )
            ),
            date,
        ),
        "naming.svg": figures.naming(
            EDITIONS,
            names,
            [
                (scope, (counts["named"], counts["placeholder"]))
                for scope, counts in source_counts.items()
            ],
            date,
        ),
        "open-atlas.svg": figures.atlas_button(),
    }
    for filename, content in outputs.items():
        path = ASSETS / filename
        if not path.exists() or path.read_text() != content:
            path.write_text(content)
            print(f"Updated {path}")


if __name__ == "__main__":
    main()
