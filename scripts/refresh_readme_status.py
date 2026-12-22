"""Refresh README statistics and graphs from the pinned Rebrew environment."""

import json
import os
import re
import subprocess
from collections import Counter
from html import escape
from pathlib import Path
from typing import Any
from unittest.mock import patch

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
from rebrew.theme import TOKENS
from rebrew.workspace.names import is_placeholder_name

VARIABLE_PLACEHOLDER = re.compile(
    r"(?:local_[0-9a-fA-F]+|param_?\d+|(?:[a-z]{1,3}Var|[av])\d+"
    r"|(?:in_stack|unaff|extraout|extraout_var)_.+|(?:DAT|UNK|PTR_DAT)_.+)"
)

BACKGROUND, SURFACE, TRACK = (TOKENS[key] for key in ("sunken", "surface", "pressed"))
INK, MUTED, BORDER = (TOKENS[key] for key in ("ink", "faint", "line"))
RADIUS = TOKENS["radius"].removesuffix("px")
FIGURE_FONT = '<g font-family="Arial, sans-serif">'
NAMING_COLORS = ("#0f7a42", "#a67600", "#445b99")
# Apply by verdict: the upstream palette shares a red between two states.
MAP_FILLS = {
    "EXACT": "#008650",
    "RELOC": "#194d88",
    "ASSEMBLY": "#6543a1",
    "LIBRARY": "#ac5593",
    "PROVEN": "#493625",
    "NEAR_MATCHING": "#a67600",
    "SIZE_MISMATCH": "#c64e10",
    "PENDING": "#78818c",
    "COMPILE_ERROR": "#770022",
}
# Chart labels per target. The clients' title strings read "Gold Edition - 2.06";
# the servers carry no version string. The English server ships with the English
# 2.06 clients; the German one was linked 11 minutes before German 2.06 GildeGold.exe.
EDITIONS = {
    "server.dll": "English 2.06 server",
    "Europa1400Gold_TL.exe": "English 2.06, T&L",
    "Europa1400Gold.exe": "English 2.06, DirectDraw",
    "GildeGold_TL.exe": "German 2.06, T&L",
    "GildeGold.exe": "German 2.06, DirectDraw",
    "server_de.dll": "German 2.06 server",
}


def edition_label(name: str) -> str:
    """Return the chart label for target *name*: file name plus language and version."""
    return f"{name} ({EDITIONS[name]})"


def capture(*args: str) -> str:
    # Hermetic env: the pre-push caller pins these, but a direct run must
    # not let ambient LC_ALL/TZ/hash seed or a foreign rebrew on PATH
    # change the generated SVGs. Same pins as Makefile/gate.sh.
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
        # Anchor to this script's checkout, not the process cwd: a
        # relative ".venv/bin/rebrew" fails spuriously from any subdir
        # and picks up a foreign .venv (FAKE-REBREW) when run elsewhere.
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


def figure_header(title: str, date: str, subtitle: str, description: str, height: int) -> list[str]:
    return [
        (
            '<svg xmlns="http://www.w3.org/2000/svg" xml:lang="en" width="715" '
            f'height="{height}" viewBox="0 0 715 {height}" role="img" '
            'style="max-width:100%;height:auto" aria-labelledby="title description">'
        ),
        f'<title id="title">{escape(title)}</title>',
        f'<desc id="description">{escape(description)}</desc>',
        f'<rect width="715" height="{height}" rx="{RADIUS}" fill="{BACKGROUND}"/>',
        FIGURE_FONT,
        f'<text x="24" y="33" font-size="19" fill="{INK}">{escape(title)}</text>',
        f'<text x="691" y="32" font-size="13" fill="{MUTED}" text-anchor="end">{escape(date)}</text>',
        f'<text x="24" y="57" font-size="13" fill="{MUTED}">{escape(subtitle)}</text>',
    ]


def figure_card(y: int, height: int, title: str) -> list[str]:
    return [
        (
            f'<rect x="24" y="{y}" width="667" height="{height}" rx="{RADIUS}" '
            f'fill="{SURFACE}" stroke="{BORDER}"/>'
        ),
        f'<text x="40" y="{y + 27}" font-size="15" fill="{INK}">{escape(title)}</text>',
    ]


def naming_svg(
    title: str,
    date: str,
    groups: list[tuple[str, list[tuple[str, tuple[int, ...]]]]],
    categories: tuple[str, ...],
) -> str:
    height = 98 + sum(50 + 48 * len(rows) for _, rows in groups)
    description = " ".join(
        f"{group}. {label}: "
        + ", ".join(
            f"{count:,} {category.lower()}"
            for count, category in zip(values, categories, strict=True)
        )
        + "."
        for group, rows in groups
        for label, values in rows
    )
    svg = figure_header(title, date, "Name counts and proportions", description, height)

    def label(x: int, y: int, text: str, size: int, color: str, anchor: str = "start") -> None:
        svg.append(
            f'<text x="{x}" y="{y}" font-size="{size}" fill="{color}" '
            f'text-anchor="{anchor}">{escape(text)}</text>'
        )

    colors = NAMING_COLORS[: len(categories)]
    columns = (363, 522, 675)[-len(categories) :]
    for x, category, color in zip(columns, categories, colors, strict=True):
        label(x, 57, category, 13, color, "end")
    y = 80
    for group, rows in groups:
        card_height = 38 + 48 * len(rows)
        svg.extend(figure_card(y, card_height, group))
        for index, (text, values) in enumerate(rows):
            top = y + 34 + 48 * index
            label(40, top + 15, text, 14, MUTED)
            for x, count, color in zip(columns, values, colors, strict=True):
                label(x, top + 15, f"{count:,}", 15, color, "end")
            svg.append(f'<rect x="40" y="{top + 24}" width="635" height="10" fill="{TRACK}"/>')
            start = 40.0
            total = sum(values)
            for count, color in zip(values, colors, strict=True):
                if count:
                    width = 635 * count / total
                    svg.append(
                        f'<rect x="{start:.2f}" y="{top + 24}" width="{width:.2f}" height="10" fill="{color}"/>'
                    )
                    start += width
        y += card_height + 12
    return "\n".join([*svg, "</g>", "</svg>", ""])


def outstanding_svg(date: str, targets: dict[str, Any], extern_counts: tuple[int, int, int]) -> str:
    panels = []
    for target, report in sorted(targets.items()):
        functions, data, status = report["functions"], report["data"], report["status"]
        panels.append(
            (
                target,
                [
                    ("Without source", functions["total"] - functions["covered"]),
                    ("Stubs", status.get("STUB", 0)),
                    ("Near matches", status.get("NEAR_MATCHING", 0)),
                    ("Size mismatches", status.get("SIZE_MISMATCH", 0)),
                    ("Matched assembly", report["naked_matched"]),
                    ("Compile errors", status.get("COMPILE_ERROR", 0)),
                    ("Unchecked data", data["unchecked"]),
                    ("Displaced data", data["displaced"]),
                    ("Other data drift", data["drift"] - data["displaced"]),
                ],
            )
        )
    panels.append(
        (
            "Extern declarations · tracked src/",
            list(
                zip(
                    ("Declaration sites", "Distinct names", "No definition in src/"),
                    extern_counts,
                    strict=True,
                )
            ),
        )
    )
    height = 98 + sum(50 + 46 * ((len(items) + 2) // 3) for _, items in panels)
    description = " ".join(
        f"{name}. " + ", ".join(f"{label}: {count:,}" for label, count in items) + "."
        for name, items in panels
    )
    svg = figure_header(
        "Outstanding reconstruction work",
        date,
        "Function, data and extern counts",
        description,
        height,
    )
    y = 80
    for name, items in panels:
        card_height = 38 + 46 * ((len(items) + 2) // 3)
        svg.extend(figure_card(y, card_height, name))
        for index, (label, count) in enumerate(items):
            row, column = divmod(index, 3)
            x, top = 40 + column * 218, y + 41 + row * 46
            svg.append(f'<text x="{x}" y="{top + 13}" font-size="19" fill="{INK}">{count:,}</text>')
            svg.append(
                f'<text x="{x}" y="{top + 30}" font-size="14" fill="{MUTED}">{escape(label)}</text>'
            )
        y += card_height + 12
    return "\n".join([*svg, "</g>", "</svg>", ""])


def main() -> None:
    snapshot = capture("rebrew", "status", "--all-targets", "--json")
    targets = json.loads(snapshot)["targets"]
    data_names = json.loads(capture("rebrew", "data", "status", "--all-targets", "--json"))[
        "targets"
    ]
    date = capture(
        "git", "log", "-1", "--format=%cs", "--", "src", "db", "layout", "rebrew-*.toml"
    ).strip()
    groups = []
    for name, target in sorted(targets.items()):
        total = target["functions"]["total"]
        names = function_names(name, total)
        data = data_names[name]
        c_matches = sum(target["status"].get(key, 0) for key in ("EXACT", "RELOC"))
        c_matches -= target["naked_matched"]
        groups.append(
            (
                f"{edition_label(name)} · {c_matches:,} / {total:,} C matches",
                [
                    ("Functions", tuple(names[key] for key in ("named", "generated", "unnamed"))),
                    ("Data", tuple(data[key] for key in ("meaningful", "generated", "unnamed"))),
                ],
            )
        )
    source_counts, extern_counts = source_name_counts()
    variables: list[tuple[str, tuple[int, ...]]] = [
        (scope, (counts["named"], counts["placeholder"]))
        for scope, counts in sorted(source_counts.items())
    ]

    assets = Path("docs/assets")
    outputs = {
        assets
        / "catalog-naming.svg": naming_svg(
            "Function and data naming", date, groups, ("Named", "Generated", "Unnamed")
        ),
        assets
        / "variable-naming.svg": naming_svg(
            "C variable naming",
            date,
            [("Source declarations", variables)],
            ("Other names", "Placeholders"),
        ),
        assets / "outstanding-work.svg": outstanding_svg(date, targets, extern_counts),
    }
    for mode, filename in (
        ("summary", "reconstruction-status.svg"),
        ("map", "function-map.svg"),
        ("data", "data-verification.svg"),
    ):
        report = {"targets": targets}
        if mode == "map":
            palette = {
                state: (MAP_FILLS[state], label)
                for state, (_, label) in progress_svg.MAP_COLORS.items()
            }
            # Cache selection must use the same epoch as the status subprocess.
            with (
                patch.dict(progress_svg.MAP_COLORS, palette),
                patch.dict(os.environ, {"SOURCE_DATE_EPOCH": "0"}),
            ):
                rows = progress_svg.collect_map(report)
                progress = progress_svg.render_map(
                    {edition_label(name): items for name, items in rows.items()}, date
                )
        else:
            labeled = {"targets": {edition_label(name): t for name, t in targets.items()}}
            progress = progress_svg.render(labeled, date, data=mode == "data")
        # The upstream monospace footnotes run past the 715px viewport.
        outputs[assets / filename] = re.sub(r'<g font-family="[^"]+">', FIGURE_FONT, progress)
    for path, content in outputs.items():
        if not path.exists() or path.read_text() != content:
            path.write_text(content)
            print(f"Updated {path}")


if __name__ == "__main__":
    main()
