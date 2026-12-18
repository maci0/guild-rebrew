# Selected people, selection box and move orders

Generated from [`data/app/app-sv-person-selection.json`](../../data/app/app-sv-person-selection.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md) / [Frame loop body (main_RunFrameLoop)](app-frame-loop.md)

Keeps the set of selected characters inside a building (selected flag per entity slot, sv_SelectedPersonCount) and turns clicks into orders for them: walk to a floor point, use a gate, or redirect a Streife (patrol). A left drag pulls a selection box. A right click clears the selection. The count is rebuilt from the slot flags every frame.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-sv-person-selection)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 14 |  |

Reviewed: a second reader compared every transition with the code.

![Selected people, selection box and move orders](../../svg/app/app-sv-person-selection.svg)

```mermaid
stateDiagram-v2
    state "Nobody selected" as s0
    state "People selected" as s1
    state "Selection box open" as s2
    state "Recount" as s3
    [*] --> s0
    s0 --> s1: select-click
    s1 --> s1: select-click
    s0 --> s2: drag-start [own_building && !right_held]
    s1 --> s2: drag-start [own_building && !right_held]
    s2 --> s3: drag-end
    s1 --> s1: ground-click [inside]
    s1 --> s0: gate-click
    s1 --> s1: patrol-click
    s1 --> s0: right-click
    s0 --> s0: right-click
    s0 --> s3: recount
    s1 --> s3: recount
    s3 --> s1: [hits ＞ 0]
    s3 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Nobody selected | `0` | initial | No character is selected. Clicks on the floor do nothing. |  |
| People selected |  | normal | One or more of the player's people are selected. They are tinted in the scene and their action counters are shown. |  |
| Selection box open |  | normal | The player holds the left button and drags a rectangle; characters inside it are being collected. |  |
| Recount |  | choice | The selected flags of all 0x300 entity slots are counted again and the grey tint of each character is brought in line with its flag. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Nobody selected | select-click |  | People selected | The player clicked one of his people, who is now selected. Done by sv_HandleObjects. | `count = 1` | `sv_ClearObjectSelection` `d3snd_PlayObjectClickSound` | `0x005308ee` |
| 1 | People selected | select-click |  | People selected | Clicking another person replaces the selection. | `count = 1` | `sv_ClearObjectSelection` `d3snd_PlayObjectClickSound` | `0x005308ee` |
| 2 | Nobody selected | drag-start | `own_building && !right_held` | Selection box open | The player starts to drag a box in an own building. |  | `d3_BeginSelectionBox` | `0x005316c9` |
| 3 | People selected | drag-start | `own_building && !right_held` | Selection box open | A new box is started; what it catches replaces the selection. |  | `d3_BeginSelectionBox` | `0x005316c9` |
| 4 | Selection box open | drag-end |  | Recount | The button is released: a sound plays, the box disappears and the people it marked are counted. |  | `d3snd_PlaySelectedObjectClickSound` `d3_ClearSelectionBox` | `0x00531672` |
| 5 | People selected | ground-click | `inside` | People selected | Each selected, controllable person is told to walk. The first search starts at the clicked cell and tries nearby offsets. The offset counter advances across all people in this click. At eight or more tries the code falls back to the clicked cell. It stops the person’s running action and script before sending the walk order. | `orders += count` | `d3sm_RaycastScreenPoint` `he_AssignActionSlot` `evt_RequestScriptExit` `cm_RequestWalkOnPath` | `0x005318f7` |
| 6 | People selected | gate-click |  | Nobody selected | The people of the current scene are sent through the clicked gate or out of the building, and the selection is dropped. | `orders += count`<br>`count = 0` | `cm_SendCancelCharacterActions` `he_AssignActionSlot` `init_EnsureObjektSceneContext` `init_AllocateGebaeudeSceneSlot` `cm_RequestUseGate` `sv_ClearObjectSelection` | `0x00531a23` |
| 7 | People selected | patrol-click |  | People selected | The click recorded a building as target (global 0x7e4318). he_RedirectStreifeSelection sends the selected Streife (patrol) there; what else that function does is outside this slice. |  | `he_RedirectStreifeSelection` | `0x00531a58` |
| 8 | People selected | right-click |  | Nobody selected | A right click deselects everybody. | `count = 0` | `sv_ClearObjectSelection` | `0x00531b64` |
| 9 | Nobody selected | right-click |  | Nobody selected | The player right-clicked although nobody was selected, so nothing changes. |  |  | `0x00531b53` |
| 10 | Nobody selected | recount |  | Recount | The count is rebuilt from the slot flags, which other code may have changed. |  | `ResetDisplayCounters` `d3_SetObjectGreyTint` `d2_AddDisplayCounter` | `0x00531a5d` |
| 11 | People selected | recount |  | Recount | The count is rebuilt from the slot flags; the first selected slot becomes d2_SelectedPerson. |  | `ResetDisplayCounters` `d3_SetObjectGreyTint` `d2_AddDisplayCounter` | `0x00531a5d` |
| 12 | Recount | automatic | `hits > 0` | People selected | Some people are selected. | `count = hits` |  | `0x00531af6` |
| 13 | Recount | automatic |  | Nobody selected | Nobody is selected. | `count = 0` |  | `0x00531a5d` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `select-click` | Click on a controllable character | The player left-clicks one of the own characters in the scene. |
| `drag-start` | Left drag latch set | The player holds the left button and moves the mouse far enough for the drag latch to set. |
| `drag-end` | Left drag latch cleared | The player releases the left button after dragging a selection box. |
| `ground-click` | Left click on the floor | The player left-clicks the floor of the interior while people are selected. |
| `gate-click` | Left click on a gate or exit | The player left-clicks a gate, door or exit of the interior while people are selected. |
| `patrol-click` | Click on a building while people are selected | The player left-clicks a building while people are selected. |
| `right-click` | io_RightButtonReleased | The player releases the right mouse button. |
| `recount` | End of frame recount | The end of the per-frame update, where the selected flags are counted again. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hits` | input | int | 1 | 0..32 | Number of entity slots whose selected flag is set when the frame recounts. |
| `own_building` | input | bool | 1 |  | The player is inside a building owned by the local player (owner word at +0x27), the Windows cursor mode is on and no window is under the mouse. |
| `right_held` | input | bool | 0 |  | io_RightButtonHeld. |
| `inside` | input | bool | 1 |  | The player is inside or visiting a building, its scene has a walk map and no window is under the mouse. |
| `count` | output | int | 0 |  | sv_SelectedPersonCount. |
| `orders` | output | int | 0 |  | Walk or gate orders sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `sv_UpdateObjectSelection` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00531620` | [`sv_UpdateObjectSelection.c`](../../../../src/Develop/DieGildeAddOn/game/sv_UpdateObjectSelection.c) |
| `sv_HandleObjects` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005305d0` | [`sv_HandleObjects.c`](../../../../src/Develop/DieGildeAddOn/game/sv_HandleObjects.c) |
| `sv_ClearObjectSelection` | C source | EXACT | GOLDTL `0x005305a0` | [`sv_ClearObjectSelection.c`](../../../../src/Develop/DieGildeAddOn/game/sv_ClearObjectSelection.c) |

## Findings

Native code differs from the recovered C source here.

- sv_UpdateObjectSelection.c:158 resets the floor-walk offset counter inside the entity loop. GoldTL initializes it before the loop at 0x0053173e, advances it at 0x0053186c and branches back to 0x00531746 from 0x0053191d, carrying the count across people.

## Notes

- Read from the GoldTL bytes at 0x531620 (sv_UpdateObjectSelection) and 0x5305d0 (sv_HandleObjects).
- The left drag latch is state index 5 of the mouse state (symbol io_LeftButtonDoubleClicked); see app-io-mouse-left-click.
- With addresses masked, GoldDETL 0x519fa0 and Gold 0x52bef0 are instruction for instruction equal to GoldTL 0x531620; only the call targets carry other names in the Gold symbol set (d3_ResetSelectionBox, d3_PickSupermapCell) and the library routines sit at other addresses.
- Which characters a selection box marks is decided in d3_UpdateCharacterBoxSelection and d3_UpdateSelectionBoxCharacters, called from main_RunFrameLoop, outside this slice.
- The gate order loop walks the 32 entries of ch_ContextCharacters and uses each entry with byte +0x188 set, not only entities whose slot flag is selected.
- A display counter is added for a selected person only while its action record matches its owner (+0x2c) and the player is inside a building or has a building other than type 0x120 selected.
