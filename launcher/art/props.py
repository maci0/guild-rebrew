"""Single things that move in front of the town: the merchant's cog, the clouds and the reeds on the near bank.

Each one is seen from the front with the camera tilted as in the town, on its own transparent picture.
"""

from __future__ import annotations

import math

import bpy
import materials
import numpy as np
from kit import UP, Frame, Kit, hex_color, noise
from town import BACK, CANDLE, FRONT_N, RIGHT, barrel, merlons, window

# Left, top, width and height of each picture in units, with the waterline or the middle at its origin
FRAMES = {
    "ship": (-84.0, -128.0, 168.0, 146.0),
    "bank": (-150.0, -112.0, 300.0, 132.0),
    "sails": (-40.0, -40.0, 80.0, 80.0),
    "pier": (-52.0, -46.0, 104.0, 70.0),
    "load": (-13.0, -4.0, 26.0, 32.0),
    "sun": (-58.0, -58.0, 116.0, 116.0),
    "moon": (-44.0, -44.0, 88.0, 88.0),
}
# Fires on board: place and power
LAMPS = {
    "ship": (
        (61.0, -8.0, 42.0, 9000.0),
        (44.0, -15.0, 20.0, 6000.0),
        (-20.0, -4.0, 26.0, 5000.0),
        (10.0, 0.0, 24.0, 7000.0),
    ),
    "pier": ((36.0, -53.0, 30.0, 16000.0), (-10.0, -30.0, 34.0, 9000.0)),
}
CLOUDS = {
    "cloud0": (230.0, 92.0, 5),
    "cloud1": (300.0, 118.0, 9),
    "cloud2": (190.0, 70.0, 3),
    "cloud3": (260.0, 84.0, 12),
    "cloud4": (150.0, 56.0, 21),
    "storm0": (420.0, 170.0, 31),
    "storm1": (400.0, 180.0, 44),
}
for _name, (_w, _h, _seed) in CLOUDS.items():
    FRAMES[_name] = (-_w / 2, -_h / 2, _w, _h)

LONG = 56.0  # half the length of the hull


def breadth(u: np.ndarray) -> np.ndarray:
    return 15.5 * np.clip(1 - np.abs(u) ** 3.0, 0, 1) ** 0.72


def sheer(u: np.ndarray) -> np.ndarray:
    return 14.5 + 9.5 * np.abs(u) ** 2.4


def hull_point(u: np.ndarray, t: np.ndarray, out: float = 0.0) -> np.ndarray:
    """A point of the hull: `u` from bow to stern, `t` from the keel to the rail. Positive y is the far side."""
    z = -7 + (sheer(u) + 7) * t
    full = np.sin(np.clip(t * 1.25 + 0.12, 0, 1) * math.pi / 2) ** 0.8
    # The posts of a cog are straight and lean outwards.
    x = u * (LONG - 13 + 13 * t)
    return np.stack((x, breadth(u) * full + out, z), -1)


def ship(kit: Kit) -> None:
    rng = kit.rng
    oak, dark = hex_color(0x8C5C36), hex_color(0x4A301F)
    kit.place((0, 0, 0), 1.0, -0.30)
    # Overlapping planks
    strakes = 11
    u = np.linspace(-1, 1, 61)
    for side in (-1, 1):
        for i in range(strakes):
            t0, t1 = i / strakes, (i + 1.16) / strakes
            t = np.array((t0, t0, t1, t1))
            lift = np.array((0.0, 0.75, 0.35, 0.0))
            rows = [
                hull_point(u, np.full_like(u, tt), 0)
                + np.stack(
                    (0 * u, np.full_like(u, ll) * np.clip(1 - np.abs(u) ** 8, 0, 1), 0 * u), -1
                )
                for tt, ll in zip(t, lift)
            ]
            p = np.stack(rows)
            p[..., 1] *= side
            s = np.cumsum(np.concatenate(([0], np.linalg.norm(np.diff(p[1], axis=0), axis=1))))
            uv = np.stack(
                (
                    np.broadcast_to(np.array((0, 0.6, 3.2, 3.6))[:, None], p.shape[:2]),
                    np.broadcast_to(s, p.shape[:2]),
                ),
                -1,
            ) + rng.uniform(0, 200, 2)
            tone = np.repeat(1 + 0.22 * (rng.random(10) - 0.5), 6)[:60]
            wet = 0.42 if i < 3 else 1.0
            color = np.broadcast_to((oak * wet)[None, None] * tone[None, :, None], (3, 60, 3))
            kit.grid("planks", p, uv, color, False)
            # Clench nails
            for q in np.linspace(-0.94, 0.94, 46):
                n = hull_point(np.array(q), np.array(t0 + 0.028), 0.85)
                n[1] *= side
                kit.blob("iron", n[None], np.array((0.17,)), hex_color(0x2C2622))
        # The rail
        p = hull_point(u, np.ones_like(u))
        p[:, 1] *= side
        for a, b in zip(p[:-1], p[1:]):
            kit.rod(tuple(a + UP * 0.4), tuple(b + UP * 0.4), 1.5, "timber", dark)
        p = hull_point(u, np.full_like(u, 0.62), 0.6)
        p[:, 1] *= side
        for a, b in zip(p[:-1], p[1:]):
            kit.rod(tuple(a), tuple(b), 1.2, "timber", dark)
    # Cross beams end outside the planks, as on every cog.
    for q in (-0.62, -0.28, 0.08, 0.42, 0.7):
        a = hull_point(np.array(q), np.array(0.74), 2.2)
        b = a * np.array((1, -1, 1))
        kit.rod(tuple(a), tuple(b), 2.0, "timber", dark)
    # Posts, keel, rudder, deck
    kit.rod((-(LONG - 13) - 1, 0, -8), (-LONG - 2, 0, 29), 2.6, "timber", dark)
    kit.rod((LONG - 13 + 1, 0, -8), (LONG + 2, 0, 28), 2.6, "timber", dark)
    kit.box(
        Frame(np.array((LONG - 8.0, -0.8, -8.0)), RIGHT, FRONT_N),
        "planks",
        (0, 8.5),
        (0, 25),
        (-1.4, 0),
        oak * 0.8,
        "z",
        0.3,
        -0.33,
    )
    d = np.linspace(-0.93, 0.93, 40)
    w = breadth(d) * 0.98
    deck = np.stack(
        (
            np.stack((d * (LONG - 4), -w, np.full(40, 10.0)), -1),
            np.stack((d * (LONG - 4), w, np.full(40, 10.0)), -1),
        )
    )
    kit.grid("planks", deck, deck[..., 1::-1], hex_color(0xA98658), False)

    # The castles at both ends
    def castle(x0: float, x1: float, half: float, z: float, tall: float) -> None:
        # Posts and knees stand on the rail and lean out to the corners.
        for x in (x0 + 1, (x0 + x1) / 2, x1 - 1):
            t = max(-0.94, min(0.94, x / LONG))
            for side in (-1, 1):
                foot_ = np.array(
                    (
                        t * LONG * 0.985,
                        side * float(breadth(np.array(t))) * 0.96,
                        float(sheer(np.array(t))),
                    )
                )
                kit.rod(tuple(foot_), (x, side * (half - 1), z), 1.6, "timber", dark)
                low = np.array((max(-0.9, min(0.9, (x - (6 if x > 0 else -6)) / LONG)),))
                q = np.array(
                    (
                        float(low[0]) * LONG * 0.985,
                        side * float(breadth(low)[0]) * 0.98,
                        float(sheer(low)[0]),
                    )
                )
                kit.rod(tuple(q), (x, side * (half - 1), z - 0.6), 1.1, "timber", dark)
        front = Frame(np.array((x0, -half, z)), RIGHT, FRONT_N)
        kit.box(front, "planks", (-0.6, x1 - x0 + 0.6), (-1, 0.8), (-2 * half, 0.8), oak, "u", 0.2)
        for f, width in (
            (front, x1 - x0),
            (Frame(np.array((x0, half, z)), -BACK, -RIGHT), 2 * half),
            (Frame(np.array((x1, -half, z)), BACK, RIGHT), 2 * half),
            (Frame(np.array((x1, half, z)), -RIGHT, BACK), x1 - x0),
        ):
            n = max(3, int(width / 2.4))
            for i in range(n):
                kit.box(
                    f,
                    "planks",
                    (width * i / n, width * (i + 1) / n - 0.12),
                    (0.6, tall),
                    (-0.7, 0),
                    kit.shade(oak, 0.2),
                    "z",
                    0.1,
                )
            kit.box(
                f,
                "timber",
                (-0.4, width + 0.4),
                (tall - 0.6, tall + 0.5),
                (-1, 0.4),
                dark,
                "u",
                0.15,
            )
            merlons(kit, f, width, tall + 0.4, 3.2, "timber", oak * 0.8, 0.9)
        m = max(2, int((x1 - x0) / 7))
        for i in range(m):  # painted shields along the wall
            c = (i + 0.5) * (x1 - x0) / m
            tone = (0x8E2F26, 0xC79A3A)[i % 2]  # the colors of one house
            s = np.array(
                ((-2.3, 2.6), (2.3, 2.6), (2.2, 0), (1.2, -2.0), (0, -3.2), (-1.2, -2.0), (-2.2, 0))
            )
            kit.quad(
                "paint",
                front.at(c + s[:, 0], tall * 0.55 + s[:, 1], np.full(7, 0.45)),
                hex_color(tone),
            )
            kit.molding(
                front,
                "gold",
                np.concatenate((s, s[:1])) + np.array((c, tall * 0.55)),
                0.4,
                (0.2, 0.7),
                hex_color(0xD9A23A),
            )

    castle(LONG - 25, LONG + 4, 11.5, 27.5, 6.0)
    castle(-LONG - 5, -LONG + 13, 8.0, 31.0, 5.0)
    f = Frame(np.array((LONG - 22.0, -10.4, 11.0)), RIGHT, FRONT_N)
    window(kit, f, 5, 5, 5, 5, dark, lit=1)
    window(kit, f, 15, 5, 5, 5, dark, lit=1)
    # Mast, yard, crow's nest
    foot = np.array((3.0, 0.0, 8.0))
    kit.turned(
        "timber", tuple(foot), [(2.0, 0), (1.8, 40), (1.3, 92), (0.8, 108)], hex_color(0x8A6440), 14
    )
    for z in (30, 46, 62, 78):
        kit.turned(
            "linen", (3, 0, 8 + z), [(2.0, 0), (2.2, 0.5), (2.0, 1.6)], hex_color(0xA08858), 14
        )
    kit.turned("planks", (3, 0, 98), [(1.4, 0), (4.6, 1.2), (5.4, 7), (4.8, 7), (4.0, 2)], oak, 16)
    kit.turned("timber", (3, 0, 104.6), [(5.2, 0), (5.8, 0.2), (5.8, 1), (5.2, 1.1)], dark, 16)
    kit.blob("gold", np.array(((3.0, 0, 117.0),)), np.array((1.2,)), hex_color(0xE8B040))
    # The sail is braced towards the viewer and full of wind.
    yaw = 0.42
    a = np.array((math.cos(yaw), -math.sin(yaw), 0.0))
    n = np.array((-math.sin(yaw), -math.cos(yaw), 0.0))
    yard = np.array((3.0, -3.0, 92.0))
    kit.rod(tuple(yard - a * 36), tuple(yard + a * 36), 2.0, "timber", dark)
    rows, cols = 40, 57
    v, s = np.meshgrid(np.linspace(0, 1, rows), np.linspace(-1, 1, cols), indexing="ij")
    belly = (
        13 * np.sin(np.clip(v * 1.02, 0, 1) * math.pi * 0.86) ** 0.9 * (1 - np.abs(s) ** 2.6 * 0.72)
    )
    folds = 0.5 * np.sin(s * 34 + 2 * v) * (1 - v) ** 2 + 0.7 * noise(s * 5, v * 6, 3) - 0.35
    wide = 34 * (1 - 0.07 * np.sin(v * math.pi)) * (1 - 0.05 * v)
    drop = 54 * v + 3.4 * v * np.abs(s) ** 2 * -1 + 2.0 * (1 - s**2) * v**4 * -1
    p = (
        yard
        + (s * wide)[..., None] * a
        + (belly + folds)[..., None] * n
        + (-1.2 - drop)[..., None] * UP
    )
    stripe = (np.floor((s[:-1, :-1] + 1.0001) / 2 * 8).astype(int) % 2)[..., None]
    seam = (np.abs(np.modf((s[:-1, :-1] + 1) / 2 * 16)[0]) < 0.07)[..., None]
    worn = noise(s[:-1, :-1] * 9 + 4, v[:-1, :-1] * 7, 6)[..., None]
    red = hex_color(0x923E32) * (0.85 + 0.5 * worn) + 0.02 * worn
    cloth = hex_color(0xD8C6A0) * (
        1.05 - 0.35 * noise(s[:-1, :-1] * 4, v[:-1, :-1] * 5 + 9, 11)[..., None]
    )
    stain = np.clip(v[:-1, :-1, None] - 0.72, 0, 1) * 0.9  # spray darkens the foot
    color = np.where(stripe == 0, red, cloth) * np.where(seam, 0.72, 1.0) * (1 - stain)
    kit.grid("linen", p, np.stack((s * 34, v * 56), -1), color)
    for i in range(cols):  # lashings at the yard and points for reefing
        if i % 3 == 0:
            q = yard + float(s[0, i]) * 34 * a
            kit.rod(
                tuple(q - UP * 1.6 + n * 0.8),
                tuple(q + UP * 1.2 - n * 0.4),
                0.5,
                "linen",
                hex_color(0xC9B58A),
            )
            for r in (24, 28):
                kit.rod(
                    tuple(p[r, i] + n * 0.3),
                    tuple(p[r, i] + n * 0.7 - UP * 3),
                    0.3,
                    "linen",
                    hex_color(0xC9B58A),
                )
    rope = hex_color(0x7A6646)
    for e, side in ((0, -1), (cols - 1, 1)):
        cleat = (-34.0, -13.2, 18.0) if side < 0 else (33.0, -13.4, 18.0)
        kit.rod(tuple(p[-1, e]), cleat, 0.45, "linen", rope)
        kit.rod(
            (cleat[0] - 1.6, cleat[1], cleat[2]),
            (cleat[0] + 1.6, cleat[1], cleat[2]),
            0.8,
            "timber",
            dark,
        )
        kit.rod(tuple(yard + a * 35 * side), (3 + side * 50, 0, 30), 0.4, "linen", rope)
        kit.rod(tuple(yard + a * 34 * side), (3, 0, 112), 0.45, "linen", rope)
        for r in range(rows - 1):
            kit.rod(tuple(p[r, e]), tuple(p[r + 1, e]), 0.6, "linen", rope)
    for q in range(cols - 1):
        kit.rod(tuple(p[-1, q]), tuple(p[-1, q + 1]), 0.6, "linen", rope)
    # Shrouds with ratlines, and stays
    for side in (-1, 1):
        ends = [
            hull_point(np.array(x / LONG), np.array(1.0)) * np.array((1, side, 1))
            for x in (-9.0, -4.0, 1.0, 6.0, 11.0)
        ]
        for q in ends:
            kit.rod(tuple(q), (3, side * 0.8, 97), 0.42, "linen", rope)
        for i in range(1, 15):
            t = i / 17
            lo, hi = (ends[k] * (1 - t) + np.array((3, side * 0.8, 97)) * t for k in (0, 4))
            kit.rod(tuple(lo), tuple(hi), 0.3, "linen", rope)
    kit.rod((3, 0, 108), (-LONG - 2, 0, 30), 0.5, "linen", rope)
    kit.rod((3, 0, 108), (LONG + 2, 0, 34), 0.5, "linen", rope)
    # Cargo on deck, a lantern at the stern, an anchor at the bow
    for x, y, z in ((-20, -7, 10), (-12, -8, 10), (-16, -7.5, 18), (-28, -6, 10), (20, -8, 10)):
        barrel(kit, x, y, z, 8.5)
    for x, r in ((-34, 4.2), (12, 4.6), (26, 3.8)):
        kit.turned(
            "linen",
            (x, -6.5, 10),
            [
                (r, 0),
                (r * 1.1, r * 0.8),
                (r * 0.8, r * 1.7),
                (r * 0.3, r * 2.0),
                (r * 0.42, r * 2.3),
                (0.01, r * 2.2),
            ],
            hex_color(0xC4A772),
            14,
        )
    kit.rod((LONG + 1, -4, 33), (LONG + 5, -4, 45), 0.8, "iron", hex_color(0x2A2624))
    kit.blob("glass", np.array(((LONG + 5.4, -4, 42.4),)), np.array((1.5,)), CANDLE * 1.6)
    kit.turned("iron", (LONG + 5.4, -4, 44.0), [(2.0, 0), (0.3, 1.8)], hex_color(0x2A2624), 8)
    g = Frame(np.array((-LONG + 9.0, -10.5, 6.0)), RIGHT, FRONT_N)
    kit.bar(g, "iron", (0, 0), (0, 11), 0.9, (0, 0.9), hex_color(0x35302C))
    kit.bar(g, "timber", (-4, 10), (4, 10), 1.2, (-0.2, 1.1), dark)
    b = np.linspace(-2.6, -0.54, 9)
    kit.molding(
        g,
        "iron",
        np.stack((5 * np.cos(b), 5.2 + 5 * np.sin(b)), -1),
        1.0,
        (0, 0.9),
        hex_color(0x35302C),
    )


def reeds(kit: Kit) -> None:
    """The near bank: a tongue of land at the right with grass, reeds, cattails, irises and stones."""
    rng = kit.rng
    kit.place((0, 0, 0))

    def rise(x: np.ndarray, y: np.ndarray) -> np.ndarray:
        t = np.clip(
            (x + 112 + np.where(y > 0, 0.5, -0.15) * y + 22 * noise(x / 40 + 3, y / 34, 8) - 11)
            / 250,
            0,
            1,
        )
        return (
            -13
            + 34 * t**1.25
            - 0.10 * np.maximum(y, -90)
            + 0.02 * np.minimum(y + 90, 0)
            + 5 * noise(x / 26, y / 26, 5)
            + 1.4 * noise(x / 7, y / 7, 6)
        )

    y, x = np.meshgrid(np.linspace(-330, 60, 130), np.linspace(-170, 170, 130), indexing="ij")
    p = np.stack((x, y, rise(x, y)), -1)
    # The land ends where it would lie under water.
    shore = 13 - 0.10 * np.maximum(y, -90) + 0.02 * np.minimum(y + 90, 0)
    dry = (p[..., 2] + 26 - shore)[:-1, :-1] > 0.6
    cells = np.stack((p[:-1, :-1], p[:-1, 1:], p[1:, 1:], p[1:, :-1]), 2)[dry]
    kit.add(
        "grass",
        cells.reshape(-1, 3),
        np.arange(4 * len(cells)).reshape(-1, 4),
        cells[..., :2],
        np.broadcast_to(hex_color(0x54602F), (len(cells), 3)),
    )

    def blades(
        m: int,
        tall: tuple[float, float],
        wide: float,
        tone: int,
        low: float,
        reach: tuple[float, float] = (-80, 55),
        segments: int = 4,
    ) -> None:
        bx, by = rng.uniform(-150, 168, m), rng.uniform(*reach, m)
        keep = (rise(bx, by) > low + rng.uniform(-1.5, 2.0, m)) & (
            bx > -104 + np.where(by > 0, -0.5, 0.15) * by + rng.uniform(-6, 6, m)
        )
        bx, by = bx[keep], by[keep]
        n = len(bx)
        h = rng.uniform(*tall, n) * (0.65 + 0.7 * noise(bx / 17, by / 17, 9))
        lean = np.stack((rng.normal(-0.12, 0.3, n), rng.normal(0, 0.2, n)), -1) * h[:, None]
        t = np.linspace(0, 1, segments + 1)
        face = rng.uniform(-0.9, 0.9, n)
        side = np.stack((np.cos(face), np.sin(face), 0 * face), -1)
        base = np.stack((bx, by, rise(bx, by) - 1), -1)
        spine = base[:, None] + np.stack(
            (
                lean[:, None, 0] * t**2,
                lean[:, None, 1] * t**2,
                h[:, None] * (t - 0.16 * t**3 * np.hypot(*lean.T)[:, None] / h[:, None]),
            ),
            -1,
        )
        w = wide * (1 - t) ** 0.7 * (0.5 + 0.9 * t + 0.1)
        w[-1] = 0.02
        a, b = spine - side[:, None] * w[None, :, None], spine + side[:, None] * w[None, :, None]
        v = np.stack((a, b), 2).reshape(-1, 3)
        i = (np.arange(n) * 2 * (segments + 1))[:, None, None] + (np.arange(segments) * 2)[
            None, :, None
        ]
        f = (i + np.array((0, 1, 3, 2))[None, None]).reshape(-1, 4)
        c = hex_color(tone) * rng.uniform(0.6, 1.4, (n, 1)) * np.array((1, 1, 1)) + rng.uniform(
            0, 0.05, (n, 1)
        ) * np.array((1, 0.8, 0.1))
        kit.add("leaf", v, f, np.zeros((len(f), 4, 2)), np.repeat(c, segments, 0))

    blades(26000, (5, 13), 0.42, 0x5B8232, -7)
    blades(52000, (3, 9), 0.42, 0x54762E, -40, (-330, -60))
    blades(3000, (8, 19), 0.5, 0x7C9A40, -40, (-330, -60))
    blades(5000, (12, 24), 0.5, 0x7C9A40, -5)
    blades(900, (30, 58), 1.15, 0x6A8A44, -9)
    # Cattails
    for _ in range(34):
        bx, by = float(rng.uniform(-70, 145)), float(rng.uniform(-40, 40))
        bz = float(rise(np.array(bx), np.array(by)))
        if bz < -9:
            continue
        h = float(rng.uniform(44, 74))
        tip = np.array((bx + float(rng.normal(-2, 5)), by, bz + h))
        foot = np.array((bx, by, bz))
        kit.rod(tuple(foot), tuple(tip), 0.6, "timber", hex_color(0x8A8A4A))
        way = (tip - foot) / np.linalg.norm(tip - foot)
        q = tip - way * 13
        for i in range(8):
            c = q + way * i * 1.1
            kit.blob(
                "timber", c[None], np.array((1.35 if 0 < i < 7 else 1.0,)), hex_color(0x5A331C)
            )
    # Yellow irises, white daisies, stones
    for _ in range(26):
        bx, by = float(rng.uniform(-60, 140)), float(rng.uniform(-60, 20))
        bz = float(rise(np.array(bx), np.array(by)))
        if bz < -6:
            continue
        h = float(rng.uniform(16, 27))
        kit.rod((bx, by, bz), (bx + 1, by, bz + h), 0.5, "leaf", hex_color(0x5B8232))
        c = np.array((bx + 1, by, bz + h))
        for k in range(6):
            q = k * math.pi / 3
            way = np.array((math.cos(q), math.sin(q), 0.5 if k % 2 else -0.4))
            kit.leaves(
                "paint",
                (c + way * 1.4)[None],
                (way * 0.3 + UP * 0.6)[None],
                1.9,
                hex_color(0xF0C22A),
            )
    m = 420
    bx, by = rng.uniform(-60, 160, m), rng.uniform(-240, 10, m)
    bz = rise(bx, by)
    ok = bz > -4
    c = np.stack((bx, by, bz + rng.uniform(5, 11, m)), -1)[ok]
    kit.blob("paint", c, np.full((len(c), 3), (1.1, 1.1, 0.35)), hex_color(0xF6F2E8))
    kit.blob("paint", c + np.array((0, -0.3, 0.3)), np.full(len(c), 0.45), hex_color(0xF0B030))
    for _ in range(64):
        bx, by = float(rng.uniform(-150, 60)), float(rng.uniform(-300, 30))
        r = float(rng.uniform(1.6, 5.2))
        kit.blob(
            "cliff",
            np.array(((bx, by, float(rise(np.array(bx), np.array(by))) + r * 0.2),)),
            np.array(((r * 1.3, r, r * 0.75),)),
            hex_color(0x8C8578) * float(rng.uniform(0.7, 1.2)),
        )


def sails(kit: Kit) -> None:
    """The four sails of the mill, seen from the front. The launcher turns the picture."""
    kit.place((0, 0, 0))
    old, wood = hex_color(0x5A4636), hex_color(0x8A6E50)
    for i in range(4):
        a = i * math.pi / 2 + math.pi / 4
        way, side = np.array((math.cos(a), 0, math.sin(a))), np.array(
            (-math.sin(a), 0, math.cos(a))
        )
        kit.rod(tuple(way * -3), tuple(way * 38), 1.3, "timber", old)
        for q in (1.0, 5.2, 9.4):
            kit.rod(tuple(way * 7 + side * q), tuple(way * 37.4 + side * q), 0.5, "timber", wood)
        kit.rod(tuple(way * 7 - side * 2.6), tuple(way * 37.4 - side * 2.6), 0.5, "timber", wood)
        for k in range(12):
            r = 7 + k * 30.4 / 11
            kit.rod(
                tuple(way * r - side * 2.8 - BACK * 0.2),
                tuple(way * r + side * 9.7 - BACK * 0.2),
                0.45,
                "timber",
                wood,
            )
        # Canvas over the lattice, a little slack, one of the four reefed
        n, m = 25, 13
        v, s = np.meshgrid(np.linspace(0, 1, n), np.linspace(0, 1, m), indexing="ij")
        top = 0.62 if i == 2 else 1.0
        slack = (
            0.5 * np.sin(v * 11 * math.pi) ** 2
            + 0.9 * np.sin(s * math.pi)
            + 0.6 * noise(v * 6, s * 3, 5 + i)
        )
        p = (
            (8 + v * 29 * top)[..., None] * way
            + (0.9 + s * 8.4)[..., None] * side
            - (0.5 + slack * 0.7)[..., None] * BACK
        )
        kit.grid(
            "linen",
            p,
            np.stack((s * 9, v * 30), -1),
            hex_color(0xD8CBAA) * np.where(s[:-1, :-1] > 0.86, 0.8, 1.0)[..., None],
        )
    kit.rod((0, -3.4, 0), (0, 2, 0), 4.0, "timber", old)
    kit.blob("iron", np.array(((0, -3.6, 0),)), np.array((1.6,)), hex_color(0x35302C))


def pier(kit: Kit) -> None:
    """A landing of oak that reaches into the river below the crane. Its back edge meets the quay at y = -5."""
    rng = kit.rng
    kit.place((0, 0, 0))
    oak, wet, dark = hex_color(0x8C6E50), hex_color(0x2C2A22), hex_color(0x5A4433)
    y0, y1, deck = -58.0, -4.0, 6.4
    for j, y in enumerate((y0 + 2, y0 + 27, y1 - 3)):
        for i in range(6):
            x = -40 + 16 * i + float(rng.normal(0, 0.5))
            tall = float(rng.uniform(13, 19)) if j == 0 and i in (0, 2, 5) else deck
            lean = float(rng.normal(0, 0.5))
            r = float(rng.uniform(2.9, 3.6))
            kit.rod((x, y, -16), (x + lean * 0.4, y, 1.4), r * 1.04, "timber", wet)
            kit.rod(
                (x + lean * 0.4, y, 1.4), (x + lean, y, tall), r, "timber", kit.shade(dark, 0.2)
            )
            if tall > deck:
                kit.turned(
                    "timber",
                    (x + lean, y, tall - 0.3),
                    [(r * 0.55, 0), (r * 0.5, 0.7), (0.02, 1.0)],
                    oak,
                    10,
                )
                for q in range(5):  # a mooring line around the head
                    kit.turned(
                        "linen",
                        (x + lean, y, tall - 5 + q * 0.62),
                        [(r * 0.5, 0), (r * 0.62, 0.3), (r * 0.5, 0.6)],
                        hex_color(0xA8905C),
                        12,
                    )
            m = 26  # weed at the waterline
            a = rng.uniform(math.pi, 2 * math.pi, m)
            c = np.stack(
                (x + 0.55 * r * np.cos(a), y + 0.55 * r * np.sin(a), rng.uniform(-2.4, 1.8, m)), -1
            )
            kit.leaves(
                "leaf",
                c,
                np.stack((np.cos(a), np.sin(a), 0 * a - 0.6), -1),
                0.6,
                hex_color(0x3E5226),
            )
        for i in range(5):  # braces
            x = -40 + 16 * i
            s = 1 if (i + j) % 2 else -1
            kit.rod(
                (x + 8 - 7 * s, y - 1.9, -4),
                (x + 8 + 7 * s, y - 1.9, deck - 1.6),
                1.3,
                "timber",
                kit.shade(dark, 0.2),
            )
        kit.rod(
            (-44, y - 0.4, deck - 1.4), (44, y - 0.4, deck - 1.4), 2.6, "timber", kit.shade(dark)
        )
    n = 40
    f = Frame(np.array((-44.0, y0 - 2.0, deck)), RIGHT, FRONT_N)
    for i in range(n):
        if i == 23:
            continue  # a lost plank
        w = 88 / n
        out = float(rng.uniform(-0.4, 0.9))
        kit.box(
            f,
            "planks",
            (i * w + 0.12, (i + 1) * w - 0.12),
            (0, 1.2 + float(rng.uniform(-0.12, 0.2))),
            (-(y1 - y0) - 2, out),
            kit.shade(oak, 0.3),
            "d",
            0.12,
        )
    # Cargo: barrels, bales, crates, sacks, a coil of rope, a net
    top = deck + 1.2
    for x, y, z, s in (
        (-30, -30, 0, 10.5),
        (-20, -26, 0, 10.5),
        (-25, -27, 10.2, 9.5),
        (37, -15, 0, 10.5),
    ):
        barrel(kit, x, y, top + z, s)
    for x, y, w, h, tone, turn in (
        (3, -22, 13, 8, 0xB79A6C, 0.24),
        (5, -21, 10, 6.4, 0x9C8458, -0.3),
    ):
        z = top if h == 8 else top + 8
        way = np.array((math.cos(turn), math.sin(turn), 0.0))
        g = Frame(np.array((float(x), float(y), z)), way, np.array((way[1], -way[0], 0.0)))
        kit.box(g, "linen", (0, w), (0, h), (-9, 0), hex_color(tone), "u", 1.6)
        for q in (0.28, 0.72):
            kit.box(
                g,
                "linen",
                (w * q - 0.3, w * q + 0.3),
                (-0.05, h + 0.12),
                (-9.1, 0.15),
                hex_color(0x6B5636),
                "z",
                0.05,
            )
    for x, y, s in ((-8, -34, 8.5), (-11, -22, 9.5)):
        g = Frame(np.array((float(x), float(y), top)), RIGHT, FRONT_N)
        for k in range(4):
            kit.box(
                g,
                "planks",
                (0, s),
                (k * s * 0.2, (k + 1) * s * 0.2 - 0.12),
                (-s, 0),
                kit.shade(hex_color(0xA9814F), 0.2),
                "u",
                0.12,
            )
        for u in (0.0, s - 1.1):
            kit.box(g, "timber", (u, u + 1.1), (0, s * 0.8), (-s - 0.2, 0.35), dark, "z", 0.1)
    for x, y, r, lean in ((19, -43, 3.6, 0.5), (12.4, -42, 3.2, -0.6), (16, -36, 3.5, 0.2)):
        a, t = np.meshgrid(np.linspace(0, 2 * math.pi, 33), np.linspace(0, 1, 26))
        wide = r * np.interp(
            t,
            (0, 0.06, 0.3, 0.62, 0.8, 0.88, 0.94, 1.0),
            (0.9, 1.12, 1.16, 0.92, 0.5, 0.26, 0.42, 0.05),
        )
        wide = wide * (1 + 0.13 * np.sin(a * 2 + x) * (1 - t) + 0.05 * np.sin(a * 7 + 3 * t) * t)
        slump = lean * r * t**2 + 0.35 * r * np.maximum(t - 0.5, 0)
        c = np.stack(
            (
                x + wide * np.cos(a) + slump,
                y + wide * 0.86 * np.sin(a),
                top + r * 1.9 * t * (1 - 0.12 * np.cos(a - 1)),
            ),
            -1,
        )
        kit.grid(
            "linen",
            c,
            np.stack((a * r, t * r * 2), -1),
            hex_color(0xA98F62) * float(rng.uniform(0.75, 1.1)),
        )
    for q in range(4):
        a = np.linspace(0, 2 * math.pi, 17)
        g = [
            np.array(
                (
                    -36 + (3.6 - 0.25 * q) * math.cos(t),
                    -48 + (3.6 - 0.25 * q) * math.sin(t),
                    top + 0.5 + q * 0.8,
                )
            )
            for t in a
        ]
        for u, v in zip(g[:-1], g[1:]):
            kit.rod(tuple(u), tuple(v), 0.9, "linen", hex_color(0xA8905C))
    # One barrel lies in chocks, its head towards the river
    mid = np.array((30.0, -30.0, top + 4.6))
    for i in range(16):
        a0, a1 = i * math.pi / 8, (i + 1) * math.pi / 8
        t = np.linspace(-1, 1, 9)
        r = 4.5 * (1 - 0.2 * t * t)
        rows = [
            mid + np.stack((r * math.cos(b), 0 * t + 6.2 * t, r * math.sin(b)), -1)
            for b in (a0, a1 - 0.03)
        ]
        kit.grid(
            "planks",
            np.stack(rows[::-1]),
            np.stack([np.stack((t * 6, 0 * t + k), -1) for k in range(2)]),
            kit.shade(hex_color(0x9A6A3C), 0.25),
            False,
        )
    for q in (-5.4, -2.2, 2.2, 5.4):
        a = np.linspace(0, 2 * math.pi, 33)
        r = 4.62 * (1 - 0.2 * (q / 6.2) ** 2)
        kit.molding(
            Frame(mid + np.array((0, q, 0)), RIGHT, FRONT_N),
            "iron",
            np.stack((r * np.cos(a), r * np.sin(a)), -1),
            0.5,
            (-0.5, 0.5),
            hex_color(0x4C4642),
        )
    kit.quad(
        "planks",
        mid
        + np.array(
            [
                (3.5 * math.cos(b), -5.7, 3.5 * math.sin(b))
                for b in np.linspace(0, 2 * math.pi, 17)[:-1]
            ]
        ),
        hex_color(0x8A5E36),
    )
    kit.rod(tuple(mid + (1.6, -6.0, -1.4)), tuple(mid + (1.6, -5.2, -1.4)), 1.0, "timber", dark)
    for side in (-1, 1):
        kit.rod(
            tuple(mid + (side * 4.2, -5, -3.9)),
            tuple(mid + (side * 4.2, 5, -3.9)),
            1.6,
            "timber",
            dark,
        )
    # A post with a lantern, a ladder into the water
    kit.rod((43, -50, -10), (43, -50, 38), 2.0, "timber", dark)
    kit.rod((43.6, -50, 36), (35, -50, 36), 1.1, "timber", dark)
    kit.rod((43, -50, 29), (38, -50, 35.6), 0.8, "timber", dark)
    kit.rod((36, -50, 36), (36, -50, 33), 0.35, "iron", hex_color(0x2A2624))
    kit.blob("glass", np.array(((36.0, -50.0, 30.6),)), np.array(((1.5, 1.5, 2.2),)), CANDLE * 1.7)
    kit.turned("iron", (36, -50, 32.2), [(2.3, 0), (0.4, 1.8)], hex_color(0x2A2624), 8)
    kit.turned("iron", (36, -50, 27.6), [(1.8, 0), (1.9, 0.7)], hex_color(0x2A2624), 8)
    for x in (24.0, 29.6):
        kit.rod((x, y0 - 3.4, -14), (x, y0 - 3.0, deck + 9), 0.9, "timber", dark)
    for i in range(8):
        z = -12 + i * 3.0
        kit.rod((24, y0 - 3.4, z), (29.6, y0 - 3.4, z), 0.7, "timber", dark if z > 1 else wet)


def bump(
    u: np.ndarray, v: np.ndarray, cu: float, cv: float, su: float, sv: float, h: float
) -> np.ndarray:
    return h * np.exp(-(((u - cu) / su) ** 2) - ((v - cv) / sv) ** 2)


def relief(kit: Kit, u: np.ndarray, v: np.ndarray, h: np.ndarray, r: float) -> None:
    """A chased gold plate that looks at the viewer. `h` is its height, NaN outside of the figure."""
    p = np.stack((u * r, -h * r, v * r), -1)
    rows, cols = h.shape
    i = np.arange(rows * cols).reshape(rows, cols)
    f = np.stack((i[:-1, :-1], i[:-1, 1:], i[1:, 1:], i[1:, :-1]), -1).reshape(-1, 4)
    ok = ~np.isnan(h.reshape(-1))[f].any(1)
    f = f[ok]
    used = np.unique(f)
    back = np.full(rows * cols, -1)
    back[used] = np.arange(len(used))
    n = len(f)
    kit.add(
        "gilt",
        p.reshape(-1, 3)[used],
        back[f],
        np.zeros((n, 4, 2)),
        np.broadcast_to(hex_color(0xF2B640), (n, 3)),
    )


def sun(kit: Kit) -> None:
    """A gilded sun with a calm face, as on an astronomical clock. The disc has a radius of 27."""
    kit.place((0, 0, 0))
    gold, deep = hex_color(0xF2B640), hex_color(0xD8862A)
    q = np.linspace(-1, 1, 420)
    v, u = np.meshgrid(q, q, indexing="ij")
    r2 = u * u + v * v
    h = 0.34 * np.sqrt(np.clip(1 - r2, 0, 1))
    w = np.abs(u)
    ramp = np.clip((0.3 - v) / 0.42, 0, 1)
    h += 0.17 * ramp**1.3 * np.exp(-((u / 0.075) ** 2)) * (v > -0.14) * (v < 0.3)
    h += bump(u, v, 0, -0.115, 0.075, 0.06, 0.13) + bump(w, v, 0.085, -0.135, 0.045, 0.04, 0.08)
    h += bump(w, v, 0.30, 0.10, 0.19, 0.115, -0.13)
    eye = ((w - 0.31) / 0.135) ** 2 + ((v - 0.09) / 0.085) ** 2
    h += 0.10 * np.sqrt(np.clip(1 - eye, 0, 1))
    lid = v - (0.055 + 0.55 * (w - 0.31) ** 2)
    h -= 0.05 * np.exp(-((lid / 0.014) ** 2)) * (np.abs(w - 0.31) < 0.15)
    brow = v - (0.30 - 0.9 * (w - 0.27) ** 2)
    h += (
        0.075
        * np.exp(-((brow / 0.032) ** 2))
        * np.clip((0.56 - w) / 0.1, 0, 1)
        * np.clip((w - 0.05) / 0.06, 0, 1)
    )
    h += bump(w, v, 0.40, -0.16, 0.19, 0.16, 0.085) + bump(u, v, 0, -0.64, 0.17, 0.12, 0.08)
    mouth = v + 0.385 - 0.42 * u * u
    wide = np.clip((0.27 - w) / 0.09, 0, 1)
    h += (
        0.075 * np.exp(-(((mouth - 0.045) / 0.036) ** 2))
        + 0.085 * np.exp(-(((mouth + 0.045) / 0.040) ** 2))
    ) * wide
    h -= 0.055 * np.exp(-((mouth / 0.012) ** 2)) * np.clip((0.30 - w) / 0.05, 0, 1)
    h -= bump(u, v, 0, -0.25, 0.03, 0.05, 0.03)
    h[r2 > 0.985] = np.nan
    relief(kit, u, v, h, 26.0)
    a = np.linspace(0, 2 * math.pi, 97)
    f = Frame(np.zeros(3), RIGHT, FRONT_N)
    for r, wide_, high in ((26.6, 2.4, 3.2), (28.6, 1.2, 1.6)):
        kit.molding(
            f, "gilt", np.stack((r * np.cos(a), r * np.sin(a)), -1), wide_, (-2.0, high), gold
        )
    for i in range(48):
        t = i * math.pi / 24
        kit.blob(
            "gilt",
            np.array(((27.7 * math.cos(t), -2.4, 27.7 * math.sin(t)),)),
            np.array((0.55,)),
            gold,
        )
    for i in range(16):  # straight and flaming rays by turns
        t = i * math.pi / 8
        way, side = np.array((math.cos(t), 0, math.sin(t))), np.array(
            (-math.sin(t), 0, math.cos(t))
        )
        s = np.linspace(0, 1, 40)
        long = 25.0 if i % 2 == 0 else 24.0
        bend = 0 * s if i % 2 == 0 else 1.9 * np.sin(s * 2 * math.pi * 1.35) * (0.35 + s)
        half = (4.3 * (1 - s) if i % 2 == 0 else 3.7 * (1 - s) ** 0.8) + 0.05
        mid = way * (29.4 + s * long)[:, None] + side * bend[:, None]
        rows = np.stack(
            (
                mid - side * half[:, None],
                mid - BACK * (1.9 * (1 - s) + 0.3)[:, None],
                mid + side * half[:, None],
            )
        )
        kit.grid("gilt", rows, np.zeros((3, 40, 2)), gold if i % 2 == 0 else deep, False)


def moon(kit: Kit) -> None:
    """A silver crescent whose inner edge is a sleeping face. The disc has a radius of 34."""
    kit.place((0, 0, 0))
    knots = np.array(
        (
            (0.26, 0.955),
            (0.02, 0.80),
            (-0.13, 0.60),
            (-0.20, 0.38),
            (-0.21, 0.22),
            (-0.10, 0.10),
            (0.06, -0.06),
            (-0.10, -0.15),
            (-0.09, -0.21),
            (-0.04, -0.28),
            (-0.13, -0.335),
            (-0.05, -0.40),
            (-0.14, -0.49),
            (-0.03, -0.60),
            (0.03, -0.72),
            (0.26, -0.955),
        )
    )
    t = np.linspace(0, len(knots) - 1.001, 500)
    i = t.astype(int)
    p = [knots[np.clip(i + k, 0, len(knots) - 1)] for k in (-1, 0, 1, 2)]
    f = (t - i)[:, None]
    inner = 0.5 * (
        2 * p[1]
        + (p[2] - p[0]) * f
        + (2 * p[0] - 5 * p[1] + 4 * p[2] - p[3]) * f**2
        + (3 * p[1] - p[0] - 3 * p[2] + p[3]) * f**3
    )
    q = np.linspace(-1, 1, 440)
    v, u = np.meshgrid(q, q, indexing="ij")
    edge = np.interp(v, inner[::-1, 1], inner[::-1, 0])
    r = np.hypot(u, v)
    inside = (r < 0.995) & (u < edge)
    near = np.full(u.shape, 9.0)
    for x, y in inner:
        near = np.minimum(near, np.hypot(u - x, v - y))
    d = np.minimum(near, 1 - r)
    h = 0.30 * np.sqrt(np.clip(1 - (1 - np.clip(d / 0.34, 0, 1)) ** 2, 0, 1))
    eye = ((u + 0.42) / 0.13) ** 2 + ((v - 0.10) / 0.075) ** 2
    h += bump(u, v, -0.40, 0.11, 0.17, 0.11, -0.09) + 0.10 * np.sqrt(np.clip(1 - eye, 0, 1))
    lid = v - (0.065 + 0.6 * (u + 0.42) ** 2)
    h -= 0.05 * np.exp(-((lid / 0.015) ** 2)) * (np.abs(u + 0.42) < 0.15)
    brow = v - (0.29 - 0.8 * (u + 0.36) ** 2)
    h += 0.06 * np.exp(-((brow / 0.035) ** 2)) * np.clip((0.2 - np.abs(u + 0.38)) / 0.06, 0, 1)
    h += bump(u, v, -0.46, -0.24, 0.17, 0.17, 0.08)
    mouth = v + 0.335 - 0.25 * (u + 0.1)
    h -= 0.06 * np.exp(-((mouth / 0.014) ** 2)) * np.clip((u + 0.36) / 0.08, 0, 1)
    h[~inside] = np.nan
    relief(kit, u, v, h, 34.0)


def load(kit: Kit) -> None:
    """Barrels in a net under the hook of the crane. The hook is at the origin."""
    kit.place((0, 0, 0))
    rope = hex_color(0x9A8050)
    kit.turned(
        "iron",
        (0, 0, -3.4),
        [(0.3, 3.4), (1.0, 2.6), (1.0, 1.4), (0.4, 0.8)],
        hex_color(0x35302C),
        10,
    )
    for x, y, z, s in ((-4.6, -1, -25.5, 9.5), (4.6, 0, -25.5, 9.5), (0, -2, -16.4, 9)):
        barrel(kit, x, y, z, s)
    kit.box(
        Frame(np.array((-9.5, -5.5, -27.0)), RIGHT, FRONT_N),
        "planks",
        (0, 19),
        (0, 1.4),
        (-11, 0),
        hex_color(0x8A6440),
        "u",
        0.15,
    )
    for x in (-9.0, 9.0):
        for y in (-5.0, 5.0):
            kit.rod((x, y, -26), (x * 0.95, y, -14), 0.5, "linen", rope)
            kit.rod((x * 0.95, y, -14), (0, 0, -2.4), 0.5, "linen", rope)
    for z in (-22.0, -18.0, -14.0):
        k = 0.96
        for a, b in (
            ((-9 * k, -5.1), (9 * k, -5.1)),
            ((9 * k, -5.1), (9 * k, 5)),
            ((-9 * k, -5.1), (-9 * k, 5)),
        ):
            kit.rod((a[0], a[1], z), (b[0], b[1], z), 0.4, "linen", rope)
    for x in np.linspace(-6, 6, 5):
        kit.rod((float(x), -5.2, -26), (float(x), -5.2, -14), 0.35, "linen", rope)
        kit.rod((float(x), -5.2, -14), (0, 0, -2.4), 0.35, "linen", rope)


def cloud(name: str) -> bpy.types.Object:
    """A cumulus as a real volume: towers of puffs on puffs over a flat base, with billows all over."""
    w, h, seed = CLOUDS[name]
    storm = name.startswith("storm")
    rng = np.random.default_rng(seed)
    bpy.ops.mesh.primitive_cube_add(size=1)
    box = bpy.context.object
    box.name = name
    deep = h * 1.2
    box.scale = (w, deep, h)
    mat = bpy.data.materials.new(name)
    mat.use_nodes = True
    n = materials.Nodes(mat.node_tree)
    n.tree.nodes.remove(n.tree.nodes["Principled BSDF"])
    at = n.new("ShaderNodeNewGeometry").outputs["Position"]
    base = -h * 0.34
    # Two or three heads of different height, each a heap of puffs that shrink towards the rim
    flatter = {"cloud1": 0.42, "cloud4": 0.6}.get(name, 1.0)
    heads = [
        (float(rng.uniform(-0.12, 0.12)), 1.0),
        (float(rng.uniform(-0.62, -0.42)), float(rng.uniform(0.45, 0.72))),
        (float(rng.uniform(0.4, 0.6)), float(rng.uniform(0.5, 0.8))),
    ]
    if name == "cloud3":  # one tower at the left that leans, a long tail to the right
        heads = [(-0.5, 1.0), (0.05, 0.5), (0.52, 0.3)]
    if name == "cloud1":
        heads = [(-0.55, 0.8), (0.1, 1.0), (0.62, 0.7)]
    puffs = []
    for middle, high in heads:
        tall = high * flatter
        for _ in range(12 if tall == flatter else 8):
            up = float(rng.random()) ** 1.3
            spread_ = (0.30 if tall == flatter else 0.24) * (1 - 0.72 * up)
            r = h * (0.235 - 0.10 * up) * (0.75 + 0.5 * float(rng.random())) * (0.78 + 0.3 * tall)
            x = (middle + float(rng.uniform(-1, 1)) * spread_) * w * 0.5
            z = base + r * 0.35 + up * tall * h * 0.60
            puffs.append(
                (x, float(rng.uniform(-0.5, 0.5)) * deep * 0.4 * (1 - up), min(z, h * 0.46 - r), r)
            )
    for middle, tall in heads:  # a core, so that no light shines through between the puffs
        for i in range(5):
            up = i / 4
            r = h * (0.24 - 0.09 * up) * (0.8 + 0.28 * tall)
            puffs.append(
                (middle * w * 0.5, 0.0, min(base + r * 0.6 + up * tall * h * 0.5, h * 0.44 - r), r)
            )
    for _ in range(9):  # the low skirt that ties the heads together
        x = float(rng.uniform(-0.80, 0.80))
        r = h * float(rng.uniform(0.10, 0.17)) * (1.15 - 0.6 * abs(x))
        puffs.append((x * w * 0.5, float(rng.uniform(-0.2, 0.2)) * deep, base + r * 0.4, r))
    body: object = None
    for x, y, z, r in puffs:
        away = n.new("ShaderNodeVectorMath", operation="DISTANCE")
        n.put(away.inputs[0], at)
        away.inputs[1].default_value = (x, y, z)
        inside = n.math("SUBTRACT", r, away.outputs["Value"])
        body = inside if body is None else n.math("SMOOTH_MAX", body, inside, h * 0.035)

    def billow(size: float, high: float) -> object:
        """Rounded lumps with sharp creases between them."""
        warp = n.new("ShaderNodeTexNoise", noise_dimensions="3D")
        n.put(warp.inputs["Vector"], at)
        warp.inputs["Scale"].default_value = 0.8 / size
        bent = n.vector(
            "ADD",
            at,
            n.scaled(n.vector("SUBTRACT", warp.outputs["Color"], (0.5, 0.5, 0.5)), size * 0.9),
        )
        cell = n.new("ShaderNodeTexVoronoi", voronoi_dimensions="3D", feature="F1")
        n.put(cell.inputs["Vector"], bent)
        cell.inputs["Scale"].default_value = 1 / size
        return n.math("MULTIPLY", n.math("SUBTRACT", 0.62, cell.outputs["Distance"]), high)

    for size, high in ((h * 0.17, h * 0.10), (h * 0.075, h * 0.050), (h * 0.034, h * 0.024)):
        body = n.math("ADD", body, billow(size, high))
    wisp = n.new("ShaderNodeTexNoise", noise_dimensions="3D")
    n.put(wisp.inputs["Vector"], at)
    wisp.inputs["Scale"].default_value = 10.0 / h
    wisp.inputs["Detail"].default_value = 8
    wisp.inputs["Roughness"].default_value = 0.6
    body = n.math("SUBTRACT", body, n.math("MULTIPLY", wisp.outputs[0], h * 0.07))
    split = n.new("ShaderNodeSeparateXYZ")
    n.put(split.inputs[0], at)
    flat = n.step(
        n.math("ADD", split.outputs[2], n.math("MULTIPLY", wisp.outputs[0], h * 0.07)),
        base - h * 0.01,
        base + h * 0.07,
    )
    density = n.math("MULTIPLY", n.step(body, 0.0, h * 0.05), flat)
    volume = n.new("ShaderNodeVolumePrincipled")
    volume.inputs["Color"].default_value = (0.986, 0.986, 0.989, 1)
    volume.inputs["Anisotropy"].default_value = 0.3
    n.put(volume.inputs["Density"], n.math("MULTIPLY", density, (90.0 if storm else 72.0) / h))
    n.link(volume.outputs[0], n.tree.nodes["Material Output"].inputs["Volume"])
    box.data.materials.append(mat)
    return box


def build(name: str, shelf: dict[str, bpy.types.Material], group: bpy.types.Collection) -> None:
    if name in CLOUDS:
        box = cloud(name)
        for c in box.users_collection:
            c.objects.unlink(box)
        group.objects.link(box)
        return
    kit = Kit(name, 1400)
    {
        "ship": ship,
        "bank": reeds,
        "sails": sails,
        "pier": pier,
        "sun": sun,
        "moon": moon,
        "load": load,
    }[name](kit)
    kit.build(shelf, group)
