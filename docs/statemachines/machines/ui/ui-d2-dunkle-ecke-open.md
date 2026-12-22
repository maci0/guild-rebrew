# Dunkle Ecke (dark corner) entry

Generated from [`data/ui/ui-d2-dunkle-ecke-open.json`](../../data/ui/ui-d2-dunkle-ecke-open.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Entry point of the Dunkle Ecke (dark corner) of a tavern, where shady services are offered. It looks up the corner object (type 0x12c) and opens the owner dialog in the player's own tavern or the guest view elsewhere.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-dunkle-ecke-open)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 5 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Dunkle Ecke (dark corner) entry](../../svg/ui/ui-d2-dunkle-ecke-open.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not open" as s0
    state "Owner or guest" as s1
    state "Owner dialog" as s2
    state "Guest dialog" as s3
    state "Back in the room" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s4: [!spot_found]
    s1 --> s2: [own_building]
    s1 --> s3
    s2 --> s4: dialog-closed
    s3 --> s4: dialog-closed
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The player stands in the tavern room. |  |
| Owner or guest |  | choice | The tavern owner manages the Dunkle Ecke (dark corner), every other player uses it as a guest. |  |
| Owner dialog |  | normal | The owner's dialog for the Dunkle Ecke (dark corner) is on screen (d2_RunDunkleEckeOwnerDialog). | [Dunkle Ecke evidence offers](ui-d2-dunkle-ecke-owner-dialog.md) |
| Guest dialog |  | normal | The guest's dialog for the Dunkle Ecke (dark corner) is on screen (d2_ShowDunkleEcke). |  |
| Back in the room |  | final | The camera and UI mode are restored. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | enter |  | Owner or guest | The game looks up the Dunkle Ecke (dark corner) object of this room. |  | `gm_QueryEntities` | `d2_OpenDunkleEcke.c:13` |
| 1 | Owner or guest | automatic | `!spot_found` | Back in the room | The room has no usable Dunkle Ecke (dark corner) right now. Only the camera mode is ended. |  | `d3_EndCameraAndUiMode` | `d2_OpenDunkleEcke.c:22` |
| 2 | Owner or guest | automatic | `own_building` | Owner dialog | The player owns the tavern and gets the owner's dialog. |  | `d2_RunDunkleEckeOwnerDialog` | `d2_OpenDunkleEcke.c:16` |
| 3 | Owner or guest | automatic |  | Guest dialog | The player is a guest in a foreign tavern and gets the guest dialog. |  | `d2_ShowDunkleEcke` | `d2_OpenDunkleEcke.c:19` |
| 4 | Owner dialog | dialog-closed |  | Back in the room | The owner dialog closed. The camera returns to the room. |  | `d3_EndCameraAndUiMode` | `d2_OpenDunkleEcke.c:22` |
| 5 | Guest dialog | dialog-closed |  | Back in the room | The guest dialog closed. The camera returns to the room. |  | `d3_EndCameraAndUiMode` | `d2_OpenDunkleEcke.c:22` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_OpenDunkleEcke(building, room) | The player clicks the Dunkle Ecke (dark corner) in a tavern. |
| `dialog-closed` | The opened dialog returns | The owner or guest dialog ended. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `spot_found` | input | bool | 1 |  | gm_QueryEntities found an object of type 0x12c in the room. |
| `own_building` | input | bool | 0 |  | The building owner slot is the local player. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenDunkleEcke` | C source | RELOC | GOLDTL `0x005a2d60` | [`d2_OpenDunkleEcke.c`](../../../../src/Develop/Units/d2.v1/d2_OpenDunkleEcke.c) |
