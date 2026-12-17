# Scene click handling (sv_HandleObjects)

Generated from [`data/app/app-sv-click-target.json`](../../data/app/app-sv-click-target.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md) / [Frame loop body (main_RunFrameLoop)](app-frame-loop.md)

Runs once per frame when the loop allows clicks (flag 0x10). A left click inside the 3D view on the hovered object is turned into one of several reactions: fly the camera to a spot, select a character, focus a building or an item, or drop the selection. The same path is taken without a click when the player has just entered a building and its entrance object must be activated.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-sv-click-target)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 8 | 16 |  |

Reviewed: a second reader compared every transition with the code.

![Scene click handling (sv_HandleObjects)](../../svg/app/app-sv-click-target.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "No click this frame" as s0
    state "Camera flies to the spot" as s1
    state "Character selected" as s2
    state "Character clicked, not selected" as s3
    state "Gebaeude focused" as s4
    state "Objekt focused" as s5
    state "Door or gate clicked" as s6
    state "Selection reset" as s7
    [*] --> s0
    s0 --> s0: frame [!clicked && !enter_pending]
    s0 --> s7: frame [target == 0 && !guard_flag]
    s0 --> s0: frame [target == 0]
    s0 --> s1: frame [target == 1]
    s0 --> s2: frame [target == 2 && controllable]
    s0 --> s3: frame [target == 2]
    s0 --> s4: frame [target == 3]
    s0 --> s5: frame [target == 4]
    s0 --> s6: frame [target == 5]
    s1 --> s0: done
    s2 --> s0: done
    s3 --> s0: done
    s4 --> s0: done
    s5 --> s0: done
    s6 --> s0: done
    s7 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No click this frame |  | initial | The per-frame click results (sv_ClickedObjekt, sv_SelectedObjekt, sv_ActiveSceneCharacter, sv_SelectedInteriorItem, he_StreifeTargetGroup) are zeroed at the start of every call. |  |
| Camera flies to the spot |  | normal | The clicked object has flag 0x40 at +0x214 and is not a door, class 6 item or gate. The camera animates to it and the object's script callback at +0x108 is called with code 2. |  |
| Character selected |  | normal | The player picked one of the controllable people. It becomes d2_SelectedPerson, gets its selected flag and a click sound is played. |  |
| Character clicked, not selected |  | normal | The person is not the player's to command. The click is still recorded as the active scene character for other code, and the selection is cleared. |  |
| Gebaeude focused |  | normal | The clicked building becomes d2_SelectedBuilding and the camera focus object. |  |
| Objekt focused |  | normal | The clicked item becomes d2_SelectedItem and the focus object. An item of prototype class 0x1d clears the person selection. |  |
| Door or gate clicked |  | normal | The click is recorded for sv_UpdateObjectSelection, which sends the selected people through the gate. |  |
| Selection reset |  | normal | The player clicked into empty space, so the current selection is dropped. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No click this frame | frame | `!clicked && !enter_pending` | No click this frame | No usable click: nothing happens this frame. |  |  | `0x00530797` |
| 1 | No click this frame | frame | `target == 0 && !guard_flag` | Selection reset | A click on nothing deselects everything. | `selected_persons = 0` | `sv_ResetSelectionState` | `0x005309ed` |
| 2 | No click this frame | frame | `target == 0` | No click this frame | A click on nothing while the selection guard is set is ignored. |  |  | `0x005309e1` |
| 3 | No click this frame | frame | `target == 1` | Camera flies to the spot | The player clicked a place the camera can travel to. |  | `d3_AnimateCameraToNode` | `0x00530840` |
| 4 | No click this frame | frame | `target == 2 && controllable` | Character selected | The old selection is cleared and this person alone is selected. | `selected_persons = 1` | `gm_GetEntityUiFlags` `sv_ClearObjectSelection` `d3snd_PlayObjectClickSound` | `0x005308ee` |
| 5 | No click this frame | frame | `target == 2` | Character clicked, not selected | A person the player cannot command was clicked; the old selection is cleared. Both character branches run only when byte +8 of the character slot is nonzero; a character with byte +8 equal to 0 leaves the selection unchanged (0x005308a6). | `selected_persons = 0` | `gm_GetEntityUiFlags` `sv_ClearObjectSelection` | `0x005308ca` |
| 6 | No click this frame | frame | `target == 3` | Gebaeude focused | The player clicked a building, which becomes the selected building. |  |  | `0x00530992` |
| 7 | No click this frame | frame | `target == 4` | Objekt focused | The player clicked an item, which becomes the selected item. |  | `sv_ClearObjectSelection` | `0x005309a7` |
| 8 | No click this frame | frame | `target == 5` | Door or gate clicked | The player clicked a door or gate. |  |  | `0x00530820` |
| 9 | Camera flies to the spot | done |  | No click this frame | The click is consumed; the flight continues over the next frames. d2_CameraUiFrameLoopDepth remembers the loop depth at the click. |  |  | `0x00530893` |
| 10 | Character selected | done |  | No click this frame | The selection stays until it is changed or cleared. |  |  | `0x00530960` |
| 11 | Character clicked, not selected | done |  | No click this frame | The click is handled and nobody is selected any more. |  |  | `0x00530960` |
| 12 | Gebaeude focused | done |  | No click this frame | The focus stays on the building. |  |  | `0x005309a1` |
| 13 | Objekt focused | done |  | No click this frame | The focus stays on the item. |  |  | `0x005309b7` |
| 14 | Door or gate clicked | done |  | No click this frame | The click on the door is stored for the next step: sv_UpdateObjectSelection acts on it later in the same frame. |  |  | `0x0053082b` |
| 15 | Selection reset | done |  | No click this frame | The selection is dropped and nothing is selected. |  |  | `0x005309ed` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | sv_HandleObjects() | The frame loop calls the click handler once per frame when scene clicks are allowed. |
| `done` | Reaction finished | The reaction to the click is finished within the same call. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `clicked` | input | bool | 1 |  | io_LeftButtonClicked, no camera animation running, cursor inside the viewport, no window or scene dialog under it. |
| `enter_pending` | input | bool | 0 |  | d2_InsideBuildingActive (0x7e2700) is set and the entered building's entrance object was found in the scene. |
| `target` | input | int | 2 | 0 = nothing, 1 = camera spot, 2 = character, 3 = Gebaeude, 4 = Objekt, 5 = door or gate | What sv_UpdateSceneHover found. |
| `controllable` | input | bool | 1 |  | gm_GetEntityUiFlags bit 0x800 for the character, and it is not a role 0x1c assistant with bit 0 of +0x1b4 set (idling) (see character-script-flag). |
| `guard_flag` | input | bool | 0 |  | sv_SelectionGuardFlag (0x7746f4). |
| `selected_persons` | output | int | 0 |  | sv_SelectedPersonCount (0x7746f0). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `sv_HandleObjects` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005305d0` | [`sv_HandleObjects.c`](../../../../src/Develop/DieGildeAddOn/game/sv_HandleObjects.c) |
| `sv_ClearObjectSelection` | C source | EXACT | GOLDTL `0x005305a0` | [`sv_ClearObjectSelection.c`](../../../../src/Develop/DieGildeAddOn/game/sv_ClearObjectSelection.c) |

## Notes

- Read from the GoldTL bytes at 0x5305d0 (SIZE_MISMATCH in all three client editions). The native control flow agrees with the C source.
- One click can combine several reactions in the code (for example camera flight plus building focus); the dispatcher shows the main one per target.
- sv_ClearObjectSelection clears d2_SelectedPerson, the selected flag of all 0x300 entity slots and sv_SelectedPersonCount.
- The purpose of sv_SelectionGuardFlag is not visible in this function.
- Every handled click on a scene object stores the hovered Gebaeude and the hovered Objekt (either may be null) into the two selection globals at 0x7e2aa0 and 0x7e2a9c, so clicking something else drops the previous building or item selection.
- With addresses masked, GoldDETL 0x518f50 is instruction for instruction equal to GoldTL. Gold 0x52aea0 is equal except for the flag test of the camera flight: Gold tests bit 1 of +0x211 (0x0052b0fb) where GoldTL tests bit 0x40 of +0x214 (0x0053082b).
- The building-entry path (d2_InsideBuildingActive with d2_EnteredBuildingEntity, d2_EnteredBuildingObjekt and its name) looks up the entrance object by name with d3_FindSceneObject(0, 0x60, 0, name) and clears the flag.
