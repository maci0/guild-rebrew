# The town

Blender 5.3 Python scripts (no game assets): `kit.py` (walls/beams/windows/roofs/aging), `materials.py` (moss/soot/wet stone/snow), `town.py` (houses/cathedral/castle/quay/hills), `props.py` (ship/sails/pier/bank/clouds/sun/moon), `render.py` (lights/camera/passes), `fetch.py` (downloads textures/models).

## Lighting

To cover every hour, season and weather from one file, each layer (hills/back/front) and prop renders once per light (sky, dawn, morning, afternoon, dusk, back, lamps) plus seasonal albedo passes. `src/art.c` sums linear lights by hour tint/strength and multiplies by season albedo. `marks.json` locates windows, lamps, chimneys, bells, and flags.

## Render

```sh
python fetch.py LIB --size 8k                                     # ~2 GB
blender -b --factory-startup -P render.py -- --lib LIB --out town --scale 2 --samples 96 --texture 4096
blender -b --factory-startup -P render.py -- --lib LIB --out things --scale 2 --samples 64 --texture 4096 \
    --props ship,sails,pier,load,bank,sun,moon,cloud0,cloud1,cloud2,cloud3,cloud4,storm0,storm1
uv run --no-project --with numpy --with pillow --with scipy --with OpenEXR python ../tools/make_town.py town things
```

Quick preview: `--look day|night`, `--scale 0.5 --samples 8`. Shipped renders cap 8K textures to `--texture 4096` (8192 exceeded 17 GB VRAM).
