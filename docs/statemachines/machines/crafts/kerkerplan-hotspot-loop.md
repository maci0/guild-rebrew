# Kerkerplan (dungeon plan) hotspot loop

Generated from [`data/crafts/kerkerplan-hotspot-loop.json`](../../data/crafts/kerkerplan-hotspot-loop.json). Do not edit.

[Atlas](../../README.md) / [crafts](README.md) / [All systems of the game](../app/game-systems.md) / [Crafts overview](crafts-overview.md)

d2_RunKerkerplanHotspot is the modal loop of a building visit that offers the Kerkerplan (dungeon plan) object. Every frame it registers the hotspot text; a click on it opens the Kerkerplan dialog. The loop ends when the frame loop ends.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/kerkerplan-hotspot-loop)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 3 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Kerkerplan (dungeon plan) hotspot loop](../../svg/crafts/kerkerplan-hotspot-loop.svg)

```mermaid
stateDiagram-v2
    state "Not in the loop" as s0
    state "Hotspot offered" as s1
    state "Kerkerplan dialog" as s2
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: frame [loop_alive]
    s1 --> s0: frame
    s1 --> s2: click [loop_alive]
    s2 --> s1: frame [loop_alive]
    s2 --> s0: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not in the loop |  | initial | The building visit is not showing the Kerkerplan hotspot. |  |
| Hotspot offered |  | normal | The status text ob_KERKERPLAN is registered every frame as a clickable hotspot (type 0x16) and the game waits for a click. |  |
| Kerkerplan dialog |  | normal | d2_RunKerkerplanDialog runs. It was not read here. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not in the loop | enter |  | Hotspot offered | The visit starts. Old status texts are cleared. |  | `d2_ClearStatusTextSlots` | `d2_RunKerkerplanHotspot:5` |
| 1 | Hotspot offered | frame | `loop_alive` | Hotspot offered | Another frame passes with the hotspot on screen. |  | `main_RunFrameLoop` `RegisterStatusText` | `d2_RunKerkerplanHotspot:7` |
| 2 | Hotspot offered | frame |  | Not in the loop | The frame loop ended, so the player left the building view. |  |  | `d2_RunKerkerplanHotspot:6` |
| 3 | Hotspot offered | click | `loop_alive` | Kerkerplan dialog | The player clicked the dungeon plan. Its dialog opens. | `dialogs++` | `d2_RunKerkerplanDialog` | `d2_RunKerkerplanHotspot:9` |
| 4 | Kerkerplan dialog | frame | `loop_alive` | Hotspot offered | The dialog returned and the hotspot is offered again. |  |  | `d2_RunKerkerplanHotspot:6` |
| 5 | Kerkerplan dialog | frame |  | Not in the loop | The dialog returned and the next frame loop call ends the loop, so the visit leaves the hotspot without offering it again. |  |  | `d2_RunKerkerplanHotspot:6` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunKerkerplanHotspot(a) | gm_RunGebaeudeVisit enters the loop for a visited building of type 0xb7. |
| `frame` | frame without a click on the hotspot | One pass of the frame loop in which the player did not click the dungeon plan. |
| `click` | sv_ClickedObjekt == hotspot id | The player clicks the Kerkerplan hotspot. The click is tested in the same frame, right after the hotspot is registered, and only when sv_ClickedObjekt is nonzero. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `loop_alive` | input | bool | 1 |  | main_RunFrameLoop(d2_RunKerkerplanHotspot, 0x67fff) returned nonzero. |
| `dialogs` | output | int | 0 |  | How often the Kerkerplan dialog was opened. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunKerkerplanHotspot` | C source | RELOC | GOLDTL `0x005acf90` | [`lc_location.c`](../../../../src/Develop/Units/d2.v1/lc_location.c) |

## Notes

- Kerker is German for dungeon or jail. The dialog itself (d2_RunKerkerplanDialog) belongs to the UI code.
- The function belongs to the locations (lc), which is why it is filed with this slice.
