"""The launcher's town as a 3D set, seen from across the river. Run by Blender, see README.md.

The camera maps the plane of the quay (y = 0) to the launcher's 1200 by 720 units, so that people, lamps, bells
and boats, which the launcher draws itself, meet the picture. `at` finds the point behind a point of the window.
"""

from __future__ import annotations

import math
import sys
from pathlib import Path

import numpy as np

sys.path.insert(0, str(Path(__file__).resolve().parent))

from kit import UP, Frame, Kit, fbm, hex_color, noise  # noqa: E402

FAR = 1800.0  # distance of the camera from the quay
EYE = 190.0  # its height above the water
WATER = 566.0
MID = 600.0
MARGIN = 14
WIDTH, HEIGHT = 1200 + 2 * MARGIN, 569

STONE, WARM_STONE = hex_color(0xC9B998), hex_color(0xD8C49C)
ASHLAR = hex_color(0xCFC4AC)
SLATE = hex_color(0x5E6B80)
TIMBERS = [hex_color(c) for c in (0x4A2E1D, 0x3B2618, 0x5A3A26, 0x2E211A, 0x64301F, 0x4F4338)]
PLASTERS = [
    hex_color(c)
    for c in (
        0xF3E8CF,
        0xEBD9AE,
        0xE7C795,
        0xF0DCC0,
        0xDDC3A0,
        0xE3B78E,
        0xDCE0D2,
        0xF6EFDF,
        0xC9D2C8,
        0xE8B9A0,
    )
]
ROOFS = [
    hex_color(c)
    for c in (
        0xA8553A,
        0x964632,
        0xB56C48,
        0x8A4634,
        0xA3614A,
        0x7E4C3C,
        0xB87B55,
        0x6F4236,
        0x9B6B50,
        0xAD5B3C,
    )
]
SHUTTERS = [hex_color(c) for c in (0x35604A, 0x7A2B22, 0x2F4F6E, 0x6B5230, 0x9A7B3C, 0x4B6A3C)]
FLOWERS = [hex_color(c) for c in (0xD8262C, 0xF0567A, 0xF6F0EA, 0xF2B33A, 0xB84AA8)]
CANDLE = np.array((1.0, 0.47, 0.13))
FRONT_N = np.array((0.0, -1.0, 0.0))
RIGHT = np.array((1.0, 0.0, 0.0))
BACK = np.array((0.0, 1.0, 0.0))

marks: dict[str, list[tuple[float, ...]]] = {}


def depth_scale(y: float | np.ndarray) -> float | np.ndarray:
    return (FAR + y) / FAR


def at(sx: float, sy: float, y: float) -> tuple[float, float, float]:
    k = float(depth_scale(y))
    return MID + (sx - MID) * k, y, EYE + (WATER - sy - EYE) * k


def seen_at(p: np.ndarray) -> tuple[float, float]:
    k = float(depth_scale(p[1]))
    return MID + (p[0] - MID) / k, WATER - (EYE + (p[2] - EYE) / k)


def mark(kit: Kit, name: str, u: float, y: float, z: float, *more: float) -> None:
    """Remembers where a point of a building appears in the window."""
    p = kit.world(np.array((u, y, z)))
    marks.setdefault(name, []).append((*seen_at(p), *more))


def flame(kit: Kit, p: np.ndarray, watt: float) -> None:
    """A light at a flame, for the renderer."""
    x, y, z = (float(v) for v in kit.world(np.asarray(p, float)))
    marks.setdefault("flame", []).append((x, y, z, watt))


def ridge(x: np.ndarray | float) -> np.ndarray:
    """The near hills. They rise under the castle and the windmill."""
    x = np.asarray(x, float)
    a, b, c = (x - 1142) / 84, (x - 668) / 60, (x - 250) / 170
    return (
        474
        - 74 * (noise(x / 210, 0, 23) * 0.75 + noise(x / 78, 0, 32) * 0.25)
        - 78 * np.exp(-a * a)
        - 74 * np.exp(-b * b)
        - 46 * np.exp(-c * c)
    )


def ground(x: np.ndarray | float) -> np.ndarray:
    """The town climbs to the church."""
    x = np.asarray(x, float)
    d, e = (x - 948) / 240, (x - 260) / 300
    return WATER - 30 - 62 * np.exp(-d * d) - 34 * np.exp(-e * e)


CHURCHYARD = (864.0, 1008.0, 138.0)  # left, right and front of the paved terrace below the church
COURT = (788.0, 866.0, 146.0)  # the same for the house of the council


def slope(sx: np.ndarray, y: np.ndarray) -> np.ndarray:
    """Height in the window of the ground at a depth."""
    rows = np.array((52.0, 80.0, 175.0, 330.0, 520.0, 700.0))
    lift = np.array((18.0, 20.0, 0.0, -14.0, -46.0, -60.0))
    g = ground(sx)
    s = np.interp(y, rows, lift)
    near = np.clip((y - 60) / 115, 0, 1)
    near = near * near * (3 - 2 * near)
    out = (WATER - 18) * (1 - near) + (g + s) * near
    # A cutting for the steps that climb from the quay
    way = np.clip((26 - np.abs(sx - 936)) / 3, 0, 1)
    out = out + 14 * way * np.clip((84 - y) / 30, 0, 1)
    for (left, right, front), level in ((COURT, 499.0), (CHURCHYARD, 482.0)):
        flat = (
            np.clip((sx - left + 3) / 4, 0, 1)
            * np.clip((right + 3 - sx) / 4, 0, 1)
            * np.clip((y - front) / 2, 0, 1)
            * np.clip((212 - y) / 14, 0, 1)
        )
        out = out * (1 - flat) + (level - (y - front) * 0.09) * flat
    return out


# ---- Parts of houses ----


def window(
    kit: Kit,
    f: Frame,
    u: float,
    z: float,
    w: float,
    h: float,
    frame: np.ndarray,
    *,
    lit: float | None = None,
    shutter: np.ndarray | None = None,
    flowers: bool = False,
    d: float = 0.0,
) -> None:
    rng = kit.rng
    burns = rng.random() < 0.24 if lit is None else rng.random() < lit
    power = 0.25 * 4.0 ** float(rng.random()) if burns else 0.0
    glow = CANDLE * np.array((1, rng.uniform(0.85, 1.2), rng.uniform(0.7, 1.5)))
    for a, b, part in (
        (0.0, 0.34, 1.0),
        (0.34, 0.68, 0.72),
        (0.68, 1.0, 0.34),
    ):  # candles stand low in a room
        kit.quad(
            "glass",
            f.at(
                np.array((u, u + w, u + w, u)), z + h * np.array((a, a, b, b)), np.full(4, d + 0.12)
            ),
            np.append(glow, power * part),
        )
    t = 0.62
    for a, b, c, e in (
        (u - t, u + w + t, z - t, z),
        (u - t, u + w + t, z + h, z + h + t),
        (u - t, u, z, z + h),
        (u + w, u + w + t, z, z + h),
    ):
        kit.box(
            f, "timber", (a, b), (c, e), (d, d + 0.95), frame, "u" if b - a > e - c else "z", 0.12
        )
    kit.box(
        f, "timber", (u + w / 2 - 0.2, u + w / 2 + 0.2), (z, z + h), (d, d + 0.5), frame, "z", 0.05
    )
    if h > 6:
        kit.box(
            f,
            "timber",
            (u, u + w),
            (z + h * 0.62, z + h * 0.62 + 0.36),
            (d, d + 0.5),
            frame,
            "u",
            0.05,
        )
    kit.box(f, "timber", (u - 1.0, u + w + 1.0), (z - 1.3, z - 0.5), (d, d + 1.7), frame, "u", 0.15)
    if shutter is not None:
        for side in (-1, 1):
            x = u - t - w * 0.5 if side < 0 else u + w + t
            swing = rng.uniform(0, 0.6)
            kit.box(
                f,
                "planks",
                (x, x + w * 0.5),
                (z - 0.2, z + h + 0.2),
                (d + 0.2 + swing, d + 0.65 + swing),
                kit.shade(shutter, 0.2),
                "z",
                0.08,
            )
            for y in (0.2, 0.78):
                kit.box(
                    f,
                    "iron",
                    (x, x + w * 0.5),
                    (z + h * y, z + h * y + 0.3),
                    (d + 0.6 + swing, d + 0.8 + swing),
                    hex_color(0x2A2624),
                    "u",
                    0.03,
                )
    if flowers:
        kit.box(
            f,
            "planks",
            (u - 0.8, u + w + 0.8),
            (z - 2.2, z - 0.8),
            (d + 0.9, d + 2.5),
            TIMBERS[2],
            "u",
            0.1,
        )
        m = int(w * 7)
        p = f.at(
            rng.uniform(u - 0.9, u + w + 0.9, m),
            rng.uniform(z - 1.6, z + 0.9, m),
            rng.uniform(d + 0.8, d + 2.9, m),
        )
        kit.leaves("leaf", p, np.tile(f.n + UP * 0.6, (m, 1)), 0.55, hex_color(0x4C7A34))
        m = int(w * 4)
        p = f.at(
            rng.uniform(u - 0.8, u + w + 0.8, m),
            rng.uniform(z - 1.2, z + 1.2, m),
            rng.uniform(d + 1.2, d + 3.0, m),
        )
        kit.blob("paint", p, rng.uniform(0.26, 0.46, m), FLOWERS[int(rng.integers(5))])
    if not burns:
        c = f.at(u + w / 2, z + h / 2, d + 0.4)
        mark(
            kit,
            "lamp",
            float(c[0]),
            float(c[1]),
            float(c[2]),
            w * kit.scale / float(depth_scale(kit.world(c)[1])),
            h * kit.scale / float(depth_scale(kit.world(c)[1])),
            kit.world(c)[1],
        )


def door(
    kit: Kit,
    f: Frame,
    u: float,
    w: float,
    h: float,
    stone: np.ndarray,
    color: np.ndarray,
    d: float = 0.0,
) -> None:
    hole = (u, 0.0, u + w, h)
    curve = kit.arch(f, "stone", hole, stone, False, 0.4, d + 0.5)
    kit.molding(f, "stone", curve + np.array((0, 0.3)), 1.2, (d, d + 1.1), stone)
    for x in (u - 0.7, u + w - 0.3):
        kit.box(f, "stone", (x, x + 1.0), (0, h - w / 2), (d, d + 1.1), stone, "z", 0.15)
    boards = max(3, int(w / 1.4))
    for i in range(boards):
        kit.box(
            f,
            "planks",
            (u + w * i / boards, u + w * (i + 1) / boards - 0.06),
            (0, h),
            (d, d + 0.35),
            kit.shade(color, 0.2),
            "z",
            0.07,
        )
    for z in (h * 0.22, h * 0.6):
        kit.box(
            f,
            "iron",
            (u + 0.3, u + w * 0.85),
            (z, z + 0.4),
            (d + 0.3, d + 0.55),
            hex_color(0x1F1C1B),
            "u",
            0.05,
        )
    kit.box(f, "stone", (u - 1.2, u + w + 1.2), (-1.0, 0.5), (d, d + 3.0), stone, "u", 0.2)
    if kit.rng.random() < 0.5:
        c = f.at(u + w + 1.9, h - 2.4, d + 2.2)
        kit.rod(
            tuple(f.at(u + w + 1.9, h + 0.4, d)),
            tuple(c + UP * 2.4),
            0.4,
            "iron",
            hex_color(0x2A2624),
        )
        kit.blob("glass", c[None], np.array(((0.75, 0.75, 1.0),)), CANDLE * 1.5)
        kit.turned("iron", tuple(c + UP * 0.9), [(1.1, 0), (0.2, 0.9)], hex_color(0x2A2624), 8)
        flame(kit, c - f.n * -1.6, 9000)


def storey(
    kit: Kit,
    f: Frame,
    w: float,
    z: float,
    h: float,
    wall: np.ndarray,
    wood: np.ndarray,
    frame: np.ndarray,
    style: int,
    shutter: np.ndarray | None,
    *,
    open_: bool = True,
    flowers: bool = False,
) -> None:
    """One storey of timber framing: sill, posts, rails, braces, and windows between the posts."""
    rng = kit.rng
    plaster = "old_plaster" if style % 4 == 3 else "plaster"
    kit.wall(f, plaster, (0, w), (z, z + h), wall)
    if style % 12 in (5, 10):  # limewashed: the frame is hidden, openings are few
        kit.box(f, "timber", (-0.3, w + 0.3), (z, z + 1.3), (-0.6, 0.7), kit.shade(wood), "u")
        m = max(1, int(w / 13))
        for i in range(m):
            u = w * (i + 0.5) / m + float(rng.uniform(-1.4, 1.4))
            if open_ and rng.random() < 0.85:
                window(
                    kit,
                    f,
                    u - 2.4,
                    z + h * 0.36,
                    4.8,
                    h * 0.42,
                    frame,
                    shutter=shutter if rng.random() < 0.5 else None,
                )
        return
    t, out = 1.55, (-0.6, 0.55)
    kit.box(f, "timber", (-0.3, w + 0.3), (z, z + t), (out[0], out[1] + 0.35), kit.shade(wood), "u")
    kit.box(
        f,
        "timber",
        (-0.3, w + 0.3),
        (z + h - t, z + h),
        (out[0], out[1] + 0.15),
        kit.shade(wood),
        "u",
    )
    bays = max(2, int(round(w / 9.5)))
    step = (w - t) / bays
    rail = z + h * 0.42
    for i in range(bays + 1):
        kit.box(
            f,
            "timber",
            (step * i, step * i + t),
            (z + t, z + h - t),
            out,
            kit.shade(wood, 0.16),
            "z",
        )
    glazed = (
        [i for i in range(bays) if i not in (0, bays - 1)]
        if bays > 3
        else ([0, 1] if bays == 2 else [1])
    )
    if bays > 4:
        glazed = [i for i in range(bays) if i % 2 == 1] if style & 1 else glazed
    for i in range(bays):
        u0, u1 = step * i + t, step * (i + 1)
        kit.box(
            f,
            "timber",
            (u0 - 0.2, u1 + 0.2),
            (rail, rail + t * 0.85),
            (out[0], out[1] - 0.12),
            kit.shade(wood),
            "u",
        )
        if open_ and i in glazed:
            pad = 0.9
            window(
                kit,
                f,
                u0 + pad,
                rail + t + 0.4,
                u1 - u0 - 2 * pad,
                z + h - t - rail - t - 1.4,
                frame,
                shutter=shutter if rng.random() < 0.85 else None,
                flowers=flowers and rng.random() < 0.6,
                d=0.1,
            )
            if style % 3 == 0:
                kit.bar(
                    f,
                    "timber",
                    (u0, z + t),
                    (u1, rail),
                    t * 0.72,
                    (-0.4, out[1] - 0.2),
                    kit.shade(wood),
                )
                kit.bar(
                    f,
                    "timber",
                    (u0, rail),
                    (u1, z + t),
                    t * 0.72,
                    (-0.4, out[1] - 0.24),
                    kit.shade(wood),
                )
            elif style % 3 == 1:
                kit.bar(
                    f,
                    "timber",
                    (u0, z + t),
                    ((u0 + u1) / 2, rail),
                    t * 0.66,
                    (-0.4, out[1] - 0.2),
                    kit.shade(wood),
                )
                kit.bar(
                    f,
                    "timber",
                    ((u0 + u1) / 2, rail),
                    (u1, z + t),
                    t * 0.66,
                    (-0.4, out[1] - 0.2),
                    kit.shade(wood),
                )
        else:
            outer = i < bays / 2
            foot, head = (u0, u1) if not outer else (u1, u0)
            kit.bar(
                f,
                "timber",
                (foot, z + h - t),
                (head, z + t),
                t * 0.8,
                (-0.4, out[1] - 0.2),
                kit.shade(wood),
            )
            if style % 2 == 0:
                kit.bar(
                    f,
                    "timber",
                    (head, z + h - t),
                    ((foot + head) / 2, rail + t),
                    t * 0.66,
                    (-0.4, out[1] - 0.3),
                    kit.shade(wood),
                )


def joists(kit: Kit, f: Frame, w: float, z: float, out: float, wood: np.ndarray) -> None:
    """Beam ends that carry the storey above."""
    m = max(4, int(w / 3.6))
    for i in range(m):
        u = (w - 1.2) * i / (m - 1)
        kit.box(
            f,
            "timber",
            (u, u + 1.2),
            (z - 1.3, z),
            (-0.5, out + 0.5),
            kit.shade(wood, 0.2),
            "d",
            0.14,
        )


def chimney(kit: Kit, x: float, y: float, z: float, h: float, smokes: bool) -> None:
    f = Frame(np.array((x - 2.2, y - 1.8, z)), RIGHT, FRONT_N)
    brick = hex_color(0xA5674A)
    kit.box(f, "brick", (0, 4.4), (-10, h), (-3.6, 0), brick, "z", 0.15)
    kit.box(f, "brick", (-0.5, 4.9), (h - 2.6, h - 1.6), (-4.1, 0.5), brick * 0.85, "u", 0.15)
    kit.box(f, "brick", (-0.7, 5.1), (h, h + 0.9), (-4.3, 0.7), brick * 0.8, "u", 0.15)
    for i in range(2):
        kit.turned(
            "clay",
            (x - 1.1 + i * 2.2, y, z + h + 0.9),
            [(0.8, 0), (0.65, 2.2), (0.8, 2.4), (0.5, 2.4), (0.4, 0.4)],
            ROOFS[i],
            10,
        )
    if smokes:
        mark(kit, "smoke", x, y, z + h + 3, float(kit.world(np.array((x, y, z)))[1]))


def gable_house(kit: Kit, w: float, d: float, floors: int, *, smokes: bool = False) -> float:
    """The gable looks at the river. Local origin: left front corner on the ground."""
    rng = kit.rng
    wall = PLASTERS[int(rng.integers(len(PLASTERS)))]
    wood = TIMBERS[int(rng.integers(len(TIMBERS)))]
    roof = ROOFS[int(rng.integers(len(ROOFS)))]
    frame = hex_color(0xD9C7A4) if rng.random() < 0.4 else wood * 0.8
    shutter = SHUTTERS[int(rng.integers(len(SHUTTERS)))]
    style = int(rng.integers(12))
    h0 = float(rng.uniform(16, 19))
    front = Frame(np.zeros(3), RIGHT, FRONT_N)
    left = Frame(np.array((0, d, 0.0)), -BACK, -RIGHT)
    right = Frame(np.array((w, 0, 0.0)), BACK, RIGHT)
    base = WARM_STONE * rng.uniform(0.75, 1.0)
    for f, length in ((front, w), (left, d), (right, d)):
        kit.wall(f, "stone", (0, length), (-26, h0), base)
    kit.box(front, "stone", (-0.6, w + 0.6), (-26, 1.6), (-1, 0.8), base * 0.9, "u", 0.3)
    dw = 7.0
    du = float(rng.uniform(3, w * 0.35))
    door(kit, front, du, dw, 12.5, STONE, SHUTTERS[int(rng.integers(len(SHUTTERS)))] * 0.8)
    rest = w - du - dw - 5
    if rest > 8:
        window(kit, front, du + dw + 4, 5, rest - 1.5, 7, wood, lit=0.55, shutter=shutter)
    z, grow = h0, 0.0
    for _ in range(1, floors):
        h = float(rng.uniform(15.5, 18))
        out = 1.5
        joists(kit, Frame(np.array((-grow, -grow, 0)), RIGHT, FRONT_N), w + 2 * grow, z, out, wood)
        grow += out
        f = Frame(np.array((-grow, -grow, 0)), RIGHT, FRONT_N)
        storey(
            kit,
            f,
            w + 2 * grow,
            z,
            h,
            wall,
            wood,
            frame,
            style,
            shutter,
            flowers=rng.random() < 0.13,
        )
        for g in (
            Frame(np.array((-grow, d, 0.0)), -BACK, -RIGHT),
            Frame(np.array((w + grow, -grow, 0.0)), BACK, RIGHT),
        ):
            storey(kit, g, d + grow, z, h, wall, wood, frame, style + 1, None)
        z += h
    # The gable
    span = w + 2 * grow
    half = span / 2
    pitch = math.radians(float(rng.uniform(51, 58)))
    rise = half * math.tan(pitch)
    f = Frame(np.array((-grow, -grow - 0.8, 0)), RIGHT, FRONT_N)
    joists(kit, Frame(np.array((-grow, -grow, 0)), RIGHT, FRONT_N), span, z, 0.8, wood)
    tri = np.array(((0, z), (span, z), (half, z + rise)))
    kit.quad("plaster", f.at(tri[:, 0], tri[:, 1], np.zeros(3)), wall, tri)
    t = 1.5
    kit.box(f, "timber", (0, span), (z, z + t), (-0.5, 0.9), kit.shade(wood), "u")
    level = z + t
    k = 0
    while level + 12 < z + rise:
        inset = (level - z) / math.tan(pitch)
        wide = span - 2 * inset
        tall = min(14.0, z + rise - level)
        bays = max(2, int(wide / 8.5))
        step = (wide - 6) / bays
        for i in range(bays + 1):
            u = inset + 3 + step * i
            top = min(level + tall, z + (min(u, span - u) - 1) * math.tan(pitch))
            kit.box(
                f, "timber", (u - t / 2, u + t / 2), (level, top), (-0.4, 0.5), kit.shade(wood), "z"
            )
        if wide > 17:
            m = 1 if bays % 2 else 2
            for i in range(m):
                c = half + (i - (m - 1) / 2) * step
                window(
                    kit,
                    f,
                    c - step / 2 + 1.5,
                    level + 4.2,
                    step - 3,
                    6.2,
                    frame,
                    lit=0.07,
                    shutter=shutter if k == 0 and rng.random() < 0.6 else None,
                    d=0.1,
                )
                kit.box(
                    f,
                    "timber",
                    (c - step / 2, c + step / 2),
                    (level + 2, level + 3.2),
                    (-0.4, 0.4),
                    wood,
                    "u",
                )
            for side in (-1, 1):
                edge = half + side * (m * step / 2 + 0.6)
                kit.bar(
                    f,
                    "timber",
                    (edge, level),
                    (edge + side * min(6.5, wide / 2 - m * step / 2 - 4), level + 8),
                    t * 0.8,
                    (-0.4, 0.35),
                    kit.shade(wood),
                )
        level += tall
        inset = (level - z) / math.tan(pitch)
        if span - 2 * inset > 4:
            kit.box(
                f,
                "timber",
                (inset, span - inset),
                (level - t / 2, level + t / 2),
                (-0.5, 0.7),
                kit.shade(wood),
                "u",
            )
        k += 1
    # A hoist under the tip.
    top = z + rise
    if rng.random() < 0.5:
        kit.box(f, "timber", (half - 0.8, half + 0.8), (top - 6.4, top - 4.8), (-2, 5.5), wood, "d")
        kit.box(
            f,
            "iron",
            (half - 0.12, half + 0.12),
            (top - 11, top - 6.4),
            (4.4, 4.64),
            hex_color(0x4A3A28),
            "z",
            0.02,
        )
    # Roof
    over, eave = 3.2, 3.0
    run = (half + eave) / math.cos(pitch)
    y0, y1 = -grow - over, d + 1
    zf = z - eave * math.tan(pitch)
    for side in (-1, 1):
        o = np.array((half - grow + side * (half + eave), y0 if side > 0 else y1, zf))
        u = BACK * side
        v = np.array((-side * math.cos(pitch), 0, math.sin(pitch)))
        corners = (
            np.array((o, o + u * (y1 - y0), o + u * (y1 - y0) + v * run, o + v * run)) - UP * 0.3
        )
        kit.quad("planks", corners, wood * 0.7)
        kit.tiles("clay", o, u, v, y1 - y0, run, roof)
        # Barge boards along the gable.
        kit.rod(
            (o[0], y0, zf - 0.6),
            (half - grow, y0, zf + run * math.sin(pitch) - 0.4),
            1.5,
            "timber",
            wood,
        )
        for i in range(3):
            q = (i + 0.7) / 3.4
            p = np.array((o[0], y0 + over, zf - 1.4)) + v * run * q
            kit.rod(tuple(p), tuple(p - np.array((0, over, 0))), 1.0, "timber", wood)
    tip = np.array((half - grow, y0 - 0.3, zf + run * math.sin(pitch) + 0.1))
    kit.ridge("clay", tip, tip + BACK * (y1 - y0), 1.5, roof * 0.9)
    if rng.random() < 0.7:
        chimney(
            kit,
            half - grow + float(rng.choice((-1, 1))) * half * 0.35,
            float(rng.uniform(d * 0.35, d * 0.7)),
            top - half * 0.3 * math.tan(pitch),
            13,
            smokes,
        )
    return top


def eaves_house(kit: Kit, w: float, d: float, floors: int, *, smokes: bool = False) -> float:
    """The roof slopes towards the river, with dormers."""
    rng = kit.rng
    wall = PLASTERS[int(rng.integers(len(PLASTERS)))]
    wood = TIMBERS[int(rng.integers(len(TIMBERS)))]
    roof = ROOFS[int(rng.integers(len(ROOFS)))]
    frame = hex_color(0xD9C7A4) if rng.random() < 0.4 else wood * 0.8
    shutter = SHUTTERS[int(rng.integers(len(SHUTTERS)))]
    style = int(rng.integers(12))
    h0 = float(rng.uniform(15, 18))
    base = WARM_STONE * rng.uniform(0.75, 1.0)
    front = Frame(np.zeros(3), RIGHT, FRONT_N)
    for f, length in (
        (front, w),
        (Frame(np.array((0, d, 0.0)), -BACK, -RIGHT), d),
        (Frame(np.array((w, 0, 0.0)), BACK, RIGHT), d),
    ):
        kit.wall(
            f,
            "stone" if floors > 1 else "plaster",
            (0, length),
            (-26, h0),
            base if floors > 1 else wall,
        )
    kit.box(front, "stone", (-0.6, w + 0.6), (-26, 1.6), (-1, 0.8), base * 0.9, "u", 0.3)
    slots = max(3, int(w / 11))
    step = w / slots
    gate = int(rng.integers(slots))
    for i in range(slots):
        u = step * i + step / 2
        if i == gate:
            door(
                kit,
                front,
                u - 3.8,
                7.6,
                12.6,
                STONE,
                SHUTTERS[int(rng.integers(len(SHUTTERS)))] * 0.8,
            )
        else:
            window(kit, front, u - 3, 5.2, 6, 6.6, wood, lit=0.42, shutter=shutter)
    z, grow = h0, 0.0
    for _ in range(1, floors):
        h = float(rng.uniform(15, 17.5))
        joists(kit, Frame(np.array((-grow, -grow, 0)), RIGHT, FRONT_N), w + 2 * grow, z, 1.5, wood)
        grow += 1.5
        storey(
            kit,
            Frame(np.array((-grow, -grow, 0)), RIGHT, FRONT_N),
            w + 2 * grow,
            z,
            h,
            wall,
            wood,
            frame,
            style,
            shutter,
            flowers=rng.random() < 0.15,
        )
        for g in (
            Frame(np.array((-grow, d, 0.0)), -BACK, -RIGHT),
            Frame(np.array((w + grow, -grow, 0.0)), BACK, RIGHT),
        ):
            storey(kit, g, d + grow, z, h, wall, wood, frame, style, None)
        z += h
    deep = d + grow
    pitch = math.radians(float(rng.uniform(49, 55)))
    rise = deep / 2 * math.tan(pitch)
    y0 = -grow
    for x, way in ((-grow, -1), (w + grow, 1)):
        tri = np.array(((x, y0, z), (x, y0 + deep, z), (x, y0 + deep / 2, z + rise)))
        kit.quad("plaster", tri, wall)
        kit.rod(
            (x + way * 0.5, y0, z), (x + way * 0.5, y0 + deep / 2, z + rise), 1.5, "timber", wood
        )
        kit.rod(
            (x + way * 0.5, y0 + deep, z),
            (x + way * 0.5, y0 + deep / 2, z + rise),
            1.5,
            "timber",
            wood,
        )
    eave, verge = 3.4, 2.6
    run = (deep / 2 + eave) / math.cos(pitch)
    zf = z - eave * math.tan(pitch)
    x0, long = -grow - verge, w + 2 * (grow + verge)
    for side in (-1, 1):
        o = (
            np.array((x0, y0 - eave, zf))
            if side < 0
            else np.array((x0 + long, y0 + deep + eave, zf))
        )
        u = RIGHT * -side
        v = np.array((0, -side * math.cos(pitch), math.sin(pitch)))
        kit.quad(
            "planks",
            np.array((o, o + u * long, o + u * long + v * run, o + v * run)) - UP * 0.3,
            wood * 0.7,
        )
        kit.tiles("clay", o, u, v, long, run, roof)
    kit.box(
        Frame(np.array((x0, y0 - eave + 0.4, zf)), RIGHT, FRONT_N),
        "timber",
        (0, long),
        (-0.9, 0.2),
        (-0.6, 0.5),
        wood,
        "u",
    )
    tip = np.array((x0, y0 + deep / 2, z + rise + 0.2))
    kit.ridge("clay", tip, tip + RIGHT * long, 1.5, roof * 0.9)
    # Dormers
    kind = float(rng.random())
    count = 0 if kind < 0.35 else 1 if kind < 0.55 else max(1, int(w / 24))
    if kind < 0.35:
        for _ in range(2):  # only slits that let the attic breathe
            c, q = float(rng.uniform(8, w - 8)), float(rng.uniform(0.3, 0.62))
            p = np.array((c - 2.6, y0 + deep / 2 * q - 1.1, z + rise * q + 0.2))
            kit.rod(tuple(p), tuple(p + RIGHT * 5.2), 1.7, "clay", roof * 0.7)
            kit.quad(
                "planks",
                np.array(
                    (
                        p + (0.4, -0.95, -0.7),
                        p + (4.8, -0.95, -0.7),
                        p + (4.8, -0.95, 0.5),
                        p + (0.4, -0.95, 0.5),
                    )
                ),
                TIMBERS[1] * 0.2,
            )
    for i in range(count):
        c = w * (i + 0.5) / count + float(rng.uniform(-1.5, 1.5))
        dz = z + rise * 0.16
        dy = y0 + (dz - z) / math.tan(pitch) - 1.2
        dw, dh = 8.4, 7.4
        f = Frame(np.array((c - dw / 2, dy, dz)), RIGHT, FRONT_N)
        kit.box(f, "plaster", (0, dw), (0, dh), (-14, 0), wall, "u", 0.1)
        for u in (0, dw - 1.1):
            kit.box(f, "timber", (u, u + 1.1), (0, dh), (-1, 0.5), wood, "z", 0.12)
        kit.box(f, "timber", (0, dw), (0, 1.1), (-1, 0.7), wood, "u", 0.12)
        window(kit, f, 2.0, 1.9, dw - 4.0, dh - 3.2, frame, lit=0.07)
        slant = math.radians(47)
        reach = dw / 2 + 1.7
        run2 = reach / math.cos(slant)
        peak = dh + (dw / 2) * math.tan(slant)
        tri = np.array(((0, dh), (dw, dh), (dw / 2, peak)))
        kit.quad("plaster", f.at(tri[:, 0], tri[:, 1], np.zeros(3)), wall, tri)
        long2 = 1.8 + (dh + reach * math.tan(slant)) / math.tan(pitch) + 2
        for side in (-1, 1):
            o = np.array(
                (
                    c + side * reach,
                    dy - 1.8 if side > 0 else dy - 1.8 + long2,
                    dz + dh - 1.7 * math.tan(slant),
                )
            )
            v = np.array((-side * math.cos(slant), 0, math.sin(slant)))
            kit.quad(
                "planks",
                np.array(
                    (o, o + BACK * side * long2, o + BACK * side * long2 + v * run2, o + v * run2)
                )
                - UP * 0.25,
                wood * 0.7,
            )
            kit.tiles("clay", o, BACK * side, v, long2, run2, roof)
            kit.rod(
                (o[0], dy - 1.8, o[2] - 0.4),
                (c, dy - 1.8, o[2] + run2 * math.sin(slant) - 0.3),
                1.0,
                "timber",
                wood,
            )
        p = np.array((c, dy - 2.0, dz + peak + 0.2))
        kit.ridge("clay", p, p + BACK * long2, 1.1, roof * 0.9)
    if rng.random() < 0.85:
        chimney(kit, w * float(rng.uniform(0.2, 0.8)), y0 + deep / 2 + 3, z + rise - 4, 13, smokes)
    return z + rise


# ---- Stone buildings ----


def merlons(
    kit: Kit,
    f: Frame,
    w: float,
    z: float,
    size: float,
    mat: str,
    tint: np.ndarray,
    thick: float = 3.0,
) -> None:
    n = max(2, int(w / (size * 1.75)))
    step = (w - size) / (n - 1)
    for i in range(n):
        u = step * i
        kit.box(
            f,
            mat,
            (u, u + size),
            (z, z + size * 1.25),
            (-thick, 0),
            kit.shade(tint, 0.1),
            "u",
            0.18,
        )
        kit.box(
            f,
            mat,
            (u - 0.3, u + size + 0.3),
            (z + size * 1.25, z + size * 1.25 + 0.8),
            (-thick - 0.3, 0.3),
            kit.shade(tint * 1.05),
            "u",
            0.2,
        )


def corbels(kit: Kit, f: Frame, w: float, z: float, out: float, mat: str, tint: np.ndarray) -> None:
    n = max(3, int(w / 4.2))
    step = (w - 1.6) / (n - 1)
    for i in range(n):
        u = step * i
        kit.box(f, mat, (u, u + 1.6), (z - 2, z), (-0.5, out), kit.shade(tint), "u", 0.2)
        kit.box(f, mat, (u, u + 1.6), (z - 4, z - 2), (-0.5, out * 0.55), kit.shade(tint), "u", 0.2)
        if i < n - 1:
            kit.arch(f, mat, (u + 1.6, z - 1.8, u + step, z), tint, False, out, out)


def lancet(
    kit: Kit,
    f: Frame,
    u: float,
    z: float,
    w: float,
    h: float,
    mat: str,
    tint: np.ndarray,
    *,
    glass: str = "stained",
    lit: float = 1.0,
    color: np.ndarray | None = None,
    mullions: int = 1,
    deep: float = 1.8,
) -> None:
    """The stone inside a pointed opening of a wall: arch, molding, tracery and glass. The wall needs a hole there."""
    curve = kit.arch(f, mat, (u, z, u + w, z + h), tint, True, deep)
    kit.molding(
        f, mat, np.concatenate(([[u, z]], curve, [[u + w, z]])), 0.9, (-0.3, 0.7), tint * 1.05
    )
    if glass:
        cobalt, ruby, amber, white, green = (
            np.array(c)
            for c in (
                (0.05, 0.13, 0.62),
                (0.72, 0.03, 0.03),
                (1.0, 0.42, 0.06),
                (0.75, 0.62, 0.40),
                (0.05, 0.34, 0.12),
            )
        )
        lights = mullions + 1
        across = 5
        cells = max(4, int(h / 1.5))
        design = marks.setdefault("design", [])
        kind = len(design) % 3
        design.append((0.0,))
        if color is None and kind == 1:
            lit *= 0.35  # every third bay stays dark
        for i in range(cells):
            for j in range(lights * across):
                c = color
                k = j % across
                if c is not None:  # leaded panes, uneven as blown glass is
                    c = c * (0.62 + 0.75 * float(kit.rng.random())) * (1.0 - 0.6 * i / cells)
                elif kind == 0:  # ruby medallions between borders of amber and white
                    away = abs((i % 7) - 3) + abs(k - 2) * 1.6
                    if k in (0, across - 1):
                        c = (amber if i % 3 == 0 else ruby if i % 3 == 1 else white) * 0.8
                    else:
                        c = (
                            ruby
                            if away < 1.7
                            else (
                                amber if away < 2.7 else green * 0.8 if (i + k) % 5 == 0 else cobalt
                            )
                        )
                elif kind == 1:  # a deep blue field with single stars
                    c = amber if (i * 3 + k) % 11 == 0 else cobalt * (0.7 + 0.5 * ((i + k) % 2))
                else:  # a saint: head, robe and pedestal under a canopy
                    t, q = i / cells, abs(k - 2)
                    c = cobalt * 0.8
                    if t < 0.16 or t > 0.84:
                        c = white if (i + k) % 2 else amber * 0.8
                    elif t < 0.6 and q < 2:
                        c = (
                            (ruby if j // across % 2 else green * 1.3)
                            if q < 1 or t < 0.45
                            else amber * 0.7
                        )
                    elif t < 0.7 and q < 1:
                        c = white * 1.2
                    elif t < 0.74 and q < 2:
                        c = amber
                if color is None:
                    c = c * (0.8 + 0.4 * ((i * 7 + j * 5) % 4) / 3)
                a, b = u + w * j / (lights * across), u + w * (j + 1) / (lights * across)
                p, q = z + h * i / cells, z + h * (i + 1) / cells
                edge = 0.09
                kit.quad(
                    "iron",
                    f.at(np.array((a, b, b, a)), np.array((p, p, q, q)), np.full(4, -deep + 0.06)),
                    hex_color(0x15130F),
                )
                kit.quad(
                    glass,
                    f.at(
                        np.array((a + edge, b - edge, b - edge, a + edge)),
                        np.array((p + edge, p + edge, q - edge, q - edge)),
                        np.full(4, -deep + 0.1),
                    ),
                    np.append(c, lit * (0.55 + 0.45 * math.sin((i + 0.5) / cells * math.pi))),
                )
    spring = z + h - w * 0.8
    for j in range(1, mullions + 1):
        x = u + w * j / (mullions + 1)
        kit.box(
            f,
            mat,
            (x - 0.32, x + 0.32),
            (z, spring + w * 0.25),
            (-deep, -deep + 1.0),
            tint,
            "z",
            0.1,
        )
    if mullions:
        a = np.linspace(0, 2 * math.pi, 13)
        r = w * 0.2
        ring = np.stack((u + w / 2 + r * np.cos(a), spring + w * 0.36 + r * np.sin(a)), -1)
        kit.molding(f, mat, ring, 0.55, (-deep, -deep + 0.9), tint)


def pinnacle(
    kit: Kit, x: float, y: float, z: float, w: float, h: float, mat: str, tint: np.ndarray
) -> None:
    f = Frame(np.array((x - w / 2, y - w / 2, z)), RIGHT, FRONT_N)
    kit.box(f, mat, (0, w), (0, h * 0.42), (-w, 0), tint, "z", 0.2)
    for a in range(4):
        c, s = math.cos(a * math.pi / 2), math.sin(a * math.pi / 2)
        g = Frame(
            np.array((x, y, z)) + np.array((c, s, 0)) * w * 0.5,
            np.array((-s, c, 0.0)),
            np.array((c, s, 0.0)),
        )
        tri = np.array(((-w * 0.6, h * 0.34), (w * 0.6, h * 0.34), (0, h * 0.34 + w * 1.1)))
        kit.quad(mat, g.at(tri[:, 0], tri[:, 1], np.full(3, 0.35)), tint * 1.05)
    kit.turned(
        mat,
        (x, y, z + h * 0.42),
        [(w * 0.58, 0), (w * 0.1, h * 0.5), (0.02, h * 0.56)],
        tint,
        8,
        False,
    )
    m = 5
    for i in range(m):
        t = (i + 0.4) / m
        r = w * 0.58 * (1 - t) + 0.25
        a = np.arange(4) * math.pi / 2 + math.pi / 4
        kit.blob(
            mat,
            np.stack(
                (x + r * np.cos(a), y + r * np.sin(a), np.full(4, z + h * (0.42 + 0.5 * t))), -1
            ),
            np.full(4, 0.34),
            tint,
        )
    kit.blob(mat, np.array(((x, y, z + h),)), np.array((0.55,)), tint)


def spire(kit: Kit, x: float, y: float, z: float, w: float, h: float, tint: np.ndarray) -> None:
    """An octagonal spire of slate with a gilded cross."""
    r = w / 2 / math.cos(math.pi / 8)
    a = np.arange(8) * math.pi / 4 + math.pi / 8
    foot = np.stack((x + r * np.cos(a), y + r * np.sin(a), np.full(8, z)), -1)
    tip = np.array((x, y, z + h))
    for i in range(8):
        p, q = foot[i], foot[(i + 1) % 8]
        side = q - p
        width = float(np.linalg.norm(side))
        u = side / width
        up = tip - (p + q) / 2
        run = float(np.linalg.norm(up))
        kit.quad("slate", np.array((p, q, tip)), tint * 0.6)
        kit.tiles(
            "slate",
            p,
            u,
            up / run,
            width,
            run,
            tint,
            (1.7, 2.2),
            (0, width / 2),
            (0, width / 2),
            0.2,
            0.16,
            0.0,
        )
        kit.rod(tuple(p), tuple(tip), 0.6, "slate", tint * 0.8)
    # Small windows in the spire.
    for i in (5, 6):
        m = (foot[i] + foot[(i + 1) % 8]) / 2
        base = m + (tip - m) * 0.16
        f = Frame(base + np.array((-1.4, -1.2, 0)), RIGHT, FRONT_N)
        kit.box(f, "timber", (0, 2.8), (0, 3.6), (-3, 0), TIMBERS[1], "z", 0.1)
        tri = np.array(((-0.6, 3.5), (3.4, 3.5), (1.4, 7.0)))
        kit.quad("slate", f.at(tri[:, 0], tri[:, 1], np.full(3, 0.3)), tint)
    for r2, zz in ((1.5, 0.0), (0.9, 2.6)):
        kit.blob("gold", np.array(((x, y, z + h + zz),)), np.array((r2,)), hex_color(0xE8B040))
    f = Frame(np.array((x, y, z + h)), RIGHT, FRONT_N)
    kit.box(f, "gold", (-0.4, 0.4), (0, 14), (-0.4, 0.4), hex_color(0xE8B040), "z", 0.1)
    kit.box(f, "gold", (-3.2, 3.2), (8.6, 9.4), (-0.4, 0.4), hex_color(0xE8B040), "u", 0.1)


def church(kit: Kit) -> None:
    """Local origin: left front corner of the left tower."""
    s = ASHLAR
    # The nave to the right, with an aisle in front of it.
    nave = Frame(np.array((66.0, 22.0, 0)), RIGHT, FRONT_N)
    length = 140.0
    bays = 5
    step = (length - 40) / bays
    holes = [(40 + step * i + 4, 36.0, 40 + step * (i + 1) - 4, 76.0) for i in range(bays)]
    kit.wall(nave, "ashlar", (0, length), (-30, 82), s, holes, 2.4)
    for h in holes:
        lancet(
            kit,
            nave,
            h[0],
            h[1],
            h[2] - h[0],
            h[3] - h[1],
            "ashlar",
            s,
            mullions=2,
            deep=2.4,
            lit=0.3,
        )
    kit.box(nave, "ashlar", (30, length + 1.5), (80, 83), (-1, 1.8), s * 1.05, "u", 0.3)
    kit.box(nave, "ashlar", (30, length + 1.5), (83, 86), (-0.4, 0.8), s, "u", 0.2)
    aisle = Frame(np.array((66.0, -2.0, 0)), RIGHT, FRONT_N)
    holes = [(40 + step * i + 4.5, 4.0, 40 + step * (i + 1) - 4.5, 24.0) for i in range(bays)]
    kit.wall(aisle, "ashlar", (36, length), (-30, 29), s, holes, 2.0)
    for h in holes:
        lancet(
            kit,
            aisle,
            h[0],
            h[1],
            h[2] - h[0],
            h[3] - h[1],
            "ashlar",
            s,
            mullions=1,
            deep=2.0,
            lit=0.22,
        )
    kit.box(aisle, "ashlar", (36, length + 1), (28, 30), (-1, 1.4), s * 1.05, "u", 0.3)
    run = math.hypot(24, 9)
    kit.tiles(
        "slate",
        np.array((102.0, -3.4, 29.6)),
        RIGHT,
        np.array((0, 24 / run, 9 / run)),
        length - 36 + 1,
        run + 1,
        SLATE,
        (2.0, 2.5),
        thick=0.24,
        spread=0.16,
        moss=0.03,
    )
    # Flying buttresses.
    for i in range(bays + 1):
        u = 106 + step * i
        f = Frame(np.array((u - 1.7, -8.0, 0)), RIGHT, FRONT_N)
        kit.box(f, "ashlar", (0, 3.4), (-30, 30), (-6, 0), kit.shade(s, 0.06), "z", 0.4)
        kit.box(f, "ashlar", (0.2, 3.2), (30, 44), (-6, -1.6), kit.shade(s, 0.06), "z", 0.4)
        pinnacle(kit, u, -4.2, 44, 3.0, 17, "ashlar", s)
        for t in range(6):
            a, b = t / 6, (t + 1) / 6
            p = (u, -4 + 26 * a, 42 + 30 * math.sin(a * math.pi / 2))
            q = (u, -4 + 26 * b, 42 + 30 * math.sin(b * math.pi / 2))
            kit.rod(p, q, 2.0, "ashlar", s)
        pinnacle(kit, u, 21.0, 86, 2.2, 11, "ashlar", s)
    # Its roof
    deep, pitch = 44.0, math.radians(57)
    run = (deep / 2 + 1.4) / math.cos(pitch)
    o = np.array((86.0, 22 - 1.4, 84.0))
    v = np.array((0, math.cos(pitch), math.sin(pitch)))
    kit.quad(
        "slate",
        np.array((o, o + RIGHT * 124, o + RIGHT * 124 + v * run, o + v * run)) - UP * 0.4,
        SLATE * 0.5,
    )
    kit.tiles("slate", o, RIGHT, v, 124, run, SLATE, (2.1, 2.7), thick=0.24, spread=0.2, moss=0.02)
    back = np.array((86.0, 22 + deep + 1.4, 84.0))
    kit.quad(
        "slate",
        np.array((back, back + RIGHT * 124, o + RIGHT * 124 + v * run, o + v * run)),
        SLATE * 0.6,
    )
    tip = o + v * run + UP * 0.2
    kit.quad("ashlar", np.array((o + RIGHT * 123, back + RIGHT * 123, tip + RIGHT * 123)), s)
    kit.ridge("slate", tip, tip + RIGHT * 124, 1.1, SLATE * 0.8, 4)
    for i in range(20):
        p = tip + RIGHT * (4 + i * 6.2) + UP * 1.2
        kit.rod(tuple(p), tuple(p + UP * 2.6), 0.35, "gold", hex_color(0xC99A38))
        kit.blob("gold", (p + UP * 3)[None], np.array((0.6,)), hex_color(0xE8B040))
    # Ridge turret
    t0 = tip + RIGHT * 62
    for i in range(8):
        a = i * math.pi / 4 + math.pi / 8
        p = t0 + np.array((3.8 * math.cos(a), 3.8 * math.sin(a), -6))
        kit.rod(tuple(p), tuple(p + UP * 18), 1.0, "ashlar", s)
    kit.turned(
        "ashlar", tuple(t0 + UP * 11), [(4.4, 0), (5.0, 0.8), (5.0, 1.8), (4.2, 2.0)], s, 8, False
    )
    spire(kit, float(t0[0]), float(t0[1]), float(t0[2]) + 13, 8.6, 22, SLATE)
    # The front between the towers: portal hidden by houses, rose window, gable.
    gable = Frame(np.array((34.0, 3.0, 0)), RIGHT, FRONT_N)
    kit.wall(gable, "ashlar", (0, 34), (-30, 70), s, [(6, -4, 28, 40)], 7.0)
    for i in range(5):  # stepped arches of the portal
        q = i * 1.35
        hole = (6 + q, -4.0, 28 - q, 40 - q * 1.5)
        curve = kit.arch(gable, "ashlar", hole, s, True, 1.5, -1.4 * i, 21.0)
        kit.molding(
            gable,
            "ashlar",
            np.concatenate(([[hole[0], -4]], curve, [[hole[2], -4]])),
            1.2,
            (-1.4 * i - 0.8, -1.4 * i + 0.7),
            s * (1.08 if i % 2 else 0.92),
        )
        for u in (hole[0] + 0.3, hole[2] - 0.3):
            kit.turned(
                "ashlar",
                tuple(gable.at(u, 0, -1.4 * i + 0.2)),
                [(0.9, -4), (0.6, -2), (0.55, 17), (1.0, 18.6), (1.0, 20)],
                s,
                10,
            )
    back_ = Frame(gable.o + np.array((0, 7.0, 0)), RIGHT, FRONT_N)
    kit.wall(back_, "ashlar", (10, 24), (18, 36), s * 0.9)
    for u in (13.4, 17.0, 20.6):  # saints in the tympanum
        kit.turned(
            "ashlar",
            tuple(back_.at(u, 20 + (2 if u == 17.0 else 0), 0.8)),
            [(1.3, 0), (1.0, 3), (1.2, 5), (0.5, 6), (0.75, 7), (0.5, 8.2), (0.02, 8.6)],
            s * 1.1,
            12,
        )
    kit.box(back_, "ashlar", (10, 24), (17, 19), (-0.5, 1.2), s * 1.05, "u", 0.2)
    for i in range(8):
        kit.box(
            back_,
            "planks",
            (11.6 + i * 1.35, 11.6 + i * 1.35 + 1.28),
            (-4, 17),
            (0, 0.5),
            kit.shade(hex_color(0x6A3520), 0.15),
            "z",
            0.1,
        )
    for z in (1, 6, 11):
        kit.box(
            back_, "iron", (11.8, 22.2), (z, z + 0.6), (0.4, 0.8), hex_color(0x2A2220), "u", 0.05
        )
    kit.box(back_, "ashlar", (16.5, 17.5), (-4, 17), (0, 1.6), s, "z", 0.2)
    peak = np.array(((4, 38), (17, 62), (30, 38)))
    for a_, b_ in ((peak[0], peak[1]), (peak[1], peak[2])):
        kit.bar(gable, "ashlar", tuple(a_), tuple(b_), 1.8, (-0.5, 2.0), s * 1.05)
    pinnacle(kit, 34 + 17, 1.2, 60, 2.0, 11, "ashlar", s)
    for u in (3.2, 30.8):
        pinnacle(kit, 34 + u, 0.8, 34, 2.8, 20, "ashlar", s)
        kit.box(gable, "ashlar", (u - 1.5, u + 1.5), (-10, 34), (-1, 3.6), s, "z", 0.3)
    kit.wall(gable, "ashlar", (0, 34), (70, 108), s, [(4, 73, 30, 99)], 3.0)
    cx, cz, r = 17.0, 86.0, 12.4
    a = np.linspace(0, 2 * math.pi, 33)
    ring = np.stack((cx + r * np.cos(a), cz + r * np.sin(a)), -1)
    corner = {0: (30, 99), 1: (4, 99), 2: (4, 73), 3: (30, 73)}
    for i in range(32):
        p = np.array((ring[i], ring[i + 1], corner[i // 8]))
        kit.quad("ashlar", gable.at(p[:, 0], p[:, 1], np.zeros(3)), s)
    for q in range(4):
        p = np.array((ring[q * 8], corner[q], corner[(q - 1) % 4]))
        kit.quad("ashlar", gable.at(p[:, 0], p[:, 1], np.zeros(3)), s)
    for rr, w, d in (
        (r, 1.6, (-1.0, 1.0)),
        (r - 1.6, 0.9, (-1.8, 0.3)),
        (r * 0.42, 0.8, (-2.6, -1.0)),
        (r * 0.2, 0.7, (-2.6, -0.8)),
    ):
        kit.molding(
            gable,
            "ashlar",
            np.stack((cx + rr * np.cos(a), cz + rr * np.sin(a)), -1),
            w,
            d,
            s * 1.05,
        )
    glasses = [
        np.array(c)
        for c in ((0.80, 0.04, 0.03), (0.06, 0.16, 0.80), (1.0, 0.45, 0.07), (0.42, 0.05, 0.30))
    ]
    for i in range(16):
        b = i * math.pi / 8
        c, k = math.cos(b), math.sin(b)
        kit.bar(
            gable,
            "ashlar",
            (cx + r * 0.42 * c, cz + r * 0.42 * k),
            (cx + r * 0.95 * c, cz + r * 0.95 * k),
            0.6,
            (-2.6, -1.0),
            s,
        )
        m = b + math.pi / 16
        lobe = np.stack(
            (
                cx + r * 0.8 * math.cos(m) + 1.5 * np.cos(a[::3]),
                cz + r * 0.8 * math.sin(m) + 1.5 * np.sin(a[::3]),
            ),
            -1,
        )
        kit.molding(gable, "ashlar", lobe, 0.42, (-2.6, -1.2), s)
        for r0, r1, g in (
            (0.2, 0.42, i % 4),
            (0.42, 0.68, (i // 2) % 2),
            (0.68, 0.98, 2 if i % 2 else 3),
        ):
            e = np.array((b, b + math.pi / 8, b + math.pi / 8, b))
            q = np.array((r0, r0, r1, r1)) * r
            kit.quad(
                "stained",
                gable.at(cx + q * np.cos(e), cz + q * np.sin(e), np.full(4, -2.8)),
                np.append(glasses[g] * (0.8 + 0.3 * (i % 3)), 1.3),
            )
    kit.quad(
        "stained",
        gable.at(
            cx + r * 0.2 * np.cos(a[:-1:4]), cz + r * 0.2 * np.sin(a[:-1:4]), np.full(8, -2.8)
        ),
        np.append(glasses[2], 1.0),
    )
    for z in (70.0, 103.0):
        kit.box(gable, "ashlar", (0, 34), (z, z + 1.8), (-1, 1.4), s * 1.05, "u", 0.3)
    tri = np.array(((-1, 108), (35, 108), (17, 138)))
    kit.quad("ashlar", gable.at(tri[:, 0], tri[:, 1], np.zeros(3)), s, tri)
    for side in (-1, 1):
        kit.bar(gable, "ashlar", (17 + side * 18, 108), (17, 138.6), 1.8, (-1, 1.4), s * 1.05)
        for i in range(6):
            t = (i + 0.7) / 6.5
            p = gable.at(17 + side * 18 * (1 - t), 109.6 + 30 * t, 0.2)
            kit.blob("ashlar", p[None], np.array((0.9,)), s)
    lancets = [(8.0 + i * 6.6, 111.0, 4.6, 13.0 + (6 if i == 1 else 0)) for i in range(3)]
    for u, z, w, h in lancets:
        kit.quad(
            "glass",
            gable.at(
                np.array((u, u + w, u + w, u)),
                np.array((z, z, z + h - 3, z + h - 3)),
                np.full(4, 0.1),
            ),
            np.append(CANDLE, 1.0),
        )
        curve = np.array(
            ((u, z), (u, z + h - 5), (u + w / 2, z + h - 1), (u + w, z + h - 5), (u + w, z))
        )
        kit.molding(gable, "ashlar", curve, 0.8, (-0.2, 0.9), s)
    # Two towers. The bells swing in the openings, so nothing may stand behind them.
    for t, x in enumerate((0.0, 66.0)):
        high = 158.0 if t else 166.0
        o = np.array((x, 0.0, 0))
        f = Frame(o, RIGHT, FRONT_N)
        belfry = [(7.0, high - 34, 16.0, high - 6), (20.0, high - 34, 29.0, high - 6)]
        lower = [(7.0, high - 116, 16.0, high - 90), (20.0, high - 116, 29.0, high - 90)]
        kit.wall(
            f,
            "ashlar",
            (0, 36),
            (-30, high),
            s,
            belfry + lower + ([(9.5, high - 72, 26.5, high - 44)] if t else []),
            3.0,
        )
        for h in belfry:
            kit.arch(f, "ashlar", h, s, True, 3.0)
            curve = np.array(
                (
                    (h[0], h[1]),
                    (h[0], h[3] - 7.5),
                    ((h[0] + h[2]) / 2, h[3]),
                    (h[2], h[3] - 7.5),
                    (h[2], h[1]),
                )
            )
            kit.molding(f, "ashlar", curve, 1.0, (-0.3, 0.8), s * 1.05)
            for i in range(5):
                kit.box(
                    f,
                    "timber",
                    (h[0], h[2]),
                    (h[1] + 1.4 * i, h[1] + 1.4 * i + 0.4),
                    (-3, -1.6),
                    TIMBERS[1],
                    "u",
                    0.05,
                )
        for h in lower:
            lancet(kit, f, h[0], h[1], h[2] - h[0], h[3] - h[1], "ashlar", s, deep=3.0, lit=0.35)
        if t:
            lancet(kit, f, 9.5, high - 72, 17, 28, "ashlar", s, mullions=2, deep=3.0, lit=0.45)
        kit.wall(
            Frame(o + np.array((0, 36.0, 0)), -BACK, -RIGHT),
            "ashlar",
            (0, 36),
            (-30, high),
            s,
            [(7.0, high - 34, 16.0, high - 6), (20.0, high - 34, 29.0, high - 6)],
            3.0,
        )
        kit.wall(
            Frame(o + np.array((36.0, 0, 0)), BACK, RIGHT),
            "ashlar",
            (0, 36),
            (-30, high),
            s,
            [(7.0, high - 34, 16.0, high - 6), (20.0, high - 34, 29.0, high - 6)],
            3.0,
        )
        kit.wall(
            Frame(o + np.array((0, 33.0, 0)), RIGHT, FRONT_N),
            "ashlar",
            (0, 36),
            (high - 40, high),
            s * 0.35,
        )
        # Buttresses at the corners, growing thinner upwards.
        for u in (-1.5, 32.5):
            for z0, z1, out in (
                (-30, high * 0.42, 5.0),
                (high * 0.42, high * 0.72, 3.6),
                (high * 0.72, high - 8, 2.2),
            ):
                kit.box(f, "ashlar", (u, u + 5), (z0, z1), (-1, out), kit.shade(s, 0.05), "z", 0.4)
                kit.box(
                    f,
                    "ashlar",
                    (u - 0.3, u + 5.3),
                    (z1, z1 + 1.2),
                    (-1, out + 0.4),
                    s * 1.06,
                    "u",
                    0.3,
                )
                tri = np.array(((u, z1 + 1.2), (u + 5, z1 + 1.2), (u + 2.5, z1 + 6)))
                kit.quad("ashlar", f.at(tri[:, 0], tri[:, 1], np.full(3, out * 0.7)), s)
        for z in (high * 0.25, high * 0.5, high * 0.75, high - 38):
            kit.box(f, "ashlar", (-0.8, 36.8), (z, z + 1.6), (-1, 1.5), s * 1.06, "u", 0.3)
            kit.box(f, "ashlar", (-0.4, 36.4), (z - 1, z), (-1, 0.8), s * 0.9, "u", 0.2)
        # Parapet with quatrefoils
        kit.box(f, "ashlar", (-2.4, 38.4), (high - 1.5, high + 0.8), (-38, 2.4), s * 1.06, "u", 0.4)
        g = Frame(o + np.array((-2.0, -2.0, high)), RIGHT, FRONT_N)
        kit.box(g, "ashlar", (0, 40), (5.4, 6.6), (-1.6, 0.3), s * 1.05, "u", 0.25)
        for i in range(9):
            q = np.stack((2.2 + i * 4.45 + 1.5 * np.cos(a[::4]), 3.1 + 1.9 * np.sin(a[::4])), -1)
            kit.molding(g, "ashlar", q, 0.7, (-1.3, 0), s)
        for px in (0.6, 35.4):
            for py in (0.6, 35.4):
                pinnacle(kit, x + px, py, high + 0.5, 4.0, 23, "ashlar", s)
        spire(kit, x + 18, 18, high + 1, 33, 68 if t else 92, SLATE)
        mark(kit, "gold", x + 18, 18, high + (68 if t else 92) + 10)
        mark(kit, "bell", x + 11.5, -1.0, high - 12)
        mark(kit, "bell", x + 24.5, -1.0, high - 12)
    # The face of the clock on the left tower. The launcher draws the hands.
    f = Frame(np.array((18.0, 0.0, 114.0)), RIGHT, FRONT_N)
    disc = np.stack((np.cos(a), np.sin(a)), -1)
    for rr, d, mat, c in (
        (12.2, 0.8, "ashlar", s * 1.05),
        (11.0, 1.2, "gold", hex_color(0xD9A23A)),
        (9.6, 1.5, "paint", hex_color(0x1F3A6B)),
        (6.4, 1.7, "paint", hex_color(0xF2E6C8)),
    ):
        kit.quad(mat, f.at(disc[:-1, 0] * rr, disc[:-1, 1] * rr, np.full(32, d)), c)
        kit.molding(f, mat, disc * rr, 0.5, (-0.2, d + 0.2), c)
    for i in range(12):
        b = i * math.pi / 6
        c, k = math.cos(b), math.sin(b)
        kit.bar(
            f,
            "gold",
            (c * 7.1, k * 7.1),
            (c * 9.1, k * 9.1),
            0.9 if i % 3 == 0 else 0.5,
            (1.4, 1.9),
            hex_color(0xF0C050),
            0.05,
        )
    mark(kit, "clock", 18.0, -1.7, 114.0)
    mark(kit, "gold", 11.0, -1.7, 122.0)


def round_tower(
    kit: Kit,
    x: float,
    y: float,
    r: float,
    h: float,
    hat: float,
    mat: str,
    tint: np.ndarray,
    roof: np.ndarray,
    *,
    foot: float = -30.0,
) -> None:
    kit.turned(mat, (x, y, 0), [(r * 1.12, foot), (r * 1.05, 6), (r, 12), (r, h - 8)], tint, 40)
    n = max(8, int(2 * math.pi * r / 4))
    top = r + 2.6
    for i in range(n):
        a = 2 * math.pi * i / n
        c, s = math.cos(a), math.sin(a)
        g = Frame(
            np.array((x, y, 0.0)) + np.array((c, s, 0)) * r,
            np.array((-s, c, 0.0)),
            np.array((c, s, 0.0)),
        )
        kit.box(g, mat, (-0.8, 0.8), (h - 12, h - 8), (-0.5, 1.5), kit.shade(tint), "z", 0.2)
        kit.box(g, mat, (-0.8, 0.8), (h - 9, h - 7), (-0.5, 2.6), kit.shade(tint), "z", 0.2)
    kit.turned(
        mat,
        (x, y, 0),
        [(r, h - 7), (top, h - 7), (top, h + 1.5), (top - 2, h + 1.5), (top - 2, h - 3)],
        tint,
        40,
    )
    n = max(7, int(2 * math.pi * top / 7.5))
    for i in range(n):
        a = 2 * math.pi * (i + 0.5) / n
        c, s = math.cos(a), math.sin(a)
        g = Frame(
            np.array((x, y, 0.0)) + np.array((c, s, 0)) * top,
            np.array((-s, c, 0.0)),
            np.array((c, s, 0.0)),
        )
        kit.box(g, mat, (-2, 2), (h + 1.4, h + 6), (-2, 0.1), kit.shade(tint), "z", 0.2)
        kit.box(g, mat, (-2.2, 2.2), (h + 6, h + 6.8), (-2.3, 0.4), tint * 1.06, "u", 0.2)
    if hat:
        kit.turned(mat, (x, y, 0), [(r - 1.5, h - 3), (r - 1.5, h + 7)], tint, 32)
        rr = r + 0.8
        profile = [
            (rr, h + 5),
            (rr * 0.72, h + 5 + hat * 0.22),
            (rr * 0.42, h + 5 + hat * 0.52),
            (0.1, h + 5 + hat),
        ]
        kit.turned("planks", (x, y, -0.4), profile, roof * 0.4, 32)
        kit.cone("clay", (x, y, 0), profile, roof)
        kit.blob("gold", np.array(((x, y, h + 5.6 + hat),)), np.array((0.9,)), hex_color(0xE8B040))
        kit.rod((x, y, h + 5 + hat), (x, y, h + 13 + hat), 0.5, "iron", hex_color(0x2A2624))


def slit(
    kit: Kit, f: Frame, u: float, z: float, mat: str, tint: np.ndarray, lit: bool = False
) -> None:
    kit.quad(
        "glass",
        f.at(
            np.array((u - 0.7, u + 0.7, u + 0.7, u - 0.7)),
            np.array((z, z, z + 7, z + 7)),
            np.full(4, 0.08),
        ),
        np.append(CANDLE, float(lit)),
    )
    for a, b, c, e in (
        (-1.6, -0.7, -0.6, 7.6),
        (0.7, 1.6, -0.6, 7.6),
        (-1.6, 1.6, 7, 8.2),
        (-1.6, 1.6, -1.2, 0),
    ):
        kit.box(
            f, mat, (u + a, u + b), (z + c, z + e), (-0.2, 0.55), kit.shade(tint * 1.08), "z", 0.12
        )


def gate_tower(kit: Kit) -> None:
    """Local origin: left front corner at the foot. 46 wide, 116 high."""
    rng = kit.rng
    s = STONE
    f = Frame(np.zeros(3), RIGHT, FRONT_N)
    kit.wall(f, "stone", (0, 46), (-8, 116), s, [(13, -8, 33, 35)], 9.0)
    curve = kit.arch(f, "stone", (13, 0, 33, 35), s, True, 9.0)
    kit.molding(
        f, "stone", np.concatenate(([[13, 0]], curve, [[33, 0]])), 2.2, (-0.3, 1.2), s * 1.08
    )
    kit.quad(
        "planks",
        f.at(np.array((13, 33, 33, 13)), np.array((-8, -8, 35, 35)), np.full(4, -8.9)),
        TIMBERS[3] * 0.4,
    )
    for i in range(6):
        kit.box(
            f,
            "iron",
            (14.6 + i * 3.3, 15.4 + i * 3.3),
            (17, 36),
            (-4.6, -3.8),
            hex_color(0x3A3431),
            "z",
            0.1,
        )
        kit.turned(
            "iron", (15.0 + i * 3.3, 4.2, 14.6), [(0.05, 0), (0.5, 2.4)], hex_color(0x3A3431), 6
        )
    for i in range(5):
        kit.box(
            f,
            "iron",
            (13.2, 32.8),
            (19 + i * 3.4, 19.7 + i * 3.4),
            (-4.9, -4.1),
            hex_color(0x3A3431),
            "u",
            0.1,
        )
    for g, w in (
        (Frame(np.array((0, 44.0, 0)), -BACK, -RIGHT), 44),
        (Frame(np.array((46.0, 0, 0)), BACK, RIGHT), 44),
    ):
        kit.wall(g, "stone", (0, w), (-8, 116), s)
        slit(kit, g, 22, 60, "stone", s, True)
    # Corner stones
    for i in range(20):
        z = -6 + i * 6.1
        long = 5.4 if i % 2 else 3.4
        for u in (0.0, 46 - long):
            kit.box(
                f,
                "ashlar",
                (u - (0.5 if u == 0 else 0), u + long + (0.5 if u else 0)),
                (z, z + 5.4),
                (-3, 0.55),
                kit.shade(ASHLAR, 0.12),
                "u",
                0.35,
            )
    for z in (46.0, 92.0):
        kit.box(f, "stone", (-0.8, 46.8), (z, z + 1.8), (-1, 1.3), s * 1.06, "u", 0.3)
    for u in (8.0, 38.0):
        slit(kit, f, u, 60, "stone", s, True)
    window(kit, f, 5.4, 97, 6, 9, ASHLAR, lit=1)
    window(kit, f, 34.6, 97, 6, 9, ASHLAR, lit=1)
    # A stone frame for the banner that the launcher draws
    kit.box(f, "timber", (13, 33), (88.6, 90), (0.6, 1.8), TIMBERS[1], "u", 0.2)
    # The fighting platform
    corbels(kit, f, 46, 112, 4.0, "stone", s)
    top = Frame(np.array((-4.0, -4.0, 0)), RIGHT, FRONT_N)
    kit.wall(top, "stone", (0, 54), (112, 121), s)
    for g in (
        Frame(np.array((-4.0, 48.0, 0)), -BACK, -RIGHT),
        Frame(np.array((50.0, -4.0, 0)), BACK, RIGHT),
    ):
        kit.wall(g, "stone", (0, 52), (112, 121), s)
        merlons(kit, g, 52, 121, 5.2, "stone", s)
    kit.box(top, "stone", (-0.4, 54.4), (111.4, 112.8), (-52, 0.5), s * 1.05, "u", 0.3)
    merlons(kit, top, 54, 121, 5.2, "stone", s)
    # The roof: four steep sides
    r = 21.5
    cx, cy = 23.0, 22.0
    z0, rise = 121.0, 66.0
    kit.box(
        Frame(np.array((cx - r + 2, cy - r + 2, 0)), RIGHT, FRONT_N),
        "plaster",
        (0, 2 * r - 4),
        (112, 124),
        (-2 * r + 4, 0),
        PLASTERS[1],
        "u",
        0.2,
    )
    tip = np.array((cx, cy, z0 + rise))
    for i in range(4):
        a = i * math.pi / 2 - math.pi / 2
        c, k = math.cos(a), math.sin(a)
        n = np.array((c, k, 0.0))
        u = np.array((-k, c, 0.0))
        p = np.array((cx, cy, z0)) + n * r - u * r
        q = p + u * 2 * r
        up = tip - (p + q) / 2
        run = float(np.linalg.norm(up))
        kit.quad("planks", np.array((p, q, tip)) - UP * 0.4, TIMBERS[1])
        kit.tiles("clay", p, u, up / run, 2 * r, run, ROOFS[1], left=(0, r), right=(0, r))
        kit.ridge("clay", p + UP * 0.6, tip + UP * 0.6, 1.0, ROOFS[1] * 0.9, 3)
    for side in (-1, 1):
        g = Frame(np.array((cx + side * 7.5 - 3, cy - r + 4.6, z0 + 9.0)), RIGHT, FRONT_N)
        kit.box(g, "timber", (0, 6), (0, 6), (-8, 0), TIMBERS[2], "z", 0.2)
        window(kit, g, 1.4, 1.2, 3.2, 3.6, TIMBERS[1], lit=1)
        tri = np.array(((-1, 6), (7, 6), (3, 13)))
        kit.quad("clay", g.at(tri[:, 0], tri[:, 1], np.full(3, 0.8)), ROOFS[1])
        for w in (-1, 1):
            q = np.array(
                (
                    g.at(3 + w * 4.4, 5.4, 1.4),
                    g.at(3 + w * 4.4, 5.4, -10),
                    g.at(3, 13.4, -10),
                    g.at(3, 13.4, 1.4),
                )
            )
            kit.quad("clay", q, ROOFS[1])
    kit.blob("gold", np.array(((cx, cy, z0 + rise + 0.6),)), np.array((1.5,)), hex_color(0xE8B040))
    kit.rod((cx, cy, z0 + rise), (cx, cy, z0 + rise + 34), 1.0, "iron", hex_color(0x2A2624))
    mark(kit, "flag", cx + 0.6, cy, z0 + rise + 33)
    ivy(kit, f, 0, 9, 54, 480, rng)


def ivy(
    kit: Kit, f: Frame, u: float, w: float, h: float, count: int, rng: np.random.Generator
) -> None:
    t = rng.random(count) ** 1.3
    a = u + w * rng.random(count) * (1 - 0.55 * t) + np.sin(t * 9 + u) * w * 0.12
    z = h * t * (0.72 + 0.28 * noise(a * 0.5, 0, 7))
    kit.leaves(
        "leaf",
        f.at(a, z, rng.uniform(0.2, 1.5, count)),
        np.tile(f.n + UP * 0.35, (count, 1)),
        0.95,
        hex_color(0x4F7D31),
    )


def council(kit: Kit) -> None:
    """The house of the council: a stepped gable of brick with sandstone. 72 wide."""
    w, h = 72.0, 74.0
    brick, sand = hex_color(0xB0603F), hex_color(0xE3CFA2)
    f = Frame(np.zeros(3), RIGHT, FRONT_N)
    bay = w / 4
    holes, arches = [], []
    for j in range(2):
        for i in range(4):
            u = bay * i + bay * 0.22
            holes.append((u, 27.0 + 26 * j - 1, u + bay * 0.56, 27.0 + 26 * j + 17))
    door_hole = (w * 0.4, -10.0, w * 0.6, 21.0)
    arches = [(bay * 0.2, 3.0, bay * 1.2, 18.0), (w - bay * 1.2, 3.0, w - bay * 0.2, 18.0)]
    kit.wall(f, "brick", (0, w), (-30, h), brick, [*holes, door_hole, *arches], 2.4)
    for hole in holes:
        lancet(
            kit,
            f,
            hole[0],
            hole[1],
            hole[2] - hole[0],
            hole[3] - hole[1],
            "ashlar",
            sand,
            glass="glass",
            color=CANDLE,
            lit=float(kit.rng.random() < 0.3) * float(kit.rng.uniform(0.3, 1.0)),
            mullions=1,
            deep=2.0,
        )
        kit.box(
            f,
            "ashlar",
            (hole[0] - 1, hole[2] + 1),
            (hole[1] - 1.2, hole[1]),
            (-1, 1.4),
            sand,
            "u",
            0.2,
        )
    for hole in arches:
        lancet(
            kit,
            f,
            hole[0],
            hole[1],
            hole[2] - hole[0],
            hole[3] - hole[1],
            "ashlar",
            sand,
            glass="glass",
            color=CANDLE,
            mullions=3,
            deep=2.4,
            lit=0.6,
        )
    crest = np.array(
        ((-2.6, 3.4), (2.6, 3.4), (2.5, 0.4), (1.5, -2.2), (0, -3.8), (-1.5, -2.2), (-2.5, 0.4))
    )
    fields = (0xA32A22, 0x28508C, 0xD0A03A, 0x2E6B40, 0xA32A22, 0xE4D8BC)
    for j in range(2):
        for i in range(3):  # arms of the guilds, faded by the weather
            u, z = bay * (i + 1), 36.0 + 26 * j
            tone = hex_color(fields[(i + 3 * j) % 6]) * 0.85
            kit.quad("paint", f.at(u + crest[:, 0], z + crest[:, 1], np.full(7, 0.5)), tone)
            kit.molding(
                f,
                "gold",
                np.concatenate((crest, crest[:1])) + np.array((u, z)),
                0.5,
                (0.2, 0.8),
                hex_color(0xD9A23A),
            )
            other = hex_color(fields[(i + 3 * j + 2) % 6])
            if (i + j) % 3 == 0:
                kit.bar(
                    f,
                    "paint",
                    (u - 2.1, z + 1.8),
                    (u + 1.6, z - 2.0),
                    1.3,
                    (0.4, 0.62),
                    other,
                    0.02,
                )
            elif (i + j) % 3 == 1:
                kit.bar(
                    f,
                    "paint",
                    (u - 2.4, z + 0.6),
                    (u + 2.4, z + 0.6),
                    1.5,
                    (0.4, 0.62),
                    other,
                    0.02,
                )
            else:
                kit.quad(
                    "paint",
                    f.at(
                        np.array((u, u + 2.5, u + 2.5, u)),
                        np.array((z, z, z + 3.3, z + 3.3)),
                        np.full(4, 0.6),
                    ),
                    other,
                )
    # The eagle of the empire on gold, between the steps of the gable
    big, mid_, mz = crest * 2.0, w / 2, h + 28.5
    kit.quad("paint", f.at(mid_ + big[:, 0], mz + big[:, 1], np.full(7, 0.6)), hex_color(0xD9A63A))
    kit.molding(
        f, "ashlar", np.concatenate((big, big[:1])) + np.array((mid_, mz)), 0.8, (0.2, 1.1), sand
    )
    wing = np.array(
        (
            (0, 1.2),
            (1.2, 3.4),
            (2.6, 5.0),
            (4.0, 5.4),
            (3.4, 3.8),
            (4.2, 3.0),
            (3.2, 1.8),
            (3.8, 0.6),
            (2.6, 0.2),
            (2.6, -1.2),
            (1.2, -0.4),
        )
    )
    black = hex_color(0x171310)
    for side in (-1, 1):
        kit.quad(
            "paint",
            f.at(mid_ + wing[:, 0] * side, mz + wing[:, 1], np.full(len(wing), 0.75)),
            black,
        )
        kit.bar(
            f, "paint", (mid_, mz - 1), (mid_ + side * 2.2, mz - 4.4), 0.7, (0.6, 0.8), black, 0.02
        )
    body = np.array(
        (
            (-1.1, 3.0),
            (0, 5.8),
            (0.7, 6.2),
            (1.9, 5.4),
            (0.9, 4.9),
            (1.1, 3.0),
            (0.9, -1.4),
            (0, -5.8),
            (-0.9, -1.4),
        )
    )
    kit.quad("paint", f.at(mid_ + body[:, 0], mz + body[:, 1], np.full(len(body), 0.8)), black)
    # A gilded band with letters over the windows
    kit.box(f, "gold", (3, w - 3), (h - 3.4, h - 2.9), (-0.5, 0.35), hex_color(0xC9962F), "u", 0.05)
    kit.box(
        f,
        "gold",
        (3, w - 3),
        (h - 0.9 - 0.4, h - 0.9),
        (-0.5, 0.35),
        hex_color(0xC9962F),
        "u",
        0.05,
    )
    curve = kit.arch(f, "ashlar", (door_hole[0], 0, door_hole[2], 21), sand, True, 3.0, 0.3)
    for k in range(3):
        c = curve.copy()
        c[:, 0] = (c[:, 0] - w / 2) * (1 + 0.12 * k) + w / 2
        c[:, 1] = c[:, 1] * (1 + 0.05 * k)
        kit.molding(
            f,
            "ashlar",
            np.concatenate(([[c[0, 0], 0]], c, [[c[-1, 0], 0]])),
            1.0,
            (-0.5, 1.6 - 0.4 * k),
            sand,
        )
    for i in range(8):
        kit.box(
            f,
            "planks",
            (door_hole[0] + i * 1.8, door_hole[0] + i * 1.8 + 1.7),
            (-8, 21),
            (-2.4, -1.8),
            kit.shade(hex_color(0x5A2F1C), 0.2),
            "z",
            0.1,
        )
    for z in (22.0, 48.0, h - 0.6):
        kit.box(f, "ashlar", (-0.8, w + 0.8), (z, z + 1.7), (-1, 1.5), sand, "u", 0.3)
    for i in range(15):
        z = -6 + i * 5.6
        long = 5.0 if i % 2 else 3.2
        for u in (0.0, w - long):
            kit.box(
                f, "ashlar", (u, u + long), (z, z + 5), (-1, 0.5), kit.shade(sand, 0.08), "u", 0.3
            )
    # Steps of the gable
    step, rise = w / 11, 11.0
    for i in range(6):
        z = h + rise * i
        a, b = step * i, w - step * i
        inner = []
        if i in (0, 1, 4):
            m = 4 if i == 0 else (3 if i == 1 else 1)
            span = (b - a - 2 * step) / m
            inner = [
                (
                    a + step + span * j + span * 0.2,
                    z + 1.5,
                    a + step + span * j + span * 0.8,
                    z + rise - 0.4,
                )
                for j in range(m)
            ]
        kit.wall(f, "brick", (a, b), (z, z + rise), brick, inner, 1.6)
        for q in inner:
            kit.arch(f, "ashlar", q, sand, True, 1.6)
            window(kit, f, q[0] + 0.7, q[1], q[2] - q[0] - 1.4, q[3] - q[1] - 2.6, sand, d=-1.5)
        for u in (a, b - step):
            kit.wall(
                Frame(np.array((u if u == a else b, 0, 0)), BACK, RIGHT),
                "brick",
                (0, 4),
                (z, z + rise),
                brick,
            )
            kit.box(
                f,
                "ashlar",
                (u - 0.7, u + step + 0.7),
                (z + rise, z + rise + 1.3),
                (-4.6, 1.0),
                sand,
                "u",
                0.25,
            )
            pinnacle(kit, u + step / 2, 1.8, z + rise + 1.3, 1.7, 7.5, "ashlar", sand)
    z = h + rise * 6
    kit.box(
        f,
        "ashlar",
        (step * 5 - 0.7, w - step * 5 + 0.7),
        (z, z + 1.3),
        (-4.6, 1.0),
        sand,
        "u",
        0.25,
    )
    kit.quad(
        "brick",
        np.array(((0, 4, h), (w, 4, h), (w - step * 5, 4, z), (step * 5, 4, z))),
        brick * 0.7,
    )
    # Roof and sides behind the gable
    depth = 78.0
    pitch = math.atan2(rise * 6, w / 2)
    run = (w / 2) / math.cos(pitch)
    for side in (-1, 1):
        o = np.array((w / 2 + side * w / 2, 4 if side > 0 else depth, h))
        v = np.array((-side * math.cos(pitch), 0, math.sin(pitch)))
        kit.quad(
            "planks",
            np.array(
                (
                    o,
                    o + BACK * side * (depth - 4),
                    o + BACK * side * (depth - 4) + v * run,
                    o + v * run,
                )
            )
            - UP * 0.4,
            TIMBERS[1],
        )
        kit.tiles("clay", o, BACK * side, v, depth - 4, run, ROOFS[3])
    kit.wall(Frame(np.array((0, depth, 0)), -BACK, -RIGHT), "brick", (0, depth), (-30, h), brick)
    kit.wall(Frame(np.array((w, 0, 0)), BACK, RIGHT), "brick", (0, depth), (-30, h), brick)
    # A gilded weathercock
    c = np.array((w / 2, -1.0, z + 1))
    kit.rod(tuple(c), tuple(c + UP * 14), 0.7, "iron", hex_color(0x2A2624))
    g = Frame(c + UP * 13, RIGHT, FRONT_N)
    outline = np.array(
        (
            (-6, 2),
            (-5.4, 5.6),
            (-2.6, 3.4),
            (0.6, 3.0),
            (1.8, 6.6),
            (3.0, 7.4),
            (3.6, 6.2),
            (5.4, 5.4),
            (3.6, 4.6),
            (3.4, 1.6),
            (0.8, -0.4),
            (-2.6, -0.2),
        )
    )
    for d in (-0.3, 0.3):
        kit.quad(
            "gold",
            g.at(outline[:, 0], outline[:, 1], np.full(len(outline), d)),
            hex_color(0xF0B838),
        )
    kit.molding(
        g, "gold", np.concatenate((outline, outline[:1])), 0.5, (-0.4, 0.4), hex_color(0xF0B838)
    )
    kit.blob("gold", (c + UP * 11)[None], np.array((1.0,)), hex_color(0xF0B838))
    mark(kit, "gold", float(c[0]), float(c[1]), float(c[2]) + 17)


def churchyard(kit: Kit) -> None:
    """The paved terrace below the church, held by a wall, with a fountain, a cross and the court of the council."""
    rng = kit.rng
    for (left, right, front), stone in ((CHURCHYARD, 0xB5A78D), (COURT, 0xA99A80)):
        y, sx = np.meshgrid(
            np.linspace(front + 1, 200, 26), np.linspace(left, right, 90), indexing="ij"
        )
        k = depth_scale(y)
        p = np.stack(
            (
                MID + (sx - MID) * k,
                y,
                EYE + (WATER - slope(sx, y) - EYE) * k + 0.45 + 0.35 * noise(sx / 9, y / 9, 3),
            ),
            -1,
        )
        worn = 0.8 + 0.4 * noise(sx / 17, y / 12, 5)[:-1, :-1, None]
        kit.grid("cobble", p, p[..., :2], hex_color(stone) * worn)
        # The wall in front of it with a low parapet, open where steps lead up
        n = int((right - left) / 6.4)
        for i in range(n):
            x0 = left + (right - left) * i / n
            if stone == 0xB5A78D and 919 < x0 < 953:
                continue
            px, py, pz = at(x0, float(slope(np.array(x0 + 3), np.array(front + 4.0))), front)
            f = Frame(np.array((px, py, pz)), RIGHT, FRONT_N)
            w = (right - left) / n * float(depth_scale(front))
            tall = 5.0 if stone == 0xB5A78D else 1.2
            kit.box(
                f, "stone", (0, w), (-34, tall), (-2.6, 0), kit.shade(STONE * 0.94, 0.1), "u", 0.25
            )
            kit.box(
                f,
                "ashlar",
                (-0.1, w - 0.1),
                (tall, tall + 1.0),
                (-3.2, 0.7),
                kit.shade(ASHLAR, 0.08),
                "u",
                0.25,
            )
            if i % 5 == 2 and stone == 0xB5A78D:
                kit.box(
                    f,
                    "ashlar",
                    (-0.8, 2.4),
                    (-34, tall + 3.4),
                    (-3.6, 1.5),
                    kit.shade(ASHLAR * 0.95),
                    "z",
                    0.35,
                )
                kit.blob("ashlar", f.at(0.8, tall + 5.0, -1.0)[None], np.array((1.7,)), ASHLAR)
            if rng.random() < 0.3:
                m = 60
                c = f.at(
                    rng.uniform(0, w, m),
                    tall - np.abs(rng.normal(0, 9, m)),
                    rng.uniform(0.2, 1.4, m),
                )
                kit.leaves("leaf", c, np.tile(FRONT_N + UP * 0.4, (m, 1)), 0.8, hex_color(0x4E7434))
    # The fountain: an octagonal basin, a column and a gilded saint
    kit.place(at(893, float(slope(np.array(893.0), np.array(160.0))), 160), float(depth_scale(160)))
    kit.turned(
        "ashlar",
        (0, 0, 0),
        [
            (12.4, 0),
            (12.4, 1.4),
            (11.2, 1.5),
            (10.8, 6.6),
            (11.6, 7.2),
            (11.6, 8.2),
            (10.0, 8.2),
            (10.0, 5.6),
            (0.02, 5.6),
        ],
        ASHLAR * 0.95,
        8,
        False,
    )
    kit.turned("glass", (0, 0, 6.9), [(10.0, 0), (0.02, 0.05)], np.array((0.02, 0.05, 0.07)), 24)
    kit.turned(
        "ashlar",
        (0, 0, 5),
        [(2.6, 0), (2.4, 2), (1.6, 3), (1.4, 14), (2.4, 15.4), (2.4, 17)],
        ASHLAR,
        16,
    )
    for q in range(4):
        a = q * math.pi / 2 + 0.6
        tip = np.array((4.8 * math.cos(a), 4.8 * math.sin(a), 13.0))
        kit.rod(
            (1.2 * math.cos(a), 1.2 * math.sin(a), 13.6),
            tuple(tip),
            0.7,
            "iron",
            hex_color(0x4A3A28),
        )
        for i in range(7):  # falling water
            t = i / 6
            kit.blob(
                "paint",
                (tip * np.array((1 + 0.35 * t, 1 + 0.35 * t, 1)) - UP * 6.3 * t * t)[None],
                np.array(((0.22, 0.22, 0.55),)),
                np.array((0.62, 0.72, 0.78)),
            )
    kit.turned(
        "gold",
        (0, 0, 22),
        [
            (1.6, 0),
            (1.3, 2),
            (1.9, 5),
            (1.7, 7.6),
            (0.7, 9),
            (1.0, 10.2),
            (0.7, 11.4),
            (0.02, 11.8),
        ],
        hex_color(0xD9A23A),
        14,
    )
    kit.rod((2.2, -0.6, 22), (2.2, -0.6, 36), 0.5, "gold", hex_color(0xD9A23A))
    mark(kit, "gold", 0, 0, 33)
    # A cross of stone
    kit.place(at(985, float(slope(np.array(985.0), np.array(156.0))), 156), float(depth_scale(156)))
    for i in range(3):
        kit.box(
            Frame(np.array((-6.0 + i * 1.6, -6.0 + i * 1.6, 0)), RIGHT, FRONT_N),
            "ashlar",
            (0, 12 - 3.2 * i),
            (i * 1.8, i * 1.8 + 1.8),
            (-12 + 3.2 * i, 0),
            ASHLAR * 0.9,
            "u",
            0.3,
        )
    f = Frame(np.array((0.0, -1.0, 5.4)), RIGHT, FRONT_N)
    kit.box(f, "ashlar", (-1.1, 1.1), (0, 25), (-2, 0), ASHLAR, "z", 0.3)
    kit.box(f, "ashlar", (-6, 6), (15.6, 17.8), (-2, 0), ASHLAR, "u", 0.3)
    a = np.linspace(0, 2 * math.pi, 25)
    kit.molding(
        f,
        "ashlar",
        np.stack((4.2 * np.cos(a), 16.7 + 4.2 * np.sin(a)), -1),
        0.9,
        (-1.6, -0.4),
        ASHLAR,
    )
    kit.place((0, 0, 0))


def town_wall(kit: Kit, u0: float, u1: float, h: float, gaps: list[tuple[float, float]]) -> None:
    rng = kit.rng
    f = Frame(np.zeros(3), RIGHT, FRONT_N)
    kit.wall(f, "stone", (u0, u1), (-6, h), STONE)
    kit.box(f, "stone", (u0, u1), (-6, 2.4), (-1, 1.6), STONE * 0.8, "u", 0.5)
    kit.box(f, "stone", (u0, u1), (h - 1, h + 0.4), (-7, 0.9), STONE * 1.05, "u", 0.3)
    n = int((u1 - u0) / 9.4)
    for i in range(n):
        u = u0 + i * 9.4
        kit.box(
            f, "stone", (u, u + 5.6), (h, h + 6.2), (-2.8, 0.2), kit.shade(STONE, 0.12), "u", 0.3
        )
        kit.box(
            f,
            "stone",
            (u - 0.35, u + 5.95),
            (h + 6.2, h + 7.1),
            (-3.2, 0.6),
            kit.shade(STONE * 1.06),
            "u",
            0.25,
        )
    for i in range(int((u1 - u0) / 34)):
        u = u0 + 18 + i * 34
        if not any(a < u < b for a, b in gaps):
            slit(kit, f, u, h * 0.32, "stone", STONE, rng.random() < 0.3)


def stall(kit: Kit, w: float, cloth: np.ndarray, goods: str, *, plain: bool = False) -> None:
    """A market stall, front at y = 0, 42 units wide. The keeper and the sign are drawn by the launcher."""
    rng = kit.rng
    wood = TIMBERS[2]
    deep = 15.0
    for x in (1.5, w - 3.0):
        for y, z in ((0.6, 25.0), (deep, 31.0)):
            kit.rod((x + 0.75, y, 0), (x + 0.75, y, z), 1.4, "timber", kit.shade(wood))
    f = Frame(np.zeros(3), RIGHT, FRONT_N)
    n = 12
    for i in range(n):
        kit.box(
            f,
            "planks",
            (1 + (w - 2) * i / n, 1 + (w - 2) * (i + 1) / n - 0.12),
            (0, 9.4),
            (-1.4, -0.6),
            kit.shade(hex_color(0x9A7046), 0.2),
            "z",
            0.1,
        )
    kit.box(f, "planks", (0.2, w - 0.2), (9.4, 10.4), (-9, 0.6), hex_color(0xA57A4C), "u", 0.2)
    kit.box(
        f,
        "planks",
        (1.4, w - 1.4),
        (15.6, 16.4),
        (-deep, -deep + 4),
        hex_color(0x8A6440),
        "u",
        0.15,
    )
    # Goods in baskets and on the board
    for i in range(6):
        x = 3.6 + (w - 7) * i / 5
        y = float(rng.uniform(3.4, 6.4))
        if goods == "smith":
            if i % 2:
                kit.turned(
                    "iron",
                    (x, y, 10.4),
                    [
                        (0.01, 0),
                        (1.9, 0.1),
                        (2.2, 1.6),
                        (2.4, 1.8),
                        (2.1, 1.8),
                        (1.8, 0.5),
                        (0.01, 0.4),
                    ],
                    hex_color(0xB9BDC2),
                    16,
                )
            else:
                kit.rod((x - 2, y, 10.8), (x + 2, y - 2, 10.8), 0.6, "iron", hex_color(0x9A9EA4))
                kit.rod(
                    (x + 1.4, y - 2.8, 10.8),
                    (x + 2.6, y - 1, 10.8),
                    1.2,
                    "iron",
                    hex_color(0x6A6E74),
                )
        elif goods == "potter":
            r = float(rng.uniform(1.3, 2.0))
            kit.turned(
                "clay",
                (x, y, 10.4),
                [
                    (r * 0.5, 0),
                    (r, r * 0.9),
                    (r * 0.9, r * 1.7),
                    (r * 0.45, r * 2.3),
                    (r * 0.62, r * 2.7),
                    (r * 0.4, r * 2.6),
                ],
                ROOFS[i % 5] * 1.2,
                16,
            )
        else:
            kit.turned(
                "thatch",
                (x, y, 10.4),
                [(1.7, 0), (2.4, 1.8), (2.6, 2.0), (2.2, 1.8)],
                hex_color(0xC79A55),
                14,
            )
            m = 14
            a = rng.uniform(0, 6.28, m)
            q = np.sqrt(rng.random(m)) * 1.8
            tone = (
                hex_color(0xC8281E),
                hex_color(0xD9A02A),
                hex_color(0x7FA33A),
                hex_color(0x8E3E8E),
                hex_color(0xE07A22),
            )[i % 5]
            kit.blob(
                "paint",
                np.stack((x + q * np.cos(a), y + q * np.sin(a), 12.2 + rng.uniform(0, 1.2, m)), -1),
                rng.uniform(0.5, 0.75, m),
                tone,
            )
    # The awning sags between its poles.
    rows, cols = 10, 43
    v, u = np.meshgrid(np.linspace(0, 1, rows), np.linspace(0, 1, cols), indexing="ij")
    x = -1.5 + (w + 3) * u
    y = -5.4 + (deep + 6.6) * v
    z = (
        23.6
        + 8.6 * v
        - np.sin(u * math.pi) * 0.9
        - np.sin(v * math.pi) * 1.3
        + 0.22 * np.sin(u * 40)
    )
    stripes = (np.arange(cols - 1) // 6) % 2
    tint = np.where(stripes[:, None] == 0, cloth, hex_color(0xD9CCAB))
    if plain:
        tint = np.where(stripes[:, None] < 2, cloth, cloth)
        z = z - 1.6 * np.sin(u * math.pi) ** 2 * np.sin(v * math.pi)
    sheet = np.array(np.broadcast_to(tint, (rows - 1, cols - 1, 3)))
    if plain:
        for r0, c0, r1, c1, tone in (
            (1, 6, 5, 14, 0x8A6A45),
            (4, 24, 8, 31, 0xB59A70),
            (0, 34, 3, 39, 0x6E5A44),
        ):
            sheet[r0:r1, c0:c1] = hex_color(tone)
    p = np.stack((x, y, z), -1)
    kit.grid("linen", p, np.stack((x, y * 1.4), -1), sheet)
    # Scallops along the edge
    drop = np.array((0.0, 1.6, 3.2))
    u1 = np.linspace(0, 1, cols)
    lobes = 1.0 + 1.6 * np.abs(np.sin(np.arange(cols) / 6 * math.pi))
    zz = z[0][None] - drop[:, None] / 3.2 * (1.9 + 0.5 * lobes[None])
    xx = np.broadcast_to(-1.5 + (w + 3) * u1, zz.shape)
    yy = (
        y[0][None]
        - drop[:, None] * 0.06
        + 0.3 * np.sin(np.arange(cols) * 0.8)[None] * drop[:, None] / 3
    )
    kit.grid(
        "linen",
        np.stack((xx, yy, zz), -1),
        np.stack((xx, zz), -1),
        np.broadcast_to(tint, (2, cols - 1, 3)),
    )
    kit.rod((-1, -5, 24.6), (w + 1, -5, 24.6), 0.8, "timber", wood)
    for x in (2.2, w - 2.2):
        kit.rod((x, 0.6, 20), (x, -4.8, 24.4), 0.7, "timber", wood)
    # Pole of the sign
    kit.rod((w - 1, -1.5, 0), (w - 1, -1.5, 50), 1.3, "timber", TIMBERS[1])
    kit.rod((w - 1, -1.5, 47.6), (w + 9, -1.5, 47.6), 0.8, "iron", hex_color(0x2A2624))
    kit.rod((w - 1, -1.5, 42), (w + 4, -1.5, 47.4), 0.6, "iron", hex_color(0x2A2624))
    # A lantern hangs under the cloth
    kit.blob("glass", np.array(((w * 0.5, -3.0, 21.0),)), np.array((0.9,)), CANDLE)


def lantern(kit: Kit) -> None:
    """A lantern of horn and iron on a rough post. Its flame hangs at a height of 36.5 over the origin."""
    rng = kit.rng
    wood, iron = TIMBERS[int(rng.integers(3))], hex_color(0x2B2828)
    side = -1.0 if rng.random() < 0.5 else 1.0
    lean = float(rng.normal(0, 0.5))
    kit.rod((side * 6.4, 1.5, -1), (side * 6.4 + lean, 1.5, 45), 2.0, "timber", wood)
    kit.rod((side * 7.6 + lean, 1.5, 43.4), (-side * 1.2, 1.5, 43.4), 1.3, "timber", wood)
    kit.rod((side * 6.4 + lean, 1.5, 34.5), (side * 1.2, 1.5, 42.8), 1.0, "timber", wood)
    for q in (-1, 1):
        kit.rod((side * 6.4 + q * 2.8, 1.5, -1), (side * 6.4, 1.5, 6), 1.1, "timber", wood)
    kit.rod((0, 1.5, 43), (0, 1.5, 41.2), 0.35, "iron", iron)
    kit.turned("iron", (0, 1.5, 39.4), [(2.5, 0), (1.9, 0.8), (0.4, 1.9)], iron, 10)
    kit.turned("iron", (0, 1.5, 33.4), [(2.1, 0), (2.3, 0.3), (2.3, 0.8), (1.9, 0.9)], iron, 10)
    for i in range(5):
        a, b = i * math.pi * 0.4, (i + 1) * math.pi * 0.4
        p = [np.array((1.9 * math.cos(t), 1.5 + 1.9 * math.sin(t), 34.2)) for t in (a, b)]
        kit.rod(tuple(p[0]), tuple(p[0] + UP * 5.3), 0.32, "iron", iron)
        kit.quad(
            "glass",
            np.array((p[0], p[1], p[1] + UP * 5.3, p[0] + UP * 5.3)),
            np.append(CANDLE * 1.5, 1.0),
        )
    mark(kit, "lantern", 0, 1.5, 36.5)


def barrel(kit: Kit, x: float, y: float, z: float, s: float) -> None:
    wood = hex_color(0x9A6A3A)
    t = np.linspace(0, 1, 9)
    kit.turned(
        "planks",
        (x, y, z),
        [
            (0.01, 0.02 * s),
            *((s * (0.36 + 0.13 * math.sin(q * math.pi)), s * q) for q in t),
            (0.33 * s, s * 0.94),
            (0.01, s * 0.94),
        ],
        wood,
        20,
    )
    for q in (0.08, 0.26, 0.74, 0.92):
        r = s * (0.375 + 0.13 * math.sin(q * math.pi))
        kit.turned(
            "iron",
            (x, y, z + s * q - 0.35),
            [(r - 0.1, 0), (r + 0.1, 0.02), (r + 0.1, 0.7), (r - 0.1, 0.72)],
            hex_color(0x3A3634),
            20,
        )


def crane(kit: Kit) -> None:
    """The treadwheel crane of the harbor. Origin: middle of the foot, the wheel in front."""
    rng = kit.rng
    wood, dark = hex_color(0x8A6240), hex_color(0x4F3524)
    f = Frame(np.array((0.0, -13.0, 0)), RIGHT, FRONT_N)
    # A tower of boards that grows narrower
    for side, (a, n) in enumerate(
        ((RIGHT, FRONT_N), (BACK, RIGHT), (-RIGHT, BACK), (-BACK, -RIGHT))
    ):
        for i in range(13):
            t0, t1 = -1 + i * 2 / 13, -1 + (i + 1) * 2 / 13 - 0.02
            lo, hi = 24.0, 18.6
            if side == 0 and abs((t0 + t1) / 2) < 0.72:
                pts = np.array(
                    (
                        (t0 * lo * 0.975, lo, 0),
                        (t1 * lo * 0.975, lo, 0),
                        (t1 * lo * 0.965, lo * 0.985, 4),
                        (t0 * lo * 0.965, lo * 0.985, 4),
                    )
                )
                top = np.array(
                    (
                        (t0 * 20.4, 20.4, 45.5),
                        (t1 * 20.4, 20.4, 45.5),
                        (t1 * hi, hi, 56),
                        (t0 * hi, hi, 56),
                    )
                )
                sets = (pts, top)
            else:
                sets = (
                    np.array(
                        ((t0 * lo, lo, 0), (t1 * lo, lo, 0), (t1 * hi, hi, 56), (t0 * hi, hi, 56))
                    ),
                )
            tone = kit.shade(wood, 0.22)
            for q in sets:
                p = q[:, :1] * a + q[:, 1:2] * n + q[:, 2:] * UP
                kit.quad(
                    "planks", p, tone, np.stack((q[:, 0], q[:, 2]), -1) + rng.uniform(0, 200, 2)
                )
    for x in (-1, 1):
        for y in (-1, 1):
            kit.rod((x * 24, y * 24, -2), (x * 18.8, y * 18.8, 57), 2.6, "timber", dark)
    for z in (4.0, 45.0, 55.0):
        r = 24.4 - 5.4 * z / 56
        kit.rod((-r, -r, z), (r, -r, z), 1.8, "timber", dark)
        kit.rod((r, -r, z), (r, r, z), 1.8, "timber", dark)
        kit.rod((-r, -r, z), (-r, r, z), 1.8, "timber", dark)
    kit.quad(
        "planks", np.array(((-20, -4, 2), (20, -4, 2), (18, -4, 50), (-18, -4, 50))), dark * 0.25
    )
    # The wheel
    f = Frame(np.array((0.0, -17.0, 25.0)), RIGHT, FRONT_N)
    a = np.linspace(0, 2 * math.pi, 37)
    for d in ((0.0, 1.4), (-9.0, -7.6)):
        kit.molding(
            f, "timber", np.stack((16.6 * np.cos(a), 16.6 * np.sin(a)), -1), 2.0, d, wood * 0.9
        )
        kit.molding(
            f, "timber", np.stack((13.2 * np.cos(a), 13.2 * np.sin(a)), -1), 1.0, d, wood * 0.8
        )
        for i in range(4):
            b = i * math.pi / 4 + 0.2
            c, s = 16 * math.cos(b), 16 * math.sin(b)
            kit.bar(f, "timber", (-c, -s), (c, s), 1.4, (d[0] + 0.1, d[1] + 0.2), wood)
    for i in range(36):
        b = a[i]
        g = Frame(
            f.o + np.array((15.4 * math.cos(b), 0, 15.4 * math.sin(b))),
            np.array((-math.sin(b), 0, math.cos(b))),
            FRONT_N,
            np.array((math.cos(b), 0, math.sin(b))),
        )
        kit.box(g, "planks", (-1.2, 1.2), (-0.3, 0.3), (-8, 0.4), kit.shade(wood, 0.25), "d", 0.08)
    kit.rod((0, -30, 25), (0, 10, 25), 3.0, "timber", dark)
    # The turning head
    for side in (-1, 1):
        o = np.array((-29.0 if side < 0 else 29.0, side * -1 * 0, 0))
        del o
        u = RIGHT * -side
        v = np.array((0, -side * 0.62, 0.785))
        q = np.array((29.0 * side, side * 22.0, 53.0))
        kit.quad(
            "planks",
            np.array((q, q + u * 58, q + u * 58 + v * 35.5, q + v * 35.5)) - UP * 0.3,
            dark,
        )
        kit.tiles(
            "planks",
            q,
            u,
            v,
            58,
            35.5,
            hex_color(0x7D5A40),
            (3.2, 4.0),
            (0, 12),
            (0, 12),
            0.4,
            0.24,
            0.1,
        )
    for x in (-1, 1):
        kit.quad(
            "planks",
            np.array(((x * 28.6, -21.5, 53.4), (x * 28.6, 21.5, 53.4), (x * 17, 0, 80.6))),
            hex_color(0x6B4A33),
        )
    kit.rod((-17.5, 0, 81), (17.5, 0, 81), 1.6, "timber", dark)
    # The jib, its stay, the rope
    for y in (-3.0, 3.0):
        kit.rod((10, y - 10, 58), (-62, y * 0.3 - 16, 124), 3.0, "timber", wood)
    for i in range(6):
        t = 0.25 + i * 0.13
        p = np.array((10 - 72 * t, -10.0 - 6 * t, 58 + 66 * t))
        w = 3.0 * (1 - 0.7 * t)
        kit.rod((p[0], p[1] - w, p[2]), (p[0], p[1] + w, p[2]), 1.2, "timber", dark)
    kit.rod((-8, -8, 90), (-52, -14, 114), 1.4, "timber", dark)
    kit.rod((-10, -6, 70), (-8, -8, 90), 2.2, "timber", dark)
    g = Frame(np.array((-62.0, -16.0, 123.0)), RIGHT, FRONT_N)
    kit.molding(
        g,
        "timber",
        np.stack((2.6 * np.cos(a[::3]), 2.6 * np.sin(a[::3])), -1),
        1.0,
        (-1.2, 1.2),
        dark,
    )
    kit.rod((-8, -8, 91), (-61, -16, 126), 0.5, "linen", hex_color(0x8A7550))
    kit.blob("glass", np.array(((0.0, -13.0, 42.0),)), np.array((1.6,)), CANDLE * 1.5)
    mark(kit, "hook", -64.6, -16, 123)


def castle(kit: Kit) -> None:
    """Local origin: middle of the rock on which it stands."""
    rng = kit.rng
    s = hex_color(0xCDBD9C)
    roof = hex_color(0x4F6078)
    f = Frame(np.array((-46.0, -20.0, 0)), RIGHT, FRONT_N)
    kit.wall(f, "rubble", (0, 92), (-24, 17), s)
    merlons(kit, f, 92, 17, 4.0, "rubble", s)
    for u in (12, 30, 60, 78):
        slit(kit, f, u, 5, "rubble", s, True)

    def block(x: float, y: float, w: float, d: float, h: float, crown: bool = True) -> Frame:
        g = Frame(np.array((x, y, 0)), RIGHT, FRONT_N)
        kit.wall(g, "rubble", (0, w), (-24, h), s)
        for q, long in (
            (Frame(np.array((x, y + d, 0)), -BACK, -RIGHT), d),
            (Frame(np.array((x + w, y, 0)), BACK, RIGHT), d),
        ):
            kit.wall(q, "rubble", (0, long), (-24, h), s)
            if crown:
                merlons(kit, q, long, h, 3.4, "rubble", s)
        if crown:
            corbels(kit, g, w, h - 0.5, 1.6, "rubble", s)
            kit.box(g, "rubble", (-1.6, w + 1.6), (h - 0.5, h + 1), (-d - 1, 1.8), s, "u", 0.3)
            merlons(
                kit,
                Frame(g.o + np.array((-1.6, -1.6, 0)), RIGHT, FRONT_N),
                w + 3.2,
                h + 1,
                3.6,
                "rubble",
                s,
            )
        return g

    # Keep
    g = block(-30, 0, 32, 28, 84)
    for z in (30, 50, 66):
        window(kit, g, 8, z, 3.4, 7, s, lit=0.6)
        window(kit, g, 21, z, 3.4, 7, s, lit=0.4)
    hip_roof(kit, (-21, 7, 84), 14, 14, 7, roof)
    kit.rod((-14, 14, 90), (-14, 14, 112), 0.7, "iron", hex_color(0x2A2624))
    # Hall
    g = block(4, -6, 44, 22, 40, False)
    for i in range(5):
        window(kit, g, 4 + i * 8.2, 22, 4.4, 10, s, lit=float(rng.random() < 0.8))
        window(kit, g, 4 + i * 8.2, 6, 4.0, 7, s)
    hip_roof(kit, (2, -8, 40), 48, 26, 27, roof, 9)
    round_tower(kit, 54, -4, 8.5, 58, 34, "rubble", s, roof, foot=-26)
    round_tower(kit, -46, -14, 8, 34, 26, "rubble", s, roof, foot=-26)
    round_tower(kit, 24, 22, 6.0, 92, 30, "rubble", s, roof, foot=-26)
    # The way up: an outer gate on the shoulder, and a wall that climbs to the castle
    for i in range(7):
        x = -92 + i * 7.0
        kit.box(
            Frame(np.array((x, -16 + i * 0.6, 0)), RIGHT, FRONT_N),
            "rubble",
            (0, 7.4),
            (-60 + i * 3, -22 + i * 5.0),
            (-3, 0),
            kit.shade(s, 0.08),
            "u",
            0.3,
        )
        kit.box(
            Frame(np.array((x + 1.5, -16 + i * 0.6, 0)), RIGHT, FRONT_N),
            "rubble",
            (0, 3.6),
            (-22 + i * 5.0, -18 + i * 5.0),
            (-3, 0),
            kit.shade(s, 0.08),
            "u",
            0.3,
        )
    q = block(-104, -22, 17, 14, -2)
    curve = kit.arch(q, "rubble", (4.5, -24, 12.5, -10), s, False, 0.3, 0.3)
    kit.molding(q, "rubble", curve, 1.0, (0, 0.9), s)
    kit.quad(
        "planks",
        q.at(np.array((4.5, 12.5, 12.5, 4.5)), np.array((-30, -30, -10, -10)), np.full(4, 0.2)),
        TIMBERS[3] * 0.3,
    )
    for x, z in ((54, 40), (-46, 20)):
        kit.quad(
            "glass",
            np.array(((x - 1, -30, z), (x + 1, -30, z), (x + 1, -30, z + 5), (x - 1, -30, z + 5)))
            + np.array((0, {54: 17.3, -46: 7.6}[x], 0)),
            np.append(CANDLE, 1.0),
        )


def hip_roof(
    kit: Kit,
    o: tuple[float, float, float],
    w: float,
    d: float,
    h: float,
    tint: np.ndarray,
    inset: float | None = None,
) -> None:
    """A roof with four slopes over a rectangle. The ridge is `inset` shorter on both sides."""
    inset = min(w, d) / 2 if inset is None else inset
    x, y, z = o
    a, b = np.array((x + inset, y + d / 2, z + h)), np.array((x + w - inset, y + d / 2, z + h))
    corners = [
        np.array((x, y, z)),
        np.array((x + w, y, z)),
        np.array((x + w, y + d, z)),
        np.array((x, y + d, z)),
    ]
    for p, q, m, inl, inr in (
        (corners[0], corners[1], (a + b) / 2, inset, inset),
        (corners[1], corners[2], b, d / 2, d / 2),
        (corners[2], corners[3], (a + b) / 2, inset, inset),
        (corners[3], corners[0], a, d / 2, d / 2),
    ):
        side = q - p
        width = float(np.linalg.norm(side))
        u = side / width
        up = m - (p + q) / 2
        up = up - u * float(up @ u)
        run = float(np.linalg.norm(up))
        kit.quad(
            "slate",
            np.array((p, q, p + up + u * (width - inr), p + up + u * inl)) - UP * 0.3,
            tint * 0.5,
        )
        kit.tiles(
            "slate",
            p,
            u,
            up / run,
            width,
            run,
            tint,
            (2.0, 2.6),
            (0, inl),
            (0, inr),
            0.24,
            0.16,
            0.02,
        )
    if float(np.linalg.norm(b - a)) > 1:
        kit.ridge("slate", a, b, 1.0, tint * 0.8)
    for p, q in ((corners[0], a), (corners[1], b)):
        kit.ridge("slate", p, q, 0.8, tint * 0.8)
    for p in (a, b):
        kit.rod(tuple(p), tuple(p + UP * 7), 0.5, "gold", hex_color(0xC99A38))
        kit.blob("gold", (p + UP * 3)[None], np.array((0.8,)), hex_color(0xE8B040))


def windmill(kit: Kit) -> None:
    """A post mill: a boarded box that turns on a trestle. The launcher turns the sails."""
    wood, old = hex_color(0x7C6248), hex_color(0x5A4636)
    for a in (0.5, 2.07):  # crossed beams on stones
        c, s = math.cos(a), math.sin(a)
        kit.rod((-13 * c, -13 * s, 0), (13 * c, 13 * s, 0), 2.4, "timber", old)
        for q in (-1, 1):
            kit.blob(
                "ashlar",
                np.array(((q * 12.5 * c, q * 12.5 * s, -1.8),)),
                np.array(((2.6, 2.6, 2.2),)),
                STONE * 0.7,
            )
            kit.rod((q * 11 * c, q * 11 * s, 1), (q * 1.4 * c, q * 1.4 * s, 13), 1.8, "timber", old)
    kit.turned("timber", (0, 0, -1), [(2.2, 0), (2.0, 20)], old, 12)
    z0, z1, w, d = 13.0, 41.0, 11.0, 13.0
    f = Frame(np.array((-w, -d, 0.0)), RIGHT, FRONT_N)
    for g, long in (
        (f, 2 * w),
        (Frame(np.array((-w, d, 0.0)), -BACK, -RIGHT), 2 * d),
        (Frame(np.array((w, -d, 0.0)), BACK, RIGHT), 2 * d),
        (Frame(np.array((w, d, 0.0)), -RIGHT, BACK), 2 * w),
    ):
        n = int(long / 2)
        for i in range(n):
            kit.box(
                g,
                "planks",
                (long * i / n, long * (i + 1) / n - 0.1),
                (z0, z1),
                (-0.8, 0),
                kit.shade(wood, 0.22),
                "z",
                0.1,
            )
        for z in (z0, z1 - 1):
            kit.box(g, "timber", (-0.4, long + 0.4), (z, z + 1.5), (-0.6, 0.5), old, "u", 0.15)
    window(kit, f, 4.2, 20, 3.4, 4.4, old, lit=1)
    pitch = math.radians(56)
    run = (w + 2) / math.cos(pitch)
    for side in (-1, 1):
        o = np.array(
            (side * (w + 2), -d - 2 if side > 0 else d + 2, z1 - 2 * math.tan(pitch) + 1.6)
        )
        v = np.array((-side * math.cos(pitch), 0, math.sin(pitch)))
        u = BACK * side
        kit.quad(
            "planks",
            np.array((o, o + u * (2 * d + 4), o + u * (2 * d + 4) + v * run, o + v * run))
            - UP * 0.3,
            old,
        )
        kit.tiles(
            "planks",
            o,
            u,
            v,
            2 * d + 4,
            run,
            hex_color(0x8A7458),
            (1.6, 2.6),
            thick=0.2,
            spread=0.2,
            moss=0.1,
        )
        tri = np.array(
            ((-w, side * d, z1), (w, side * d, z1), (0, side * d, z1 + w * math.tan(pitch)))
        )
        kit.quad("planks", tri, wood * 0.9)
    # Stair and tail beam at the back
    for y in (-3, 3):
        kit.rod((w + 1, y, 14), (w + 19, y + 3, -4), 1.0, "timber", old)
    for i in range(9):
        t = (i + 0.5) / 9
        kit.rod(
            (w + 1 + 18 * t, -3 + 3 * t, 14 - 18 * t),
            (w + 1 + 18 * t, 3 + 3 * t, 14 - 18 * t),
            0.8,
            "timber",
            wood,
        )
    kit.rod((w, 1, 17), (w + 27, 5, -1), 1.6, "timber", old)
    kit.rod((-2, -d - 3, 37), (-2, 0, 38), 2.0, "timber", old)
    mark(kit, "mill", -2, -d - 3, 37)


# ---- The land ----


def land(kit: Kit) -> None:
    """The slope under the houses."""
    sx = np.linspace(-90, 1290, 460)
    if kit.layer == "front":
        y = np.concatenate((np.linspace(52, 120, 40), np.linspace(124, 200, 20)))
    else:
        y = np.linspace(170, 720, 90)
    gy, gx = np.meshgrid(y, sx, indexing="ij")
    k = depth_scale(gy)
    sy = slope(gx, gy) - 2.0 * (fbm(gx / 24, gy / 24, 3, 3) - 0.5)
    p = np.stack((MID + (gx - MID) * k, gy, EYE + (WATER - sy - EYE) * k), -1)
    green = hex_color(0x6E8E3C)
    worn = hex_color(0x8F7A55)
    t = fbm(gx / 40, gy / 30, 3, 9)[:-1, :-1, None]
    kit.grid("grass", p, p[..., :2], np.where(t > 0.62, worn, green * (0.75 + 0.6 * t)))


def quay(kit: Kit) -> None:
    f = Frame(np.array((0.0, -6.0, 0)), RIGHT, FRONT_N)
    x0, x1 = -140.0, 1340.0
    kit.wall(f, "quay", (x0, x1), (-10, 5.6), hex_color(0x8E8A78))
    kit.quad(
        "cobble",
        np.array(((x0, -5, 7), (x1, -5, 7), (x1, 54, 7.6), (x0, 54, 7.6))),
        hex_color(0xB3A58A),
    )
    # The back of the quay is open where the steps to the church begin.
    way = [at(sx, 556, 53.0)[0] for sx in (911.0, 961.0)]
    for span in ((x0, way[0]), (way[1], x1)):
        kit.wall(
            Frame(np.array((0.0, 53.0, 0)), RIGHT, FRONT_N), "stone", span, (4, 24), STONE * 0.7
        )
    x = x0
    while x < x1:
        w = float(kit.rng.uniform(11, 19))
        kit.box(
            f,
            "ashlar",
            (x, x + w - 0.3),
            (5.4, 7.6),
            (-5, 1.0),
            kit.shade(ASHLAR * 0.9, 0.15),
            "u",
            0.45,
        )
        x += w
    for x in (742, 884, 1032, 1106, 640, 480, 300, 120):
        px, py, pz = at(x + 2, 0, -1)
        del pz
        kit.turned(
            "iron",
            (px, py, 7.4),
            [(2.4, 0), (1.9, 0.8), (1.6, 4), (2.6, 5.4), (2.4, 6.6), (0.02, 7.2)],
            hex_color(0x35322F),
            14,
        )
    # Rings and stains on the wall
    a = np.linspace(0, 2 * math.pi, 13)
    for x in range(60, 1240, 74):
        kit.molding(
            f,
            "iron",
            np.stack((x + 1.7 * np.cos(a), 1.6 + 1.7 * np.sin(a)), -1),
            0.5,
            (0.2, 0.7),
            hex_color(0x3B322B),
        )
    # Stairs down to the water
    for i in range(5):
        kit.box(
            f,
            "ashlar",
            (1068 + i * 0.0, 1088),
            (4.4 - i * 1.7, 6.2 - i * 1.7),
            (-1, 2.4 + i * 2.0),
            ASHLAR * 0.85,
            "u",
            0.3,
        )


def vines(kit: Kit) -> None:
    """A small vineyard and gardens on the slope inside the wall."""
    rng = kit.rng
    rows = []
    for j in range(6):
        y = 74 + j * 11.0
        for x in np.arange(696, 772, 6.4):
            sx = x + (j % 2) * 3
            sy = float(slope(np.array(sx), np.array(y)))
            px, py, pz = at(sx, sy, y)
            kit.rod((px, py, pz - 1), (px, py, pz + 7), 0.5, "timber", TIMBERS[2])
            m = 16
            p = np.stack(
                (
                    px + rng.normal(0, 2.2, m),
                    py + rng.normal(0, 0.9, m),
                    pz + 3.6 + rng.normal(0, 1.7, m).clip(-3, 4),
                ),
                -1,
            )
            rows.append(p)
    p = np.concatenate(rows)
    kit.leaves("leaf", p, np.tile(np.array((0, -0.8, 0.7)), (len(p), 1)), 0.85, hex_color(0x5B8234))


def path(kit: Kit, points: list[tuple[float, float]], wide: float, wider: float = 0.0) -> None:
    """A paved way over the slope, through points given as window x and depth."""
    q = np.array(points, float)
    t = np.linspace(0, len(q) - 1, 40 * (len(q) - 1))
    sx = np.interp(t, np.arange(len(q)), q[:, 0]) + 2.4 * np.sin(t * 5)
    y = np.interp(t, np.arange(len(q)), q[:, 1])
    way = np.stack((np.gradient(sx), np.gradient(y)), -1)
    way /= np.linalg.norm(way, axis=1)[:, None]
    lines = []
    for side in np.linspace(-1, 1, 5):
        edge = (
            side
            * (wide + (max(wider, wide) - wide) * t / t[-1])
            * (1 + 0.16 * noise(t * 7, side, 4))
        )
        px, py = sx - way[:, 1] * edge, y + way[:, 0] * edge * 1.6
        k = depth_scale(py)
        lines.append(
            np.stack(
                (
                    MID + (px - MID) * k,
                    py,
                    EYE + (WATER - slope(px, py) - EYE) * k + 0.5 + 0.35 * (1 - side * side),
                ),
                -1,
            )
        )
    p = np.stack(lines)
    kit.grid("cobble", p, p[..., :2], hex_color(0xA99A80))
    for i in range(0, len(t), 2):
        for j in (0, -1):
            kit.blob(
                "ashlar",
                (p[j, i] + kit.rng.normal(0, 0.3, 3))[None],
                np.array((float(kit.rng.uniform(0.6, 1.2)),)),
                kit.shade(STONE * 0.8, 0.2),
            )


def meadow(kit: Kit, near: float = 54.0, far: float = 180.0, m: int = 150000) -> None:
    """Grass, flowers and herbs between the wall and the houses."""
    rng = kit.rng
    sx, y = rng.uniform(-20, 1220, m), near + (far - near) * rng.random(m) ** 1.2
    keep = (fbm(sx / 16, y / 16, 3, 31) > 0.34) & (np.abs(sx - 938) >= 25)
    keep &= ~((sx > CHURCHYARD[0]) & (sx < CHURCHYARD[1]) & (y > CHURCHYARD[2]) & (y < 200))
    sx, y = sx[keep], y[keep]
    k = depth_scale(y)
    p = np.stack((MID + (sx - MID) * k, y, EYE + (WATER - slope(sx, y) - EYE) * k + 0.5), -1)
    m = len(p)
    lean = rng.normal(0, 0.45, (m, 2))
    tall = (1.0 + 2.2 * fbm(sx / 22, y / 22, 2, 8) ** 2) * rng.uniform(0.6, 1.3, m)
    tip = p + np.stack((lean[:, 0] * tall, lean[:, 1] * tall, tall), -1)
    side = np.stack((np.full(m, 0.24), rng.normal(0, 0.1, m), np.zeros(m)), -1)
    v = np.stack((p - side, p + side, tip), 1).reshape(-1, 3)
    tone = fbm(sx / 30, y / 26, 3, 9)[:, None]
    color = (hex_color(0x5E8230) * (1 - tone) + hex_color(0xA3A650) * tone) * rng.uniform(
        0.7, 1.3, (m, 1)
    )
    kit.add("leaf", v, np.arange(3 * m).reshape(m, 3), np.zeros((m, 3, 2)), color)
    for color_, seed, share in (
        (0xF4F0E6, 3, 0.62),
        (0xD8392C, 4, 0.7),
        (0xF0C23A, 5, 0.66),
        (0x7C6BC4, 6, 0.72),
    ):
        pick = (fbm(sx / 12, y / 12, 2, seed * 40) > share) & (rng.random(m) < 0.25)
        kit.blob("paint", tip[pick], rng.uniform(0.22, 0.42, int(pick.sum())), hex_color(color_))


def gardens(kit: Kit) -> None:
    """Beds of cabbage, a well, haystacks, wood piles, beehives and fences."""
    rng = kit.rng

    def spot(sx: float, y: float) -> tuple[float, float, float]:
        return at(sx, float(slope(np.array(sx), np.array(y))), y)

    for sx, y in ((792, 84), (1016, 106), (606, 112), (342, 114), (146, 114), (90, 100)):
        for j in range(4):
            for i in range(9):
                px, py, pz = spot(sx + i * 3.3, y + j * 6.5)
                n = 14
                a = rng.uniform(0, 6.28, n)
                q = np.stack(
                    (px + 0.8 * np.cos(a), py + 0.8 * np.sin(a), pz + rng.uniform(0.4, 1.4, n)), -1
                )
                kit.leaves(
                    "leaf",
                    q,
                    np.stack((np.cos(a), np.sin(a), np.full(n, 0.8)), -1),
                    0.85,
                    hex_color((0x7FA04A, 0x5A8A5A, 0x8A9A3A, 0x4E7A3A)[j]),
                )
            px, py, pz = spot(sx + 13, y + j * 6.5 + 3)
            kit.box(
                Frame(np.array((px - 16, py, pz)), RIGHT, FRONT_N),
                "timber",
                (0, 32),
                (-0.6, 0.6),
                (-0.5, 0.5),
                hex_color(0x4A3626),
                "u",
                0.1,
            )
    for sx, y in ((1096, 132), (770, 128), (420, 100), (244, 128)):
        px, py, pz = spot(sx, y)
        kit.turned(
            "thatch",
            (px, py, pz - 1),
            [(5.2, 0), (5.9, 3), (5.2, 7), (3.2, 10.4), (0.8, 12.6), (0.02, 13)],
            hex_color(0xC2A052),
            20,
        )
        kit.rod((px, py, pz + 10), (px, py, pz + 16), 0.5, "timber", TIMBERS[2])
    px, py, pz = spot(1012, 82)  # the well
    kit.turned("stone", (px, py, pz - 1), [(5.2, 0), (5.2, 5.4), (4.0, 5.4), (4.0, 0.5)], STONE, 24)
    for x in (-4.6, 4.6):
        kit.rod((px + x, py, pz + 4), (px + x, py, pz + 15), 1.0, "timber", TIMBERS[2])
    kit.rod((px - 5.4, py, pz + 11), (px + 5.4, py, pz + 11), 1.1, "timber", TIMBERS[0])
    for side in (-1, 1):
        kit.tiles(
            "clay",
            np.array((px - 7.5 if side < 0 else px + 7.5, py + side * 6, pz + 13.4)),
            RIGHT * -side,
            np.array((0, -side * 0.72, 0.69)),
            15,
            8.4,
            ROOFS[2],
        )
    for sx, y in ((1126, 134), (522, 126), (30, 128)):
        px, py, pz = spot(sx, y)
        for j in range(5):
            for i in range(9 - j % 2):
                c = (px + (i + 0.5 * (j % 2)) * 1.7, py, pz + 0.8 + j * 1.45)
                kit.rod(
                    (c[0], c[1] - 3, c[2]),
                    (c[0], c[1] + 3, c[2]),
                    1.5,
                    "timber",
                    kit.shade(hex_color(0x9A7A55), 0.3),
                )
    for sx in (1022, 1029, 1036):
        px, py, pz = spot(sx, 134)
        kit.turned(
            "thatch",
            (px, py, pz + 2),
            [(2.6, 0), (2.8, 1.6), (2.2, 3.6), (0.9, 5), (0.02, 5.3)],
            hex_color(0xCDAA5C),
            16,
        )
        kit.box(
            Frame(np.array((px - 3, py - 2.6, pz)), RIGHT, FRONT_N),
            "planks",
            (0, 6),
            (0, 2),
            (-5.4, 0),
            TIMBERS[2],
            "u",
            0.1,
        )
    for u0, u1, y in ((776, 822, 80), (1008, 1040, 94), (330, 378, 110), (130, 178, 110)):
        for sx in np.arange(u0, u1, 2.2):
            px, py, pz = spot(float(sx), y)
            kit.box(
                Frame(np.array((px, py, pz)), RIGHT, FRONT_N),
                "planks",
                (-0.55, 0.55),
                (-1, 4.6 + float(rng.uniform(-0.5, 0.5))),
                (-0.2, 0.2),
                kit.shade(hex_color(0x9B8566), 0.25),
                "z",
                0.1,
            )
        for h in (1.4, 3.4):
            a, b = spot(u0, y), spot(u1, y)
            kit.rod(
                (a[0], a[1] + 0.4, a[2] + h),
                (b[0], b[1] + 0.4, b[2] + h),
                0.5,
                "timber",
                TIMBERS[2],
            )


def tree_model(kit: Kit, form: int) -> None:
    """A broad leaved tree, 40 units high, at the origin."""
    rng = kit.rng
    bark = hex_color(0x6B5240)
    high = (40.0, 38.0, 42.0, 40.0, 44.0, 36.0)[form]
    wide = (13.5, 15.0, 11.0, 14.0, 9.0, 15.5)[form]
    low = (0.32, 0.28, 0.26, 0.36, 0.2, 0.3)[form]
    kit.turned(
        "timber",
        (0, 0, 0),
        [(2.6, -3), (1.7, 1), (1.3, high * 0.25), (0.9, high * 0.5), (0.3, high * 0.8)],
        bark,
        12,
    )
    n = 24
    mid = high * (1 + low) / 2
    half = high * (1 - low) / 2
    d = rng.normal(0, 1, (n, 3))
    d /= np.linalg.norm(d, axis=1)[:, None]
    q = d * rng.uniform(0.45, 0.8, n)[:, None]
    taper = 1 - 0.38 * np.clip(q[:, 2], -0.3, 1)
    centers = np.stack((q[:, 0] * wide * taper, q[:, 1] * wide * taper, mid + q[:, 2] * half), -1)
    green = hex_color((0x5C8432, 0x4E7A34, 0x6E8E3C, 0x47703A, 0x7A9444, 0x587F2E)[form])
    for c in centers:
        kit.rod(
            (0, 0, float(min(high * 0.62, max(high * 0.2, c[2] - 6)))),
            tuple(float(v) for v in c),
            0.6,
            "timber",
            bark,
        )
        r = wide * float(rng.uniform(0.32, 0.5))
        kit.blob("leaf", c[None], np.array((r * 0.72,)), green * 0.28)
        m = int(r * r * 13)
        w = rng.normal(0, 1, (m, 3))
        w /= np.linalg.norm(w, axis=1)[:, None]
        p = c + w * r * rng.uniform(0.72, 1.12, m)[:, None]
        kit.leaves("leaf", p, w, 0.72, green * float(rng.uniform(0.75, 1.3)))


def orchard(kit: Kit) -> None:
    """Old fruit trees on the slope: in blossom in spring, heavy with apples in autumn."""
    rng = kit.rng
    bark = hex_color(0x5E4B3E)
    for sx, y, h in (
        (760, 122, 36),
        (788, 96, 33),
        (828, 112, 38),
        (868, 98, 34),
        (896, 112, 37),
        (978, 112, 36),
        (1004, 94, 32),
        (354, 132, 36),
        (384, 104, 34),
        (236, 100, 34),
    ):
        px, py, pz = at(sx, float(slope(np.array(float(sx)), np.array(float(y)))), y)
        root = np.array((px, py, pz - 1))
        fork = root + np.array((float(rng.normal(0, 2)), 0, h * 0.34))
        kit.rod(tuple(root), tuple(fork), 2.0, "timber", bark)
        for _ in range(13):
            a = float(rng.uniform(0, 6.28))
            out = h * float(rng.uniform(0.18, 0.42))
            c = fork + np.array(
                (out * math.cos(a) * 1.25, out * math.sin(a), h * float(rng.uniform(0.2, 0.58)))
            )
            bend = (fork + c) / 2 + np.array((0, 0, -h * 0.05)) + rng.normal(0, 0.8, 3)
            kit.rod(tuple(fork), tuple(bend), 1.1, "timber", bark)
            kit.rod(tuple(bend), tuple(c), 0.7, "timber", bark)
            m = 260
            w = rng.normal(0, 1, (m, 3))
            w /= np.linalg.norm(w, axis=1)[:, None]
            r = h * float(rng.uniform(0.15, 0.23))
            p = c + w * r * rng.uniform(0.3, 1.15, m)[:, None] * np.array((1.2, 1.1, 0.8))
            low = np.clip(0.62 + 0.5 * w[:, 2:], 0.35, 1.1)
            kit.leaves("orchard", p, w + UP * 0.3, 0.8, hex_color(0x5E8638) * low)
            kit.blob("apple", p[:7] - UP * 0.6, np.full(7, 0.6), hex_color(0x5E8638))


def bushes(kit: Kit, spots: list[tuple[float, float, float]]) -> None:
    rng = kit.rng
    for sx, y, r in spots:
        px, py, pz = at(sx, float(slope(np.array(sx), np.array(y))), y)
        m = int(260 * r / 5)
        d = rng.normal(0, 1, (m, 3))
        d /= np.linalg.norm(d, axis=1)[:, None]
        q = np.array((px, py, pz + r * 0.6)) + d * r * rng.uniform(0.75, 1.08, m)[
            :, None
        ] * np.array((1.1, 1.0, 0.85))
        kit.leaves("leaf", q, d, 0.9, hex_color(0x46702C) * rng.uniform(0.8, 1.3))


def hills(kit: Kit) -> None:
    """Rolling land behind the town, and mountains at the end of the world."""
    sx = np.linspace(-120, 1320, 720)
    t = np.linspace(0, 1, 200)
    y = 720 + 2300 * t**1.5
    gy, gx = np.meshgrid(y, sx, indexing="ij")
    s = np.clip((gy - 720) / 1080, 0, 1)
    s = s * s * (3 - 2 * s)
    top = ridge(gx)
    sy = 512 * (1 - s) + top * s + np.clip((gy - 1900) / 900, 0, 1) * 60
    sy = sy - 14 * s * (fbm(gx / 60, gy / 160, 4, 4) - 0.5)
    k = depth_scale(gy)
    p = np.stack((MID + (gx - MID) * k, gy, EYE + (WATER - sy - EYE) * k), -1)
    # Fields in strips, as the villages shared them
    c, r = gx[:-1, :-1], gy[:-1, :-1]
    field_id = (
        np.floor(c / 66 + 0.6 * np.sin(r / 170)).astype(int) * 31
        + np.floor(r / 190 + 0.4 * np.sin(c / 90)).astype(int) * 57
    )
    strip = np.floor((c * (0.5 + field_id % 3 * 0.2) + r * 0.16 * (field_id % 5 - 2)) / 5.5).astype(
        int
    )
    palette = np.array(
        [
            hex_color(v)
            for v in (
                0x7E9A45,
                0x94A850,
                0xC2AC58,
                0x6C8A3C,
                0xA98F52,
                0x88A24A,
                0xB7A95E,
                0x5F7F38,
            )
        ]
    )
    color = palette[(strip * 7 + field_id * 3) % 8]
    wild = (fbm(c / 50, r / 160, 3, 12) > 0.52)[..., None]
    color = np.where(wild, hex_color(0x728F40), color)
    kit.grid("grass", p, p[..., :2] / 3, color)


def mountains(kit: Kit) -> None:
    sx = np.linspace(-160, 1360, 1100)
    y = np.linspace(7000, 15000, 300)
    gy, gx = np.meshgrid(y, sx, indexing="ij")
    k = depth_scale(gy)
    x = MID + (gx - MID) * k
    form = fbm(x / 2600, gy / 2600, 7, 21, True) * 0.72 + fbm(x / 900, gy / 900, 5, 8, True) * 0.28
    rise = np.interp(
        gx,
        (-160, 80, 300, 500, 670, 800, 940, 1110, 1360),
        (0.8, 0.95, 0.62, 0.74, 0.60, 0.66, 0.62, 0.50, 0.62),
    )
    into = np.sin(np.clip((gy - 7000) / 6500, 0, 1) * math.pi * 0.62)
    high = 95 + 330 * into * rise * form**1.25
    z = EYE + (high - EYE) * k
    kit.grid("rock", np.stack((x, gy, z), -1), np.stack((x, gy), -1), hex_color(0x7E8288))


def crag(kit: Kit, sx: float, sy: float, y: float, w: float, h: float) -> None:
    """A rock that carries the castle: ledges near the top, scree at the foot."""
    a = np.linspace(0, 2 * math.pi, 420)
    t = np.linspace(0, 1, 170)
    gt, ga = np.meshgrid(t, a, indexing="ij")
    k = float(depth_scale(y))
    ox, oy, oz = at(sx, sy, y)
    c, d = np.cos(ga), np.sin(ga)
    ribs = fbm(c * 3.1 + 9, d * 3.1 + gt * 1.4, 6, 77, True)
    ledge = np.abs(np.modf(gt * 6 + 1.4 * fbm(c * 2 + 4, d * 2, 2, 3))[0] - 0.5)
    west = np.exp(-(((ga - math.pi) / 0.55) ** 2))  # a shoulder that carries the road to the gate
    r = (
        w * k * (0.47 + 0.74 * gt**0.9) * (0.76 + 0.52 * ribs)
        + 6 * k * ledge * (1 - gt)
        + w * k * 0.62 * west * (1 - 0.35 * gt)
    )
    rim = (fbm(c * 3 + 2, d * 3 + 5, 4, 15) - 0.62) * 26 * k * (1 - gt) - 34 * k * west * (
        1 - gt
    ) ** 2
    z = rim - h * k * gt**1.15 * (0.92 + 0.16 * fbm(c * 5 + 3, d * 5 + gt * 9, 4, 5))
    p = np.stack((ox + r * c, oy + r * 0.62 * d, oz + z), -1)
    up = np.clip(
        1.25 - np.abs(np.gradient(z, axis=0)) / (np.abs(np.gradient(r, axis=0)) + 0.5) * 0.5, 0, 1
    )
    green = (np.clip(up * fbm(ga * 5, gt * 14, 3, 6) * 1.7 - 0.35, 0, 0.8) * (0.25 + gt))[
        :-1, :-1, None
    ]
    kit.grid(
        "cliff",
        p,
        np.stack((ga * w * k * 0.6, z), -1),
        hex_color(0xA39783) * (1 - green) + hex_color(0x5F7A36) * green,
        False,
    )
    turns = np.array(
        (
            (5.75, 0.80),
            (5.0, 0.68),
            (4.1, 0.60),
            (3.75, 0.54),
            (4.3, 0.46),
            (5.1, 0.38),
            (5.35, 0.33),
            (4.8, 0.27),
            (4.0, 0.19),
            (3.45, 0.11),
            (3.2, 0.05),
        )
    )
    q = np.linspace(0, len(turns) - 1, 150)
    ra, rt = np.interp(q, np.arange(len(turns)), turns[:, 0]), np.interp(
        q, np.arange(len(turns)), turns[:, 1]
    )
    way = p[(rt * 169).astype(int), (ra / (2 * math.pi) * 419).astype(int)].copy()
    for i in range(3):
        soft = np.convolve(np.pad(way[:, i], 6, "edge"), np.ones(13) / 13, "valid")
        way[:, i] = soft
    out = np.stack((np.cos(ra), np.sin(ra), 0 * ra), -1)
    inner, outer = way - out * 6 * k, way + out * 6.5 * k
    kit.grid(
        "cobble",
        np.stack((outer, inner)) + UP * 0.8,
        np.stack((outer, inner))[..., :2],
        hex_color(0xB3A58A),
        False,
    )
    for i in range(len(q) - 1):
        a_, b_ = outer[i], outer[i + 1]
        foot = UP * k * (11 + 5 * float(kit.rng.random()))
        top = UP * k * (4.2 if i % 3 else 5.6)
        kit.quad(
            "rubble",
            np.array((a_ - foot, b_ - foot, b_ + top, a_ + top)),
            kit.shade(STONE * 0.9, 0.12),
        )
        kit.rod(tuple(a_ + top), tuple(b_ + top), 1.6 * k, "rubble", STONE)
    edge = p[0]
    middle = np.broadcast_to(np.array((ox, oy, oz - 6 * k)), edge.shape)
    kit.grid(
        "cliff",
        np.stack((middle, edge)),
        np.stack((middle, edge))[..., :2],
        hex_color(0x8F8668),
        False,
    )


def row(
    kit: Kit,
    start: float,
    end: float,
    y: float,
    lift: float,
    gaps: list[tuple[float, float]],
    smokes: bool,
    deep: float,
    taller: int = 0,
) -> None:
    """Houses along the slope. They stand in groups that follow bent streets, and leave the `gaps` open."""
    rng = kit.rng
    x, n, left, yaw = start, 0, 0, 0.0
    gaps = sorted(gaps)
    while x < end:
        if left == 0:
            left = int(rng.integers(2, 5))
            yaw = float(rng.choice((-0.36, -0.24, -0.1, 0.08, 0.2, 0.34)))
        left -= 1
        gable = rng.random() < 0.6
        turn = (yaw if gable else yaw * 0.55) + float(rng.normal(0, 0.03))
        floors = max(2, min(4, int(rng.integers(2, 5)) - (1 if rng.random() < 0.4 else 0) + taller))
        w = float(rng.uniform(32, 46) if gable else rng.uniform(48, 70))
        d = deep if gable else deep * 0.8
        wide = w * math.cos(turn) + d * abs(math.sin(turn))
        hit = next((g for g in gaps if x + wide > g[0] and x < g[1]), None)
        if hit:
            x, left = hit[1], 0
            continue
        yy = y + float(rng.uniform(-10, 14))
        sy = (
            float(min(slope(np.array(q), np.array(yy)) for q in (x, x + wide / 2, x + wide))) + lift
        )
        k = float(depth_scale(yy))
        kit.place(at(x + (d * math.sin(turn) if turn > 0 else 0), sy, yy), k, turn, 1.0)
        smoke = smokes and n % 3 == 1
        if gable:
            gable_house(kit, w, d, floors, smokes=smoke)
        else:
            eaves_house(kit, w, d, floors, smokes=smoke)
        x += wide + float(rng.uniform(1.5, 6))
        n += 1
    kit.place((0, 0, 0))


def steps(
    kit: Kit,
    sx: float,
    y0: float,
    y1: float,
    sy0: float,
    sy1: float,
    wide0: float,
    wide1: float,
    n: int,
) -> None:
    """Stone steps between walls, from one height in the window to another. Marks the way for the procession."""
    rng = kit.rng
    edges = np.linspace(y0, y1, n + 1)
    levels = np.linspace(sy0, sy1, n + 1)[1:]
    for i in range(n):
        y = float(edges[i])
        w = (wide0 + (wide1 - wide0) * i / max(1, n - 1)) * float(depth_scale(y))
        px, py, pz = at(sx, float(levels[i]), y)
        low = at(sx, float(np.linspace(sy0, sy1, n + 1)[i]), y)[2]
        run = float(edges[i + 1] - edges[i]) + 0.8
        f = Frame(np.array((px - w / 2, py, 0)), RIGHT, FRONT_N)
        m = max(3, int(w / 8))
        for j in range(m):
            kit.box(
                f,
                "ashlar",
                (w * j / m, w * (j + 1) / m - 0.12),
                (low - 14, pz),
                (-run, 0),
                kit.shade(ASHLAR * 0.92, 0.1),
                "u",
                0.22,
            )
        kit.quad(
            "stone",
            f.at(
                np.array((0, w, w, 0)), np.array((low, low, pz - 0.5, pz - 0.5)), np.full(4, 0.06)
            ),
            STONE * 0.42,
        )
        for q in (-3.4, w):
            kit.box(
                f,
                "stone",
                (q, q + 3.4),
                (low - 18, pz + 4.0),
                (-run, 0),
                kit.shade(STONE, 0.08),
                "d",
                0.3,
            )
            kit.box(
                f,
                "ashlar",
                (q - 0.4, q + 3.8),
                (pz + 4.0, pz + 5.0),
                (-run, 0),
                kit.shade(ASHLAR, 0.06),
                "d",
                0.25,
            )
            if i in (0, n - 1):
                kit.box(
                    f,
                    "ashlar",
                    (q - 0.8, q + 4.2),
                    (low - 18, pz + 9),
                    (-3.8, 0.8),
                    ASHLAR,
                    "z",
                    0.4,
                )
                kit.blob("ashlar", f.at(q + 1.7, pz + 11, -1.5)[None], np.array((2.2,)), ASHLAR)
        marks.setdefault("steps", []).append(seen_at(np.array((px, py, pz))))
        if i % 5 == 3:
            m = 60
            for q in (-8, w + 8):
                c = f.at(
                    q + rng.normal(0, 3, m), pz - 1 + rng.uniform(0, 5, m), rng.normal(0, 3, m)
                )
                kit.leaves("leaf", c, np.tile(UP - BACK * 0.5, (m, 1)), 0.9, hex_color(0x4F7A32))


def torch(kit: Kit, sx: float, sy: float, y: float, tall: float, watt: float) -> None:
    """A torch on a pole."""
    x, yy, z = at(sx, sy, y)
    kit.rod((x, yy, z - 2), (x, yy, z + tall), 0.9, "timber", TIMBERS[1])
    kit.turned(
        "iron", (x, yy, z + tall), [(0.6, 0), (1.7, 1.8), (1.4, 1.8)], hex_color(0x2A2624), 8
    )
    kit.blob(
        "glass", np.array(((x, yy, z + tall + 2.8),)), np.array(((1.0, 1.0, 1.9),)), CANDLE * 2.2
    )
    flame(kit, np.array((x, yy - 2.4, z + tall + 3)), watt)
    marks.setdefault("torch", []).append(seen_at(np.array((x, yy, z + tall + 3))))


def granary(kit: Kit, w: float, d: float) -> None:
    """The warehouse of a merchant: loading doors above each other, a hoist, a painted mark on old plaster."""
    rng = kit.rng
    wall, wood = hex_color(0xD8C29A), TIMBERS[3]
    f = Frame(np.zeros(3), RIGHT, FRONT_N)
    h = 92.0
    doors = [(w / 2 - 4.6, z, w / 2 + 4.6, z + 13.0) for z in (26.0, 46.0, 66.0)]
    kit.wall(f, "old_plaster", (0, w), (20, h), wall, doors, 3.0)
    kit.wall(f, "stone", (0, w), (-26, 20), STONE, [(w / 2 - 7, -6, w / 2 + 7, 17)], 4.0)
    curve = kit.arch(f, "stone", (w / 2 - 7, -6, w / 2 + 7, 17), STONE, False, 4.0)
    kit.molding(
        f,
        "ashlar",
        np.concatenate(([[w / 2 - 7, -6]], curve, [[w / 2 + 7, -6]])),
        1.8,
        (-0.3, 1.0),
        ASHLAR,
    )
    kit.quad(
        "planks",
        f.at(
            np.array((w / 2 - 7, w / 2 + 7, w / 2 + 7, w / 2 - 7)),
            np.array((-6, -6, 17, 17)),
            np.full(4, -3.6),
        ),
        TIMBERS[2] * 0.6,
    )
    for k, q in enumerate(doors):
        kit.quad(
            "planks",
            f.at(
                np.array((q[0], q[2], q[2], q[0])),
                np.array((q[1], q[1], q[3], q[3])),
                np.full(4, -2.9),
            ),
            TIMBERS[1] * (0.15 if k == 1 else 0.7),
        )
        for a, b in ((q[0] - 4.7, q[0]), (q[2], q[2] + 4.7)):
            kit.box(
                f,
                "planks",
                (a, b),
                (q[1], q[3]),
                (0.1, 0.8),
                kit.shade(hex_color(0x7A3426), 0.15),
                "z",
                0.1,
            )
            for z in (q[1] + 2.4, q[3] - 3):
                kit.box(f, "iron", (a, b), (z, z + 0.5), (0.7, 1.0), hex_color(0x25211F), "u", 0.04)
        kit.box(
            f, "timber", (q[0] - 0.8, q[2] + 0.8), (q[1] - 1.2, q[1]), (-3, 2.0), wood, "u", 0.15
        )
    for z in (22.0, 43.0, 63.0, 84.0):
        kit.box(f, "timber", (-0.5, w + 0.5), (z - 2.2, z - 0.8), (-0.6, 0.7), wood, "u", 0.2)
    for z in (30.0, 50.0, 70.0):
        for u in (3.0, w - 6.4):
            if w > 34:
                window(kit, f, u, z, 3.2, 5, wood, lit=0.12)
    for q in (
        Frame(np.array((0, d, 0.0)), -BACK, -RIGHT),
        Frame(np.array((w, 0, 0.0)), BACK, RIGHT),
    ):
        kit.wall(q, "old_plaster", (0, d), (-26, h), wall)
        for z in (30.0, 50.0, 70.0):
            for i in range(3):
                window(kit, q, 7 + i * (d - 14) / 2.4, z, 3.2, 5, wood, lit=0.12)
    # The mark: a post with a cross stroke and a hook, faded red
    red = hex_color(0x8E3A2A)
    for a, b in (
        ((w - 9, 85), (w - 9, 96)),
        ((w - 12, 92), (w - 6, 92)),
        ((w - 9, 85), (w - 5.6, 88)),
    ):
        kit.bar(f, "paint", a, b, 1.0, (0, 0.15), red, 0.02)
    pitch = math.radians(57)
    rise = w / 2 * math.tan(pitch)
    tri = np.array(((0, h), (w, h), (w / 2, h + rise)))
    kit.quad("old_plaster", f.at(tri[:, 0], tri[:, 1], np.zeros(3)), wall, tri)
    kit.box(f, "timber", (-0.5, w + 0.5), (h - 0.6, h + 0.8), (-0.6, 0.8), wood, "u", 0.2)
    window(kit, f, w / 2 - 3, h + 7, 6, 8, wood, lit=0.3)
    # A roofed hoist beam and the sack on its rope
    top = h + rise
    kit.box(f, "timber", (w / 2 - 1.1, w / 2 + 1.1), (top - 9, top - 6.8), (-4, 12), wood, "d", 0.2)
    for side in (-1, 1):
        q = np.array(
            (
                f.at(w / 2 + side * 5, top - 7.0, 13),
                f.at(w / 2 + side * 5, top - 7.0, -2),
                f.at(w / 2, top + 1.0, -2),
                f.at(w / 2, top + 1.0, 13),
            )
        )
        kit.quad("clay", q, ROOFS[5])
    kit.rod(
        tuple(f.at(w / 2, top - 9, 9.6)),
        tuple(f.at(w / 2, 58, 9.6)),
        0.4,
        "linen",
        hex_color(0x9C8558),
    )
    c = f.at(w / 2, 49, 9.6)
    kit.turned(
        "linen",
        (float(c[0]), float(c[1]), float(c[2])),
        [(0.02, 0), (3.2, 0.6), (3.9, 3.4), (3.0, 6.6), (0.9, 8.2), (1.5, 9.4), (0.02, 9.2)],
        hex_color(0xC9AE7A),
        16,
    )
    run = (w / 2 + 3) / math.cos(pitch)
    zf = h - 3 * math.tan(pitch)
    for side in (-1, 1):
        o = np.array((w / 2 + side * (w / 2 + 3), -2.4 if side > 0 else d + 1, zf))
        v = np.array((-side * math.cos(pitch), 0, math.sin(pitch)))
        u = BACK * side
        kit.quad(
            "planks",
            np.array((o, o + u * (d + 3.4), o + u * (d + 3.4) + v * run, o + v * run)) - UP * 0.3,
            wood,
        )
        kit.tiles("clay", o, u, v, d + 3.4, run, ROOFS[7])
        kit.rod(
            (o[0], -2.4, zf - 0.4),
            (w / 2, -2.4, zf + run * math.sin(pitch) - 0.3),
            1.4,
            "timber",
            wood,
        )
    tip = np.array((w / 2, -2.6, zf + run * math.sin(pitch) + 0.1))
    kit.ridge("clay", tip, tip + BACK * (d + 3.6), 1.4, ROOFS[7])
    del rng


def build() -> dict[str, Kit]:
    front, back, far = Kit("front", 1400), Kit("back", 57), Kit("hills", 11)

    def on(
        kit: Kit,
        sx: float,
        y: float,
        lift: float = 0.0,
        scale: float = 1.0,
        yaw: float = 0.0,
        wobble: float = 0.0,
    ) -> None:
        high = min(float(slope(np.array(sx + q), np.array(y))) for q in (0.0, 18.0, 36.0))
        kit.place(at(sx, high + lift, y), float(depth_scale(y)) * scale, yaw, wobble)

    # Front: the quay with its market, the wall, the first row of houses
    land(front)
    quay(front)
    path(front, [(1063, 66), (1050, 84), (1006, 96), (962, 101), (936, 110)], 5.5, 11.0)
    path(front, [(950, 102), (890, 108), (840, 122), (826, 145)], 3.4)
    churchyard(front)
    path(front, [(655, 62), (640, 110), (560, 140), (420, 134), (260, 146), (80, 140)], 3.2)
    meadow(front)
    gardens(front)
    orchard(front)
    vines(front)
    front.place(at(0, 559, 46), float(depth_scale(46)))
    # Every stretch of the wall has its own age and height. One steps back to give the market room.
    for u0, u1, h in (
        (-30, 168, 26),
        (168, 330, 30),
        (330, 470, 25),
        (470, 640, 29),
        (672, 742, 25),
        (742, 876, 30),
        (968, 1046, 31),
        (1084, 1250, 26),
    ):
        town_wall(front, u0, u1, h, [])
    # The way to the church begins at a gap in this stretch.
    front.place(at(0, 556, 62), float(depth_scale(62)))
    town_wall(front, 876, 912, 25, [])
    town_wall(front, 961, 972, 25, [])
    front.place(at(0, 559, 46), float(depth_scale(46)))
    for u, h in ((168, 38), (470, 37), (742, 39), (876, 38), (906, 35), (969, 40)):
        town_wall(front, u - 7, u + 7, h, [(0, 2000)])
        front.box(
            Frame(np.zeros(3), RIGHT, FRONT_N),
            "stone",
            (u - 7.4, u + 7.4),
            (-6, h - 1),
            (-16, 2.6),
            front.shade(STONE),
            "u",
            0.4,
        )
    f = Frame(np.zeros(3), RIGHT, FRONT_N)
    ivy(front, f, 980, 34, 28, 520, front.rng)
    ivy(front, f, 1096, 24, 27, 420, front.rng)
    ivy(front, f, 420, 40, 25, 520, front.rng)
    front.place(at(1040, 560, 34), float(depth_scale(34)))
    gate_tower(front)
    front.place(at(655, 560, 40), float(depth_scale(40)))
    round_tower(front, 0, 18, 17, 62, 44, "stone", STONE, ROOFS[1])
    slit(front, Frame(np.array((0, 0.6, 0)), RIGHT, FRONT_N), 0, 26, "stone", STONE, True)
    ivy(front, Frame(np.array((0, 0.4, 0)), RIGHT, FRONT_N), -12, 15, 42, 420, front.rng)
    front.place(at(795, 498.6, 152), float(depth_scale(152)) * 0.98)
    council(front)
    # The way to the church stays open, and a gap behind the crane shows the castle.
    row(front, -34, 1236, 178, 1, [(330, 362), (780, 1168)], True, 48)
    on(front, 1006, 176, 0, 0.92, 0.34)
    gable_house(front, 36, 44, 2, smokes=True)
    on(front, 1168, 128, 1, 0.94, -0.12, 0.6)
    granary(front, 46, 44)
    for x, w, floors, y, yaw in (
        (728, 34, 2, 80, 0.22),
        (580, 36, 2, 76, -0.2),
        (430, 38, 2, 78, 0.18),
        (210, 36, 2, 76, -0.24),
    ):
        on(front, x, y, 2, 0.84, yaw, 1.0)
        gable_house(front, w / 0.84, 34, floors)
    for x, w, y in ((316, 60, 82), (60, 58, 80)):
        on(front, x, y, 2, 0.84, 0.06, 1.0)
        eaves_house(front, w / 0.84, 34, 2, smokes=True)
    front.place((0, 0, 0))
    steps(front, 936, 53.5, 107, WATER - 7.6, 523, 44, 42, 12)
    steps(front, 936, 107, 140, 523, 482, 42, 34, 12)
    steps(front, 941, 184, 214, 478, 462, 42, 38, 6)
    for x in (913, 960):
        torch(front, x, float(slope(np.array(float(x)), np.array(142.0))), 142, 24, 12000)
    for x, y, wide, cloth, goods, plain in (
        (692, 14, 44, 0x9C4034, "smith", False),
        (806, 24, 38, 0xA08A62, "potter", True),
        (870, 36, 42, 0x4A6C86, "potter", False),
        (968, 14, 38, 0x71804A, "fruit", False),
        (520, 16, 44, 0xA9823C, "potter", False),
        (180, 16, 42, 0x9C4034, "fruit", False),
    ):
        front.place(
            at(x, 559.4 - y * 0.05, y), float(depth_scale(y)), float(front.rng.normal(0, 0.05))
        )
        stall(front, wide, hex_color(cloth), goods, plain=plain)
    for x in (678, 752, 880, 1022, 1098, 500, 300, 100):
        front.place(at(x, 559, 4), 1.0)
        lantern(front)
    front.place(at(1163, 559, 30), float(depth_scale(30)))
    crane(front)
    front.place((0, 0, 7))
    for x, y, z, s in (
        (1112, 12, 0, 11),
        (1122, 14, 0, 11),
        (1117, 13, 11, 10),
        (1004, 14, 0, 10),
        (764, 20, 0, 10),
        (772, 15, 0, 9),
        (1130, 8, 0, 10),
        (604, 12, 0, 11),
        (400, 12, 0, 11),
        (411, 12, 0, 11),
    ):
        px, py, _ = at(x, 0, y)
        barrel(front, px, py, z, s)
    for x, y, s in (
        (1010, 16, 8.5),
        (1016, 9, 7),
        (782, 22, 8),
        (988, 26, 9),
        (1092, 24, 9),
        (618, 14, 9),
    ):
        px, py, _ = at(x, 0, y)
        f = Frame(np.array((px, py, 0)), RIGHT, FRONT_N)
        front.box(f, "planks", (0, s), (0, s * 0.8), (-s, 0), hex_color(0xA9814F), "u", 0.2)
        for u in (0, s - 1):
            front.box(f, "timber", (u, u + 1), (0, s * 0.8), (-s - 0.2, 0.25), TIMBERS[2], "z", 0.1)
    front.place((0, 0, 0))
    bushes(
        front,
        [
            (702, 92, 6),
            (986, 90, 5),
            (1110, 96, 6),
            (1150, 90, 7),
            (640, 84, 7),
            (780, 100, 5),
            (560, 90, 7),
            (380, 88, 7),
            (130, 90, 7),
            (20, 88, 7),
        ],
    )
    # Back: two more rows, the church above its steps, a tower of the old wall
    land(back)
    row(back, -40, 1250, 330, 2, [(330, 358), (640, 744), (888, 1140)], True, 50)
    on(back, 650, 330, 2, 0.9, 0.12)
    eaves_house(back, 52, 38, 2, smokes=True)
    on(back, 1052, 330, 2, 0.9, -0.2)
    gable_house(back, 40, 44, 2)
    row(back, -50, 1260, 520, 0, [(340, 366), (628, 706), (882, 1140)], False, 50, 1)
    meadow(back, 214, 390, 90000)
    steps(back, 941, 216, 392, 462, float(ground(940)) - 25, 38, 34, 13)
    for x in (921, 961):
        torch(back, x, float(ground(940)) - 25, 394, 26, 20000)
    back.place(at(884, float(ground(940)) - 24, 400), float(depth_scale(400)))
    church(back)
    back.place(at(716, float(ground(716)) - 12, 300), float(depth_scale(300)))
    round_tower(back, 0, 14, 15, 124, 52, "stone", STONE, ROOFS[3])
    for z in (50, 84):
        slit(back, Frame(np.array((0, -1.3, 0)), RIGHT, FRONT_N), 0, z, "stone", STONE, True)
    back.place((0, 0, 0))
    # Hills, the castle on its rock, the mill, mountains
    hills(far)
    mountains(far)
    y = 1500.0
    crag(far, 1138, 338, y, 104, 150)
    far.place(at(1139, 334, y), float(depth_scale(y)) * 0.80)
    castle(far)
    y = 1650.0
    far.place(at(668, float(ridge(668)) + 3, y), float(depth_scale(y)) * 1.05)
    windmill(far)
    far.place((0, 0, 0))
    return {"front": front, "back": back, "hills": far}
