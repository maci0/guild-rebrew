# Divorce action

Generated from [`data/ui/ui-d2-divorce-action.json`](../../data/ui/ui-d2-divorce-action.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Orders and intrigue dialogs](map-ui-intrigue.md)

Divorce of a married character. Computer controlled characters decide by two thresholds and divorce without a dialog; a player gets a confirmation dialog and pays a settlement of 8 percent of the wealth to the spouse.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-divorce-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 8 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Divorce action](../../svg/ui/ui-d2-divorce-action.svg)

```mermaid
stateDiagram-v2
    state "Not called" as s0
    state "Player or computer?" as s1
    state "Computer decision" as s2
    state "Confirmation shown" as s3
    state "Returned 0x22" as s4
    state "Returned 0x11" as s5
    state "Returned 0x81" as s6
    state "Returned 2" as s7
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: [!is_player]
    s1 --> s3
    s2 --> s4: [!ai_willing]
    s2 --> s5
    s3 --> s6: click-accept [can_do]
    s3 --> s3: click-accept
    s3 --> s7: click-cancel
    s3 --> s7: right-click
    s4 --> [*]
    s5 --> [*]
    s6 --> [*]
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not called |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Player or computer? |  | choice | Players are asked, computer characters decide by rule. |  |
| Computer decision |  | choice | A computer character checks whether it wants and can afford the divorce. |  |
| Confirmation shown |  | normal | The player sees text 0x1d8f with a title of the character, the cost of 8 action points, the figure s.n - (int)(wealth * -0.04), which is about 12 percent of the wealth (not the 8 percent that is paid), and the spouse's name twice. |  |
| Returned 0x22 |  | final | The computer character does not divorce. |  |
| Returned 0x11 |  | final | The computer character is divorced; the spouse received 8 percent of its wealth. |  |
| Returned 0x81 |  | final | The player is divorced and has paid the settlement. Text 0x1d90 was written before closing. |  |
| Returned 2 |  | final | The player kept the marriage. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not called | open |  | Player or computer? | A married character asks for a divorce. |  |  | `d2_RunDivorceAction.c:56` |
| 1 | Player or computer? | automatic | `!is_player` | Computer decision | The character is computer controlled. |  |  | `d2_RunDivorceAction.c:56` |
| 2 | Player or computer? | automatic |  | Confirmation shown | The character is a player, so the confirmation dialog opens. |  | `gm_CalcPersonWealth` `gm_LookupEntityRecordById` `d2_LoadForm` | `d2_RunDivorceAction.c:81` |
| 3 | Computer decision | automatic | `!ai_willing` | Returned 0x22 | Too few action points (+0x194) or too little cash. | `ret = 0x22` |  | `d2_RunDivorceAction.c:57` |
| 4 | Computer decision | automatic |  | Returned 0x11 | The spouse links of both partners are cleared, 8 points are deducted and the settlement is paid. | `ret = 0x11` | `cm_RequestModifyHealth` `cm_RequestChangeAttribute` `cm_RequestMoveCredits` `cm_StepCommandQueue` | `d2_RunDivorceAction.c:66` |
| 5 | Confirmation shown | click-accept | `can_do` | Returned 0x81 | The player confirms. 8 points are deducted (not awaited), then the spouse links of both partners are cleared and 8 percent of the wealth goes to the spouse; these three requests are each awaited before the next one is sent. | `ret = 0x81` | `d2_CheckActionBlocker` `gm_CheckEntityStock` `cm_RequestModifyHealth` `cm_BeginPacketFieldDelta` `cm_AppendCommandSyncField` `cm_SendSetAttribute` `cm_RequestMoveCredits` `cm_GetCommandStatus` `cm_StepCommandQueue` | `d2_RunDivorceAction.c:106` |
| 6 | Confirmation shown | click-accept |  | Confirmation shown | The player lacks the action points or the money, so nothing happens and the dialog stays. |  |  | `d2_RunDivorceAction.c:103` |
| 7 | Confirmation shown | click-cancel |  | Returned 2 | The player presses the cancel button. | `ret = 2` |  | `d2_RunDivorceAction.c:134` |
| 8 | Confirmation shown | right-click |  | Returned 2 | The player right clicks, which dismisses the dialog. | `ret = 2` |  | `d2_RunDivorceAction.c:140` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunDivorceAction(p) | The game calls this function. |
| `click-accept` | Accept (action 2) | The player presses the accept button. d2_DialogButtonAction is 2 (0 in the GOLD build). |
| `click-cancel` | Cancel (action 1) | The player presses the cancel button. d2_DialogButtonAction is 1. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_player` | input | bool | 1 |  | Entity state is 6 or 7 (player or remote player). |
| `ai_willing` | input | bool | 1 |  | Non player path: the action points (+0x194) are at least 8 and cash is at least 12 percent of the wealth. |
| `can_do` | input | bool | 1 |  | d2_CheckActionBlocker(p, 8) passes and gm_CheckEntityStock covers the settlement. |
| `ret` | output | int | 0 | 2 = cancelled, 17 = 0x11 done without dialog, 34 = 0x22 refused, 129 = 0x81 done by player | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunDivorceAction` | C source | RELOC | GOLDTL `0x005d52d0` | [`d2_RunDivorceAction.c`](../../../../src/Develop/Units/d2.v1/d2_RunDivorceAction.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The scan listed this file for a state write; the write is the local return mode (s.mode), not persistent state.
- Field +0x194 holds the action points; d2_CheckActionBlocker compares the same field with the cost.
- GOLD uses accept action 0 through DIVORCE_ACCEPT. Loop flags 0x657c7.
