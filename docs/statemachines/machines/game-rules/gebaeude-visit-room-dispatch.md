# Room menu dispatcher

Generated from [`data/game-rules/gebaeude-visit-room-dispatch.json`](../../data/game-rules/gebaeude-visit-room-dispatch.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Buildings, goods and the market](map-game-rules-economy.md) / [Gebaeude (building) visit](gebaeude-visit.md)

Inside a building the type id of the current room object selects one of 44 room menus (45 room types; 0xe5 and 0xe6 share the church menu), or the default interior for plain rooms. Tutorial hooks 0x19 and 0x1a fire before and after the menu.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gebaeude-visit-room-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 6 | 8 | `*(u16*) room_object` |

Reviewed: a second reader compared every transition with the code.

![Room menu dispatcher](../../svg/game-rules/gebaeude-visit-room-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Switch on room type" as s1
    state "Menu for a room type below 0x100" as s2
    state "Menu for a room type from 0x100" as s3
    state "Default interior" as s4
    state "Menu returned" as s5
    [*] --> s0
    s0 --> s1: enter-room
    s5 --> s1: enter-room
    s1 --> s2: [room ＜ 0x100 && known_low]
    s1 --> s3: [room ≥ 0x100 && known_high]
    s1 --> s4
    s2 --> s5: leave-room
    s3 --> s5: leave-room
    s4 --> s5: leave-room
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No room menu is open. |  |
| Switch on room type |  | choice | The room type decides which menu the player gets. |  |
| Menu for a room type below 0x100 |  | normal | Residence rooms, tavern table, church, dungeon, guard rooms and workshops. | [Room menus, room types below 0x100](gebaeude-room-menus-low.md) |
| Menu for a room type from 0x100 |  | normal | Town hall, guild hall, customs office, tavern host, brewery, alchemist, tailor and residence extras. | [Room menus, room types 0x100 and above](gebaeude-room-menus-high.md) |
| Default interior |  | normal | A plain room: d2_RunDefaultBuildingInterior lets the player look around and use the standard room controls. |  |
| Menu returned |  | normal | The menu ended and the tutorial hook 0x1a was notified. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | enter-room |  | Switch on room type | The player stands in a room; the tutorial is told (hook 0x19) and the menu is chosen. |  | `d2_DispatchTutorialInput` | `gm_RunGebaeudeVisit.c:219` |
| 1 | Menu returned | enter-room |  | Switch on room type | The player enters the next room. |  | `d2_DispatchTutorialInput` | `gm_RunGebaeudeVisit.c:219` |
| 2 | Switch on room type | automatic | `room < 0x100 && known_low` | Menu for a room type below 0x100 | A special room with a type below 0x100 gets its own menu. |  |  | `gm_RunGebaeudeVisit.c:221` |
| 3 | Switch on room type | automatic | `room >= 0x100 && known_high` | Menu for a room type from 0x100 | A special room with a type from 0x100 gets its own menu. |  |  | `gm_RunGebaeudeVisit.c:297` |
| 4 | Switch on room type | automatic |  | Default interior | Every other room uses the default interior. |  | `d2_RunDefaultBuildingInterior` | `gm_RunGebaeudeVisit.c:349` |
| 5 | Menu for a room type below 0x100 | leave-room |  | Menu returned | The player is done in this room, because its menu has closed. The tutorial is told (hook 0x1a). |  | `d2_DispatchTutorialInput` | `gm_RunGebaeudeVisit.c:352` |
| 6 | Menu for a room type from 0x100 | leave-room |  | Menu returned | The player is done in this room, because its menu has closed. The tutorial is told (hook 0x1a). |  | `d2_DispatchTutorialInput` | `gm_RunGebaeudeVisit.c:352` |
| 7 | Default interior | leave-room |  | Menu returned | The player left the plain room. |  | `d2_DispatchTutorialInput` | `gm_RunGebaeudeVisit.c:352` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter-room` | Room scene ready | The visit loop has shown the interior scene. |
| `leave-room` | Room HUD returns | The player picked another room or the exit. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `room` | input | int | 19 | 0..767 | Type id of the room object the player is in. |
| `known_low` | input | bool | 1 |  | The room type is one of the cases below 0x100. |
| `known_high` | input | bool | 0 |  | The room type is one of the cases from 0x100. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_RunGebaeudeVisit` | C source | RELOC | GOLDTL `0x005a76b0` | [`gm_RunGebaeudeVisit.c`](../../../../src/Develop/DieGildeAddOn/game/gm_RunGebaeudeVisit.c) |

## Sub-machines

- [Room menus, room types 0x100 and above](gebaeude-room-menus-high.md): Half of the room type switch in gm_RunGebaeudeVisit: which interior menu opens for room types from 0x100 (town hall, guild hall, customs, tavern host, brewery, alchemist, tailor, residence extras).
- [Room menus, room types below 0x100](gebaeude-room-menus-low.md): Half of the room type switch in gm_RunGebaeudeVisit: which interior menu opens for room types below 0x100 (residence rooms, tavern table, church, dungeon, guard rooms, workshops).

## Notes

- The switch is one C statement; it is split into two child machines only to keep each under 40 states.
