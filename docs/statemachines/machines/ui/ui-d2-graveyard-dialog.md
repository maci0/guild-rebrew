# Graveyard grave entry

Generated from [`data/ui/ui-d2-graveyard-dialog.json`](../../data/ui/ui-d2-graveyard-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md)

Entry point at the Friedhof (cemetery) for the family grave: a dynasty that already rents a grave here gets the grave menu, one without any grave gets the rent offer, one with a grave elsewhere gets a message.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-graveyard-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 5 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Graveyard grave entry](../../svg/ui/ui-d2-graveyard-dialog.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not called" as s0
    state "Which grave situation?" as s1
    state "d2_RunRentAGraveMenu" as s2
    state "d2_OpenRentAGraveDialog" as s3
    state "Returned" as s4
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: [has_grave_here && form_ok]
    s1 --> s4: [has_grave_here]
    s1 --> s3: [!has_grave_elsewhere]
    s1 --> s4
    s2 --> s4: sub-closed
    s3 --> s4: sub-closed
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not called |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Which grave situation? |  | choice | Decides which of three screens the player gets. |  |
| d2_RunRentAGraveMenu |  | normal | Menu of the rented grave (machine ui-d2-rent-a-grave-menu); the title text 0x4107 names the grave type. |  |
| d2_OpenRentAGraveDialog |  | normal | Offer to rent a grave. |  |
| Returned |  | final | Back in the cemetery. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not called | open |  | Which grave situation? | The player clicks the grave object. |  | `FindSlotEntryFiltered` | `d2_RunGraveyardDialog.c:41` |
| 1 | Which grave situation? | automatic | `has_grave_here && form_ok` | d2_RunRentAGraveMenu | The dynasty rents a grave in this cemetery. |  | `gm_GetEntitySlotIndex` `io_FormatTextBuffer` `d2_CreateRentAGraveDialog` `d2_RunRentAGraveMenu` | `d2_RunGraveyardDialog.c:54` |
| 2 | Which grave situation? | automatic | `has_grave_here` | Returned | The grave form could not be created; the function returns without ending camera and UI mode. |  | `gm_GetEntitySlotIndex` `io_FormatTextBuffer` `d2_CreateRentAGraveDialog` | `d2_RunGraveyardDialog.c:59` |
| 3 | Which grave situation? | automatic | `!has_grave_elsewhere` | d2_OpenRentAGraveDialog | The dynasty has no grave yet. |  | `gv_FindEntityGraveSlot` `d2_OpenRentAGraveDialog` | `d2_RunGraveyardDialog.c:66` |
| 4 | Which grave situation? | automatic |  | Returned | The dynasty already has a grave in another cemetery; a message says so. |  | `gv_FindEntityGraveSlot` `d2_ShowModalMessageBox` | `d2_RunGraveyardDialog.c:70` |
| 5 | d2_RunRentAGraveMenu | sub-closed |  | Returned | The grave menu has ended; the grave form is destroyed, camera and UI mode end and the function returns. |  | `d2_DestroyForm` `d3_EndCameraAndUiMode` | `d2_RunGraveyardDialog.c:55` |
| 6 | d2_OpenRentAGraveDialog | sub-closed |  | Returned | The rent offer has ended; camera and UI mode end and the function returns. |  | `d3_EndCameraAndUiMode` | `d2_RunGraveyardDialog.c:67` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunGraveyardDialog(building) | The game calls this function. |
| `sub-closed` | Nested dialog returns | The dialog opened from the menu has returned. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_grave_here` | input | bool | 0 |  | FindSlotEntryFiltered finds the local player's grave entry in this building. |
| `form_ok` | input | bool | 1 |  | d2_CreateRentAGraveDialog returned nonzero. |
| `has_grave_elsewhere` | input | bool | 0 |  | gv_FindEntityGraveSlot returns nonzero for the local player. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunGraveyardDialog` | C source | RELOC | GOLDTL `0x0058fa40` | [`d2_RunGraveyardDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunGraveyardDialog.c) |

## Notes

- The message is txt_TextEntries[0x42f8] (global g_14b5f00), 'You have already a family grave in another graveyard.' in the game's text data (key _GRAVEYARD_ALREADY_OWN_GRAVE). The branch is reached only when gv_FindEntityGraveSlot (GOLDTL 0x004f46e0, RELOC) finds a slot of the player in another building of category 0x1d among the 256 building instances, after the lookup in this building found none.
