# Character work animation scripts in buildings

Generated from [`data/engine3d/d3-building-scene-scripts.json`](../../data/engine3d/d3-building-scene-scripts.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Camera and view](map-engine3d-camera.md) / [World and building view setup](d3-scene-view-context.md)

Inside a building every visible character can run one location script that animates what the character is doing: a job named after its current action, or meister (master at work), pause (break), faulenzen (idling), besucher (visitor) or bewohner (resident). d3_UpdateBuildingSceneScripts starts a free numbered variant of the script per character and asks it to exit when the character stops working there.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-building-scene-scripts)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Character work animation scripts in buildings](../../svg/engine3d/d3-building-scene-scripts.svg)

```mermaid
stateDiagram-v2
    state "No script" as s0
    state "Script running" as s1
    state "Exit requested" as s2
    [*] --> s0
    s0 --> s1: update [wants_script && file_exists]
    s0 --> s0: update
    s1 --> s1: update [wants_script]
    s1 --> s2: update [must_stop && is_job_script]
    s1 --> s1: update
    s2 --> s2: update
    s1 --> s0: script-ended
    s2 --> s0: script-ended
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No script | `-1` | initial | The character stands in the building without a location script. |  |
| Script running | `script id` | normal | The character plays its work, break or visitor animation loop at one of the up to eight numbered spots of the scene. |  |
| Exit requested | `script id` | normal | The script was told to finish. The character completes the current animation step before it is released. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No script | update | `wants_script && file_exists` | Script running | The lowest variant number not used by another character in the room is picked, so two workers do not stand at the same spot, and the script is started for this character. | `started++` | `evt_LoadScript` `evt_CallScriptFunction` | `d3_UpdateBuildingSceneScripts:181` |
| 1 | No script | update |  | No script | No script is wanted, or the scene has no script file for this job: the character just stands there. |  |  | `d3_UpdateBuildingSceneScripts:175` |
| 2 | Script running | update | `wants_script` | Script running | The character is already animated and still has the same reason to be. |  | `evt_FindScriptById` | `d3_UpdateBuildingSceneScripts:131` |
| 3 | Script running | update | `must_stop && is_job_script` | Exit requested | Work is over (closing time, a new order, or the character is no longer employed here), so the work loop is asked to end. |  | `evt_RequestScriptExit` | `d3_UpdateBuildingSceneScripts:208` |
| 4 | Script running | update |  | Script running | No reason to stop, or the running script is not a job script: it is left alone. |  |  | `d3_UpdateBuildingSceneScripts:188` |
| 5 | Exit requested | update |  | Exit requested | The script is still winding down. |  |  | `d3_UpdateBuildingSceneScripts:131` |
| 6 | Script running | script-ended |  | No script | The script ended by itself. d3_UpdateBuildingSceneScripts:134 is where the next update sees the cleared id. |  |  | `d3_UpdateBuildingSceneScripts:134` |
| 7 | Exit requested | script-ended |  | No script | The requested exit completed and the character is free for a new script. |  |  | `d3_UpdateBuildingSceneScripts:134` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d3_UpdateBuildingSceneScripts(building) | Runs while a building is viewed, for each of the 32 context characters that is in this building and scene. |
| `script-ended` | Script finished | The script engine ended the script; the id at +0x28 of the character's scene info is -1 again. That write is not covered by this machine. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `wants_script` | input | bool | 1 |  | A job name was chosen for the character and it should be animated now. |
| `file_exists` | input | bool | 1 |  | The script file locations\<scene>\<job><k>_<scene>.esc or its variant 0 exists and loads. |
| `must_stop` | input | bool | 0 |  | The character works in this building and either has character type byte +0x180 = 0 (the same type that gets meister, faulenzen or pause at d3_UpdateBuildingSceneScripts:109), the closing hour of the season has passed, or a type 4 action with pending work waits. |
| `is_job_script` | input | bool | 1 |  | The running script name contains one of the he_ActionJobNames entries. |
| `started` | output | int | 0 |  | Scripts started. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateBuildingSceneScripts` | C source | RELOC | GOLDTL `0x00530c60` | [`d3_UpdateBuildingSceneScripts.c`](../../../../src/Develop/Units/d3/d3_UpdateBuildingSceneScripts.c) |

## Notes

- Job name selection (d3_UpdateBuildingSceneScripts:50-128): he_FindActionMetaName gives the name of the current action; without one, category 0x16 buildings use besucher for the selected visitor, category 1 buildings use bewohner for residents, and employees of the building without a script use meister, faulenzen or pause. A character with action 0x1c and mask 1 of +0x1b4 gets faulenzen whenever it has no script yet (d3_UpdateBuildingSceneScripts:124-128).
- The scene name is Training_Allgemein for character type 0x16, else the building scene name or the selected object's name (d3_UpdateBuildingSceneScripts:160-170). The script path root is x:\engine\gfx\scripts\.
- The free variant scan (d3_UpdateBuildingSceneScripts:140-159) stops at the first other character whose script name has a non-digit after the job name, so later characters are not checked; a digit 8 or 9 is written past the 8 entry flag array; with all 8 variants taken k is 8. A missing variant file falls back to variant 0 even when that spot is in use.
- Every 500 game ticks the function also notifies the scene hook with code 6 (d3_UpdateBuildingSceneScripts:35-42).
- A stored script id whose script no longer exists is neither restarted nor cleared by this function (d3_UpdateBuildingSceneScripts:131-134).
- GOLD 0x0052b530 and GOLDDETL 0x005195e0 are RELOC twins.
