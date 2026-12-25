# Tech tree (building upgrade) dialog

Generated from [`data/ui/ui-d2-tech-tree-dialog.json`](../../data/ui/ui-d2-tech-tree-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Dependency diagram of the upgrades of a building. Clicking a node that is not built yet offers to buy it for money or, when the prototype byte +0x40 is set, for action points. Clicking a built node may enter that object. After a purchase the loop waits for the command status.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-tech-tree-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 12 | 23 |  |

Reviewed: a second reader compared every transition with the code.

![Tech tree (building upgrade) dialog](../../svg/ui/ui-d2-tech-tree-dialog.svg)

```mermaid
stateDiagram-v2
    state "Entry checks" as s0
    state "Returned without a form" as s1
    state "Message txt_TextEntries[0x1e]∶ diagram could not be opened" as s2
    state "Diagram techtree\TechTree open" as s3
    state "In d2_ShowTechTreeEffects" as s4
    state "Node clicked" as s5
    state "Yes/no box∶ buy for money" as s6
    state "Yes/no box∶ buy for action points" as s7
    state "Message 0x74∶ not enough action points" as s8
    state "Waiting for command status" as s9
    state "In d2_EnterBuildingObjekt" as s10
    state "Diagram closed" as s11
    [*] --> s0
    s0 --> s1: call [visited && !tutFlag]
    s0 --> s1: call [!haveRoot]
    s0 --> s2: call [!diagramOk]
    s2 --> s1: answer
    s0 --> s3: call
    s3 --> s11: rmb
    s3 --> s4: btn-effects
    s4 --> s3: returned
    s3 --> s5: node [tutEvent]
    s5 --> s10: [built && canEnter]
    s5 --> s3: [built]
    s5 --> s7: [apCost != 0]
    s5 --> s6: [fundsOk]
    s5 --> s3
    s10 --> s3: returned
    s6 --> s9: answer [yes]
    s6 --> s3: answer [!yes]
    s7 --> s3: answer [!yes]
    s7 --> s8: answer [apCost ＞ points]
    s7 --> s9: answer
    s8 --> s3: answer
    s9 --> s9: wait-frame [!acked]
    s9 --> s3: wait-frame [acked]
    s1 --> [*]
    s11 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Entry checks |  | initial | The player opens the upgrade tree of a building. |  |
| Returned without a form |  | final | The upgrade tree cannot be shown for this building. |  |
| Message txt_TextEntries[0x1e]: diagram could not be opened |  | normal | The player is told that the upgrade tree could not be opened. |  |
| Diagram techtree\TechTree open |  | normal | Loop flags 0x657c7. d2_UpdateDependencyDiagram runs at the end of every frame. |  |
| In d2_ShowTechTreeEffects |  | normal | The player reads the list of what the upgrades do. |  |
| Node clicked |  | choice | The player clicked an upgrade in the tree and the game decides what that click means. |  |
| Yes/no box: buy for money |  | normal | Text 0x1a for a private building, 0x1c for a city building. Price is eval_ObjektPreis2Credits(type, 100) * (difficulty * 0.25 + 0.5). |  |
| Yes/no box: buy for action points |  | normal | The player is asked whether to buy the upgrade for action points. |  |
| Message 0x74: not enough action points |  | normal | The player is told how many action points are missing for this upgrade. |  |
| Waiting for command status |  | normal | Runs main_RunFrameLoop(0, 0x657c7) until cm_GetCommandStatus is nonzero; skipped when the send returned -1. |  |
| In d2_EnterBuildingObjekt |  | normal | The player clicked an upgrade that is already built and visits that object. d2_EnterBuildingObjekt is called with the object name "ob_" plus the upper case prototype name. |  |
| Diagram closed |  | final | d2_CloseDependencyDiagram, d2_HudTreasuryCitySlot = 0 and, for the visited building, tutorial input 0x11 with phase 1. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Entry checks | call | `visited && !tutFlag` | Returned without a form | The tutorial does not allow upgrades yet. |  | `d2_TutorialAllowsFlag` | `0x0059aa2d` |
| 1 | Entry checks | call | `!haveRoot` | Returned without a form | The building has no upgrade root object. |  | `d2_DispatchTutorialInput` `gm_QueryEntities` | `0x0059aa98` |
| 2 | Entry checks | call | `!diagramOk` | Message txt_TextEntries[0x1e]: diagram could not be opened | The diagram form could not be created. |  | `d2_OpenDependencyDiagram` `d2_ShowModalMessageBox` | `0x0059aace` |
| 3 | Message txt_TextEntries[0x1e]: diagram could not be opened | answer |  | Returned without a form | The player closes the error message. |  |  | `0x0059aace` |
| 4 | Entry checks | call |  | Diagram techtree\TechTree open | The upgrade tree is drawn with the upgrades the building already has. |  | `d2_DispatchTutorialInput` `d2_OpenDependencyDiagram` `gm_CollectGebaeudeUpgrades` | `0x0059ab14` |
| 5 | Diagram techtree\TechTree open | rmb |  | Diagram closed | The player right clicks to close the upgrade tree. |  | `d2_CloseDependencyDiagram` | `0x0059ab2f` |
| 6 | Diagram techtree\TechTree open | btn-effects |  | In d2_ShowTechTreeEffects | The player asks for the description of the upgrade effects. |  | `d2_ShowTechTreeEffects` | `0x0059ab52` |
| 7 | In d2_ShowTechTreeEffects | returned |  | Diagram techtree\TechTree open | The player has closed the list of effects and sees the upgrade diagram again. |  |  | `0x0059ab52` |
| 8 | Diagram techtree\TechTree open | node | `tutEvent` | Node clicked | The player clicks an upgrade and the tutorial allows the click. |  | `d2_DispatchTutorialEvent` `gm_QueryEntities` | `0x0059abc9` |
| 9 | Node clicked | automatic | `built && canEnter` | In d2_EnterBuildingObjekt | The upgrade is already built and is an object one can step up to, so the camera goes to that object. |  | `d2_EnterBuildingObjekt` | `0x0059afe1` |
| 10 | Node clicked | automatic | `built` | Diagram techtree\TechTree open | The upgrade is already built; nothing more to do. |  |  | `0x0059ac0f` |
| 11 | Node clicked | automatic | `apCost != 0` | Yes/no box: buy for action points | The upgrade is paid in action points. | `textId = 0x1b` | `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `0x0059aec3` |
| 12 | Node clicked | automatic | `fundsOk` | Yes/no box: buy for money | The upgrade is paid in money and the payer has enough. | `textId = cityOwned ? 0x1c : 0x1a` | `eval_ObjektPreis2Credits` `gm_CheckEntityStock` `d2_CheckFundsAndNotify` `d2_ShowModalMessageBox` | `0x0059ade8` |
| 13 | Node clicked | automatic |  | Diagram techtree\TechTree open | Funds check failed: the text is formatted but no box is shown. |  | `io_FormatTextBuffer` | `0x0059adce` |
| 14 | In d2_EnterBuildingObjekt | returned |  | Diagram techtree\TechTree open | The player has left the object and sees the upgrade diagram again. |  |  | `0x0059afe1` |
| 15 | Yes/no box: buy for money | answer | `yes` | Waiting for command status | A private building pays the owner record through cm_RequestMoveCredits and adds the amount to the player table entry +0x40; a city building pays from its treasury. Command type is 0x0c when the prototype kind byte is 6, else 2. | `bought++` | `d2_DispatchTutorialInput` `cm_SendLogAction` `cm_RequestMoveCredits` `cm_RequestTransferCurrencyNoKill` `cm_SendCopyEntityData` `cm_SendTraceEnd` | `0x0059ae96` |
| 16 | Yes/no box: buy for money | answer | `!yes` | Diagram techtree\TechTree open | The player decides against the purchase. |  |  | `0x0059ade8` |
| 17 | Yes/no box: buy for action points | answer | `!yes` | Diagram techtree\TechTree open | The player decides against the purchase. |  |  | `0x0059aed2` |
| 18 | Yes/no box: buy for action points | answer | `apCost > points` | Message 0x74: not enough action points | The player agreed but lacks the action points. | `textId = 0x74` | `d2_ShowModalMessageBox` | `0x0059af08` |
| 19 | Yes/no box: buy for action points | answer |  | Waiting for command status | The player agreed; the action points are spent and the upgrade order is sent. | `bought++`<br>`points -= apCost` | `cm_SendLogAction` `cm_RequestModifyHealth` `cm_SendCopyEntityData` `cm_SendTraceEnd` | `0x0059af30` |
| 20 | Message 0x74: not enough action points | answer |  | Diagram techtree\TechTree open | The player closes the notice. |  |  | `0x0059af08` |
| 21 | Waiting for command status | wait-frame | `!acked` | Waiting for command status | The server has not confirmed the command yet, so the dialog keeps waiting. |  | `main_RunFrameLoop` | `0x0059af64` |
| 22 | Waiting for command status | wait-frame | `acked` | Diagram techtree\TechTree open | The server confirmed the upgrade and the tree is redrawn. |  | `d2_UpdateDependencyDiagram` | `0x0059af4e` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Dialog function called | The function is called. |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |
| `btn-effects` | Effects entry (text 0x17e2) clicked | The player clicks the line that explains the upgrade effects. |
| `node` | Diagram node clicked | d2_DialogButtonAction in 0xdf to 0x3bb and the current element is a diagram node. The upgrade type is the action minus 0xdf. |
| `answer` | Message box answered | The player answers or closes a message box. |
| `wait-frame` | Frame while waiting for the command | One frame drawn while the dialog waits for the server to answer the command. |
| `returned` | Nested screen returns | A nested view has closed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `visited` | input | bool | 0 |  | The building is d2_VisitedBuilding (tutorial tracking applies). |
| `tutFlag` | input | bool | 1 |  | d2_TutorialAllowsFlag(0x200) != 0. |
| `haveRoot` | input | bool | 1 |  | gm_QueryEntities found the root object (type a1, or fallback class 4 type 2). |
| `diagramOk` | input | bool | 1 |  | d2_OpenDependencyDiagram returned a form index >= 0. |
| `tutEvent` | input | bool | 1 |  | d2_DispatchTutorialEvent(0x2b, building, 0, node) != 0. |
| `built` | input | bool | 0 |  | The clicked upgrade already exists in the building. |
| `apCost` | input | int | 0 | 0..20 | Prototype byte +0x40 of the upgrade: action point price, 0 for a money price. |
| `points` | input | int | 10 | 0..30 | Action points of the local player (+0x194). |
| `cityOwned` | input | bool | 0 |  | Building owner slot equals the city entity slot (public building, paid from the treasury). |
| `fundsOk` | input | bool | 1 |  | gm_CheckEntityStock for the player or d2_CheckFundsAndNotify for the treasury. |
| `yes` | input | bool | 1 |  | The yes/no message box returned nonzero. |
| `acked` | input | bool | 1 |  | cm_GetCommandStatus(handle) != 0. |
| `canEnter` | input | bool | 0 |  | A root object exists and d2_InteriorBuilding is set (the native test also contains a comparison that is always false). |
| `textId` | output | int | 0 |  | Text id of the last message box. |
| `bought` | output | int | 0 |  | Number of upgrade commands sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunTechTreeDialog` | native disassembly | RELOC | GOLDTL `0x0059aa10` | [`d2_RunTechTreeDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunTechTreeDialog.c) |

## Notes

- Transitions were read from the GOLDTL native code; the C body in the repository agrees with the native control flow where it was compared.
- A node click refused by the tutorial (event 0x2b returns 0) skips the diagram update of that frame.
- The log markers around a purchase use the string "upgrade".
- For the visited building, tutorial input 0x11 with phase 0 is sent at 0x0059aa4a before the root query. The exits for a missing root object (0x0059aaa6) and a failed diagram (0x0059aade) return without the phase 1 input and without clearing d2_HudTreasuryCitySlot.
- GOLD (0x00591cd0) and GOLDDETL (0x0057fd30) were compared instruction by instruction with GOLDTL: all three listings have the same instructions apart from absolute addresses, so the machine holds for every edition.
