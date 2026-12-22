# Breakout attempt of the captive player

Generated from [`data/ui/ui-d2-thief-rescue-attempt.json`](../../data/ui/ui-d2-thief-rescue-attempt.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md) / [Abduction cell menu](ui-d2-abduction-dialog.md)

Runs when the local player's own character is held captive and the player clicks the breakout text in the cell. After a confirmation box and an action point check it rolls once against a chance built from three skills. Success frees the character and ends the kidnapping action, failure only posts messages. Both ends leave the interior UI mode.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-thief-rescue-attempt)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 7 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Breakout attempt of the captive player](../../svg/ui/ui-d2-thief-rescue-attempt.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Confirmation box" as s1
    state "Action point check" as s2
    state "Skill roll" as s3
    state "Captive freed" as s4
    state "Attempt failed" as s5
    state "Not attempted" as s6
    [*] --> s0
    s0 --> s1: attempt
    s1 --> s6: no
    s1 --> s2: yes
    s2 --> s6: [!points_ok]
    s2 --> s3
    s3 --> s4: [roll_wins]
    s3 --> s5
    s4 --> [*]
    s5 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog function has not been called. Nothing of it is on screen. |  |
| Confirmation box |  | normal | Text 0x3fea with the cost, d2_ShowModalMessageBox flags 0x11. |  |
| Action point check |  | choice | The game checks whether the player can afford the action point cost of the attempt. |  |
| Skill roll |  | choice | One random roll against the skill based chance decides the attempt. |  |
| Captive freed |  | final | The captive is free and walks home. Both sides receive a message and the interior view closes. |  |
| Attempt failed |  | final | The attempt failed. Both sides receive a message, the cost is spent, and the interior view closes. |  |
| Not attempted |  | final | The player declined or cannot afford the attempt. Nothing changed and the interior view closes. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | attempt |  | Confirmation box | The player asks to break out. A yes/no box states the cost of the attempt. | `outcome = 0` | `d2_SetOverlayAnimation` `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `d2_AttemptThiefRescue.c:42` |
| 1 | Confirmation box | no |  | Not attempted | The player answers no, so nothing is attempted. | `outcome = 3` | `d3_EndCameraAndUiMode` | `d2_AttemptThiefRescue.c:44` |
| 2 | Confirmation box | yes |  | Action point check | The player answers yes and the cost check follows. |  | `d2_CheckActionBlocker` | `d2_AttemptThiefRescue.c:47` |
| 3 | Action point check | automatic | `!points_ok` | Not attempted | The player lacks the action points for the attempt, so it is dropped without a roll. | `outcome = 3` | `d3_EndCameraAndUiMode` | `d2_AttemptThiefRescue.c:47` |
| 4 | Action point check | automatic |  | Skill roll | The player can pay, so the action points are taken and the breakout is rolled. cm_RequestModifyHealth(player, -cost) is sent before the roll, so the cost is paid on failure too. |  | `gm_GetEntitySkill` `cm_RequestModifyHealth` `gm_RandomFloat01` | `d2_AttemptThiefRescue.c:54` |
| 5 | Skill roll | automatic | `roll_wins` | Captive freed | The breakout works: the player's character is free and walks home. Field +0x65 of the building (the prisoner) is set to -1, the character is unblocked and the type 0x3d action (kidnapping) ends. The player gets message 0x3feb, the owner of the building 0x3fed. | `outcome = 1` | `cm_RequestChangeAttribute` `cm_SendBlockCharacter` `ch_StartMovement` `he_StartHandlungSearch` `cm_SendSetHE` `he_PostEntityMessage` `d3_EndCameraAndUiMode` | `d2_AttemptThiefRescue.c:55` |
| 6 | Skill roll | automatic |  | Attempt failed | The breakout fails and the player's character stays in the cell. The player gets message 0x3fec, the owner of the building 0x3fee. | `outcome = 2` | `he_PostEntityMessage` `d3_EndCameraAndUiMode` | `d2_AttemptThiefRescue.c:84` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `attempt` | d2_AttemptThiefRescue(record) | The player clicked the rescue text in the abduction cell. |
| `yes` | Message box confirmed | The player confirmed that the rescue should be tried. |
| `no` | Message box declined | The player declined, so no rescue is tried. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `points_ok` | input | bool | 1 |  | d2_CheckActionBlocker(player, cost) is nonzero. cost is byte +0x1b1 (rounds the character is still held) times 2. |
| `roll_wins` | input | bool | 0 |  | gm_RandomFloat01() < (skill 4 + skill 3 + skill 2) * 0.2 + 0.15. |
| `outcome` | output | int | 0 | 0 = none, 1 = freed, 2 = failed, 3 = not attempted | How the breakout ended: the captive was freed, the attempt failed, or it was not tried at all. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_AttemptThiefRescue` | C source | RELOC | GOLDTL `0x005aee90` | [`d2_AttemptThiefRescue.c`](../../../../src/Develop/Units/d2.v1/d2_AttemptThiefRescue.c) |

## Notes

- The function name says thief rescue, but the code frees the local player's own captured character; the menu text is contact_AUSBRECHEN (break out). Entity byte +0x1b1 is the number of rounds the person is still away (jail, kidnapped, held for ransom); command 0x5B adds to it and each round start takes one off.
