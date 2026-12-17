# 2D UI layer start-up (d2_Open)

Generated from [`data/ui/ui-d2-open-init.json`](../../data/ui/ui-d2-open-init.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Surfaces, shapes and start-up](map-ui-drawing.md)

One time start of the 2D UI layer: allocates the control tables, reads the resource index file, the optional list of excluded shapes, picks the resolution tier and creates the screen and white helper surfaces. Any failed step returns 0 and the game cannot show UI.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-open-init)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 8 | 14 |  |

Reviewed: a second reader compared every transition with the code.

![2D UI layer start-up (d2_Open)](../../svg/ui/ui-d2-open-init.svg)

```mermaid
stateDiagram-v2
    state "2D layer not started" as s0
    state "Allocate tables" as s1
    state "Read resource index" as s2
    state "Read excluded shapes" as s3
    state "Pick resolution tier" as s4
    state "Create helper surfaces" as s5
    state "UI layer ready" as s6
    state "Start-up failed" as s7
    [*] --> s0
    s0 --> s1: enter
    s1 --> s7: [resource_file_open]
    s1 --> s2
    s2 --> s7: [!index_opened]
    s2 --> s7: [resource_count ＞ 0x800]
    s2 --> s3
    s3 --> s4
    s4 --> s5: [screen_width == 0x320]
    s4 --> s5: [screen_width == 0x400]
    s4 --> s5: [screen_width == 0x480]
    s4 --> s5
    s5 --> s7: [!screen_surface_ok]
    s5 --> s7: [!white_surface_ok]
    s5 --> s6
    s6 --> [*]
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 2D layer not started |  | initial | No UI tables exist yet. Nothing can be drawn or clicked. |  |
| Allocate tables |  | choice | Memory for controls, z order, dirty rectangles and the resource table is reserved and every form, window and control slot gets its own index. |  |
| Read resource index |  | choice | The index file lists every UI graphic (up to 2048 entries of 0x54 bytes) so forms can find their art by name. |  |
| Read excluded shapes |  | choice | An optional text file names shapes in quotes that the UI must leave out. A missing file is not an error. |  |
| Pick resolution tier |  | choice | The UI art exists for three screen widths. The matching set is chosen here. |  |
| Create helper surfaces |  | choice | A screen sized surface for composing the UI and a small all white surface for tinted fills are created. |  |
| UI layer ready |  | final | Fonts and the standard resource ids (borders, cursor, icons) are looked up. Forms can now be loaded. |  |
| Start-up failed |  | final | d2_Open returned 0. The caller cannot show any UI. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 2D layer not started | enter |  | Allocate tables | The engine starts the UI layer. Tables are allocated and cleared and the largest usable texture size is taken from the 3D device. |  | `m_alloc` `d2_CreateRenderToSurface` `d2_InitQuadVertexBuffer` | `d2_Open.c:288` |
| 1 | Allocate tables | automatic | `resource_file_open` | Start-up failed | The resource file handle is still set from an earlier start, so a second start is refused. |  |  | `d2_Open.c:324` |
| 2 | Allocate tables | automatic |  | Read resource index | The path of the resource index is built from the project name and remembered together with its directory. |  | `sprintf` `fopen` | `d2_Open.c:343` |
| 3 | Read resource index | automatic | `!index_opened` | Start-up failed | The resource index file cannot be opened. An error text is formatted and start-up stops. |  |  | `d2_Open.c:346` |
| 4 | Read resource index | automatic | `resource_count > 0x800` | Start-up failed | The index claims more than 2048 resources, more than the table can hold. The player gets an error message and start-up stops. |  | `fclose` `ReportClientMessage` | `d2_Open.c:352` |
| 5 | Read resource index | automatic |  | Read excluded shapes | All index entries are read into the resource table. |  | `fread` `fclose` | `d2_Open.c:355` |
| 6 | Read excluded shapes | automatic |  | Pick resolution tier | The quoted names of the excluded shape list are counted and stored when the file exists. Then every resource with flag mask 1 at byte +0x44 and a nonzero field +0x38 is loaded up front with d2_Show (the meaning of that field is unknown). |  | `fopen` `fgets` `m_alloc` `shp_InitRenderState` `d2_Show` | `d2_Open.c:410` |
| 7 | Pick resolution tier | automatic | `screen_width == 0x320` | Create helper surfaces | The game runs at 800x600, so the smallest UI art is used. | `tier = 0` |  | `d2_Open.c:419` |
| 8 | Pick resolution tier | automatic | `screen_width == 0x400` | Create helper surfaces | The game runs at 1024x768, so the middle UI art is used. | `tier = 1` |  | `d2_Open.c:422` |
| 9 | Pick resolution tier | automatic | `screen_width == 0x480` | Create helper surfaces | The game runs at 1152x864, so the largest UI art is used. | `tier = 2` |  | `d2_Open.c:425` |
| 10 | Pick resolution tier | automatic |  | Create helper surfaces | Any other width keeps the tier that was set before. The UI scale factor still follows the width (width / 800). |  |  | `d2_Open.c:427` |
| 11 | Create helper surfaces | automatic | `!screen_surface_ok` | Start-up failed | The screen sized surface cannot be created, usually for lack of video memory. Start-up stops. |  |  | `d2_Open.c:447` |
| 12 | Create helper surfaces | automatic | `!white_surface_ok` | Start-up failed | The white helper surface cannot be created. Start-up stops. |  |  | `d2_Open.c:462` |
| 13 | Create helper surfaces | automatic |  | UI layer ready | Both surfaces exist. The screen surface is cleared, the white one filled, the default font selected and the standard art ids resolved. | `result = 1` | `d2_ClearSurface` `d2_WriteSurfacePixel` `d2_SelectFont` `d3_LoadTextureWithDefaultTint` `d2_FindResourceByName` | `d2_Open.c:486` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_Open(window, width, height, project, subpath) | The engine starts the 2D layer once after the 3D device exists. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `resource_file_open` | input | bool | 0 |  | d2_ResourceFile is already nonzero, so the layer was opened before. |
| `index_opened` | input | bool | 1 |  | fopen of the resource index file succeeded. |
| `resource_count` | input | int | 0 | 0..4096 | Entry count read from the index file. More than 0x800 (2048) is rejected. |
| `screen_width` | input | int | 800 | 800 = 800x600, 1024 = 1024x768, 1152 = 1152x864 | Screen width argument in pixels. |
| `screen_surface_ok` | input | bool | 1 |  | d2_CreateSurface for the screen sized surface returned a handle. |
| `white_surface_ok` | input | bool | 1 |  | d2_CreateSurface for the 32x32 white surface returned a handle. |
| `tier` | output | int | 0 | 0 = 800 wide, 1 = 1024 wide, 2 = 1152 wide | d2_ResourceResolutionTier: which set of resolution dependent UI resources is used. |
| `result` | output | bool | 0 |  | Return value. 1 means the UI layer is usable. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_Open` | C source | RELOC | GOLDTL `0x004700a0` | [`d2_Open.c`](../../../../src/Develop/Units/d2.v1/d2_Open.c) |

## Notes

- Line numbers are for the GOLDTL body (lines 287-486). The GOLD body (lines 134-274, SIZE_MISMATCH, not compared with native) differs: it reads no excluded shape list, creates four surfaces (screen sized 0xb, 256x256, screen sized 4 and 6) instead of the screen and white surfaces, and falls back to the previous resource id + 8 when the last standard name is missing.
- d2_ResourceFile is closed but never cleared. After a successful start it holds the closed handle of the excluded shape list, or 0 when that file is missing, so the re-entry refusal at line 323 only works when the list exists. After the more than 0x800 entries failure it keeps the closed index handle, so every later start is refused.
- A missing black texture only reports a message (line 473) and does not fail the start.
