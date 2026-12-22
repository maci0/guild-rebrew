# Building interior idle loops

Generated from [`data/ui/ui-d2-building-interior-idle-loop.json`](../../data/ui/ui-d2-building-interior-idle-loop.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Three identical functions that serve as the screen of a building interior with no controls of its own. gm_RunGebaeudeVisit calls them for the rooms 0xd6 Laboratory, 0xbb Torture Chamber and 0x4d Passage System of the Thieves' Guild. They clear the status text slots once and then run frames with loop flags 0x67fff until the frame loop ends.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-building-interior-idle-loop)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 2 | 3 |  |

Reviewed: a second reader compared every transition with the code.

![Building interior idle loops](../../svg/ui/ui-d2-building-interior-idle-loop.svg)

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
| 0 | Not in the interior | enter |  | Interior shown | Hover texts left from the previous screen are cleared. | `frames = 0` | `d2_ClearStatusTextSlots` | `d2_RunIdleBuildingInterior0x4d.c:9` |
| 1 | Interior shown | frame |  | Interior shown | The shared frame loop draws the scene and handles input. | `frames++` | `main_RunFrameLoop` | `d2_RunIdleBuildingInterior0x4d.c:10` |
| 2 | Interior shown | leave |  | Not in the interior | The function returns to whoever opened the interior. |  |  | `d2_RunIdleBuildingInterior0x4d.c:10` |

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
| `d2_RunIdleBuildingInterior0x4d` | C source | RELOC | GOLD `0x005a50a0` | [`d2_RunIdleBuildingInterior0x4d.c`](../../../../src/Develop/Units/d2.v1/d2_RunIdleBuildingInterior0x4d.c) |
| `d2_RunIdleBuildingInterior0xbb` | C source | RELOC | GOLD `0x005a4040` | [`d2_RunIdleBuildingInterior0xbb.c`](../../../../src/Develop/Units/d2.v1/d2_RunIdleBuildingInterior0xbb.c) |
| `d2_RunIdleBuildingInterior0xd6` | C source | RELOC | GOLD `0x00596140` | [`d2_RunIdleBuildingInterior0xd6.c`](../../../../src/Develop/Units/d2.v1/d2_RunIdleBuildingInterior0xd6.c) |
| `d2_RunIdleBuildingInterior0xd6` | C source | RELOC | GOLDTL `0x0059f320` | [`d2_RunIdleBuildingInterior0xd6.c`](../../../../src/Develop/Units/d2.v1/d2_RunIdleBuildingInterior0xd6.c) |
| `d2_RunIdleBuildingInterior0xbb` | C source | RELOC | GOLDTL `0x005ad360` | [`d2_RunIdleBuildingInterior0xbb.c`](../../../../src/Develop/Units/d2.v1/d2_RunIdleBuildingInterior0xbb.c) |
| `d2_RunIdleBuildingInterior0x4d` | C source | RELOC | GOLDTL `0x005ae3c0` | [`d2_RunIdleBuildingInterior0x4d.c`](../../../../src/Develop/Units/d2.v1/d2_RunIdleBuildingInterior0x4d.c) |

## Notes

- All three editions have the three copies. gm_RunGebaeudeVisit switches on the first word of the record that gm_QueryEntities returns for the building (gm_RunGebaeudeVisit.c:145, 218). In GOLD the jump table at 0x0059ee08 with index bytes at 0x0059ee50 sends 0xd6 to 0x00596140, 0xbb to 0x005a4040 and 0x4d to 0x005a50a0, so the GOLD name d2_RunIdleBuildingInterior0xbb belongs to the 0xbb copy. GOLDTL: 0x0059f320 (0xd6), 0x005ad360 (0xbb), 0x005ae3c0 (0x4d); GOLDDETL: 0x005841a0, 0x00591e70, 0x00592ed0. The switch value is the object id of the room being visited. In the object prototype data (A_Obj.dat, names read from the game's text data) 0xd6 is Kraeuterladen_Labor 'Laboratory' (herb shop), 0xbb Gefaengnis_Folterkammer 'Torture Chamber' (prison) and 0x4d Diebesgilde_Gangsystem 'Passage System of the Thieves' Guild', all of class 2.
