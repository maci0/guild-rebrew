# Straftat (crime) accusation dialog

Generated from [`data/ui/ui-d2-straftat-accuse-dialog.json`](../../data/ui/ui-d2-straftat-accuse-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Lets the local player accuse another person of a known crime. Five entry checks can reject the call. In the open form the first list entry spends 2 action points and rolls a skill duel; the second entry cancels.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-straftat-accuse-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Straftat (crime) accusation dialog](../../svg/ui/ui-d2-straftat-accuse-dialog.svg)

```mermaid
stateDiagram-v2
    state "Entry checks" as s0
    state "Returned 0 without a form" as s1
    state "Message 0x409f∶ target already has action 0x88" as s2
    state "Message 0x1756∶ no evidence" as s3
    state "Form misc_perga_rolle open" as s4
    state "Result message box" as s5
    state "Form destroyed" as s6
    [*] --> s0
    s0 --> s1: call [!targetOk || !blockerOk]
    s0 --> s2: call [!targetFree]
    s0 --> s3: call [evidence ≤ 0]
    s0 --> s4: call
    s2 --> s1: ok
    s3 --> s1: ok
    s4 --> s6: rmb
    s4 --> s5: pick-accuse [duelWon]
    s4 --> s5: pick-accuse [!duelWon]
    s4 --> s6: pick-cancel
    s5 --> s6: ok
    s1 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Entry checks |  | initial | The player wants to accuse someone of a crime and the game checks whether that is possible. |  |
| Returned 0 without a form |  | final | The accusation cannot be made and nothing is shown. |  |
| Message 0x409f: target already has action 0x88 |  | normal | The player is told that this person is already being accused or tried. |  |
| Message 0x1756: no evidence |  | normal | The player is told that there is no evidence against this person. |  |
| Form misc_perga_rolle open |  | normal | Text 0x1759 with the evidence count. d2_DrawLawCandidateStatus draws the target. Loop flags 0x677c7. |  |
| Result message box |  | normal | Text 0x175b when the duel was won and command 0x2e was sent, else 0x175c. |  |
| Form destroyed |  | final | The dialog for accusing someone of a Straftat (crime) is gone and the player is back in the game. main_RunFrameLoop returned 0 after d2_DialogCloseRequested was set; d2_DestroyForm ran. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Entry checks | call | `!targetOk \|\| !blockerOk` | Returned 0 without a form | There is no valid target, the target is the player, or the player lacks the 2 action points. | `result = 0` |  | `d2_RunStraftatAccuseDialog:15` |
| 1 | Entry checks | call | `!targetFree` | Message 0x409f: target already has action 0x88 | A court action against the target is already running. | `textId = 0x409f` | `d2_ShowModalMessageBox` | `d2_RunStraftatAccuseDialog:27` |
| 2 | Entry checks | call | `evidence <= 0` | Message 0x1756: no evidence | The player holds no evidence for any crime of this person. | `textId = 0x1756` | `d2_ShowModalMessageBox` | `d2_RunStraftatAccuseDialog:37` |
| 3 | Entry checks | call |  | Form misc_perga_rolle open | d2_CheckActionBlocker is tested a second time at d2_RunStraftatAccuseDialog:42 and returns 0 on failure. |  | `d2_LoadForm` `d2_DrawLawCandidateStatus` | `d2_RunStraftatAccuseDialog:46` |
| 4 | Message 0x409f: target already has action 0x88 | ok |  | Returned 0 without a form | The player closes the notice. | `result = 0` |  | `d2_RunStraftatAccuseDialog:31` |
| 5 | Message 0x1756: no evidence | ok |  | Returned 0 without a form | The player closes the notice. | `result = 0` |  | `d2_RunStraftatAccuseDialog:40` |
| 6 | Form misc_perga_rolle open | rmb |  | Form destroyed | The player right clicks to back out. The dialog closes and nothing is sent or changed. |  | `d2_DestroyForm` | `d2_RunStraftatAccuseDialog:63` |
| 7 | Form misc_perga_rolle open | pick-accuse | `duelWon` | Result message box | Sends command type 0x2e with flag 2 against the target. | `textId = 0x175b`<br>`result = 1` | `cm_RequestModifyHealth` `cm_SendCopyEntityData` `d2_ShowModalMessageBox` | `d2_RunStraftatAccuseDialog:70` |
| 8 | Form misc_perga_rolle open | pick-accuse | `!duelWon` | Result message box | The player accuses but loses the skill duel on skill 4 (gm_CalcSkillDuelScore kind 4, its name is not shown in the code), so no accusation is sent. The action points are spent anyway. | `textId = 0x175c`<br>`result = 1` | `cm_RequestModifyHealth` `d2_ShowModalMessageBox` | `d2_RunStraftatAccuseDialog:81` |
| 9 | Form misc_perga_rolle open | pick-cancel |  | Form destroyed | The player declines. The dialog closes without doing anything. |  | `d2_DestroyForm` | `d2_RunStraftatAccuseDialog:88` |
| 10 | Result message box | ok |  | Form destroyed | The player closes the result message and the scroll disappears. |  | `d2_DestroyForm` | `d2_RunStraftatAccuseDialog:84` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Dialog function called | The function is called. |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |
| `pick-accuse` | First list entry clicked | d2_DialogButtonAction != -1 and d2_CurrentElementId is the first item of window 1. |
| `pick-cancel` | Second list entry clicked | The player clicks the answer that declines. |
| `ok` | Message box dismissed | The player acknowledges the message box. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `targetOk` | input | bool | 1 |  | Record pointer is not null, its slot is not 0xffff and it is not the local player. |
| `blockerOk` | input | bool | 1 |  | d2_CheckActionBlocker(local player, 2) != 0. |
| `targetFree` | input | bool | 1 |  | he_HasNoActiveAction0x88(target, local player) != 0. |
| `evidence` | input | int | 1 | 0..9 | CountMatchingStraftatEntries(target id, local player slot). |
| `duelWon` | input | bool | 1 |  | gm_RandomFloat01() + gm_CalcSkillDuelScore(me, target, 4) >= 1.0. |
| `textId` | output | int | 0 |  | Text id of the last message box. |
| `result` | output | int | 0 |  | Value returned to the caller. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunStraftatAccuseDialog` | C source | RELOC | GOLDTL `0x005c06e0` | [`d2_RunStraftatAccuseDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunStraftatAccuseDialog.c) |

## Notes

- cm_RequestModifyHealth(me, -2) runs before the roll, so the 2 action points are spent on both outcomes.
- A right click wins over a list click in the same frame (else-if at d2_RunStraftatAccuseDialog:66).
