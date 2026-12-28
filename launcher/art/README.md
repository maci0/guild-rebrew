# The town

Every building, the ship and the clouds are Python scripts for Blender 5.3. No model of the game is used.

| File | Content |
| --- | --- |
| `kit.py` | walls, beams, windows, roofs and the noise that ages them |
| `materials.py` | textures with moss, soot, wet stone and snow |
| `town.py` | the houses, the cathedral, the castle, the quay, the hills |
| `props.py` | ship, sails, pier, river bank, clouds, sun and moon |
| `render.py` | light, camera and passes |
| `fetch.py` | downloads the textures and models |

## How the light works

The launcher needs every hour, season and weather from one file. So each layer (hills, back, front) and each
single thing is rendered once per light: sky, dawn, morning, afternoon, dusk, from behind, and lamps. A second
set of pictures holds the bare colors for each season. `src/art.c` adds the lights in linear color,
each with the strength and tint of the hour, and multiplies the sum by the colors of the season.
`marks.json` gives the places of windows, lamps, chimneys, bells and flags.

## Render

```sh
python fetch.py LIB --size 8k                                     # about 2 GB
blender -b --factory-startup -P render.py -- --lib LIB --out town --scale 2 --samples 96 --texture 4096
blender -b --factory-startup -P render.py -- --lib LIB --out things --scale 2 --samples 64 --texture 4096 \
    --props ship,sails,pier,load,bank,sun,moon,cloud0,cloud1,cloud2,cloud3,cloud4,storm0,storm1
uv run --no-project --with numpy --with pillow --with scipy --with OpenEXR \
    python ../tools/make_town.py town things
```

`--look day` or `--look night` renders one picture of everything, `--scale 0.5 --samples 8` a quick one.

The shipped pictures were rendered from 8K textures that Blender limits to 4096 pixels (`--texture 4096`):
at 8192 the scene did not fit into the 17 GB of the graphics card.
