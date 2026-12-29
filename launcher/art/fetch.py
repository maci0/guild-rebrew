"""Fetches the textures and models of the town from Poly Haven. All of them are CC0.

usage: fetch.py DIR [--size 8k]

DIR becomes the --lib of render.py: DIR/tex holds the textures, DIR/mod/NAME the models. Files that
are already complete stay. Models come at 2k, which is more than the picture shows of them.
"""

from __future__ import annotations

import argparse
import json
import urllib.request
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from typing import Any

SITE = "https://api.polyhaven.com/files/"
TEXTURES = (
    "aerial_grass_rock",
    "beige_wall_001",
    "castle_brick_01",
    "castle_wall_slates",
    "clay_roof_tiles_02",
    "cobblestone_large_01",
    "damaged_plaster",
    "leafy_grass",
    "medieval_blocks_03",
    "medieval_blocks_05",
    "medieval_red_brick",
    "medieval_wood",
    "mossy_stone_wall",
    "rock_face_03",
    "roof_slates_02",
    "rough_linen",
    "rough_wood",
    "snow_02",
    "thatch_roof_angled",
    "weathered_planks",
)
MODELS = (
    "fir_tree_01",
    "grass_medium_01",
    "grass_medium_02",
    "island_tree_01",
    "island_tree_02",
    "jacaranda_tree",
    "mountainside",
    "pine_tree_01",
    "shrub_01",
    "shrub_03",
    "tree_small_02",
    "wine_barrel_01",
    "wooden_crate_01",
    "wooden_crate_02",
    "wooden_lantern_01",
)
KINDS = {"Diffuse": "diff", "nor_gl": "nor", "Rough": "rough"}


def load(url: str) -> bytes:
    request = urllib.request.Request(url, headers={"User-Agent": "asset-fetch/1.0"})
    with urllib.request.urlopen(request, timeout=600) as reply:
        return reply.read()


def best(sizes: dict[str, Any], size: str) -> dict[str, Any]:
    """Return the wanted size, or the largest one below it."""
    fits = [k for k in sizes if int(k[:-1]) <= int(size[:-1])]
    return sizes[max(fits or sizes, key=lambda k: int(k[:-1]))]


def texture_files(name: str, size: str) -> list[tuple[str, dict[str, Any]]]:
    kinds = json.loads(load(SITE + name))
    return [
        (f"tex/{name}_{short}.jpg", best(kinds[kind], size)["jpg"]) for kind, short in KINDS.items()
    ]


def model_files(name: str) -> list[tuple[str, dict[str, Any]]]:
    blend = best(json.loads(load(SITE + name))["blend"], "2k")["blend"]
    parts = {f"{name}.blend": blend, **blend.get("include", {})}
    return [(f"mod/{name}/{path}", entry) for path, entry in parts.items()]


def fetch(folder: Path, path: str, entry: dict[str, Any]) -> None:
    to = (folder / path).resolve()
    if not to.is_relative_to(folder.resolve()):
        raise ValueError(f"path leaves the folder: {path}")
    if to.is_file() and to.stat().st_size == entry["size"]:
        return
    data = load(entry["url"])
    if len(data) != entry["size"]:
        raise ValueError(f"{path}: {len(data)} bytes instead of {entry['size']}")
    to.parent.mkdir(parents=True, exist_ok=True)
    part = to.with_name(to.name + ".part")
    part.write_bytes(data)
    part.replace(to)


def main() -> None:
    parser = argparse.ArgumentParser(description="Fetch the CC0 textures and models of the town.")
    parser.add_argument("folder", type=Path)
    parser.add_argument("--size", default="8k", help="largest side of a texture: 1k, 2k, 4k or 8k")
    args = parser.parse_args()
    with ThreadPoolExecutor(8) as pool:
        lists = [pool.submit(texture_files, name, args.size) for name in TEXTURES]
        lists += [pool.submit(model_files, name) for name in MODELS]
        files = [file for found in lists for file in found.result()]
        print(len(files), "files,", sum(e["size"] for _, e in files) >> 20, "MiB", flush=True)
        for job in [pool.submit(fetch, args.folder, *file) for file in files]:
            job.result()


if __name__ == "__main__":
    main()
