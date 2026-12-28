"""Geometry for the launcher's town: chamfered timber, walls with openings, roof tiles, foliage.

Everything is collected in numpy arrays and becomes one Blender mesh for each material and layer.
One unit is one pixel of the launcher's 1200 by 720 window on the plane of the quay.
"""

from __future__ import annotations

import math
from dataclasses import dataclass, field

import bpy
import numpy as np

UP = np.array((0.0, 0.0, 1.0))


def hex_color(value: int) -> np.ndarray:
    """Linear RGB of an sRGB color."""
    c = np.array([(value >> s & 255) / 255 for s in (16, 8, 0)])
    return np.where(c <= 0.04045, c / 12.92, ((c + 0.055) / 1.055) ** 2.4)


def noise(x: np.ndarray | float, y: np.ndarray | float, seed: int = 0) -> np.ndarray:
    """Smooth value noise from 0 to 1."""
    x, y = np.broadcast_arrays(np.asarray(x, float), np.asarray(y, float))
    xi, yi = np.floor(x).astype(np.int64), np.floor(y).astype(np.int64)
    fx, fy = x - xi, y - yi
    fx, fy = fx * fx * (3 - 2 * fx), fy * fy * (3 - 2 * fy)

    def corner(a: np.ndarray, b: np.ndarray) -> np.ndarray:
        h = (a * 374761393 + b * 668265263 + seed * 1442695041) & 0xFFFFFFFF
        h = ((h ^ (h >> 13)) * 1274126177) & 0xFFFFFFFF
        return ((h ^ (h >> 16)) & 0xFFFF) / 65535

    low = corner(xi, yi) * (1 - fx) + corner(xi + 1, yi) * fx
    high = corner(xi, yi + 1) * (1 - fx) + corner(xi + 1, yi + 1) * fx
    return low * (1 - fy) + high * fy


def fbm(
    x: np.ndarray, y: np.ndarray, octaves: int, seed: int = 0, ridged: bool = False
) -> np.ndarray:
    total, amp, norm = np.zeros(np.broadcast(x, y).shape), 1.0, 0.0
    for i in range(octaves):
        n = noise(x * 2**i, y * 2**i, seed + i * 17)
        if ridged:
            n = (1 - np.abs(2 * n - 1)) ** 2
        total += n * amp
        norm += amp
        amp *= 0.5
    return total / norm


def _chamfer_box() -> tuple[np.ndarray, np.ndarray, dict[int, tuple[np.ndarray, np.ndarray]]]:
    """Corner signs, chamfer signs, and faces by vertex count with their dominant axis."""
    sign, inset = [], []
    for corner in range(8):
        s = [1 if corner >> a & 1 else -1 for a in range(3)]
        for axis in (2, 1, 0):
            sign.append(s)
            inset.append([0 if a == axis else -s[a] for a in range(3)])
    sign_a, inset_a = np.array(sign, float), np.array(inset, float)
    point = sign_a + inset_a * 0.2
    faces: dict[int, list[tuple[list[int], int]]] = {4: [], 3: []}

    def index(s: tuple[int, ...], axis: int) -> int:
        return sum((s[a] > 0) << a for a in range(3)) * 3 + (2 - axis)

    for axis in range(3):
        b, c = (a for a in range(3) if a != axis)
        for way in (-1, 1):
            ring = []
            for sb, sc in ((-1, -1), (1, -1), (1, 1), (-1, 1)):
                s = [0, 0, 0]
                s[axis], s[b], s[c] = way, sb, sc
                ring.append(index(tuple(s), axis))
            faces[4].append((ring, axis))
        for sb in (-1, 1):
            for sc in (-1, 1):
                low, high = [0, 0, 0], [0, 0, 0]
                low[axis], high[axis] = -1, 1
                low[b] = high[b] = sb
                low[c] = high[c] = sc
                faces[4].append(
                    (
                        [
                            index(tuple(low), b),
                            index(tuple(low), c),
                            index(tuple(high), c),
                            index(tuple(high), b),
                        ],
                        b,
                    )
                )
    for corner in range(8):
        s = tuple(1 if corner >> a & 1 else -1 for a in range(3))
        faces[3].append(([index(s, 0), index(s, 1), index(s, 2)], 2))
    out = {}
    for n, items in faces.items():
        rings = []
        for ring, _ in items:
            p = point[ring]
            normal = np.cross(p[1] - p[0], p[2] - p[0])
            rings.append(ring if normal @ p.mean(0) > 0 else ring[::-1])
        out[n] = (np.array(rings), np.array([axis for _, axis in items]))
    return sign_a, inset_a, out


SIGN, INSET, BOX_FACES = _chamfer_box()


@dataclass
class Part:
    count: int = 0
    verts: list[np.ndarray] = field(default_factory=list)
    faces: dict[int, list[tuple[np.ndarray, np.ndarray, np.ndarray]]] = field(default_factory=dict)
    smooth: bool = False


@dataclass
class Frame:
    """A wall: `a` runs along it, up is up, and `n` points out of it."""

    o: np.ndarray
    a: np.ndarray
    n: np.ndarray
    up: np.ndarray = field(default_factory=lambda: UP)

    def at(self, u: np.ndarray, z: np.ndarray, d: np.ndarray) -> np.ndarray:
        u, z, d = np.broadcast_arrays(
            np.asarray(u, float), np.asarray(z, float), np.asarray(d, float)
        )
        return self.o + u[..., None] * self.a + z[..., None] * self.up + d[..., None] * self.n


class Kit:
    """Collects the geometry of one layer."""

    def __init__(self, layer: str, seed: int) -> None:
        self.layer = layer
        self.parts: dict[str, Part] = {}
        self.rng = np.random.default_rng(seed)
        self.origin = np.zeros(3)
        self.scale = 1.0
        self.turn = np.eye(3)
        self.wobble = 0.0

    def place(
        self,
        origin: tuple[float, float, float],
        scale: float = 1.0,
        yaw: float = 0.0,
        wobble: float = 0.0,
    ) -> None:
        self.origin, self.scale, self.wobble = np.array(origin, float), scale, wobble
        c, s = math.cos(yaw), math.sin(yaw)
        self.turn = np.array(((c, -s, 0), (s, c, 0), (0, 0, 1.0)))

    def world(self, p: np.ndarray) -> np.ndarray:
        """Buildings lean and sag a little with age."""
        if self.wobble:
            seed = int(abs(self.origin[0]) * 7) % 1000
            p = p + self.wobble * np.stack(
                (
                    (noise(p[..., 2] / 22, p[..., 1] / 60, seed) - 0.5)
                    * p[..., 2].clip(0, 60)
                    / 30,
                    (noise(p[..., 2] / 26, p[..., 0] / 30, seed + 1) - 0.5)
                    * p[..., 2].clip(0, 60)
                    / 50,
                    (noise(p[..., 0] / 17, p[..., 1] / 23, seed + 2) - 0.5) * 1.6,
                ),
                -1,
            )
        return self.origin + self.scale * p @ self.turn.T

    def add(
        self,
        mat: str,
        v: np.ndarray,
        f: np.ndarray,
        uv: np.ndarray,
        tint: np.ndarray,
        smooth: bool = False,
    ) -> None:
        """`v` n×3 in local units, `f` m×k, `uv` m×k×2, `tint` RGB(A) for each face or for all."""
        part = self.parts.setdefault(mat, Part(smooth=smooth))
        tint = np.asarray(tint, float)
        if tint.shape[-1] == 3:
            tint = np.concatenate((tint, np.ones((*tint.shape[:-1], 1))), -1)
        tint = np.broadcast_to(tint, (len(f), 4))
        part.verts.append(self.world(v))
        part.faces.setdefault(f.shape[1], []).append((f + part.count, uv, tint))
        part.count += len(v)

    def shade(self, color: np.ndarray, spread: float = 0.1) -> np.ndarray:
        return color * (1 + self.rng.uniform(-spread, spread))

    # Solid pieces

    def box(
        self,
        f: Frame,
        mat: str,
        u: tuple[float, float],
        z: tuple[float, float],
        d: tuple[float, float],
        tint: np.ndarray,
        grain: str = "u",
        chamfer: float = 0.22,
        turn: float = 0.0,
    ) -> None:
        low, high = np.array((u[0], z[0], d[0])), np.array((u[1], z[1], d[1]))
        half = (high - low) / 2
        c = min(chamfer, half.min() * 0.6)
        p = SIGN * half + INSET * c
        center = (low + high) / 2
        q = p
        if turn:
            k, s = math.cos(turn), math.sin(turn)
            q = np.stack((p[:, 0] * k - p[:, 1] * s, p[:, 0] * s + p[:, 1] * k, p[:, 2]), -1)
        q = q + center
        base = f.at(q[:, 0], q[:, 1], q[:, 2])
        g = "uzd".index(grain)
        offset = self.rng.uniform(0, 400, 2)
        first = True
        for faces, axis in BOX_FACES.values():
            other = np.array([[b for b in range(3) if b != a] for a in range(3)])[axis]
            swap = other[:, 0] == g
            ui = np.where(swap, other[:, 1], other[:, 0])
            vi = np.where(swap, other[:, 0], other[:, 1])
            pts = p[faces]
            uv = np.stack(
                (
                    np.take_along_axis(pts, ui[:, None, None], 2)[..., 0],
                    np.take_along_axis(pts, vi[:, None, None], 2)[..., 0],
                ),
                -1,
            )
            if first:
                self.add(mat, base, faces, uv + offset, tint)
                first = False
            else:
                part = self.parts[mat]
                rgba = np.broadcast_to(
                    np.append(tint, 1.0) if len(tint) == 3 else tint, (len(faces), 4)
                )
                part.faces.setdefault(faces.shape[1], []).append(
                    (faces + part.count - len(base), uv + offset, rgba)
                )

    def bar(
        self,
        f: Frame,
        mat: str,
        p0: tuple[float, float],
        p1: tuple[float, float],
        width: float,
        d: tuple[float, float],
        tint: np.ndarray,
        chamfer: float = 0.22,
    ) -> None:
        """A beam in the plane of the wall from one point to another."""
        length = math.hypot(p1[0] - p0[0], p1[1] - p0[1])
        cu, cz = (p0[0] + p1[0]) / 2, (p0[1] + p1[1]) / 2
        self.box(
            f,
            mat,
            (cu - length / 2, cu + length / 2),
            (cz - width / 2, cz + width / 2),
            d,
            tint,
            "u",
            chamfer,
            math.atan2(p1[1] - p0[1], p1[0] - p0[0]),
        )

    def rod(
        self,
        p0: tuple[float, float, float],
        p1: tuple[float, float, float],
        width: float,
        mat: str,
        tint: np.ndarray,
    ) -> None:
        """A square beam between two points in space."""
        a, b = np.array(p0, float), np.array(p1, float)
        way = b - a
        length = float(np.linalg.norm(way))
        way /= length
        side = np.cross(way, UP if abs(way[2]) < 0.95 else np.array((0.0, 1.0, 0.0)))
        side /= np.linalg.norm(side)
        up = np.cross(side, way)
        self.box(
            Frame(a, way, side, up),
            mat,
            (0, length),
            (-width / 2, width / 2),
            (-width / 2, width / 2),
            tint,
            "u",
        )

    def quad(
        self, mat: str, corners: np.ndarray, tint: np.ndarray, uv: np.ndarray | None = None
    ) -> None:
        corners = np.asarray(corners, float)
        if uv is None:
            e0 = corners[1] - corners[0]
            e0 = e0 / (np.linalg.norm(e0) + 1e-9)
            n = np.cross(e0, corners[-1] - corners[0])
            e1 = np.cross(n / (np.linalg.norm(n) + 1e-9), e0)
            uv = np.stack(
                ((corners - corners[0]) @ e0, (corners - corners[0]) @ e1), -1
            ) + self.rng.uniform(0, 300, 2)
        self.add(mat, corners, np.arange(len(corners))[None], np.asarray(uv)[None], tint)

    def grid(
        self, mat: str, p: np.ndarray, uv: np.ndarray, tint: np.ndarray, smooth: bool = True
    ) -> None:
        """A surface from rows and columns of points. `tint` may hold a color for each cell."""
        r, c = p.shape[:2]
        i = np.arange(r * c).reshape(r, c)
        f = np.stack((i[:-1, :-1], i[:-1, 1:], i[1:, 1:], i[1:, :-1]), -1).reshape(-1, 4)
        flat = uv.reshape(-1, 2)
        tint = np.asarray(tint, float)
        self.add(
            mat,
            p.reshape(-1, 3),
            f,
            flat[f],
            tint.reshape(-1, tint.shape[-1]) if tint.ndim > 1 else tint,
            smooth,
        )

    # Walls

    def wall(
        self,
        f: Frame,
        mat: str,
        u: tuple[float, float],
        z: tuple[float, float],
        tint: np.ndarray,
        holes: list[tuple[float, float, float, float]] | None = None,
        deep: float = 1.6,
        d: float = 0.0,
    ) -> None:
        """A flat wall. Each hole (u0, z0, u1, z1) gets sides as deep as the wall."""
        holes = holes or []
        us = np.unique(np.clip([u[0], u[1], *(h[0] for h in holes), *(h[2] for h in holes)], *u))
        zs = np.unique(np.clip([z[0], z[1], *(h[1] for h in holes), *(h[3] for h in holes)], *z))
        offset = self.rng.uniform(0, 300, 2)
        for i in range(len(us) - 1):
            for j in range(len(zs) - 1):
                um, zm = (us[i] + us[i + 1]) / 2, (zs[j] + zs[j + 1]) / 2
                if any(h[0] < um < h[2] and h[1] < zm < h[3] for h in holes):
                    continue
                a = np.array(
                    ((us[i], zs[j]), (us[i + 1], zs[j]), (us[i + 1], zs[j + 1]), (us[i], zs[j + 1]))
                )
                self.quad(mat, f.at(a[:, 0], a[:, 1], np.full(4, d)), tint, a + offset)
        for h in holes:
            ring = np.array(((h[0], h[1]), (h[2], h[1]), (h[2], h[3]), (h[0], h[3]), (h[0], h[1])))
            for i in range(4):
                a, b = ring[i], ring[i + 1]
                self.quad(
                    mat,
                    f.at(
                        np.array((a[0], b[0], b[0], a[0])),
                        np.array((a[1], b[1], b[1], a[1])),
                        np.array((d, d, d - deep, d - deep)),
                    ),
                    tint,
                )

    def arch(
        self,
        f: Frame,
        mat: str,
        hole: tuple[float, float, float, float],
        tint: np.ndarray,
        pointed: bool = True,
        deep: float = 1.6,
        d: float = 0.0,
        spring: float | None = None,
    ) -> np.ndarray:
        """Closes the upper corners of a hole, so that an arch stays open. Returns the curve."""
        u0, _, u1, z1 = hole
        half = (u1 - u0) / 2
        z0 = z1 - half * (1.6 if pointed else 1.0) if spring is None else spring
        t = np.linspace(0, 1, 9)
        if pointed:
            x = 1 - np.cos(t * math.pi / 2 * 0.95)
            y = np.sin(t * math.pi / 2 * 0.95)
            left = np.stack((u0 + half * x / x[-1], z0 + (z1 - z0) * y / y[-1]), -1)
        else:
            left = np.stack(
                (
                    u0 + half * (1 - np.cos(t * math.pi / 2)),
                    z0 + (z1 - z0) * np.sin(t * math.pi / 2),
                ),
                -1,
            )
        right = np.stack((u0 + u1 - left[:, 0], left[:, 1]), -1)
        for curve, corner in ((left, (u0, z1)), (right, (u1, z1))):
            for i in range(8):
                tri = np.array((curve[i], curve[i + 1], corner))
                self.quad(mat, f.at(tri[:, 0], tri[:, 1], np.full(3, d)), tint, tri + 40)
                a, b = curve[i], curve[i + 1]
                self.quad(
                    mat,
                    f.at(
                        np.array((a[0], b[0], b[0], a[0])),
                        np.array((a[1], b[1], b[1], a[1])),
                        np.array((d, d, d - deep, d - deep)),
                    ),
                    tint,
                )
        return np.concatenate((left, right[::-1][1:]))

    def molding(
        self,
        f: Frame,
        mat: str,
        curve: np.ndarray,
        width: float,
        d: tuple[float, float],
        tint: np.ndarray,
    ) -> None:
        """A raised edge along a curve."""
        for a, b in zip(curve[:-1], curve[1:]):
            self.bar(f, mat, tuple(a), tuple(b), width, d, tint, 0.12)

    # Roofs

    def tiles(
        self,
        mat: str,
        o: np.ndarray,
        u: np.ndarray,
        v: np.ndarray,
        width: float,
        height: float,
        tint: np.ndarray,
        size: tuple[float, float] = (1.7, 2.3),
        left: tuple[float, float] = (0.0, 0.0),
        right: tuple[float, float] = (0.0, 0.0),
        thick: float = 0.22,
        spread: float = 0.12,
        moss: float = 0.12,
    ) -> None:
        """Beaver tail tiles on a slope from `o` along `u` and up along `v`.

        `left` and `right` say how far the edges move inwards at the bottom and at the top.
        """
        u, v = np.asarray(u, float), np.asarray(v, float)
        n = np.cross(u, v)
        n /= np.linalg.norm(n)
        if n[2] < 0:
            n = -n
        tw, th = size
        rows = int(math.ceil(height / th))
        cols = int(math.ceil(width / tw)) + 1
        r, c = np.meshgrid(np.arange(rows), np.arange(cols), indexing="ij")
        cx = (c + (r % 2) * 0.5) * tw
        cy = r * th
        t = np.clip(cy / height, 0, 1)
        lo, hi = left[0] + (left[1] - left[0]) * t, width - right[0] - (right[1] - right[0]) * t
        keep = (cx + tw * 0.4 > lo) & (cx - tw * 0.4 < hi)
        cx, cy, lo, hi = cx[keep], cy[keep], lo[keep], hi[keep]
        m = len(cx)
        if not m:
            return
        w = tw * 0.47
        shape = np.array(
            (
                (-w, th * 1.7),
                (-w, th * 0.24),
                (-w * 0.7, 0.06 * th),
                (0, -0.04 * th),
                (w * 0.7, 0.06 * th),
                (w, th * 0.24),
                (w, th * 1.7),
            )
        )
        k = len(shape)
        spin = self.rng.normal(0, 0.018, m)[:, None]
        px = (
            cx[:, None]
            + shape[None, :, 0]
            + shape[None, :, 1] * spin
            + self.rng.normal(0, 0.05, m)[:, None]
        )
        py = (
            cy[:, None]
            + shape[None, :, 1]
            - shape[None, :, 0] * spin
            + self.rng.normal(0, 0.07, m)[:, None]
        )
        px = np.clip(px, lo[:, None] - 0.2, hi[:, None] + 0.2)
        py = np.minimum(py, height + 0.3)
        lift = (
            thick * (2.3 - 1.9 * shape[None, :, 1] / (th * 1.7))
            + np.abs(self.rng.normal(0, thick * 0.16, m))[:, None]
        )
        top = o + px[..., None] * u + py[..., None] * v + lift[..., None] * n
        low = top - thick * n
        verts = np.concatenate((top, low), 1).reshape(-1, 3)
        base = (np.arange(m) * 2 * k)[:, None]
        shade = 1 + self.rng.normal(0, spread, m).clip(-0.5, 0.6)
        warm = self.rng.normal(0, spread * 0.45, m)
        color = tint[None] * shade[:, None] * np.stack((1 + warm, np.ones(m), 1 - warm), -1)
        old = noise(cx / 13 + self.origin[0], cy / 11, 5) + self.rng.uniform(-0.12, 0.12, m)
        color = color * (0.62 + 0.38 * np.clip(old * 3.2, 0, 1))[:, None]
        # Moss gathers where water stays: near the eaves, in streaks down the slope
        wet = 0.6 * noise(cx / 7 + self.origin[0], cy / 30, 9) + 0.4 * noise(
            cx / 19, cy / 15 + self.origin[0], 10
        )
        wet = (
            np.clip((wet + 0.22 * (1 - cy / height) - 0.86 + moss * 1.4) * 3.0, 0, 0.75)
            if moss
            else np.zeros(m)
        )
        color = color * (1 - wet[:, None]) + hex_color(0x6B7440) * 0.55 * wet[:, None] * (
            1 + self.rng.normal(0, 0.12, (m, 1))
        )
        offset = self.rng.uniform(0, 300, (m, 1, 2))
        flat = np.broadcast_to(shape[None], (m, k, 2)) + offset
        self.add(mat, verts, base + np.arange(k)[None], flat, color)
        part = self.parts[mat]
        rgba = np.concatenate((color * 0.8, np.ones((m, 1))), -1)
        for i in range(k - 1):
            f = base + np.array((i, k + i, k + i + 1, i + 1))[None]
            uv = np.stack((flat[:, i], flat[:, i], flat[:, i + 1], flat[:, i + 1]), 1)
            part.faces.setdefault(4, []).append((f + part.count - len(verts), uv, rgba))

    def cone(
        self,
        mat: str,
        center: tuple[float, float, float],
        profile: list[tuple[float, float]],
        tint: np.ndarray,
        size: tuple[float, float] = (1.7, 2.3),
        thick: float = 0.22,
        spread: float = 0.12,
    ) -> None:
        """A round pointed roof of tiles. `profile` lists radius and height from the eaves to the tip."""
        pr = np.array(profile, float)
        run = np.concatenate(([0], np.cumsum(np.hypot(*np.diff(pr, axis=0).T))))
        tw, th = size
        o = np.array(center, float)
        w = tw * 0.47
        shape = np.array(
            (
                (-w, th * 1.7),
                (-w, th * 0.24),
                (-w * 0.7, 0.06 * th),
                (0, -0.04 * th),
                (w * 0.7, 0.06 * th),
                (w, th * 0.24),
                (w, th * 1.7),
            )
        )
        k = len(shape)
        for row in range(int(run[-1] / th)):
            s = row * th
            r = float(np.interp(s, run, pr[:, 0]))
            m = max(5, int(round(2 * math.pi * r / tw)))
            a = (np.arange(m) + (row % 2) * 0.5) * 2 * math.pi / m
            along = np.minimum(s + shape[:, 1], run[-1])
            rr = np.interp(along, run, pr[:, 0]) + thick * (2.2 - 1.8 * shape[:, 1] / (th * 1.7))
            zz = np.interp(along, run, pr[:, 1])
            fit = np.minimum(1, rr / max(r, 0.01))
            ang = (
                a[:, None]
                + shape[None, :, 0] * fit[None] / max(r, 0.4)
                + self.rng.normal(0, 0.01, m)[:, None]
            )
            top = np.stack(
                (
                    rr[None] * np.cos(ang),
                    rr[None] * np.sin(ang),
                    np.broadcast_to(zz, ang.shape) + self.rng.normal(0, 0.05, m)[:, None],
                ),
                -1,
            )
            low = top - np.array((0, 0, thick))
            verts = np.concatenate((top, low), 1).reshape(-1, 3) + o
            base = (np.arange(m) * 2 * k)[:, None]
            color = tint[None] * (1 + self.rng.normal(0, spread, m).clip(-0.5, 0.6))[:, None]
            uv = np.broadcast_to(shape[None], (m, k, 2)) + self.rng.uniform(0, 300, (m, 1, 2))
            self.add(mat, verts, base + np.arange(k)[None], uv, color)
            part = self.parts[mat]
            rgba = np.concatenate((color * 0.8, np.ones((m, 1))), -1)
            for i in range(1, 5):
                f = base + np.array((i, k + i, k + i + 1, i + 1))[None]
                part.faces.setdefault(4, []).append(
                    (
                        f + part.count - len(verts),
                        np.stack((uv[:, i], uv[:, i], uv[:, i + 1], uv[:, i + 1]), 1),
                        rgba,
                    )
                )

    def ridge(
        self,
        mat: str,
        p0: np.ndarray,
        p1: np.ndarray,
        radius: float,
        tint: np.ndarray,
        step: float = 3.4,
    ) -> None:
        """Half round tiles along a ridge or a hip."""
        way = p1 - p0
        length = float(np.linalg.norm(way))
        way = way / length
        side = np.cross(way, UP)
        side /= np.linalg.norm(side)
        up = np.cross(side, way)
        a = np.linspace(-0.15, math.pi + 0.15, 8)
        for i in range(max(1, int(length / step))):
            s = np.array((i * step, min(length, (i + 1.16) * step)))
            r = np.array((radius * 1.1, radius * 0.96)) * (1 + self.rng.normal(0, 0.03))
            p = (
                p0
                + s[:, None, None] * way
                + r[:, None, None]
                * (np.cos(a)[None, :, None] * side + np.sin(a)[None, :, None] * up)
            )
            uv = np.stack(np.broadcast_arrays(a[None] * radius, s[:, None]), -1) + self.rng.uniform(
                0, 300, 2
            )
            self.grid(mat, p, uv, self.shade(tint, 0.25))

    # Round things

    def turned(
        self,
        mat: str,
        center: tuple[float, float, float],
        profile: list[tuple[float, float]],
        tint: np.ndarray,
        sides: int = 24,
        smooth: bool = True,
        turn: float = 0.0,
    ) -> None:
        """A surface of revolution."""
        pr = np.array(profile, float)
        a = np.linspace(0, 2 * math.pi, sides + 1) + turn
        run = np.concatenate(([0], np.cumsum(np.hypot(*np.diff(pr, axis=0).T))))
        p = np.stack(
            (
                pr[:, 0, None] * np.cos(a),
                pr[:, 0, None] * np.sin(a),
                np.broadcast_to(pr[:, 1, None], (len(pr), sides + 1)),
            ),
            -1,
        )
        widest = pr[:, 0].max()
        uv = np.stack(
            (
                np.broadcast_to(a * widest, (len(pr), sides + 1)),
                np.broadcast_to(run[:, None], (len(pr), sides + 1)),
            ),
            -1,
        )
        self.grid(mat, p + np.array(center, float), uv + self.rng.uniform(0, 300, 2), tint, smooth)

    def blob(self, mat: str, at: np.ndarray, radius: np.ndarray, tint: np.ndarray) -> None:
        """Many small round things at once."""
        at = np.atleast_2d(at)
        m = len(at)
        t = np.linspace(0, math.pi, 6)
        a = np.linspace(0, 2 * math.pi, 9)
        ball = np.stack(
            (
                np.sin(t)[:, None] * np.cos(a),
                np.sin(t)[:, None] * np.sin(a),
                np.broadcast_to(np.cos(t)[:, None], (6, 9)),
            ),
            -1,
        ).reshape(-1, 3)
        i = np.arange(54).reshape(6, 9)
        f = np.stack((i[1:, :-1], i[1:, 1:], i[:-1, 1:], i[:-1, :-1]), -1).reshape(-1, 4)
        radius = np.broadcast_to(
            np.asarray(radius, float).reshape(-1, 1) if np.ndim(radius) < 2 else radius,
            (m, 3 if np.ndim(radius) == 2 else 1),
        )
        verts = (ball[None] * radius[:, None] + at[:, None]).reshape(-1, 3)
        faces = (f[None] + (np.arange(m) * 54)[:, None, None]).reshape(-1, 4)
        uv = np.broadcast_to((ball[f][..., :2])[None], (m, len(f), 4, 2)).reshape(-1, 4, 2)
        color = np.repeat(np.broadcast_to(tint, (m, 3)), len(f), 0)
        self.add(mat, verts, faces, uv, color, True)

    def leaves(
        self, mat: str, at: np.ndarray, normal: np.ndarray, size: float, tint: np.ndarray
    ) -> None:
        """Loose leaves: small folded quads that face roughly along `normal`."""
        m = len(at)
        n = normal + self.rng.normal(0, 0.55, (m, 3))
        n /= np.linalg.norm(n, axis=1)[:, None]
        side = np.cross(n, self.rng.normal(0, 1, (m, 3)))
        side /= np.linalg.norm(side, axis=1)[:, None]
        up = np.cross(n, side)
        s = (size * self.rng.uniform(0.6, 1.3, m))[:, None]
        v = np.stack(
            (
                at - up * s,
                at + side * s * 0.62 + n * s * 0.25,
                at + up * s,
                at - side * s * 0.62 + n * s * 0.25,
            ),
            1,
        ).reshape(-1, 3)
        f = np.arange(4 * m).reshape(m, 4)
        uv = np.broadcast_to(np.array(((0.5, 0), (1, 0.5), (0.5, 1), (0, 0.5)))[None], (m, 4, 2))
        color = np.broadcast_to(tint, (m, 3)) * self.rng.uniform(0.6, 1.35, (m, 1))
        self.add(mat, v, f, uv, color)

    def build(
        self, materials: dict[str, bpy.types.Material], collection: bpy.types.Collection
    ) -> int:
        total = 0
        for name, part in self.parts.items():
            verts = np.concatenate(part.verts)
            loops, starts, counts, uvs, tints = [], [], [], [], []
            at = 0
            for k, items in part.faces.items():
                f = np.concatenate([i[0] for i in items])
                loops.append(f.ravel())
                starts.append(at + np.arange(len(f)) * k)
                counts.append(np.full(len(f), k))
                uvs.append(np.concatenate([i[1] for i in items]).reshape(-1, 2))
                tints.append(np.concatenate([i[2] for i in items]))
                at += f.size
            mesh = bpy.data.meshes.new(f"{self.layer}_{name}")
            mesh.vertices.add(len(verts))
            mesh.vertices.foreach_set("co", verts.astype(np.float32).ravel())
            mesh.loops.add(at)
            mesh.loops.foreach_set("vertex_index", np.concatenate(loops).astype(np.int32))
            polys = sum(len(s) for s in starts)
            mesh.polygons.add(polys)
            mesh.polygons.foreach_set("loop_start", np.concatenate(starts).astype(np.int32))
            mesh.polygons.foreach_set("use_smooth", np.full(polys, part.smooth))
            mesh.uv_layers.new(name="uv").data.foreach_set(
                "uv", np.concatenate(uvs).astype(np.float32).ravel()
            )
            attribute = mesh.attributes.new("tint", "FLOAT_COLOR", "FACE")
            attribute.data.foreach_set("color", np.concatenate(tints).astype(np.float32).ravel())
            mesh.update(calc_edges=True)
            mesh.materials.append(materials[name])
            obj = bpy.data.objects.new(mesh.name, mesh)
            collection.objects.link(obj)
            total += polys
        return total
