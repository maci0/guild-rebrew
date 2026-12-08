"""Refresh README statistics and graphs from the pinned Rebrew environment."""

import json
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
from rebrew.workspace.names import is_placeholder_name

VARIABLE_PLACEHOLDER = re.compile(
    r"(?:local_[0-9a-fA-F]+|param_?\d+|(?:[a-z]{1,3}Var|[av])\d+"
    r"|(?:in_stack|unaff|extraout|extraout_var)_.+|(?:DAT|UNK|PTR_DAT)_.+)"
)

# Relumea dark surfaces and verdict colors from the shared brand guide.
BACKGROUND, SURFACE, TRACK = "#0b0b0c", "#131316", "#212126"
INK, MUTED, NAMED, PLACEHOLDER, UNNAMED = "#ededef", "#c5c6cf", "#4cc38a", "#e3b65c", "#a8b8ed"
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


def capture(*args: str) -> str:
    return subprocess.check_output(args, text=True)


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
        elif is_placeholder_name(label):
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


def naming_svg(
    title: str,
    date: str,
    groups: list[tuple[str, list[tuple[str, tuple[int, ...]]]]],
    categories: tuple[str, ...],
) -> str:
    height = 74 + sum(46 + 48 * len(rows) for _, rows in groups)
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
    svg = [
        (
            f'<svg xmlns="http://www.w3.org/2000/svg" width="715" height="{height}" '
            f'viewBox="0 0 715 {height}" role="img" aria-labelledby="title description">'
        ),
        f'<title id="title">{escape(title)}</title>',
        f'<desc id="description">{escape(description)}</desc>',
        f'<rect width="715" height="{height}" rx="16" fill="{BACKGROUND}"/>',
        '<g font-family="Archivo, system-ui, sans-serif">',
    ]

    def label(x: int, y: int, text: str, size: int, color: str, anchor: str = "start") -> None:
        svg.append(
            f'<text x="{x}" y="{y}" font-size="{size}" fill="{color}" '
            f'text-anchor="{anchor}">{escape(text)}</text>'
        )

    label(24, 35, title, 22, INK)
    label(691, 33, date, 12, MUTED, "end")
    colors = (NAMED, PLACEHOLDER, UNNAMED)[: len(categories)]
    columns = (363, 522, 675)[-len(categories) :]
    for x, category, color in zip(columns, categories, colors, strict=True):
        label(x, 57, category, 14, color, "end")
    y = 68
    for group, rows in groups:
        card_height = 38 + 48 * len(rows)
        svg.append(
            f'<rect x="24" y="{y}" width="667" height="{card_height}" rx="10" fill="{SURFACE}"/>'
        )
        label(40, y + 24, group, 15, INK)
        for index, (text, values) in enumerate(rows):
            top = y + 34 + 48 * index
            label(40, top + 15, text, 13, MUTED)
            for x, count, color in zip(columns, values, colors, strict=True):
                label(x, top + 15, f"{count:,}", 14, color, "end")
            svg.append(
                f'<rect x="40" y="{top + 24}" width="635" height="8" rx="4" fill="{TRACK}"/>'
            )
            start = 40.0
            total = sum(values)
            for count, color in zip(values, colors, strict=True):
                if count:
                    width = 635 * count / total
                    svg.append(
                        f'<rect x="{start:.2f}" y="{top + 24}" width="{width:.2f}" height="8" fill="{color}"/>'
                    )
                    start += width
        y += card_height + 8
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
    height = 74 + sum(48 + 46 * ((len(items) + 2) // 3) for _, items in panels)
    description = " ".join(
        f"{name}. " + ", ".join(f"{label}: {count:,}" for label, count in items) + "."
        for name, items in panels
    )
    svg = [
        (
            f'<svg xmlns="http://www.w3.org/2000/svg" width="715" height="{height}" '
            f'viewBox="0 0 715 {height}" role="img" aria-labelledby="title description">'
        ),
        '<title id="title">Outstanding reconstruction work</title>',
        f'<desc id="description">{escape(description)}</desc>',
        f'<rect width="715" height="{height}" rx="16" fill="{BACKGROUND}"/>',
        '<g font-family="Archivo, system-ui, sans-serif">',
        f'<text x="24" y="35" font-size="22" fill="{INK}">Outstanding reconstruction work</text>',
        f'<text x="691" y="33" font-size="12" fill="{MUTED}" text-anchor="end">{escape(date)}</text>',
    ]
    y = 54
    for name, items in panels:
        card_height = 38 + 46 * ((len(items) + 2) // 3)
        svg.append(
            f'<rect x="24" y="{y}" width="667" height="{card_height}" rx="10" fill="{SURFACE}"/>'
        )
        svg.append(f'<text x="40" y="{y + 24}" font-size="15" fill="{INK}">{escape(name)}</text>')
        for index, (label, count) in enumerate(items):
            row, column = divmod(index, 3)
            x, top = 40 + column * 218, y + 41 + row * 46
            svg.append(f'<text x="{x}" y="{top + 13}" font-size="16" fill="{INK}">{count:,}</text>')
            svg.append(
                f'<text x="{x}" y="{top + 30}" font-size="14" fill="{MUTED}">{escape(label)}</text>'
            )
        y += card_height + 10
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
                f"{name} · {c_matches:,} / {total:,} C matches",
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
            with patch.dict(progress_svg.MAP_COLORS, palette):
                progress = progress_svg.render_map(progress_svg.collect_map(report), date)
        else:
            progress = progress_svg.render(report, date, data=mode == "data")
        # The upstream monospace footnotes run past the 715px viewport.
        outputs[assets / filename] = re.sub(
            r'<g font-family="[^"]+">', '<g font-family="Arial, sans-serif">', progress
        )
    for path, content in outputs.items():
        if not path.exists() or path.read_text() != content:
            path.write_text(content)
            print(f"Updated {path}")


if __name__ == "__main__":
    main()
