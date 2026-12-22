# Angriff (attack) order dialog of the robber camp

Generated from [`data/ui/ui-d2-taschendiebstahl-dialog.json`](../../data/ui/ui-d2-taschendiebstahl-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Asks whether the selected robbers should attack the target building. Confirming either joins an existing attack (action 0x49, HE_ANGRIFF) on that target or sends a new command 0x49 with up to 6 selected characters. The functions and the form file locations\diebesgilde\taschendiebstahl are named after Taschendiebstahl (pickpocketing), but the order sent is kind 0x49, HE_ANGRIFF; pickpocketing is kind 0x61.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-taschendiebstahl-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Angriff (attack) order dialog of the robber camp](../../svg/ui/ui-d2-taschendiebstahl-dialog.svg)

```mermaid
stateDiagram-v2
    state "Form open (text 0x19ee)" as s0
    state "Message∶ text entry 6729, nobody selected" as s1
    state "Message 0x19ef∶ only 6 are sent" as s2
    state "Form destroyed" as s3
    [*] --> s0
    s0 --> s3: rmb
    s0 --> s3: pick-yes [existing]
    s0 --> s1: pick-yes [selected == 0]
    s0 --> s2: pick-yes [selected ＞ 6]
    s0 --> s3: pick-yes
    s0 --> s3: pick-no
    s1 --> s0: ok
    s2 --> s3: ok
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Form open (text 0x19ee) |  | initial | The player is asked whether the selected men should attack the named target (text 0x19ee with the building owner and the target). Loop flags 0x677c7. |  |
| Message: text entry 6729, nobody selected |  | normal | The player is told that no men are selected to send out. |  |
| Message 0x19ef: only 6 are sent |  | normal | The player is told that only six men can go on one attack; the rest stay behind. |  |
| Form destroyed |  | final | The attack order dialog is gone and the player is back in the game. main_RunFrameLoop returned 0 after d2_DialogCloseRequested was set; d2_DestroyForm ran. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Form open (text 0x19ee) | rmb |  | Form destroyed | The player right clicks to back out. The dialog closes and nothing is sent or changed. | `closeCode = 1` | `d2_DestroyForm` | `d2_RunTaschendiebstahlDialog.c:88` |
| 1 | Form open (text 0x19ee) | pick-yes | `existing` | Form destroyed | An attack on this target is already running, so the selected men join it. | `joined = 1`<br>`result = 1`<br>`closeCode = 2` | `he_StartHandlungSearch` `he_fn_Handlung` `he_AssignActionSlot` `d2_DestroyForm` | `d2_RunTaschendiebstahlDialog.c:154` |
| 2 | Form open (text 0x19ee) | pick-yes | `selected == 0` | Message: text entry 6729, nobody selected | The player confirmed without having anyone selected. |  | `he_StartHandlungSearch` `he_fn_Handlung` `d2_ShowModalMessageBox` | `d2_RunTaschendiebstahlDialog.c:132` |
| 3 | Form open (text 0x19ee) | pick-yes | `selected > 6` | Message 0x19ef: only 6 are sent | More than six men were selected; the first six are sent and the player is told about the limit. | `sent = 1`<br>`result = 1`<br>`closeCode = 2` | `he_StartHandlungSearch` `he_fn_Handlung` `cm_SendCopyEntityData` `d3snd_PlayWorkerOrderVoice` `d2_ShowModalMessageBox` | `d2_RunTaschendiebstahlDialog.c:147` |
| 4 | Form open (text 0x19ee) | pick-yes |  | Form destroyed | The selected men are sent to attack the target and acknowledge the order. | `sent = 1`<br>`result = 1`<br>`closeCode = 2` | `he_StartHandlungSearch` `he_fn_Handlung` `cm_SendCopyEntityData` `d3snd_PlayWorkerOrderVoice` `d2_DestroyForm` | `d2_RunTaschendiebstahlDialog.c:135` |
| 5 | Form open (text 0x19ee) | pick-no |  | Form destroyed | The player declines. The dialog closes without doing anything. | `closeCode = 1` | `d2_DestroyForm` | `d2_RunTaschendiebstahlDialog.c:165` |
| 6 | Message: text entry 6729, nobody selected | ok |  | Form open (text 0x19ee) | The form stays open; no close is requested. |  |  | `d2_RunTaschendiebstahlDialog.c:132` |
| 7 | Message 0x19ef: only 6 are sent | ok |  | Form destroyed | The player closes the notice and the order dialog disappears. |  | `d2_DestroyForm` | `d2_RunTaschendiebstahlDialog.c:150` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |
| `pick-yes` | First list entry clicked | The player clicks the first answer in the text list, the one that agrees. |
| `pick-no` | Second list entry clicked | The player clicks the second answer in the text list, the one that declines. |
| `ok` | Message box dismissed | The player acknowledges the message box. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `existing` | input | bool | 0 |  | he_StartHandlungSearch found an action 0x49 of this building whose field +0xac is the target id. |
| `selected` | input | int | 1 | 0..32 | Entries of ch_ContextCharacters that are non null with field +0x188 set. |
| `sent` | output | bool | 0 |  | A new command 0x49 was sent. |
| `joined` | output | bool | 0 |  | Selected characters were assigned to the existing action. |
| `closeCode` | output | int | 0 |  | Value written to d2_DialogCloseRequested. |
| `result` | output | int | 0 |  | Value returned to the caller. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunTaschendiebstahlDialog` | C source | RELOC | GOLDTL `0x0059d060` | [`d2_RunTaschendiebstahlDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunTaschendiebstahlDialog.c) |

## Notes

- The command record carries the building owner id, the building id, the target id and eight id slots preset to -1; only the first six can be filled.
