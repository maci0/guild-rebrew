# Stammtisch (regulars' table) entry

Generated from [`data/ui/ui-d2-stammtisch-open.json`](../../data/ui/ui-d2-stammtisch-open.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Entry point of the Stammtisch (regulars' table) of a tavern. It needs the table object (type 0x12d) and a running action of type 0x2a for the building, then opens the owner dialog in the player's own tavern or the guest dialog elsewhere.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-stammtisch-open)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 5 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Stammtisch (regulars' table) entry](../../svg/ui/ui-d2-stammtisch-open.svg)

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
| Owner or guest |  | choice | The tavern owner manages the Stammtisch (regulars' table), every other player uses it as a guest. |  |
| Owner dialog |  | normal | The owner's dialog for the Stammtisch (regulars' table) is on screen (d2_RunStammtischDialog). | [Stammtisch dialog](ui-d2-stammtisch-dialog.md) |
| Guest dialog |  | normal | The guest's dialog for the Stammtisch (regulars' table) is on screen (d2_RunPlayerStammtischDialog). | [Player Stammtisch dialog](ui-d2-player-stammtisch-dialog.md) |
| Back in the room |  | final | The camera and UI mode are restored. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | enter |  | Owner or guest | The game looks up the Stammtisch (regulars' table) object of this room. |  | `gm_QueryEntities` `he_StartHandlungSearch` | `d2_OpenStammtischDialog.c:19` |
| 1 | Owner or guest | automatic | `!spot_found` | Back in the room | The room has no usable Stammtisch (regulars' table) right now. Only the camera mode is ended. |  | `d3_EndCameraAndUiMode` | `d2_OpenStammtischDialog.c:29` |
| 2 | Owner or guest | automatic | `own_building` | Owner dialog | The player owns the tavern and gets the owner's dialog. |  | `d2_RunStammtischDialog` | `d2_OpenStammtischDialog.c:23` |
| 3 | Owner or guest | automatic |  | Guest dialog | The player is a guest in a foreign tavern and gets the guest dialog. |  | `d2_RunPlayerStammtischDialog` | `d2_OpenStammtischDialog.c:26` |
| 4 | Owner dialog | dialog-closed |  | Back in the room | The owner dialog closed. The camera returns to the room. |  | `d3_EndCameraAndUiMode` | `d2_OpenStammtischDialog.c:29` |
| 5 | Guest dialog | dialog-closed |  | Back in the room | The guest dialog closed. The camera returns to the room. |  | `d3_EndCameraAndUiMode` | `d2_OpenStammtischDialog.c:29` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_OpenStammtischDialog(building, room) | The player clicks the Stammtisch (regulars' table) in a tavern. |
| `dialog-closed` | The opened dialog returns | The owner or guest dialog ended. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `spot_found` | input | bool | 1 |  | The room has an object of type 0x12d and he_StartHandlungSearch finds a type 0x2a action for the building. |
| `own_building` | input | bool | 0 |  | The building owner slot is the local player. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenStammtischDialog` | C source | RELOC | GOLDTL `0x005a2500` | [`d2_OpenStammtischDialog.c`](../../../../src/Develop/Units/d2.v1/d2_OpenStammtischDialog.c) |
