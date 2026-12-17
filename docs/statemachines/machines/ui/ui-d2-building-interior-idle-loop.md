# Building interior idle loops (GOLD)

Generated from [`data/ui/ui-d2-building-interior-idle-loop.json`](../../data/ui/ui-d2-building-interior-idle-loop.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Three identical GOLD functions that serve as the screen of a building interior with no controls of its own. They clear the status text slots once and then run frames with loop flags 0x67fff until the frame loop ends.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-building-interior-idle-loop)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 2 | 3 |  |

![Building interior idle loops (GOLD)](../../svg/ui/ui-d2-building-interior-idle-loop.svg)

```mermaid
stateDiagram-v2
    state "Not in the interior" as s0
    state "Interior shown" as s1
    [*] --> s0
    s0 --> s1: enter
    s1 --> s1: frame
    s1 --> s0: leave
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not in the interior |  | initial | The handler is not on the frame handler stack. |  |
| Interior shown |  | normal | The 3D interior is shown with the shared HUD. Flags 0x67fff enable every shared per frame service. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not in the interior | enter |  | Interior shown | Hover texts left from the previous screen are cleared. | `frames = 0` | `d2_ClearStatusTextSlots` | `d2_UpdateBuildingInteriorLoop.c:10` |
| 1 | Interior shown | frame |  | Interior shown | The shared frame loop draws the scene and handles input. | `frames++` | `main_RunFrameLoop` | `d2_UpdateBuildingInteriorLoop.c:12` |
| 2 | Interior shown | leave |  | Not in the interior | The function returns to whoever opened the interior. |  |  | `d2_UpdateBuildingInteriorLoop.c:13` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | function called | The player enters an interior that uses one of these handlers. |
| `frame` | main_RunFrameLoop returns nonzero | One frame passed and the interior stays open. |
| `leave` | main_RunFrameLoop returns 0 | A close was requested, for example by a right click handled in the shared building UI code. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `frames` | output | int | 0 |  | Frames run inside the interior. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateBuildingInteriorLoop` | C source | RELOC | GOLD `0x005a50a0` | [`d2_UpdateBuildingInteriorLoop.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateBuildingInteriorLoop.c) |
| `d2_UpdateBuildingInterior0x4d` | C source | RELOC | GOLD `0x005a4040` | [`d2_UpdateBuildingInterior0x4d.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateBuildingInterior0x4d.c) |
| `d2_UpdateBuildingInterior0xd6` | C source | RELOC | GOLD `0x00596140` | [`d2_UpdateBuildingInterior0xd6.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateBuildingInterior0xd6.c) |

## Notes

- GOLD only: 0x005a50a0, 0x005a4040 (name suffix 0x4d) and 0x00596140 (suffix 0xd6). Which buildings use which copy was not traced; the suffixes are taken from the function names.
