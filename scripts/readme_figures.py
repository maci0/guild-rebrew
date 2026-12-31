"""Draw the README and status-page figures in the colours and lettering of the state machine atlas.

Pure functions: `refresh_readme_status.py` measures, this module draws.
`docs/assets/fonts/` holds subsets of Almendra Bold and IBM Plex Sans. Their
licences reserve the names, so the subsets are Guild Serif and Guild Sans.
"""

from __future__ import annotations

import base64
from html import escape
from itertools import groupby
from pathlib import Path
from typing import TYPE_CHECKING, NamedTuple

if TYPE_CHECKING:
    from collections.abc import Iterable, Mapping, Sequence

FONTS = Path(__file__).resolve().parent.parent / "docs/assets/fonts"
WIDTH, LEFT, RIGHT = 720, 28, 692
COLUMN = 216  # where figures begin, right of the file names

# tools/fsm-atlas/src/svg.ts and site/style.css
GROUND, TRACK, LINE = "#0a1130", "#1b2860", "#222e62"
INK, MUTED = "#f3ead2", "#98a2c6"
GOLD, BLUE, SEAL, VERDIGRIS = "#e3b44b", "#4f7fd6", "#d8463f", "#4dff7a"
SLATE, VIOLET = "#46558f", "#c9b6ff"

# Function map: any verdict without a colour here is not a byte match and is drawn in SEAL.
MAP_STATES = {
    "EXACT": (GOLD, "Exact C"),
    "RELOC": (BLUE, "Exact C, addresses masked"),
    "ASSEMBLY": (VIOLET, "Assembly"),
    "LIBRARY": (SLATE, "Library"),
}
UNMATCHED = (SEAL, "Not matched")
PITCH, BLOCK, MAP_COLUMNS = 4, 3, 80


class Edition(NamedTuple):
    """Where a target stands in the figures: its language and version, and its kind."""

    group: str
    kind: str


class Part(NamedTuple):
    """One segment of a bar."""

    count: int
    color: str


def text(x: float, y: float, value: str, style: str = "") -> str:
    attribute = f' class="{style}"' if style else ""
    return f'<text x="{x:g}" y="{y:g}"{attribute}>{escape(value)}</text>'


def text_width(value: str, size: float = 13) -> float:
    """Estimate the advance of *value* in IBM Plex Sans, a little on the wide side."""
    narrow = sum(char in "ijlrtf.,:' -/" for char in value)
    return size * (0.6 * (len(value) - narrow) + 0.36 * narrow)


def wrap(value: str, width: float) -> list[str]:
    lines = [""]
    for word in value.split():
        longer = f"{lines[-1]} {word}".strip()
        if lines[-1] and text_width(longer) > width:
            lines.append(word)
        else:
            lines[-1] = longer
    return lines


def style_sheet() -> str:
    # GitHub shows the file as an image, which loads nothing else, so the fonts are embedded.
    faces = "".join(
        f"@font-face{{font-family:{family};font-weight:{weight};src:url(data:font/woff2;base64,"
        f"{base64.b64encode((FONTS / file).read_bytes()).decode()})}}"
        for family, weight, file in (
            ("serif-subset", "700", "guild-serif.woff2"),
            ("sans-subset", "400 600", "guild-sans.woff2"),
        )
    )
    return (
        f'<style>{faces}text{{font:13px sans-subset,"IBM Plex Sans","Segoe UI",sans-serif;'
        f"fill:{MUTED};font-variant-numeric:tabular-nums}}"
        f'.t,.g{{font:700 32px serif-subset,sans-subset,"Palatino Linotype",serif;fill:{GOLD}}}'
        f".g{{font-size:21px;fill:{INK}}}.b{{font-size:14.5px;font-weight:600;fill:{INK}}}"
        f".v{{font-size:20px;font-weight:600;fill:{INK}}}.h{{font-weight:600;fill:{INK}}}"
        ".e{text-anchor:end}.m{text-anchor:middle}"
        "@media(forced-colors:active){text{fill:CanvasText}"
        "path,circle{stroke:CanvasText}rect{fill:none;stroke:CanvasText}}</style>"
    )


def sheet(
    title: str, date: str, subtitle: str, head: str, body: Iterable[str], height: float
) -> str:
    """Draw the page every figure shares; *head* is its SVG title and description."""
    return (
        "\n".join(
            [
                (
                    f'<svg xmlns="http://www.w3.org/2000/svg" xml:lang="en" width="{WIDTH}" '
                    f'height="{height:g}" viewBox="0 0 {WIDTH} {height:g}" role="img" '
                    f'aria-labelledby="title description">{style_sheet()}'
                ),
                head,
                (
                    f'<rect x=".5" y=".5" width="{WIDTH - 1}" height="{height - 1:g}" rx="10" '
                    f'fill="{GROUND}" stroke="{LINE}"/>'
                ),
                text(LEFT, 48, title, "t"),
                text(RIGHT, 48, date, "e"),
                text(LEFT, 74, subtitle),
                f'<path d="M{LEFT + 6} 92H{RIGHT - 6}" stroke="{GOLD}"/>',
                f'<circle cx="{LEFT + 3}" cy="92" r="3" fill="{GOLD}"/>',
                f'<circle cx="{RIGHT - 3}" cy="92" r="3" fill="{GOLD}"/>',
                *body,
                "</svg>",
            ]
        )
        + "\n"
    )


def described(title: str, description: str) -> str:
    return (
        f'<title id="title">{escape(title)}</title>\n'
        f'<desc id="description">{escape(description)}</desc>'
    )


def rule(y: float) -> str:
    return f'<path d="M{LEFT} {y:g}H{RIGHT}" stroke="{LINE}"/>'


def notes(y: float, *paragraphs: str) -> tuple[list[str], float]:
    """Footnotes under a rule, and the first free line below them."""
    lines = [line for value in paragraphs for line in wrap(value, RIGHT - LEFT)]
    drawn = [text(LEFT, y + 26 + 20 * i, line) for i, line in enumerate(lines)]
    return [rule(y), *drawn], y + 26 + 20 * len(lines)


def legend(y: float, items: Iterable[tuple[str, str]]) -> list[str]:
    out, x = [], float(LEFT)
    for color, label in items:
        out += [
            f'<rect x="{x:g}" y="{y - 10:g}" width="11" height="11" rx="2" fill="{color}"/>',
            text(x + 17, y, label),
        ]
        x += 17 + text_width(label) + 22
    return out


def bar(x: float, y: float, width: float, parts: Sequence[Part], total: int) -> list[str]:
    """Draw a segmented bar; every part that is not zero stays visible, with gaps between."""
    if min((part.count for part in parts), default=0) < 0 or sum(p.count for p in parts) > total:
        msg = f"Bar parts do not fit their total of {total}"
        raise ValueError(msg)
    out = [f'<rect x="{x:g}" y="{y:g}" width="{width:g}" height="6" rx="3" fill="{TRACK}"/>']
    shown = [part for part in parts if part.count]
    rest = total - sum(part.count for part in shown)
    cells = len(shown) + (rest > 0)
    room = width - 2 * (cells - 1) - 3 * cells
    for part in shown:
        length = 3 + room * part.count / total
        out.append(
            f'<rect x="{x:.2f}" y="{y:g}" width="{length:.2f}" height="6" rx="1.5" '
            f'fill="{part.color}"/>'
        )
        x += length + 2
    return out


def percent(count: int, total: int) -> str:
    """Round down, so that only a complete measure reads 100%."""
    if not total:
        return "n/a"
    permille = 1000 * count // total
    return f"{permille // 10}.{permille % 10}%"


def measure(
    x: float, y: float, width: float, parts: Sequence[Part], total: int, identical: bool = False
) -> list[str]:
    """Draw the share of the first part, the bar, and the counts below it."""
    count = parts[0].count
    out = [
        (
            text(x + 20, y + 18, "Identical", "v")
            if identical
            else text(x, y + 18, percent(count, total), "v")
        ),
        *bar(x, y + 28, width, parts, total),
        text(x, y + 51, f"{count:,} / {total:,}"),
    ]
    if identical:
        out.append(
            f'<path d="M{x + 1:g} {y + 12:g}l5 5 8-10" fill="none" stroke="{VERDIGRIS}" '
            'stroke-width="3"/>'
        )
    return out


def rows(
    editions: Mapping[str, Edition], top: float, row_height: float
) -> tuple[list[tuple[str, float]], list[str], float]:
    """Place the targets by edition group: their tops, the labels, and the first free line."""
    placed, out, y = [], [], top
    for group in dict.fromkeys(edition.group for edition in editions.values()):
        out.append(text(LEFT, y + 22, group, "g"))
        y += 40
        for name, edition in editions.items():
            if edition.group != group:
                continue
            out += [text(LEFT, y + 16, name, "b"), text(LEFT, y + 36, edition.kind)]
            placed.append((name, y))
            y += row_height
        y += 10
    return placed, out, y


def columns(count: int) -> tuple[list[float], float]:
    gap = 18
    width = (RIGHT - COLUMN - gap * (count - 1)) / count
    return [COLUMN + i * (width + gap) for i in range(count)], width


def table(
    editions: Mapping[str, Edition],
    headings: Sequence[str],
    cells: Mapping[str, Sequence[tuple[Sequence[Part], int, bool]]],
    top: float = 104,
) -> tuple[list[str], float]:
    """One row per target and one measure per column."""
    xs, width = columns(len(headings))
    placed, body, end = rows(editions, top, 72)
    body += [text(x, top + 22, heading, "h") for x, heading in zip(xs, headings, strict=True)]
    for name, y in placed:
        for x, (parts, total, identical) in zip(xs, cells[name], strict=True):
            body += measure(x, y, width, parts, total, identical)
    return body, end


def progress_badge(label: str, count: int, total: int, label_width: int) -> str:
    value = f"{100 * count / total:.2f}%" if total else "n/a"
    width = label_width + 62
    return (
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="20" '
        f'role="img" aria-label="{escape(label)} {value}">\n'
        f'  <rect width="{width}" height="20" rx="3" fill="{GROUND}"/>\n'
        f'  <path d="M{label_width} 0h59q3 0 3 3v14q0 3-3 3h-59z" fill="{GOLD}"/>\n'
        '  <g font-family="Verdana, sans-serif" font-size="11" text-anchor="middle">\n'
        f'    <text x="{label_width / 2:g}" y="14" fill="{INK}">{escape(label)}</text>\n'
        f'    <text x="{label_width + 31}" y="14" fill="{GROUND}">{value}</text>\n'
        "  </g>\n"
        "</svg>\n"
    )


def metrics(
    editions: Mapping[str, Edition],
    cells: Mapping[str, tuple[tuple[int, int], tuple[int, int], tuple[int, int]]],
    assembly: int,
    date: str,
    head: str,
) -> str:
    """Code bytes, C functions and raw-file bytes per target."""
    drawn = {}
    for name, (code, functions, file) in cells.items():
        identical = file[1] > 0 and file[0] == file[1]
        drawn[name] = [
            ([Part(code[0], GOLD)], code[1], False),
            ([Part(functions[0], GOLD)], functions[1], False),
            ([Part(file[0], VERDIGRIS if identical else GOLD)], file[1], identical),
        ]
    body, y = table(editions, ("Code bytes", "C functions", "File bytes"), drawn)
    footer, height = notes(
        y,
        "Code bytes: accounted .text, including libraries and padding.",
        "C functions: object or linked matches, without whole-function assembly "
        f"({assembly:,}) and PROVEN.",
        "File bytes: equal at the same offset in the unmodified linker output.",
        "Stored verdicts and existing builds, not a fresh verification.",
    )
    return sheet(
        "Reconstruction status",
        date,
        "Three separate measures for each original file",
        head,
        [*body, *footer],
        height,
    )


def blocks(states: Sequence[str], left: float, top: float) -> list[str]:
    """Neighbours of one state share a dashed line; unmatched functions are drawn larger."""
    runs: dict[str, list[str]] = {}
    for row in range(0, len(states), MAP_COLUMNS):
        x, y = left, top + row // MAP_COLUMNS * PITCH + PITCH / 2
        for state, group in groupby(states[row : row + MAP_COLUMNS]):
            count = len(list(group))
            runs.setdefault(state, []).append(f"M{x:g} {y:g}h{count * PITCH - 1}")
            x += count * PITCH
    return [
        f'<path d="{"".join(lines)}" stroke="{MAP_STATES.get(state, UNMATCHED)[0]}" '
        + (
            f'stroke-width="{BLOCK}" stroke-dasharray="{BLOCK} {PITCH - BLOCK}"/>'
            if state in MAP_STATES
            else f'stroke-width="{BLOCK + 3}"/>'
        )
        # Unmatched blocks last: they cover the gaps around them.
        for state, lines in sorted(runs.items(), key=lambda item: item[0] not in MAP_STATES)
    ]


def function_map(
    editions: Mapping[str, Edition], functions: Mapping[str, Sequence[str]], date: str, head: str
) -> str:
    """One block per function in address order, one column per edition group."""
    present = {state for states in functions.values() for state in states}
    items = [entry for state, entry in MAP_STATES.items() if state in present]
    if present - MAP_STATES.keys():
        items.append(UNMATCHED)
    body = legend(118, items)
    groups = list(dict.fromkeys(edition.group for edition in editions.values()))
    width = MAP_COLUMNS * PITCH - 1
    lefts = [LEFT, RIGHT - width]
    body += [text(left, 158, group, "g") for left, group in zip(lefts, groups, strict=True)]
    members = [[name for name in editions if editions[name].group == group] for group in groups]
    y = 168
    for pair in zip(*members, strict=True):
        for left, name in zip(lefts, pair, strict=True):
            body += [
                text(left, y + 18, name, "b"),
                text(left + width, y + 18, f"{len(functions[name]):,} functions", "e"),
                *blocks(functions[name], left, y + 28),
            ]
        y += 28 + PITCH * max(-(-len(functions[name]) // MAP_COLUMNS) for name in pair) + 18
    footer, height = notes(y, "Block area counts functions, not bytes of code.")
    return sheet(
        "Function map",
        date,
        "One block per function, left to right in address order",
        head,
        [*body, *footer],
        height,
    )


def data_verification(
    editions: Mapping[str, Edition],
    cells: Mapping[str, tuple[Sequence[int], Sequence[int]]],
    date: str,
    head: str,
) -> str:
    """Draw the state of global data per target.

    Bytes come as (verified, drift, unchecked, untracked), records as
    (in place, content only, drift, unchecked).
    """
    drawn = {
        name: [
            (
                [Part(count, color) for count, color in zip(values, colors, strict=True)],
                sum(values),
                False,
            )
            for values, colors in (
                (in_bytes, (GOLD, SEAL, BLUE, SLATE)),
                (records, (GOLD, VIOLET, SEAL, BLUE)),
            )
        ]
        for name, (in_bytes, records) in cells.items()
    }
    items = [
        (color, label)
        for color, label, used in (
            (GOLD, "Verified", True),
            (VIOLET, "Content only", any(r[1] for _, r in cells.values())),
            (SEAL, "Differs", any(b[1] or r[2] for b, r in cells.values())),
            (BLUE, "Not checked", any(b[2] or r[3] for b, r in cells.values())),
            (SLATE, "Not catalogued", any(b[3] for b, _ in cells.values())),
        )
        if used
    ]
    body = legend(118, items)
    more, y = table(editions, ("Initialized bytes", "Records at their address"), drawn, 132)
    footer, height = notes(
        y,
        "Initialized bytes: .data and .rdata, without zero-filled data and copied imports.",
        "Records include zero-filled data and views. "
        "Content only: right bytes, address not confirmed.",
        "A verified content check does not say which source file owns the data.",
    )
    return sheet(
        "Data verification",
        date,
        "Global data compared with the original files",
        head,
        [*body, *more, *footer],
        height,
    )


def outstanding(
    editions: Mapping[str, Edition],
    work: Mapping[str, Mapping[str, int]],
    externs: Sequence[tuple[str, int]],
    date: str,
) -> str:
    """Open counts per target. A kind of work that no target has left becomes a note."""
    kinds = list(next(iter(work.values())))
    open_kinds = [kind for kind in kinds if any(counts[kind] for counts in work.values())]
    placed, body, y = rows(editions, 104, 50)
    pitch = min(110.0, (RIGHT - COLUMN) / max(len(open_kinds), 1))
    for i, kind in enumerate(open_kinds):
        x = RIGHT - pitch * (len(open_kinds) - 1 - i)
        words = kind.split(" ", 1)
        body += [
            text(x, 126 - 15 * (len(words) - 1 - line), word, "h e")
            for line, word in enumerate(words)
        ]
        for name, top in placed:
            count = work[name][kind]
            body.append(text(x, top + 18, f"{count:,}", "v e" if count else "e"))
    done = [kind.lower() for kind in kinds if kind not in open_kinds]
    if done:
        footer, y = notes(y, f"None left in any target: {', '.join(done)}.")
        body += footer
    body += [rule(y), text(LEFT, y + 30, "Extern declarations in src", "g")]
    for i, (label, count) in enumerate(externs):
        x = LEFT + 222 * i
        body += [text(x, y + 62, f"{count:,}", "v"), text(x, y + 82, label)]
    description = " ".join(
        f"{name}. " + ", ".join(f"{label}: {count:,}" for label, count in items) + "."
        for name, items in [
            *((name, counts.items()) for name, counts in work.items()),
            ("Extern declarations in src", externs),
        ]
    )
    return sheet(
        "Outstanding work",
        date,
        "Functions and data records left to finish in each original file",
        described("Outstanding work", description),
        body,
        y + 104,
    )


def naming(
    editions: Mapping[str, Edition],
    catalogue: Mapping[str, tuple[Sequence[int], Sequence[int]]],
    source: Sequence[tuple[str, tuple[int, int]]],
    date: str,
) -> str:
    """Catalogue names as (named, generated, unnamed); source variables as (named, placeholder)."""
    colors = (GOLD, BLUE, SLATE)

    def parts(values: Sequence[int]) -> list[Part]:
        return [Part(count, color) for count, color in zip(values, colors, strict=False)]

    drawn = {
        name: [(parts(values), sum(values), False) for values in pair]
        for name, pair in catalogue.items()
    }
    unnamed = any(values[2] for pair in catalogue.values() for values in pair)
    body = legend(
        118,
        [(GOLD, "Named"), (BLUE, "Placeholder or generated name")]
        + ([(SLATE, "No name")] if unnamed else []),
    )
    more, y = table(editions, ("Functions", "Data records"), drawn, 132)
    body += [*more, rule(y), text(LEFT, y + 30, "Variables in src", "g")]
    width = 208.0
    for i, (label, values) in enumerate(source):
        x = LEFT + (width + 20) * i
        body += [
            text(x, y + 56, label, "h"),
            *measure(x, y + 64, width, parts(values), sum(values)),
        ]
    kinds = ("named", "generated", "unnamed")
    description = " ".join(
        [
            f"{name}. {label}: "
            + ", ".join(f"{n:,} {kind}" for n, kind in zip(values, kinds, strict=True))
            + "."
            for name, pair in catalogue.items()
            for label, values in zip(("Functions", "Data"), pair, strict=True)
        ]
        + [
            f"{label} in src: {named:,} named, {other:,} placeholders."
            for label, (named, other) in source
        ]
    )
    return sheet(
        "Names",
        date,
        "How much of the catalogue and the source carries a real name",
        described("Names", description),
        body,
        y + 138,
    )


def atlas_button() -> str:
    """Draw the README's link to the atlas, with the mark from the atlas page."""
    label = "Open the state machine atlas"
    return (
        '<svg xmlns="http://www.w3.org/2000/svg" width="404" height="68" viewBox="0 0 404 68" '
        f'role="img" aria-labelledby="title">{style_sheet()}<title id="title">{label}</title>\n'
        f'<rect width="404" height="68" rx="10" fill="{GOLD}"/>'
        f'<rect x="5" y="5" width="394" height="58" rx="6" fill="none" stroke="{GROUND}"/>'
        f'<g transform="translate(18 12) scale(1.1)" fill="none" stroke="{GROUND}">'
        '<circle cx="20" cy="20" r="18" stroke-width="1.5"/>'
        '<circle cx="20" cy="20" r="14" stroke-width=".8" stroke-dasharray="2 2.4"/>'
        '<path d="M12 26V15l8-5 8 5v11M16 26v-6h8v6M20 10V6" stroke-width="1.6" '
        'stroke-linejoin="round"/></g>'
        f'<text x="76" y="43" class="g" style="font-size:24px;fill:{GROUND}">{label}</text></svg>\n'
    )
