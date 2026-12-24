# Guild office intrigue (tier 3)

Generated from [`data/offices/amt-zunft-office-action.json`](../../data/offices/amt-zunft-office-action.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md) / [Guild master privileges (three tiers)](amt-zunft-privileges.md)

Execution of the tier 3 guild privilege. One random roll decides success (above 0.3). The effect depends on which guild master office the actor holds: 0x1e has a city office holder dismissed, 0x20 wins the favour of a whole office group, 0x1f and 0x21 set the holders of a group against each other. The attempt costs 8 action points and marks the privilege used whether it works or not.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-zunft-office-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 8 | 14 |  |

Reviewed: a second reader compared every transition with the code.

![Guild office intrigue (tier 3)](../../svg/offices/amt-zunft-office-action.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Route by guild office" as s1
    state "Guild 0x1e∶ dismissal" as s2
    state "Guild 0x20∶ win favour" as s3
    state "Guilds 0x1f and 0x21∶ sow discord" as s4
    state "Request not accepted" as s5
    state "Intrigue succeeded" as s6
    state "Intrigue failed" as s7
    [*] --> s0
    s0 --> s1: exec
    s1 --> s2: [office == 0x1e]
    s1 --> s4: [office == 0x1f || office == 0x21]
    s1 --> s3: [office == 0x20]
    s1 --> s5
    s2 --> s5: [target_kind != 1 || !target_valid]
    s2 --> s6: [roll_success]
    s2 --> s7
    s3 --> s5: [target_kind != 4 || !target_valid]
    s3 --> s6: [roll_success]
    s3 --> s7
    s4 --> s5: [target_kind != 4 || !target_valid]
    s4 --> s6: [roll_success]
    s4 --> s7
    s5 --> [*]
    s6 --> [*]
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No intrigue is running. |  |
| Route by guild office |  | choice | The actor's guild decides the kind of intrigue. |  |
| Guild 0x1e: dismissal |  | choice | The master of guild office 0x1e tries to have one city office holder removed from office. |  |
| Guild 0x20: win favour |  | choice | The master of guild office 0x20 tries to make all holders of one office group like him better. |  |
| Guilds 0x1f and 0x21: sow discord |  | choice | The masters of guild offices 0x1f and 0x21 try to make the holders of one office group dislike each other. |  |
| Request not accepted |  | final | Returns 0 with no cost and no mark. |  |
| Intrigue succeeded |  | final | Returns 1. The victims and the other players get the news of the successful intrigue. |  |
| Intrigue failed |  | final | Returns -1. The cost and the used mark apply and the players get the news of the failed attempt. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | exec |  | Route by guild office | The success roll is made first, before the request is checked. | `ret = 0`<br>`effect = 0` | `gm_RandomFloat01` | `amt_HandleOfficeAction:19` |
| 1 | Route by guild office | automatic | `office == 0x1e` | Guild 0x1e: dismissal | The actor is master of guild office 0x1e. |  |  | `amt_HandleOfficeAction:22` |
| 2 | Route by guild office | automatic | `office == 0x1f \|\| office == 0x21` | Guilds 0x1f and 0x21: sow discord | The actor is master of guild office 0x1f or 0x21. |  |  | `amt_HandleOfficeAction:83` |
| 3 | Route by guild office | automatic | `office == 0x20` | Guild 0x20: win favour | The actor is master of guild office 0x20. |  |  | `amt_HandleOfficeAction:84` |
| 4 | Route by guild office | automatic |  | Request not accepted | The actor holds no guild master office, so he has no intrigue. |  |  | `amt_HandleOfficeAction:85` |
| 5 | Guild 0x1e: dismissal | automatic | `target_kind != 1 \|\| !target_valid` | Request not accepted | The dismissal needs a living office holder other than the actor as target. |  |  | `amt_HandleOfficeAction:23` |
| 6 | Guild 0x1e: dismissal | automatic | `roll_success` | Intrigue succeeded | A status 4 command removes the target from his office and closes the seat. A player target gets text 0x1684, other players 0x1682, the acting player 0x1680. | `ret = 1`<br>`effect = 1`<br>returns `1` | `amt_SendOfficeCommand` `gm_ModifyHealth` `cm_RequestChangeBits` `he_PostEntityMessage` `d2_ShowModalMessageBox` | `amt_HandleOfficeAction:40` |
| 7 | Guild 0x1e: dismissal | automatic |  | Intrigue failed | The target keeps his office. A player target gets text 0x1685, other players 0x1683, the acting player 0x1681. | `ret = -1`<br>returns `-1` | `gm_ModifyHealth` `cm_RequestChangeBits` `he_PostEntityMessage` `d2_ShowModalMessageBox` | `amt_HandleOfficeAction:62` |
| 8 | Guild 0x20: win favour | automatic | `target_kind != 4 \|\| !target_valid` | Request not accepted | The intrigue needs an office group 1 to 6 as target. |  |  | `amt_HandleOfficeAction:87` |
| 9 | Guild 0x20: win favour | automatic | `roll_success` | Intrigue succeeded | The relation between the actor and every other holder of the group rises by ((random + 1) * skill 4 * 15 + 5) * 2.55. Players get text 0x167a, the acting player 0x1678. | `ret = 1`<br>`effect = 2`<br>returns `1` | `amt_FindOfficeSlotsByKind` `gm_GetEntitySkill` `cm_RequestCopyEntityData` `gm_ModifyHealth` `cm_RequestChangeBits` `he_PostEntityMessage` `d2_ShowModalMessageBox` | `amt_HandleOfficeAction:95` |
| 10 | Guild 0x20: win favour | automatic |  | Intrigue failed | Nothing changes in the group. Players get text 0x167b, the acting player 0x1679. | `ret = -1`<br>returns `-1` | `gm_ModifyHealth` `cm_RequestChangeBits` `he_PostEntityMessage` `d2_ShowModalMessageBox` | `amt_HandleOfficeAction:122` |
| 11 | Guilds 0x1f and 0x21: sow discord | automatic | `target_kind != 4 \|\| !target_valid` | Request not accepted | The intrigue needs an office group 1 to 6 as target. |  |  | `amt_HandleOfficeAction:137` |
| 12 | Guilds 0x1f and 0x21: sow discord | automatic | `roll_success` | Intrigue succeeded | For every pair of holders in the group, leaving out the actor, the relation drops by the same formula in both directions. Holders who are players get text 0x1672, other players 0x1670, the acting player 0x166e. | `ret = 1`<br>`effect = 3`<br>returns `1` | `amt_FindOfficeSlotsByKind` `gm_GetEntitySkill` `cm_RequestCopyEntityData` `gm_ModifyHealth` `cm_RequestChangeBits` `he_PostEntityMessage` `d2_ShowModalMessageBox` | `amt_HandleOfficeAction:145` |
| 13 | Guilds 0x1f and 0x21: sow discord | automatic |  | Intrigue failed | The holders' relations stay as they were. Holders who are players get text 0x1673, other players 0x1671, the acting player 0x166f. | `ret = -1`<br>returns `-1` | `amt_FindOfficeSlotsByKind` `gm_ModifyHealth` `cm_RequestChangeBits` `he_PostEntityMessage` `d2_ShowModalMessageBox` | `amt_HandleOfficeAction:192` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exec` | amt_HandleOfficeAction(actor, target) | One of the three office intrigue dialogs or the AI method ai_RunZunftLevel3 starts the intrigue. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `office` | input | int | 30 | 0..34 | Council office byte +0x169 of the actor. |
| `target_kind` | input | int | 1 |  | target[0]: 1 names a character, 4 names an office group. |
| `target_valid` | input | bool | 1 |  | For a character: exists, holds a city office, is not the actor and has an office slot. For a group: number 1 to 6. |
| `roll_success` | input | bool | 1 |  | gm_RandomFloat01() returned more than 0.3, a 70 percent chance. |
| `ret` | output | int | 0 |  | 1 success, -1 failed attempt, 0 request not accepted. |
| `effect` | output | int | 0 | 0 = none, 1 = holder dismissed, 2 = favour of the group won, 3 = group set against itself | What the successful intrigue did. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `amt_HandleOfficeAction` | C source | RELOC | GOLDTL `0x004eba60` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_HandleOfficeAction` | C source | RELOC | GOLD `0x004e9ce0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |

## Notes

- amt_HandleOfficeAction (GOLD 0x004e9ce0) is the Gold body of the same handler. d2_RunOfficeDismissalDialog, d2_RunOfficeFeudDialog and d2_RunOfficeDiscordDialog call the GoldTL or the Gold function through a macro.
- The council office selects the dialog (d2_RunHighOfficePrivilegeDialog:17-30): 0x1e opens dismissal, 0x1f and 0x21 open discord, 0x20 opens favour. The names dismissal, favour and discord used in this machine describe the code effect.
- Every accepted attempt costs 8 action points and sets bit 0x10000000 at +0x1c8 before the outcome is reported.
- The group name in the texts is text id 0x1663 + group number.
- The dismissal uses a status 4 command, so the seat is closed until the next daily synchronisation and cannot be applied for on the same day.
