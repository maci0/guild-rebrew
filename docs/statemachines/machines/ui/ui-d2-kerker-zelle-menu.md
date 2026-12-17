# Kerker cell menu loop

Generated from [`data/ui/ui-d2-kerker-zelle-menu.json`](../../data/ui/ui-d2-kerker-zelle-menu.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal click menu inside a Kerker (dungeon) cell. On entry it spawns or moves the prisoner character, then each frame registers the clickable status texts and routes a click to the kidnap, ransom or escape dialog. It ends when main_RunFrameLoop returns 0 and then destroys the character it spawned.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-kerker-zelle-menu)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 4 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Kerker cell menu loop](../../svg/ui/ui-d2-kerker-zelle-menu.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Prisoner setup" as s1
    state "Menu loop" as s2
    state "Closed" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2: [has_prisoner && needs_spawn]
    s1 --> s2
    s2 --> s2: click-kidnap [ui_flag_200]
    s2 --> s2: click-ransom [ui_flag_200]
    s2 --> s2: click-escape [has_prisoner && own_prisoner]
    s2 --> s3: loop-end
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The player is not in this room view. The menu function has not been called. |  |
| Prisoner setup |  | choice | The game makes the prisoner visible in the cell before the menu starts. Looks up the prisoner and spawns its character at dummy_EINGANG_ZELLE when needed. |  |
| Menu loop |  | normal | The player stands in the Kerker (dungeon) cell and can click the hotspots for kidnapping, ransom and breakout. main_RunFrameLoop(d2_RunKerkerZelleMenu, 0x67fff). Status texts are registered again every frame. | [Loesegeld dialog](ui-d2-loesegeld-dialog.md) |
| Closed |  | final | The player has left the cell. A prisoner figure spawned only for this view is removed again. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Prisoner setup | The player enters a dungeon cell. The menu forgets earlier choices. | `spawned = 0`<br>`opened = 0`<br>`destroyed = 0` |  | `d2_RunKerkerZelleMenu.c:32` |
| 1 | Prisoner setup | automatic | `has_prisoner && needs_spawn` | Menu loop | The prisoner has no 3D figure yet and is neither in state 6 nor 7 (meaning of these states unknown), so a figure is spawned at the cell entrance. The universe test that follows also runs for the new figure: when its universe (+0x30) differs from the cell's, a move into the cell is requested as well. | `spawned = 1` | `gm_LookupEntityRecordById` `ch_SpawnEntityCharacter` `cm_RequestChrMoveToUniverse` `d2_ClearStatusTextSlots` | `d2_RunKerkerZelleMenu.c:43` |
| 2 | Prisoner setup | automatic |  | Menu loop | No figure has to be spawned (or there is no prisoner). An existing prisoner figure whose universe (+0x30) differs from the cell's is asked to move into the cell, then the menu starts. |  | `cm_RequestChrMoveToUniverse` `d2_ClearStatusTextSlots` | `d2_RunKerkerZelleMenu.c:56` |
| 3 | Menu loop | click-kidnap | `ui_flag_200` | Menu loop | The player clicks the kidnap hotspot (text 6583) and the Entfuehrung (kidnapping) dialog opens. | `opened = 1` | `d2_StartEntfuehrungDialog` | `d2_RunKerkerZelleMenu.c:69` |
| 4 | Menu loop | click-ransom | `ui_flag_200` | Menu loop | The player clicks the ransom hotspot (text 6595) and the Loesegeld (ransom) dialog opens. | `opened = 2` | `d2_RunLoesegeldDialog` | `d2_RunKerkerZelleMenu.c:72` |
| 5 | Menu loop | click-escape | `has_prisoner && own_prisoner` | Menu loop | The player is the prisoner in this cell and clicks the breakout hotspot (text 16367). The game tries to free the prisoner. | `opened = 3` | `d2_AttemptThiefRescue` | `d2_RunKerkerZelleMenu.c:75` |
| 6 | Menu loop | loop-end |  | Closed | The player leaves the cell. A figure spawned on entry is destroyed so the prisoner is not left standing there. | `destroyed = spawned && has_prisoner` | `ch_DestroyCharacter` | `d2_RunKerkerZelleMenu.c:79` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunKerkerZelleMenu(building, visitMessage) | The game calls this function to open the screen. |
| `click-kidnap` | Click contact_ENTFUEHREN | sv_ClickedObjekt equals the handle of text 6583. |
| `click-ransom` | Click contact_LOESEGELD | sv_ClickedObjekt equals the handle of text 6595. |
| `click-escape` | Click contact_AUSBRECHEN | sv_ClickedObjekt equals the handle of text 16367. |
| `loop-end` | main_RunFrameLoop returns 0 | The frame loop reports that this room menu is over, for example because the player left the room. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_prisoner` | input | bool | 1 |  | building+0x65 is not -1 and gm_LookupEntityRecordById found the record. |
| `needs_spawn` | input | bool | 1 |  | Prisoner has no character instance and entity_state is neither 6 nor 7. |
| `ui_flag_200` | input | bool | 1 |  | d2_SelectedEntityUiFlags & 0x200. Enables the ENTFUEHREN and LOESEGELD entries. |
| `own_prisoner` | input | bool | 0 |  | The prisoner is the local player's entity and its field +0x1b1 is above 0. Enables AUSBRECHEN. |
| `spawned` | internal | bool | 0 |  | A character was spawned on entry and must be destroyed on exit. |
| `opened` | output | int | 0 | 0 = none, 1 = d2_StartEntfuehrungDialog, 2 = d2_RunLoesegeldDialog, 3 = d2_AttemptThiefRescue | Last sub dialog started. |
| `destroyed` | output | bool | 0 |  | ch_DestroyCharacter ran on exit. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunKerkerZelleMenu` | C source | RELOC | GOLDTL `0x005af140` | [`d2_RunKerkerZelleMenu.c`](../../../../src/Develop/Units/d2.v1/d2_RunKerkerZelleMenu.c) |

## Sub-machines

- [Loesegeld dialog](ui-d2-loesegeld-dialog.md): Modal ransom dialog for a kidnapped prisoner held in the building. Prechecks need an unblocked owner, a prisoner record, no pending ransom action (type 0x3e) and an existing kidnap action (type 0x3d). Three buttons demand ransom, release the prisoner or leave things as they are. Each shows a message box and closes.

## Notes

- The handles kidnap, ransom and escape keep their last registered value when their condition turns false, so a stale handle can still match. The guards model the normal case where the entry is currently registered.
- Only a GOLDTL address is recorded for this function.
