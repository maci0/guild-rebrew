# Debug action test keys

Generated from [`data/game-rules/debug-action-keys.json`](../../data/game-rules/debug-action-keys.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Missions, scripts and debug keys](map-game-rules-missions.md) / [Debug key mode](debug-key-mode.md)

Developer hotkeys of debug mode 1 (GoldTL). Each key opens one game dialog or triggers one action directly, mostly for the building selected in the town view.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/debug-action-keys)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 2 | 12 | `io_LastKeyScancode` |

Reviewed: a second reader compared every transition with the code.

![Debug action test keys](../../svg/game-rules/debug-action-keys.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Waiting for key" as s0
    state "Key dispatch" as s1
    [*] --> s0
    s0 --> s1: key
    s1 --> s0: [scancode == 0x1e]
    s1 --> s0: [scancode == 0x30 && building]
    s1 --> s0: [scancode == 0x2e && building]
    s1 --> s0: [scancode == 0x20 && building]
    s1 --> s0: [scancode == 0x12 && building]
    s1 --> s0: [scancode == 0x25 && related]
    s1 --> s0: [scancode == 0x14 && building]
    s1 --> s0: [scancode == 0x16 && building && cannon_ok]
    s1 --> s0: [scancode == 0x16 && building]
    s1 --> s0: [scancode == 0x2f && building]
    s1 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting for key |  | initial | No test action is running. |  |
| Key dispatch |  | choice | The scancode selects the dialog or action to run. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting for key | key |  | Key dispatch | A key arrives while the action test set is selected. |  |  | `gm_DispatchDebugActionKeys.c:38` |
| 1 | Key dispatch | automatic | `scancode == 0x1e` | Waiting for key | Key A opens the tavern card game dialog. |  | `d2_RunCardGameDialog` | `gm_DispatchDebugActionKeys.c:40` |
| 2 | Key dispatch | automatic | `scancode == 0x30 && building` | Waiting for key | Key B opens the Zigeuner (fortune teller) curse dialog for the selected building (d2_RunBlutracheDialog, action 0x9d). |  | `d2_RunBlutracheDialog` | `gm_DispatchDebugActionKeys.c:44` |
| 3 | Key dispatch | automatic | `scancode == 0x2e && building` | Waiting for key | Key C opens the theatre performance dialog for the selected building (d2_ShowBlutracheDialog, action 0xa0). |  | `d2_ShowBlutracheDialog` | `gm_DispatchDebugActionKeys.c:50` |
| 4 | Key dispatch | automatic | `scancode == 0x20 && building` | Waiting for key | Key D opens the Ehrerbietung (paying respect) dialog for the selected building. |  | `d2_RunEhrerbietungDialog` | `gm_DispatchDebugActionKeys.c:56` |
| 5 | Key dispatch | automatic | `scancode == 0x12 && building` | Waiting for key | Key E opens the begging tour dialog for the selected building (d2_OpenBlutracheDialog, action 0xa1). |  | `d2_OpenBlutracheDialog` | `gm_DispatchDebugActionKeys.c:62` |
| 6 | Key dispatch | automatic | `scancode == 0x25 && related` | Waiting for key | Key K takes 1000 health from the person whose id is in field +0x60 of the local player's record. gm_CreateCharacterEntity writes a parent's id there (+0x60 and +0x64 hold the two parents), so the key kills one parent of the player character. |  | `gm_LookupEntityRecordById` `gm_ApplyEntityHealthDelta` | `gm_DispatchDebugActionKeys.c:69` |
| 7 | Key dispatch | automatic | `scancode == 0x14 && building` | Waiting for key | Key T starts the graveyard owner AI routine for the local player. |  | `ai_StartGraveyardOwner` | `gm_DispatchDebugActionKeys.c:83` |
| 8 | Key dispatch | automatic | `scancode == 0x16 && building && cannon_ok` | Waiting for key | Key U fires a cannon volley from the selected building at the first building of category 0x0f, if a shot solution exists. |  | `gm_StartFilteredEntitySearch` `gm_ComputeCannonShot` `ai_FireCannonVolley` | `gm_DispatchDebugActionKeys.c:97` |
| 9 | Key dispatch | automatic | `scancode == 0x16 && building` | Waiting for key | Key U finds no shot. If a category 0x0f building exists, gm_ComputeCannonShot still ran and discarded any stored firing solution; nothing is fired. |  | `gm_StartFilteredEntitySearch` `gm_ComputeCannonShot` | `gm_DispatchDebugActionKeys.c:94` |
| 10 | Key dispatch | automatic | `scancode == 0x2f && building` | Waiting for key | Key V opens the Kanone (cannon) interface for the selected building. |  | `d2_RunKanoneUI` | `gm_DispatchDebugActionKeys.c:102` |
| 11 | Key dispatch | automatic |  | Waiting for key | Other keys, or a key whose selection is missing, do nothing. |  |  | `gm_DispatchDebugActionKeys.c:106` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `key` | gm_DispatchDebugActionKeys() | gm_DispatchDebugMode passes a key in mode 1. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `scancode` | input | int | 30 | 0..255 | io_LastKeyScancode. |
| `building` | input | bool | 1 |  | d2_SelectedBuilding is set. |
| `related` | input | bool | 1 |  | The id in field +0x60 of the local player's record resolves to a person. |
| `cannon_ok` | input | bool | 1 |  | A building of category 0x0f exists and gm_ComputeCannonShot finds a shot solution. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_DispatchDebugActionKeys` | C source | RELOC | GOLDTL `0x005359c0` | [`gm_DispatchDebugActionKeys.c`](../../../../src/Develop/DieGildeAddOn/game/gm_DispatchDebugActionKeys.c) |

## Notes

- Key letters are the US layout names of the scancodes.
- The three functions behind keys B, C and E are all named after Blutrache (blood feud), but none of them starts one. See ui-d2-blutrache-curse-dialog, ui-d2-show-blutrache-dialog and ui-d2-blutrache-order-dialog.
