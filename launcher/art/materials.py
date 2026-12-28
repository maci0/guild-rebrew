"""Materials of the town. Scanned CC0 surfaces, tinted for each piece, with grime, moss and snow."""

from __future__ import annotations

from pathlib import Path

import bpy

# Average linear color of each scan. Dividing by it leaves only the structure, and the tint gives the color.
AVERAGE = {
    "aerial_grass_rock": (0.169, 0.122, 0.026),
    "beige_wall_001": (0.339, 0.262, 0.188),
    "castle_brick_01": (0.256, 0.198, 0.124),
    "castle_wall_slates": (0.274, 0.226, 0.149),
    "clay_roof_tiles_02": (0.308, 0.085, 0.026),
    "cobblestone_large_01": (0.294, 0.216, 0.132),
    "damaged_plaster": (0.300, 0.231, 0.175),
    "leafy_grass": (0.315, 0.232, 0.103),
    "medieval_blocks_03": (0.187, 0.147, 0.099),
    "medieval_blocks_05": (0.375, 0.242, 0.135),
    "medieval_red_brick": (0.226, 0.132, 0.087),
    "medieval_wood": (0.182, 0.146, 0.115),
    "mossy_stone_wall": (0.086, 0.065, 0.037),
    "rock_face_03": (0.231, 0.144, 0.083),
    "roof_slates_02": (0.289, 0.246, 0.188),
    "rough_linen": (0.284, 0.408, 0.614),
    "rough_wood": (0.150, 0.126, 0.099),
    "snow_02": (0.379, 0.379, 0.390),
    "thatch_roof_angled": (0.092, 0.083, 0.070),
    "weathered_planks": (0.081, 0.058, 0.044),
    "white_plaster_rough_01": (0.204, 0.167, 0.098),
}

STATE = ("lamp", "spring", "autumn", "snow")


class Nodes:
    """Short names for building node trees."""

    def __init__(self, tree: bpy.types.NodeTree) -> None:
        self.tree = tree

    def new(self, kind: str, **settings: object) -> bpy.types.Node:
        node = self.tree.nodes.new(kind)
        for key, value in settings.items():
            setattr(node, key, value)
        return node

    def link(self, a: object, b: object) -> None:
        self.tree.links.new(a, b)

    def put(self, socket: object, value: object) -> None:
        if isinstance(value, bpy.types.NodeSocket):
            self.link(value, socket)
        else:
            socket.default_value = value

    def math(self, op: str, a: object, b: object = 0.0, c: object = 0.0) -> object:
        node = self.new("ShaderNodeMath", operation=op)
        self.put(node.inputs[0], a)
        self.put(node.inputs[1], b)
        self.put(node.inputs[2], c)
        return node.outputs[0]

    def vector(self, op: str, a: object, b: object) -> object:
        node = self.new("ShaderNodeVectorMath", operation=op)
        self.put(node.inputs[0], a)
        self.put(node.inputs[1], b)
        return node.outputs[0]

    def scaled(self, a: object, k: object) -> object:
        node = self.new("ShaderNodeVectorMath", operation="SCALE")
        self.put(node.inputs[0], a)
        self.put(node.inputs["Scale"], k)
        return node.outputs[0]

    def mix(self, t: object, a: object, b: object) -> object:
        node = self.new("ShaderNodeMix", data_type="RGBA")
        self.put(node.inputs[0], t)
        self.put(node.inputs[6], a)
        self.put(node.inputs[7], b)
        return node.outputs[2]

    def step(self, x: object, low: float, high: float) -> object:
        node = self.new("ShaderNodeMapRange", interpolation_type="SMOOTHSTEP")
        self.put(node.inputs[0], x)
        node.inputs[1].default_value = low
        node.inputs[2].default_value = high
        return node.outputs[0]

    def noise(self, vector: object, scale: float, detail: float = 4.0) -> object:
        node = self.new("ShaderNodeTexNoise")
        self.put(node.inputs["Vector"], vector)
        node.inputs["Scale"].default_value = scale
        node.inputs["Detail"].default_value = detail
        return node.outputs[0]


def state_group() -> bpy.types.NodeTree:
    """One place that says whether lamps burn and which season it is."""
    group = bpy.data.node_groups.get("state")
    if group:
        return group
    group = bpy.data.node_groups.new("state", "ShaderNodeTree")
    out = group.nodes.new("NodeGroupOutput")
    for name in STATE:
        group.interface.new_socket(name, in_out="OUTPUT", socket_type="NodeSocketFloat")
        value = group.nodes.new("ShaderNodeValue")
        value.name = name
        value.outputs[0].default_value = 0.0
        group.links.new(value.outputs[0], out.inputs[name])
    return group


def set_state(**values: float) -> None:
    for name in STATE:
        state_group().nodes[name].outputs[0].default_value = values.get(name, 0.0)


def image(path: Path, color: bool) -> bpy.types.Image:
    img = bpy.data.images.load(str(path), check_existing=True)
    if not color:
        img.colorspace_settings.name = "Non-Color"
    return img


def snow_cover(n: Nodes, state: bpy.types.Node, color: object, reach: float) -> object:
    """Snow lies on everything that faces up."""
    geometry = n.new("ShaderNodeNewGeometry")
    split = n.new("ShaderNodeSeparateXYZ")
    n.link(geometry.outputs["Normal"], split.inputs[0])
    patch = n.math(
        "MULTIPLY", n.math("SUBTRACT", n.noise(geometry.outputs["Position"], 0.09), 0.5), 0.55
    )
    cover = n.step(n.math("ADD", split.outputs[2], patch), reach, reach + 0.16)
    return n.mix(n.math("MULTIPLY", cover, state.outputs["snow"]), color, (0.86, 0.89, 0.93, 1))


def surface(
    textures: Path,
    name: str,
    scan: str,
    repeat: float,
    *,
    contrast: float = 1.0,
    bump: float = 1.0,
    grime: float = 0.5,
    moss: float = 0.0,
    snow: float = 0.42,
    metal: float = 0.0,
    gloss: float = 0.0,
    wash: float = 0.0,
) -> bpy.types.Material:
    """A scanned surface that repeats every `repeat` units."""
    mat = bpy.data.materials.new(name)
    mat.use_nodes = True
    n = Nodes(mat.node_tree)
    shader = n.tree.nodes["Principled BSDF"]
    shader.inputs["Specular IOR Level"].default_value = (
        0.08 if name in ("grass", "clay", "thatch", "linen") else 0.4
    )
    state = n.new("ShaderNodeGroup", node_tree=state_group())
    uv = n.new("ShaderNodeUVMap", uv_map="uv").outputs[0]
    at = n.scaled(uv, 1 / repeat)
    geometry = n.new("ShaderNodeNewGeometry")

    def scan_node(kind: str, color: bool) -> bpy.types.Node:
        node = n.new("ShaderNodeTexImage")
        node.image = image(next(textures.glob(f"{scan}_{kind}.*")), color)
        n.link(at, node.inputs[0])
        return node

    tint = n.new("ShaderNodeAttribute", attribute_name="tint")
    structure = n.vector("DIVIDE", scan_node("diff", True).outputs[0], AVERAGE[scan])
    if contrast != 1:
        structure = n.mix(contrast, (1, 1, 1, 1), structure)
    color = n.vector("MULTIPLY", structure, tint.outputs["Color"])
    # Large stains, so that no two walls repeat.
    stain = n.step(n.noise(geometry.outputs["Position"], 0.035, 6), 0.3, 0.72)
    color = n.scaled(color, n.math("ADD", n.math("MULTIPLY", stain, 0.3), 0.8))
    if wash:  # what the weather left of an old coat of lime
        coat = n.step(n.noise(geometry.outputs["Position"], 0.07, 9), 0.5, 0.6)
        color = n.mix(
            n.math("MULTIPLY", coat, wash),
            color,
            n.vector("MULTIPLY", tint.outputs["Color"], (1.22, 1.2, 1.16)),
        )
    if grime:
        dirt = n.new("ShaderNodeAmbientOcclusion", samples=8)
        dirt.inputs["Distance"].default_value = 5.0
        dark = n.step(dirt.outputs["AO"], 0.25, 0.95)
        color = n.mix(
            n.math("MULTIPLY", n.math("SUBTRACT", 1.0, dark), grime),
            color,
            n.vector("MULTIPLY", color, (0.32, 0.27, 0.22)),
        )
    if moss:
        damp = n.step(n.noise(geometry.outputs["Position"], 0.16, 8), 0.62 - moss * 0.3, 0.74)
        color = n.mix(n.math("MULTIPLY", damp, moss), color, (0.075, 0.105, 0.024, 1))
    if snow:
        color = snow_cover(n, state, color, snow)
    n.link(color, shader.inputs["Base Color"])
    rough = scan_node("rough", False).outputs[0]
    n.link(n.math("SUBTRACT", rough, gloss, True), shader.inputs["Roughness"])
    shader.inputs["Metallic"].default_value = metal
    normal = n.new("ShaderNodeNormalMap", uv_map="uv")
    normal.inputs["Strength"].default_value = bump
    n.link(scan_node("nor", False).outputs[0], normal.inputs["Color"])
    n.link(normal.outputs[0], shader.inputs["Normal"])
    return mat


def plain(
    name: str, rough: float = 0.6, metal: float = 0.0, snow: float = 0.42
) -> bpy.types.Material:
    mat = bpy.data.materials.new(name)
    mat.use_nodes = True
    n = Nodes(mat.node_tree)
    shader = n.tree.nodes["Principled BSDF"]
    state = n.new("ShaderNodeGroup", node_tree=state_group())
    color = n.new("ShaderNodeAttribute", attribute_name="tint").outputs["Color"]
    if snow:
        color = snow_cover(n, state, color, snow)
    n.link(color, shader.inputs["Base Color"])
    shader.inputs["Roughness"].default_value = rough
    shader.inputs["Metallic"].default_value = metal
    return mat


def glass(name: str, lattice: float = 1.5) -> bpy.types.Material:
    """Leaded panes. The tint is the color of the light behind them, its alpha says whether it burns."""
    mat = bpy.data.materials.new(name)
    mat.use_nodes = True
    n = Nodes(mat.node_tree)
    shader = n.tree.nodes["Principled BSDF"]
    state = n.new("ShaderNodeGroup", node_tree=state_group())
    tint = n.new("ShaderNodeAttribute", attribute_name="tint")
    split = n.new("ShaderNodeSeparateXYZ")
    n.link(n.new("ShaderNodeUVMap", uv_map="uv").outputs[0], split.inputs[0])
    lead: object = 1.0
    for way in ("ADD", "SUBTRACT"):
        across = n.math("DIVIDE", n.math(way, split.outputs[0], split.outputs[1]), lattice)
        near = n.math("ABSOLUTE", n.math("SUBTRACT", n.math("FRACT", across), 0.5))
        lead = n.math("MULTIPLY", lead, n.step(near, 0.05, 0.12))
    shade = n.math("ADD", n.math("MULTIPLY", n.noise(split.outputs[0], 0.4), 0.8), 0.55)
    n.link(n.mix(lead, (0.02, 0.02, 0.02, 1), (0.035, 0.05, 0.065, 1)), shader.inputs["Base Color"])
    n.link(
        n.math("ADD", n.math("MULTIPLY", n.math("SUBTRACT", 1.0, lead), 0.5), 0.12),
        shader.inputs["Roughness"],
    )
    n.link(tint.outputs["Color"], shader.inputs["Emission Color"])
    glow = n.math(
        "MULTIPLY",
        n.math("MULTIPLY", tint.outputs["Alpha"], state.outputs["lamp"]),
        n.math("MULTIPLY", lead, shade),
    )
    n.link(n.math("MULTIPLY", glow, 2.4), shader.inputs["Emission Strength"])
    return mat


def season_leaf(n: Nodes, state: bpy.types.Node, color: object, blossom: float = 0.0) -> object:
    """Fresh in spring, gold and red in autumn, frosted in winter."""
    geometry = n.new("ShaderNodeNewGeometry")
    patch = n.noise(geometry.outputs["Position"], 0.055, 2)
    random = n.new("ShaderNodeObjectInfo").outputs["Random"]
    ramp = n.new("ShaderNodeValToRGB")
    n.link(n.math("FRACT", n.math("ADD", n.math("MULTIPLY", patch, 1.1), random)), ramp.inputs[0])
    stops = (
        (0.0, (0.36, 0.10, 0.012, 1)),
        (0.3, (0.52, 0.24, 0.02, 1)),
        (0.55, (0.62, 0.37, 0.04, 1)),
        (0.8, (0.30, 0.05, 0.014, 1)),
        (1.0, (0.36, 0.10, 0.012, 1)),
    )
    while len(ramp.color_ramp.elements) < len(stops):
        ramp.color_ramp.elements.new(0.5)
    for element, (at, value) in zip(ramp.color_ramp.elements, stops):
        element.position, element.color = at, value
    fresh = n.mix(blossom, (0.24, 0.34, 0.06, 1), (0.86, 0.66, 0.68, 1))
    color = n.mix(n.math("MULTIPLY", state.outputs["spring"], 0.62 + 0.3 * blossom), color, fresh)
    color = n.mix(n.math("MULTIPLY", state.outputs["autumn"], 0.86), color, ramp.outputs[0])
    return n.mix(n.math("MULTIPLY", state.outputs["snow"], 0.82), color, (0.80, 0.84, 0.90, 1))


def leaf(name: str, blossom: float = 0.0) -> bpy.types.Material:
    """Leaves let some of the light through."""
    mat = bpy.data.materials.new(name)
    mat.use_nodes = True
    n = Nodes(mat.node_tree)
    n.tree.nodes.remove(n.tree.nodes["Principled BSDF"])
    state = n.new("ShaderNodeGroup", node_tree=state_group())
    color = season_leaf(
        n, state, n.new("ShaderNodeAttribute", attribute_name="tint").outputs["Color"], blossom
    )
    front = n.new("ShaderNodeBsdfDiffuse")
    back = n.new("ShaderNodeBsdfTranslucent")
    n.link(color, front.inputs[0])
    n.link(color, back.inputs[0])
    mixed = n.new("ShaderNodeMixShader")
    mixed.inputs[0].default_value = 0.4
    n.link(front.outputs[0], mixed.inputs[1])
    n.link(back.outputs[0], mixed.inputs[2])
    n.link(mixed.outputs[0], n.tree.nodes["Material Output"].inputs[0])
    return mat


def apple() -> bpy.types.Material:
    """Fruit that is red in autumn and hides among the leaves otherwise."""
    mat = plain("apple", 0.35, 0.0, 0.0)
    n = Nodes(mat.node_tree)
    shader = n.tree.nodes["Principled BSDF"]
    source = shader.inputs["Base Color"].links[0].from_socket
    state = n.new("ShaderNodeGroup", node_tree=state_group())
    color = n.mix(state.outputs["autumn"], source, (0.62, 0.035, 0.02, 1))
    color = n.mix(n.math("MULTIPLY", state.outputs["spring"], 0.9), color, (0.86, 0.66, 0.68, 1))
    n.link(
        n.mix(n.math("MULTIPLY", state.outputs["snow"], 0.82), color, (0.80, 0.84, 0.90, 1)),
        shader.inputs["Base Color"],
    )
    return mat


def season_model(mat: bpy.types.Material) -> None:
    """Teaches the seasons to a material of a library model."""
    n = Nodes(mat.node_tree)
    shader = next((node for node in n.tree.nodes if node.type == "BSDF_PRINCIPLED"), None)
    if not shader or not shader.inputs["Base Color"].is_linked:
        return
    source = shader.inputs["Base Color"].links[0].from_socket
    state = n.new("ShaderNodeGroup", node_tree=state_group())
    word = mat.name.lower()
    if any(s in word for s in ("leaf", "leaves", "twig", "needle", "grass", "tip")):
        fir = "fir" in word or "pine" in word
        color = snow_cover(n, state, source, 0.05) if fir else season_leaf(n, state, source)
    else:
        color = snow_cover(n, state, source, 0.42)
    n.link(color, shader.inputs["Base Color"])


def grass(textures: Path) -> bpy.types.Material:
    """The ground: grass, worn earth, strips of fields on the far hills."""
    mat = surface(textures, "grass", "leafy_grass", 34, contrast=0.8, grime=0.25, snow=0.0)
    n = Nodes(mat.node_tree)
    shader = n.tree.nodes["Principled BSDF"]
    source = shader.inputs["Base Color"].links[0].from_socket
    state = n.new("ShaderNodeGroup", node_tree=state_group())
    color = n.mix(
        n.math("MULTIPLY", state.outputs["autumn"], 0.45),
        source,
        n.vector("MULTIPLY", source, (1.9, 1.05, 0.7)),
    )
    color = n.mix(
        n.math("MULTIPLY", state.outputs["spring"], 0.35),
        color,
        n.vector("MULTIPLY", color, (1.1, 1.5, 0.8)),
    )
    n.link(snow_cover(n, state, color, 0.1), shader.inputs["Base Color"])
    return mat


def rock(textures: Path) -> bpy.types.Material:
    """Mountains: rock with snow wherever it can lie."""
    mat = surface(textures, "rock", "rock_face_03", 900, bump=1.5, grime=0.0, snow=0.0)
    n = Nodes(mat.node_tree)
    shader = n.tree.nodes["Principled BSDF"]
    source = shader.inputs["Base Color"].links[0].from_socket
    state = n.new("ShaderNodeGroup", node_tree=state_group())
    geometry = n.new("ShaderNodeNewGeometry")
    up = n.new("ShaderNodeSeparateXYZ")
    n.link(geometry.outputs["Normal"], up.inputs[0])
    high = n.new("ShaderNodeSeparateXYZ")
    n.link(geometry.outputs["Position"], high.inputs[0])
    line = n.math(
        "ADD",
        high.outputs[2],
        n.math("MULTIPLY", n.noise(geometry.outputs["Position"], 0.0016, 6), 700.0),
    )
    cap = n.step(n.math("ADD", line, n.math("MULTIPLY", state.outputs["snow"], 1400.0)), 760, 1150)
    lies = n.step(up.outputs[2], 0.42, 0.62)
    n.link(
        n.mix(n.math("MULTIPLY", cap, lies), source, (0.88, 0.91, 0.96, 1)),
        shader.inputs["Base Color"],
    )
    return mat


def library(textures: Path) -> dict[str, bpy.types.Material]:
    t = textures
    return {
        "stone": surface(
            t, "stone", "medieval_blocks_05", 24, contrast=0.62, bump=0.95, moss=0.25, wash=0.5
        ),
        "ashlar": surface(t, "ashlar", "medieval_blocks_03", 30, contrast=0.7, bump=1.0, moss=0.1),
        "rubble": surface(
            t, "rubble", "castle_wall_slates", 22, contrast=0.6, bump=0.8, moss=0.15, wash=0.35
        ),
        "quay": surface(t, "quay", "mossy_stone_wall", 60, contrast=0.9, bump=1.8, moss=0.6),
        "cobble": surface(
            t, "cobble", "cobblestone_large_01", 38, contrast=0.9, bump=1.5, grime=0.6, snow=0.3
        ),
        "brick": surface(t, "brick", "medieval_red_brick", 34, contrast=0.85, bump=1.2, moss=0.1),
        "plaster": surface(
            t, "plaster", "white_plaster_rough_01", 60, contrast=0.5, bump=0.9, grime=0.7
        ),
        "old_plaster": surface(
            t, "old_plaster", "damaged_plaster", 70, contrast=0.8, bump=1.0, grime=0.7
        ),
        "timber": surface(t, "timber", "rough_wood", 22, contrast=0.9, bump=1.4, grime=0.4),
        "planks": surface(t, "planks", "weathered_planks", 26, contrast=0.85, bump=1.3, grime=0.5),
        "clay": surface(
            t, "clay", "beige_wall_001", 24, contrast=0.8, bump=0.8, grime=0.55, snow=0.34
        ),
        "slate": surface(
            t, "slate", "roof_slates_02", 24, contrast=0.6, bump=0.6, grime=0.4, snow=0.3, gloss=0.2
        ),
        "thatch": surface(
            t, "thatch", "thatch_roof_angled", 40, contrast=0.9, bump=1.8, grime=0.4, snow=0.3
        ),
        "linen": surface(
            t, "linen", "rough_linen", 14, contrast=0.6, bump=0.8, grime=0.3, snow=0.4
        ),
        "iron": plain("iron", 0.45, 0.7),
        "gold": plain("gold", 0.3, 0.45, 0.0),
        "gilt": plain("gilt", 0.34, 0.8, 0.0),
        "paint": plain("paint", 0.5),
        "glass": glass("glass"),
        "stained": glass("stained", 2.2),
        "leaf": leaf("leaf"),
        "orchard": leaf("orchard", 1.0),
        "apple": apple(),
        "grass": grass(t),
        "rock": rock(t),
    }
