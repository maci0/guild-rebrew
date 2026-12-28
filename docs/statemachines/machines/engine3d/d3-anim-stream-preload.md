# Animation stream preload and attach

Generated from [`data/engine3d/d3-anim-stream-preload.json`](../../data/engine3d/d3-anim-stream-preload.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Scene objects](map-engine3d-objects.md)

Helpers that make sure a .baf animation stream is in the animation cache and attach it to a model. ecmd_PreloadAnim and ch_AniPreloadLowPoly attach and immediately remove it again, which leaves the stream cached for later use; ecmd_AttachAnimLoopedToAllHelper leaves it playing.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-anim-stream-preload)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 4 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Animation stream preload and attach](../../svg/engine3d/d3-anim-stream-preload.svg)

```mermaid
stateDiagram-v2
    state "No request" as s0
    state "Stream in cache" as s1
    state "Attached to the model" as s2
    state "Left playing" as s3
    [*] --> s0
    s0 --> s0: preload [!valid]
    s0 --> s1: preload [cached]
    s0 --> s1: preload [load_ok]
    s0 --> s0: preload
    s1 --> s2: step
    s2 --> s0: step
    s2 --> s3: keep
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No request |  | initial | Nothing is being preloaded; whether the stream is cached is remembered in the animation list. |  |
| Stream in cache |  | normal | The animation data is in memory, either found by name or just read from the .baf file. |  |
| Attached to the model |  | normal | The model has the animation in a slot and would start showing it. |  |
| Left playing |  | normal | The building or scenery model keeps the animation running, optionally from a random frame so that identical models do not move in sync. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No request | preload | `!valid` | No request | Without a path or without a mesh on the object there is nothing to attach to, so the request is dropped. |  |  | `ecmd_PreloadAnim:14` |
| 1 | No request | preload | `cached` | Stream in cache | The stream was loaded earlier and is reused. |  |  | `ecmd_PreloadAnim:15` |
| 2 | No request | preload | `load_ok` | Stream in cache | First use: the .baf file is read into the animation cache. | `cached = 1` | `d3_LoadAnimStream` | `ecmd_PreloadAnim:16` |
| 3 | No request | preload |  | No request | The low poly preload skips a name whose file cannot be loaded and goes on with the next name. |  |  | `ch_AniPreloadLowPoly:31` |
| 4 | Stream in cache | step |  | Attached to the model | The animation is put on the model with queue = 1, which also leaves it in memory for later. ecmd_PreloadAnim uses layer 0x10 and loop = 1; the matching variant uses loop = 1, mode from motion record +0xc0 and layer 0x10 only for mode 1 (else 0); the low poly variant uses layer 8 and loop = 0 (option bytes at 0x00404beb-0x00404c06). |  | `d3_AttachAnimationToContext` | `ecmd_PreloadAnim:25` |
| 5 | Attached to the model | step |  | No request | Preloading only wanted the side effects of attaching, so the animation is removed at once. The player never sees it play. |  | `d3_RemoveObjectAnimation` | `ecmd_PreloadAnim:26` |
| 6 | Attached to the model | keep |  | Left playing | The matching variant keeps the animation. With random_start the slot's current frame is set to rand() modulo (frame count - 1) and the next frame to that plus one. |  |  | `ecmd_AttachAnimLoopedToAllHelper:44` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `preload` | preload or attach call | A model is prepared for an animation it will need, or a matching idle animation is attached to scenery. |
| `step` | next phase | The same call continues with its next block; no outside stimulus is involved. |
| `keep` | ecmd_AttachAnimLoopedToAllHelper returns | The attach helper for scenery returns and leaves the animation on the model. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `valid` | input | bool | 1 |  | Path is not empty and the object has a mesh context at +0x1cc. |
| `cached` | internal | bool | 0 |  | d3_FindAnimByName finds the stream. |
| `load_ok` | input | bool | 1 |  | d3_LoadAnimStream returns a stream. |
| `random_start` | input | bool | 0 |  | Motion record field +0xc4 is nonzero (ecmd_AttachAnimLoopedToAllHelper only). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ecmd_PreloadAnim` | C source | EXACT | GOLDTL `0x0040eed0` | [`commands_d3.c`](../../../../src/Develop/Units/script/commands_d3.c) |
| `ecmd_AttachAnimLoopedToAllHelper` | C source | EXACT | GOLDTL `0x0040f1c0` | [`commands_d3.c`](../../../../src/Develop/Units/script/commands_d3.c) |
| `ch_AniPreloadLowPoly` | C source | EXACT | GOLDTL `0x00404b60` | [`character.c`](../../../../src/Develop/Units/character/character.c) |

## Notes

- ecmd_PreloadAnim and ecmd_AttachAnimLoopedToAllHelper do not check the result of d3_LoadAnimStream; only ch_AniPreloadLowPoly does (native 0x00404c23). The load_ok branch therefore describes the low poly variant.
- ch_AniPreloadLowPoly (GOLDTL 0x00404b60 is now RELOC; matches ch_AniPreloadLowPoly): per name it builds 'lowpolycharacter/<model>/<name>_<model>_LOW.baf', skips empty names and attaches to the low poly object's first mesh group.
- ecmd_AttachAnimLoopedToAllHelper only acts when the motion record's name is a substring of the object name (ecmd_AttachAnimLoopedToAllHelper:17).
- ch_AniPreloadLowPoly loops over a counted list of names (count in its second argument, 0x00404b72-0x00404c80) and runs this cycle once per name; it loads with d3_LoadAnimStream(path, name, 1), the two C helpers pass 0.
