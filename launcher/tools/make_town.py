"""Packs the renders for the launcher: res/town.bin with the pictures and src/town_map.c with the places.

Each layer has an outline, colors for each season, and one gray picture for each light that says how much of it
arrives. The launcher multiplies and adds them, so any hour, season, flash or firework lights the same houses.
"""

from __future__ import annotations

import argparse
import io
import json
import struct
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

import numpy as np
import OpenEXR
from PIL import Image
from scipy import ndimage

LAYERS = ("hills", "back", "front")
# The order of the pictures in src/art.h, with left, top, width and height as in art/town.py and art/props.py
PICTURES = {
    "hills": (-14, 0, 1228, 569),
    "back": (-14, 0, 1228, 569),
    "front": (-14, 0, 1228, 569),
    "ship": (-84, -128, 168, 146),
    "bank": (-150, -112, 300, 132),
    "sails": (-40, -40, 80, 80),
    "pier": (-52, -46, 104, 70),
    "cloud0": (-115, -46, 230, 92),
    "cloud1": (-150, -59, 300, 118),
    "cloud2": (-95, -35, 190, 70),
    "cloud3": (-130, -42, 260, 84),
    "cloud4": (-75, -28, 150, 56),
    "storm0": (-210, -85, 420, 170),
    "storm1": (-200, -90, 400, 180),
    "load": (-13, -4, 26, 32),
    "sun": (-58, -58, 116, 116),
    "moon": (-44, -44, 88, 88),
}
LIGHTS = ("sky", "dawn", "morning", "afternoon", "dusk", "behind")
SEASONS = ("spring", "summer", "autumn", "winter")
KINDS = ("alpha", *LIGHTS, "lamps", "depth", *SEASONS)
MOST = {"sky": 1.2, "lamps": 2.5}
STEP = 0.4  # in units of the window, a pixel of the renders
FULL = 1.7  # light that a stored value of 255 stands for, if not in MOST
QUALITY = {"alpha": 92, "depth": 80, "lamps": 82}


def read(path: Path) -> dict[str, np.ndarray]:
    with OpenEXR.File(str(path), separate_channels=True) as f:
        return {
            name.split(".", 1)[1]: np.asarray(c.pixels, np.float32)
            for part in f.parts
            for name, c in part.channels.items()
        }


def rgb(channels: dict[str, np.ndarray], name: str) -> np.ndarray:
    return np.stack([channels[f"{name}.{c}"] for c in "RGB"], -1)


def spread(image: np.ndarray, known: np.ndarray) -> np.ndarray:
    """Continues the picture beyond its outline, so that compression cannot darken the edge."""
    near = ndimage.distance_transform_edt(~known, return_distances=False, return_indices=True)
    out = image[tuple(near)]
    soft = ndimage.gaussian_filter(out, (6, 6, 0) if out.ndim == 3 else 6)
    away = ndimage.distance_transform_edt(~known)
    t = np.clip((away - 2) / 12, 0, 1)
    return out * (1 - t[..., None] if out.ndim == 3 else 1 - t) + soft * (
        t[..., None] if out.ndim == 3 else t
    )


def srgb(x: np.ndarray) -> np.ndarray:
    x = np.clip(x, 0, 1)
    return np.where(x <= 0.0031308, x * 12.92, 1.055 * x ** (1 / 2.4) - 0.055)


def jpeg(image: np.ndarray, quality: int, *, fine: bool = False) -> bytes:
    out = io.BytesIO()
    data = np.clip(image * 255 + 0.5, 0, 255).astype(np.uint8)
    Image.fromarray(data).save(
        out, "JPEG", quality=quality, optimize=True, subsampling=0 if fine else 2
    )
    return out.getvalue()


def shoreline(shape: tuple[int, int]) -> np.ndarray:
    """Let the land of the bank run out into the river instead of ending at the edge of the picture."""
    height, width = shape
    unit = width / PICTURES["bank"][2]
    down = np.arange(height, dtype=np.float32)[:, None] / unit
    right = np.arange(width, dtype=np.float32)[None, :] / unit
    edge = 27 * np.clip((130 - down) / 18, 0, 1) + 2 * np.sin(down * 0.9) + 1.5 * np.sin(down * 2.3)
    return np.clip((right - edge) * unit * 0.7, 0, 1)


def pack_picture(folder: Path, name: str, quality: int) -> dict[str, bytes]:
    """Clouds are white and have no seasons, single things have no depth, and few of them carry lamps."""
    out: dict[str, bytes] = {}
    if name in ("sun", "moon"):  # they shine by themselves: one finished picture
        base = read(folder / f"{name}-shine.exr")
        alpha = np.clip(base["Combined.A"], 0, 1)
        c = np.clip(rgb(base, "Combined") / np.maximum(alpha, 0.25)[..., None], 0, 1)
        return {
            "alpha": jpeg(alpha, QUALITY["alpha"]),
            "summer": jpeg(srgb(spread(c, alpha > 0.5)), 90),
        }
    airy = name.startswith(("cloud", "storm"))
    base = read(folder / f"{name}-{'sky' if airy else 'summer'}.exr")
    alpha = np.clip(base["Combined.A"], 0, 1)
    if name == "bank":
        alpha *= shoreline(alpha.shape)
    known = alpha > 0.5
    out["alpha"] = jpeg(alpha, QUALITY["alpha"])
    summer: np.ndarray | float = 1.0
    for season in SEASONS:
        path = folder / f"{name}-{season}.exr"
        if airy or not path.exists():
            continue
        c = rgb(read(path), "Diffuse Color") / np.maximum(alpha, 0.25)[..., None]
        if (name, season) == ("bank", "autumn"):  # so near, full autumn colors outshine the town
            c = 0.86 * (0.5 * c + 0.5 * (c @ np.array((0.3, 0.5, 0.2), c.dtype))[..., None])
        color = spread(np.clip(c, 0, 1), known)
        out[season] = jpeg(srgb(color), quality)
        if season == "summer":
            summer = np.maximum(color @ (0.3, 0.5, 0.2), 0.02)
    for light in LIGHTS:
        c = rgb(read(folder / f"{name}-{light}.exr"), "Combined") @ np.array(
            (0.3, 0.5, 0.2), np.float32
        )
        arrives = np.clip(c / np.maximum(alpha, 0.05 if airy else 0.25) / summer, 0, 4)
        out[light] = jpeg(
            np.sqrt(np.clip(spread(arrives, known) / MOST.get(light, FULL), 0, 1)), quality
        )
    path = folder / f"{name}-lamps.exr"
    if path.exists():
        lamps = rgb(read(path), "Combined") / np.maximum(alpha, 0.25)[..., None]
        out["lamps"] = jpeg(
            np.sqrt(np.clip(spread(lamps, known) / MOST["lamps"], 0, 1)), QUALITY["lamps"]
        )
    if name in LAYERS:
        far = np.where(known, base["Depth.Z"], 0) - 1800
        far = np.clip(np.log2(np.maximum(far, 0) / 400 + 1) / 6, 0, 1)
        out["depth"] = jpeg(spread(far, known), QUALITY["depth"])
    return out


def places(folder: Path) -> tuple[str, str]:
    """Where the launcher finds lamps, bells and chimneys, in units of its window: a header and its source."""
    marks = json.loads((folder / "marks.json").read_text())
    layer_of = {"front": "LAYER_FRONT", "back": "LAYER_BACK", "hills": "LAYER_HILLS"}
    depth = {name: read(folder / f"{name}-summer.exr") for name in LAYERS}
    scale = next(iter(depth.values()))["Combined.A"].shape[1] / 1228

    def visible(layer: str, x: float, y: float, far: float) -> bool:
        """Whether the wall at this distance is what the picture shows at a place in the window."""
        d = depth[layer]
        px, py = int((x + 14) * scale), int(y * scale)
        z = d["Depth.Z"]
        if not (0 <= px < z.shape[1] and 0 <= py < z.shape[0]):
            return False
        hidden = any(
            depth[other]["Combined.A"][py, px] > 0.5 for other in LAYERS[LAYERS.index(layer) + 1 :]
        )
        return (
            abs(float(z[py, px]) - 1800 - far) < 14 and not hidden and d["Combined.A"][py, px] > 0.9
        )

    windows = []
    for x, y, w, h, far in marks["lamp"]:
        layer = "hills" if far > 900 else "back" if far > 215 else "front"
        if not visible(layer, x, y, far):
            continue
        # A tower or a tree in front of a window cuts it off.
        left = right = 0.0
        while left < w / 2 and visible(layer, x - left - STEP, y, far):
            left += STEP
        while right < w / 2 and visible(layer, x + right + STEP, y, far):
            right += STEP
        left, right = min(left, w / 2), min(right, w / 2)
        if left + right < 2:
            continue
        windows.append(
            f"{{{x - left:.1f}f, {y - h / 2:.1f}f, {left + right:.1f}f, {h:.1f}f, {layer_of[layer]}}}"
        )
    lists = {"Pane dark_windows": windows}
    lists["Vent chimneys"] = [
        f"{{{{{x:.1f}f, {y:.1f}f}}, {layer_of['back' if far > 215 else 'front']}}}"
        for x, y, far in marks["smoke"]
    ]
    for name in ("lantern", "bell", "gold", "steps", "torch"):
        lists[f"Point {name}_at"] = [f"{{{m[0]:.1f}f, {m[1]:.1f}f}}" for m in marks[name]]
    note = "Places in the rendered town. Generated by tools/make_town.py."
    head = [
        f"/* {note} */",
        "#ifndef LAUNCHER_TOWN_MAP_H",
        "#define LAUNCHER_TOWN_MAP_H",
        "",
        '#include "town.h"',
        "",
    ]
    head += ["typedef struct {", "\tfloat x, y, w, h;", "\tint layer;", "} Pane;", ""]
    head += ["typedef struct {", "\tPoint at;", "\tint layer;", "} Vent;", ""]
    body = [f"/* {note} */", '#include "town_map.h"', ""]
    for name, items in lists.items():
        count = name.split()[1].upper()
        head += [f"#define {count}_COUNT {len(items)}", f"extern const {name}[{count}_COUNT];"]
        body.append(f"const {name}[{count}_COUNT] = {{{', '.join(items)}}};")
    for name in ("clock", "flag", "mill", "hook"):
        x, y = marks[name][0][:2]
        head.append(f"extern const Point {name}_at;")
        body.append(f"const Point {name}_at = {{{x:.1f}f, {y:.1f}f}};")
    return "\n".join([*head, "", "#endif", ""]), "\n".join([*body, ""])


def main() -> None:
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("renders", type=Path, help="folder with the town")
    p.add_argument(
        "things", type=Path, help="folder with the ship, the clouds and the other single things"
    )
    p.add_argument("--quality", type=int, default=84)
    p.add_argument("--out", type=Path, default=Path(__file__).resolve().parents[1])
    args = p.parse_args()

    def pack(name: str) -> dict[str, bytes]:
        return pack_picture(args.renders if name in LAYERS else args.things, name, args.quality)

    with ThreadPoolExecutor(3) as pool:
        packed = dict(zip(PICTURES, pool.map(pack, PICTURES), strict=True))
    entries = [
        (number, KINDS.index(kind), data)
        for number, name in enumerate(PICTURES)
        for kind, data in packed[name].items()
    ]
    for name, kinds in packed.items():
        print(name, sum(map(len, kinds.values())) >> 10, "KiB")
    at = 12 + 16 * len(PICTURES) + 12 * len(entries)
    frames = b"".join(struct.pack("<ffff", *frame) for frame in PICTURES.values())
    index, blob = [], []
    for picture, kind, data in entries:
        index.append(struct.pack("<HHII", picture, kind, at, len(data)))
        blob.append(data)
        at += len(data)
    head = b"TOW2" + struct.pack("<II", len(PICTURES), len(entries))
    (args.out / "res/town.bin").write_bytes(b"".join((head, frames, *index, *blob)))
    header, source = places(args.renders)
    (args.out / "src/town_map.h").write_text(header)
    (args.out / "src/town_map.c").write_text(source)
    print("town.bin", at >> 10, "KiB")


if __name__ == "__main__":
    main()
