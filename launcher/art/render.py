"""Renders the town in Blender: one picture of each layer for each light, and one of its colors for each season.

blender -b --factory-startup -P render.py -- --lib DIR --out DIR [--scale 2] [--samples 256] [--look dusk]
"""

from __future__ import annotations

import argparse
import json
import math
import sys
import time
from pathlib import Path

import bpy
import numpy as np
from mathutils import Vector

sys.path.insert(0, str(Path(__file__).resolve().parent))

import materials  # noqa: E402
import props  # noqa: E402
import town  # noqa: E402
from kit import Kit, noise  # noqa: E402

LAYERS = ("front", "back", "hills")
# Direction towards the light, its strength, its width in degrees
SUNS = {
    "dawn": ((-0.90, -0.30, 0.30), 4.2, 1.6),
    "morning": ((-0.76, -0.32, 0.56), 4.2, 1.2),
    "afternoon": ((0.70, -0.40, 0.60), 4.2, 1.2),
    "dusk": ((0.90, -0.32, 0.27), 4.2, 1.6),
    "behind": ((0.22, 0.84, 0.46), 5.0, 1.6),
}
LIGHTS = ("sky", *SUNS, "lamps")
SEASONS = {
    "spring": {"spring": 1.0},
    "summer": {},
    "autumn": {"autumn": 1.0},
    "winter": {"snow": 1.0},
}


def options() -> argparse.Namespace:
    p = argparse.ArgumentParser()
    p.add_argument("--lib", type=Path, required=True)
    p.add_argument("--out", type=Path, required=True)
    p.add_argument("--scale", type=float, default=1.0)
    p.add_argument("--samples", type=int, default=64)
    p.add_argument("--layers", default=",".join(LAYERS))
    p.add_argument("--passes", default=",".join((*LIGHTS, *SEASONS)))
    p.add_argument("--look", help="render one picture of everything: a light, or day, dusk, night")
    p.add_argument("--season", default="summer")
    p.add_argument("--crop", help="x0,y0,x1,y1 in units")
    p.add_argument("--no-trees", action="store_true")
    p.add_argument(
        "--texture", default="2048", help="largest side of a texture on the GPU: 2048, 4096 or 8192"
    )
    p.add_argument("--props", default="", help="render these single things instead of the town")
    return p.parse_args(sys.argv[sys.argv.index("--") + 1 :])


def load_model(lib: Path, name: str, wanted: list[str]) -> list[bpy.types.Object]:
    with bpy.data.libraries.load(str(lib / "mod" / name / f"{name}.blend")) as (source, target):
        target.objects = [o for o in source.objects if o in wanted]
    seen = set()
    for obj in target.objects:
        for mat in obj.data.materials:
            if mat and mat.name not in seen:
                seen.add(mat.name)
                materials.season_model(mat)
    return list(target.objects)


def plant(
    model: list[bpy.types.Object],
    where: tuple[float, float, float],
    size: float,
    turn: float,
    group: bpy.types.Collection,
) -> None:
    for part in model:
        obj = bpy.data.objects.new(part.name, part.data)
        obj.location = where
        obj.scale = (size, size, size)
        obj.rotation_euler = (0, 0, turn)
        group.objects.link(obj)


def trees(
    lib: Path, shelf: dict[str, bpy.types.Material], groups: dict[str, bpy.types.Collection]
) -> None:
    rng = np.random.default_rng(1400)
    broad = []
    for form in range(6):
        kit = Kit(f"tree{form}", 300 + form)
        town.tree_model(kit, form)
        models = bpy.data.collections.new(f"tree{form}")
        kit.build(shelf, models)
        broad.append((list(models.objects), 40.0))
    firs = []
    for obj in load_model(
        lib, "fir_tree_01", ["fir_tree_01_a_LOD1", "fir_tree_01_b_LOD1", "fir_tree_01_c_LOD1"]
    ):
        firs.append(([obj], float(obj.dimensions.z)))

    def grow(
        layer: str,
        sx: float,
        sy: float,
        y: float,
        height: float,
        kind: list[tuple[list[bpy.types.Object], float]],
    ) -> None:
        model, tall = kind[int(rng.integers(len(kind)))]
        k = float(town.depth_scale(y))
        plant(
            model, town.at(sx, sy, y), height * k / tall, float(rng.uniform(0, 6.28)), groups[layer]
        )

    front = (
        (690, 82, 34),
        (712, 130, 30),
        (872, 176, 40),
        (998, 160, 38),
        (1092, 124, 34),
        (1128, 150, 40),
        (1222, 96, 36),
        (640, 128, 34),
        (560, 110, 36),
        (470, 96, 34),
        (400, 124, 38),
        (290, 96, 34),
        (180, 124, 36),
        (110, 96, 32),
        (30, 120, 38),
        (-10, 90, 34),
    )
    for sx, y, h in front:
        grow(
            "front", sx, float(town.slope(np.array(float(sx)), np.array(float(y)))) + 1, y, h, broad
        )
    for sx, y, h in (
        (1108, 236, 36),
        (1124, 262, 42),
        (1098, 300, 40),
        (1136, 340, 44),
        (1112, 420, 46),
        (340, 250, 36),
        (352, 300, 40),
    ):
        grow(
            "back", sx, float(town.slope(np.array(float(sx)), np.array(float(y)))) + 1, y, h, broad
        )
    for _ in range(70):
        sx, y = float(rng.uniform(-10, 1210)), float(rng.choice((250, 265, 430, 450, 620, 660)))
        if 880 < sx < 1140 and y < 480:
            continue
        grow(
            "back",
            sx,
            float(town.slope(np.array(sx), np.array(y))) + 1,
            y,
            float(rng.uniform(26, 44)),
            broad,
        )
    count = 0
    while count < 2600:
        sx, y = float(rng.uniform(-30, 1230)), float(rng.uniform(800, 2100))
        wood = float(noise(sx / 74, y / 260, 5)) * 0.7 + float(noise(sx / 26, y / 90, 6)) * 0.3
        if (wood < 0.5 or abs(sx - 668) < 22) and rng.random() < 0.985:
            continue
        s = min(1.0, max(0.0, (y - 720) / 1080))
        s = s * s * (3 - 2 * s)
        sy = 512 * (1 - s) + float(town.ridge(sx)) * s + max(0.0, (y - 1900) / 900) * 60 + 2
        grow(
            "hills",
            sx,
            sy,
            y,
            float(rng.uniform(12, 21)),
            firs if noise(sx / 160, y / 500, 8) > 0.42 else broad,
        )
        count += 1
    for _ in range(90):  # around the foot of the castle rock
        a = float(rng.uniform(0, 6.28))
        r = float(rng.uniform(0.62, 0.95))
        grow(
            "hills",
            1138 + 110 * r * math.cos(a),
            408 + 70 * (r - 0.5) - 8 * math.sin(a),
            1500 + 130 * math.sin(a),
            float(rng.uniform(10, 17)),
            firs,
        )


def setup(args: argparse.Namespace) -> dict[str, bpy.types.Collection]:
    bpy.ops.wm.read_factory_settings(use_empty=True)
    scene = bpy.context.scene
    prefs = bpy.context.preferences.addons["cycles"].preferences
    prefs.compute_device_type = "HIP"
    prefs.refresh_devices()
    for device in prefs.devices:
        device.use = device.type == "HIP"
    scene.render.engine = "CYCLES"
    c = scene.cycles
    c.device = "GPU"
    c.samples = args.samples
    c.use_adaptive_sampling = True
    c.adaptive_threshold = 0.01
    c.use_denoising = True
    c.denoiser = "OPENIMAGEDENOISE"
    c.denoising_input_passes = "RGB_ALBEDO_NORMAL"
    c.denoising_prefilter = "ACCURATE"
    c.max_bounces = 8
    c.diffuse_bounces = 4
    c.transparent_max_bounces = 24
    c.sample_clamp_indirect = 4
    c.caustics_reflective = c.caustics_refractive = False
    c.film_exposure = 1.0
    scene.render.use_persistent_data = True
    scene.render.use_simplify = args.texture != "8192"
    c.texture_limit_render = args.texture if args.texture != "8192" else "OFF"
    scene.render.film_transparent = True
    scene.view_settings.view_transform = "Standard"
    scene.render.resolution_x = round(town.WIDTH * args.scale)
    scene.render.resolution_y = round(town.HEIGHT * args.scale)
    camera = bpy.data.objects.new("camera", bpy.data.cameras.new("camera"))
    camera.location = (town.MID, -town.FAR, town.EYE)
    camera.rotation_euler = (math.pi / 2, 0, 0)
    data = camera.data
    data.sensor_width = 36
    data.sensor_fit = "HORIZONTAL"
    data.lens = 36 * town.FAR / town.WIDTH
    data.shift_y = (town.WATER - town.HEIGHT / 2 - town.EYE) / town.WIDTH
    data.clip_start, data.clip_end = 10, 60000
    scene.collection.objects.link(camera)
    scene.camera = camera
    scene.world = bpy.data.worlds.new("world")
    groups = {}
    for layer in LAYERS:
        groups[layer] = bpy.data.collections.new(layer)
        scene.collection.children.link(groups[layer])
    return groups


def sky(strength: float) -> None:
    """A clear sky without color: brighter near the zenith, dim below the horizon."""
    world = bpy.context.scene.world
    world.use_nodes = True
    n = materials.Nodes(world.node_tree)
    n.tree.nodes.clear()
    split = n.new("ShaderNodeSeparateXYZ")
    n.link(n.new("ShaderNodeTexCoord").outputs["Generated"], split.inputs[0])
    up = n.step(split.outputs[2], -0.12, 0.5)
    shade = n.new("ShaderNodeBackground")
    n.link(n.mix(up, (0.22, 0.22, 0.22, 1), (1, 1, 1, 1)), shade.inputs[0])
    shade.inputs[1].default_value = strength
    n.link(shade.outputs[0], n.new("ShaderNodeOutputWorld").inputs[0])


def lights(lanterns: list[tuple[float, ...]]) -> dict[str, list[bpy.types.Object]]:
    scene = bpy.context.scene
    out: dict[str, list[bpy.types.Object]] = {}
    for name, (way, power, wide) in SUNS.items():
        data = bpy.data.lights.new(name, "SUN")
        data.energy, data.angle = power, math.radians(wide)
        obj = bpy.data.objects.new(name, data)
        obj.rotation_euler = Vector(way).to_track_quat("Z", "Y").to_euler()
        scene.collection.objects.link(obj)
        out[name] = [obj]
    lamps = []

    def lamp(
        sx: float,
        sy: float,
        y: float,
        watt: float,
        radius: float,
        color: tuple[float, float, float] = (1.0, 0.47, 0.13),
    ) -> None:
        data = bpy.data.lights.new("lamp", "POINT")
        k = float(town.depth_scale(y))
        data.energy, data.color, data.shadow_soft_size = watt * k * k, color, radius
        obj = bpy.data.objects.new("lamp", data)
        obj.location = town.at(sx, sy, y)
        obj.visible_camera = False
        scene.collection.objects.link(obj)
        lamps.append(obj)

    for x, y in lanterns:
        lamp(x, y, 3, 60000, 2.0)
    for x in (714, 841, 919, 955, 541, 201):
        lamp(x, 559 - 21, 12, 12000, 1.5)
    lamp(1063, 540, 38, 26000, 2.0)  # inside the gate
    for x, y in (
        (700, 66),
        (802, 66),
        (1002, 70),
        (1120, 66),
        (20, 66),
        (150, 66),
        (270, 66),
        (400, 66),
        (560, 66),
    ):  # watch fires behind the wall
        lamp(x, 526, y, 15000, 3.0)
    lamp(1163, 531, 26, 22000, 2.0)  # inside the crane
    lamp(1056, 318, 1466, 14000, 4.0)  # the guard at the gate of the castle
    for x, y, z, watt in town.marks.get("flame", []):
        data = bpy.data.lights.new("lamp", "POINT")
        data.energy, data.color, data.shadow_soft_size = watt, (1.0, 0.47, 0.13), 1.5
        obj = bpy.data.objects.new("lamp", data)
        obj.location, obj.visible_camera = (x, y, z), False
        scene.collection.objects.link(obj)
        lamps.append(obj)
    out["lamps"] = lamps
    return out


def aim(frame: tuple[float, float, float, float], scale: float) -> None:
    """Points a camera without perspective at one thing, tilted like the view of the town."""
    left, top, wide, high = frame
    scene = bpy.context.scene
    tilt = math.atan(town.EYE / town.FAR)
    camera = scene.camera
    assert camera is not None
    middle = Vector((left + wide / 2, 0, -(top + high / 2)))
    camera.rotation_euler = (math.pi / 2 - tilt, 0, 0)
    camera.location = middle - Vector((0, math.cos(tilt), -math.sin(tilt))) * 2000
    data = camera.data
    data.type = "ORTHO"
    data.ortho_scale = max(wide, high)
    data.sensor_fit = "HORIZONTAL" if wide >= high else "VERTICAL"
    data.shift_y = 0
    data.clip_start, data.clip_end = 10, 6000
    scene.render.resolution_x = round(wide * scale)
    scene.render.resolution_y = round(high * scale)


def render_props(args: argparse.Namespace, began: float) -> None:
    """One picture of each thing for each light, or a sheet with a few of them for the eye."""
    scene = bpy.context.scene
    shelf = materials.library(args.lib / "tex")
    shelf["cliff"] = materials.surface(
        args.lib / "tex", "cliff", "rock_face_03", 60, contrast=0.9, bump=1.4, moss=0.4, snow=0.36
    )
    suns = lights([])
    for obj in suns["lamps"]:
        obj.hide_render = True
    looks = {
        "day": {"sky": 0.55, "morning": 1.0},
        "evening": {"sky": 0.2, "dusk": 0.8, "behind": 0.6, "lamps": 1.0},
    }
    for name in args.props.split(","):
        group = bpy.data.collections.new(name)
        scene.collection.children.link(group)
        props.build(name, shelf, group)
        lamps = []
        for x, y, z, watt in props.LAMPS.get(name, ()):
            data = bpy.data.lights.new("lamp", "POINT")
            data.energy, data.color, data.shadow_soft_size = watt, (1.0, 0.47, 0.13), 1.5
            obj = bpy.data.objects.new("lamp", data)
            obj.location, obj.visible_camera = (x, y, z), False
            group.objects.link(obj)
            lamps.append(obj)
        suns["lamps"] = lamps
        aim(props.FRAMES[name], args.scale * (1.0 if name not in props.CLOUDS else 0.75))
        airy = name in props.CLOUDS
        scene.cycles.volume_bounces = 24 if airy else 0
        scene.cycles.max_bounces = 24 if airy else 8
        scene.cycles.samples = args.samples
        if args.look:
            for look in args.look.split(","):
                light_set(suns, looks[look])
                materials.set_state(lamp=looks[look].get("lamps", 0.0))
                scene.render.image_settings.file_format = "PNG"
                scene.view_settings.view_transform = "AgX"
                scene.render.filepath = str(args.out / f"{name}-{look}.png")
                bpy.ops.render.render(write_still=True)
                print("done", name, look, f"{time.time() - began:.1f} s", flush=True)
        else:
            seasons = SEASONS if name == "bank" else {"summer": {}}
            if name in ("sun", "moon"):
                passes = ["shine"]
            else:
                passes = [*(p for p in LIGHTS if p != "lamps" or lamps), *(() if airy else seasons)]
            render_passes(args, name, passes, suns, began, 24 if airy else 8)
        for obj in list(group.objects):
            bpy.data.objects.remove(obj)


def light_set(sets: dict[str, list[bpy.types.Object]], weights: dict[str, float]) -> None:
    sky(weights.get("sky", 0.0))
    for name, items in sets.items():
        for obj in items:
            obj.hide_render = weights.get(name, 0) <= 0
            if name in SUNS and weights.get(name, 0) > 0:
                obj.data.energy = SUNS[name][1] * weights[name]


def render_passes(
    args: argparse.Namespace,
    layer: str,
    passes: list[str],
    sets: dict[str, list[bpy.types.Object]],
    began: float,
    bounces: int = 8,
) -> None:
    scene = bpy.context.scene
    view = scene.view_layers[0]
    view.use_pass_diffuse_color = view.use_pass_emit = view.use_pass_z = True
    settings = scene.render.image_settings
    settings.media_type = "MULTI_LAYER_IMAGE"
    settings.file_format = "OPEN_EXR_MULTILAYER"
    settings.color_depth = "16"
    settings.exr_codec = "DWAA"
    for step in passes:
        if step in SEASONS:
            light_set(sets, {"sky": 1.0})
            materials.set_state(**SEASONS[step])
            scene.cycles.samples = max(32, args.samples // 4)
            scene.cycles.max_bounces = 0
        elif step == "shine":  # a finished picture of a thing that shines by itself
            light_set(sets, {"sky": 0.55, "morning": 0.75, "afternoon": 0.35})
            scene.cycles.samples = args.samples
            scene.cycles.max_bounces = 6
        else:
            light_set(sets, {step: 1.0})
            materials.set_state(lamp=float(step == "lamps"))
            scene.cycles.samples = args.samples
            scene.cycles.max_bounces = bounces
        scene.render.filepath = str(args.out / f"{layer}-{step}.exr")
        bpy.ops.render.render(write_still=True)
        print("rendered", layer, step, f"{time.time() - began:.1f} s", flush=True)


def main() -> None:
    args = options()
    args.out.mkdir(parents=True, exist_ok=True)
    began = time.time()
    if args.props:
        setup(args)
        render_props(args, began)
        return
    groups = setup(args)
    shelf = materials.library(args.lib / "tex")
    shelf["cliff"] = materials.surface(
        args.lib / "tex",
        "cliff",
        "rock_face_03",
        260,
        contrast=0.9,
        bump=1.6,
        grime=0.4,
        moss=0.3,
        snow=0.36,
    )
    kits = town.build()
    total = sum(kit.build(shelf, groups[name]) for name, kit in kits.items())
    print("faces", total, f"{time.time() - began:.1f} s", flush=True)
    if not args.no_trees:
        trees(args.lib, shelf, groups)
        print("trees planted", f"{time.time() - began:.1f} s", flush=True)
    (args.out / "marks.json").write_text(json.dumps(town.marks))
    scene = bpy.context.scene
    sets = lights([m[:2] for m in town.marks["lantern"]])

    if args.crop:
        x0, y0, x1, y1 = (float(v) for v in args.crop.split(","))
        r = scene.render
        r.use_border = r.use_crop_to_border = True
        r.border_min_x, r.border_max_x = (x0 + town.MARGIN) / town.WIDTH, (
            x1 + town.MARGIN
        ) / town.WIDTH
        r.border_min_y, r.border_max_y = 1 - y1 / town.HEIGHT, 1 - y0 / town.HEIGHT

    for look in args.look.split(",") if args.look else ():
        mixes = {
            "day": {"sky": 0.55, "morning": 1.0},
            "evening": {"sky": 0.35, "dusk": 0.8, "behind": 0.5, "lamps": 1.0},
            "night": {"sky": 0.05, "lamps": 1.0},
        }
        weights = mixes.get(look, {look: 1.0})
        light_set(sets, weights)
        materials.set_state(lamp=weights.get("lamps", 0.0), **SEASONS[args.season])
        scene.render.image_settings.file_format = "PNG"
        scene.view_settings.view_transform = "AgX"
        scene.view_settings.look = "AgX - Punchy"
        scene.view_settings.exposure = 0.0 if look != "night" else 1.2
        scene.render.filepath = str(args.out / f"look-{look}-{args.season}.png")
        bpy.ops.render.render(write_still=True)
        print("done", look, f"{time.time() - began:.1f} s", flush=True)
    if args.look:
        return

    for layer in args.layers.split(","):
        for name in LAYERS:
            for obj in groups[name].objects:
                obj.visible_camera = name == layer
        render_passes(args, layer, args.passes.split(","), sets, began)


main()
