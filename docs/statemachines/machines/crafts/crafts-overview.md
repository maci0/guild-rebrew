# Crafts overview

Generated from [`data/crafts/crafts-overview.json`](../../data/crafts/crafts-overview.json). Do not edit.

[Atlas](../../README.md) / [crafts](README.md) / [All systems of the game](../app/game-systems.md)

Special crafts and places: the laboratory of the alchemist, the graveyard, planting plots and the helpers that live in the same source files.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/crafts-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 1 (Slice overview) | 7 | 12 |  |

![Crafts overview](../../svg/crafts/crafts-overview.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Building works" as s0
    state "Alchemist laboratory lifecycle" as s1
    state "Building site vegetation visibility" as s2
    state "Command packet length by command id" as s3
    state "Game pause" as s4
    state "Graveyard plot upkeep pass" as s5
    state "Kerkerplan hotspot loop" as s6
    [*] --> s0
    s0 --> s1: to-alchemy-lab-lifecycle
    s1 --> s0: done
    s0 --> s2: to-bauplatz-vegetation-visibility
    s2 --> s0: done
    s0 --> s3: to-command-payload-size
    s3 --> s0: done
    s0 --> s4: to-game-pause-loop
    s4 --> s0: done
    s0 --> s5: to-graveyard-round-update
    s5 --> s0: done
    s0 --> s6: to-kerkerplan-hotspot-loop
    s6 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Building works |  | initial | Nothing in the workshop changes. |  |
| Alchemist laboratory lifecycle |  | normal | An alchemist laboratory (building category 0x1e) owns a 0x3c byte record at building+0x65: the id of its alchemist, a skill factor, four essence bytes and six recipe slots. The record is filled when an alchemist is hired and wiped when the alchemist is fired. | [Alchemist laboratory lifecycle](alchemy-lab-lifecycle.md) |
| Building site vegetation visibility |  | normal | lc_UpdateBuildingVegetation decides whether the decorative vegetation of a building site (Bauplatz) is shown. | [Building site vegetation visibility](bauplatz-vegetation-visibility.md) |
| Command packet length by command id |  | normal | ahm_GetCommandPayloadSize returns the length in bytes of a command packet from its first byte, the command id. The command queue and the network code call it for every packet they enqueue or send. | [Command packet length by command id](command-payload-size.md) |
| Game pause |  | normal | d2_PauseGameLoop freezes the game. It stops the game timer, shows the Pause banner, leaves the world HUD state and runs the frame loop with changed flags until the space key (scancode 0x39) is pressed or the frame loop ends. | [Game pause](game-pause-loop.md) |
| Graveyard plot upkeep pass |  | normal | gv_UpdateGraveyardPlots runs for a graveyard building from gm_UpdateOwnerBuildings. | [Graveyard (Friedhof) plot upkeep pass](graveyard-round-update.md) |
| Kerkerplan hotspot loop |  | normal | d2_RunKerkerplanHotspot is the modal loop of a building visit that offers the Kerkerplan (dungeon plan) object. Every frame it registers the hotspot text; a click on it opens the Kerkerplan dialog. The loop ends when the frame loop ends. | [Kerkerplan (dungeon plan) hotspot loop](kerkerplan-hotspot-loop.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Building works | to-alchemy-lab-lifecycle |  | Alchemist laboratory lifecycle | A laboratory is built, staffed or used. |  |  |  |
| 1 | Alchemist laboratory lifecycle | done |  | Building works | Alchemist laboratory lifecycle has finished its step and control returns to the caller. |  |  |  |
| 2 | Building works | to-bauplatz-vegetation-visibility |  | Building site vegetation visibility | A building site is checked for a new or removed building. |  |  |  |
| 3 | Building site vegetation visibility | done |  | Building works | Building site vegetation visibility has finished its step and control returns to the caller. |  |  |  |
| 4 | Building works | to-command-payload-size |  | Command packet length by command id | The command queue needs the length of a packet. |  |  |  |
| 5 | Command packet length by command id | done |  | Building works | Command packet length by command id has finished its step and control returns to the caller. |  |  |  |
| 6 | Building works | to-game-pause-loop |  | Game pause | The player pauses the game. |  |  |  |
| 7 | Game pause | done |  | Building works | Game pause has finished its step and control returns to the caller. |  |  |  |
| 8 | Building works | to-graveyard-round-update |  | Graveyard plot upkeep pass | The upkeep pass reaches a graveyard. |  |  |  |
| 9 | Graveyard plot upkeep pass | done |  | Building works | Graveyard plot upkeep pass has finished its step and control returns to the caller. |  |  |  |
| 10 | Building works | to-kerkerplan-hotspot-loop |  | Kerkerplan hotspot loop | The player visits a building that offers the dungeon plan. |  |  |  |
| 11 | Kerkerplan hotspot loop | done |  | Building works | Kerkerplan hotspot loop has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-alchemy-lab-lifecycle` | Alchemist laboratory lifecycle | A laboratory is built, staffed or used: Alchemist laboratory lifecycle. |
| `to-bauplatz-vegetation-visibility` | Building site vegetation visibility | A building site is checked for a new or removed building: Building site vegetation visibility. |
| `to-command-payload-size` | Command packet length by command id | The command queue needs the length of a packet: Command packet length by command id. |
| `to-game-pause-loop` | Game pause | The player pauses the game: Game pause. |
| `to-graveyard-round-update` | Graveyard plot upkeep pass | The upkeep pass reaches a graveyard: Graveyard (Friedhof) plot upkeep pass. |
| `to-kerkerplan-hotspot-loop` | Kerkerplan hotspot loop | The player visits a building that offers the dungeon plan: Kerkerplan (dungeon plan) hotspot loop. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ahm_ExAllocAlchemist` | C source | NEAR_MATCHING | SERVER `0x1000bdf0` | [`alchemistry_logic.c`](../../../../src/Develop/DieGildeAddOn/game/alchemistry_logic.c) |
| `lc_UpdateBuildingVegetation` | C source | RELOC | GOLDTL `0x005983d0` | [`lc_UpdateBuildingVegetation.c`](../../../../src/Develop/DieGildeAddOn/game/lc_UpdateBuildingVegetation.c) |
| `ahm_GetCommandPayloadSize` | C source | RELOC | GOLDTL `0x004c3a50` | [`ahm_GetCommandPayloadSize.c`](../../../../src/Develop/DieGildeAddOn/game/ahm_GetCommandPayloadSize.c) |
| `d2_PauseGameLoop` | C source | RELOC | GOLDTL `0x005e4c50` | [`lc_location.c`](../../../../src/Develop/DieGildeAddOn/game/lc_location.c) |
| `gv_UpdateGraveyardPlots` | native disassembly | NEAR_MATCHING | GOLDTL `0x004f3ef0` | [`gv_UpdateGraveyardPlots.c`](../../../../src/Develop/DieGildeAddOn/game/gv_UpdateGraveyardPlots.c) |
| `d2_RunKerkerplanHotspot` | C source | RELOC | GOLDTL `0x005acf90` | [`lc_location.c`](../../../../src/Develop/DieGildeAddOn/game/lc_location.c) |

## Sub-machines

- [Alchemist laboratory lifecycle](alchemy-lab-lifecycle.md): An alchemist laboratory (building category 0x1e) owns a 0x3c byte record at building+0x65: the id of its alchemist, a skill factor, four essence bytes and six recipe slots. The record is filled when an alchemist is hired and wiped when the alchemist is fired. All alchemy functions first test ahm_CheckFlag, which is true only for a character with flag bit 4 whose home building is such a laboratory with a record.
- [Building site vegetation visibility](bauplatz-vegetation-visibility.md): lc_UpdateBuildingVegetation decides whether the decorative vegetation of a building site (Bauplatz) is shown. The plants are hidden as soon as a building stands on the site: the function compares the site's anchor object and every bk_ marker object with the positions of all buildings, using a tolerance of 100 units.
- [Command packet length by command id](command-payload-size.md): ahm_GetCommandPayloadSize returns the length in bytes of a command packet from its first byte, the command id. The command queue and the network code call it for every packet they enqueue or send. Most ids have a fixed length; four have a length that depends on the packet contents.
- [Game pause](game-pause-loop.md): d2_PauseGameLoop freezes the game. It stops the game timer, shows the Pause banner, leaves the world HUD state and runs the frame loop with changed flags until the space key (scancode 0x39) is pressed or the frame loop ends.
- [Graveyard (Friedhof) plot upkeep pass](graveyard-round-update.md): gv_UpdateGraveyardPlots runs for a graveyard building from gm_UpdateOwnerBuildings. It visits every valid grave plot, lets its condition decay, settles rent that is due, then tops up the graveyard's occupants and tells a human owner about renewed and neglected plots.
- [Kerkerplan (dungeon plan) hotspot loop](kerkerplan-hotspot-loop.md): d2_RunKerkerplanHotspot is the modal loop of a building visit that offers the Kerkerplan (dungeon plan) object. Every frame it registers the hotspot text; a click on it opens the Kerkerplan dialog. The loop ends when the frame loop ends.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
