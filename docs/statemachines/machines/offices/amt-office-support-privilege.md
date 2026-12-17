# Office support privilege

Generated from [`data/offices/amt-office-support-privilege.json`](../../data/offices/amt-office-support-privilege.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md)

A privilege used once per character: the actor publicly backs one office holder. The relation between the actor and that holder rises by 100 and the relation with every other holder of the same office group drops by 20. AI characters apply it directly, the local player picks the target and confirms in a dialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-office-support-privilege)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 7 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Office support privilege](../../svg/offices/amt-office-support-privilege.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Who acts" as s1
    state "Target picker open" as s2
    state "Confirmation dialog open" as s3
    state "Support given" as s4
    state "Not available" as s5
    state "Cancelled" as s6
    [*] --> s0
    s0 --> s1: invoke
    s1 --> s5: [!is_local_player && used]
    s1 --> s5: [!is_local_player && !ai_target_holds_office]
    s1 --> s4: [!is_local_player]
    s1 --> s5: [used]
    s1 --> s2
    s2 --> s6: cancel-picker
    s2 --> s3: pick-target
    s3 --> s4: confirm
    s3 --> s6: cancel
    s4 --> [*]
    s5 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The privilege is not being used. |  |
| Who acts |  | choice | AI characters and the local player take different paths. |  |
| Target picker open |  | normal | The player chooses whom to support. The picker filter is the person type mask with range 0xc00. |  |
| Confirmation dialog open |  | normal | Form privillegien\verhoer with two list entries built from text 0x1e09 and the target's name. The frame loop runs until the dialog closes. |  |
| Support given |  | final | The relations changed, player holders of the group got a message and the privilege is marked used. |  |
| Not available |  | final | The privilege was already used or the AI had no valid target. |  |
| Cancelled |  | final | The player backed out. The privilege stays unused. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | invoke |  | Who acts | The privilege handler starts for one character. |  |  | `amt_HandleOfficeSupport.c:48` |
| 1 | Who acts | automatic | `!is_local_player && used` | Not available | An AI character already used the privilege. | `ret = 0x20`<br>returns `0x20` |  | `amt_HandleOfficeSupport.c:50` |
| 2 | Who acts | automatic | `!is_local_player && !ai_target_holds_office` | Not available | The AI's chosen target is gone or holds no city office. | `ret = 0x60`<br>returns `0x60` |  | `amt_HandleOfficeSupport.c:54` |
| 3 | Who acts | automatic | `!is_local_player` | Support given | The AI character backs its target at once. | `ret = 0x10`<br>`used = 1`<br>returns `0x10` | `amt_ApplyOfficeSupportEffect` | `amt_HandleOfficeSupport.c:59` |
| 4 | Who acts | automatic | `used` | Not available | The player is told in a message box that the privilege was already used. | `ret = 0x81`<br>returns `0x81` | `d2_ShowModalMessageBox` | `amt_HandleOfficeSupport.c:66` |
| 5 | Who acts | automatic |  | Target picker open | The player is asked to pick the office holder to support. |  | `d2_OpenTargetPicker` | `amt_HandleOfficeSupport.c:71` |
| 6 | Target picker open | cancel-picker |  | Cancelled | No target was picked, so nothing happens. | `ret = 2`<br>returns `2` |  | `amt_HandleOfficeSupport.c:73` |
| 7 | Target picker open | pick-target |  | Confirmation dialog open | The confirmation dialog opens for the picked character. |  | `d2_LoadForm` `d2_SetForm` `io_AppendText` `d2_GetWindowListItem` | `amt_HandleOfficeSupport.c:75` |
| 8 | Confirmation dialog open | confirm |  | Support given | The player confirms and the support takes effect. | `ret = 0x91`<br>`used = 1`<br>returns `0x91` | `amt_ApplyOfficeSupportEffect` `d2_DestroyForm` | `amt_HandleOfficeSupport.c:86` |
| 9 | Confirmation dialog open | cancel |  | Cancelled | The player cancels with the second entry or the right mouse button. | `ret = 2`<br>returns `2` | `d2_DestroyForm` | `amt_HandleOfficeSupport.c:91` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `invoke` | amt_HandleOfficeSupport(actor, action) | gm_HandleOfficeSupportPrivilege runs the privilege for an AI or the local player. |
| `pick-target` | Player picks a character | The target picker returned an office holder. |
| `cancel-picker` | Player leaves the picker | The target picker was closed without a choice. |
| `confirm` | Player clicks the first list entry | The confirm entry of the dialog was clicked. |
| `cancel` | Player clicks the second entry or right clicks | The dialog was cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_local_player` | input | bool | 1 |  | Actor type byte +2 is 6, the character played on this machine. |
| `used` | internal | bool | 0 |  | Bit 0x80000 of the actor's flags at +0x1cc: the privilege was used. |
| `ai_target_holds_office` | input | bool | 1 |  | AI path: the character named at +0x214 of the action exists and holds a city office. |
| `ret` | output | int | 0 |  | Result code for the privilege handler: 0x10 done, 0x20 already used, 0x60 no valid target, 0x81 player told it is used, 0x91 player confirmed, 2 cancelled. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `amt_HandleOfficeSupport` | C source | RELOC | GOLDTL `0x005dac90` | [`amt_HandleOfficeSupport.c`](../../../../src/Develop/DieGildeAddOn/game/amt_HandleOfficeSupport.c) |
| `amt_ApplyOfficeSupportEffect` | C source | RELOC | GOLDTL `0x005dab30` | [`amt_ApplyOfficeSupportEffect.c`](../../../../src/Develop/DieGildeAddOn/game/amt_ApplyOfficeSupportEffect.c) |

## Notes

- amt_ApplyOfficeSupportEffect walks the holders of the target's office group: the target gets relation +100 and, if a player, text 0x1e0a with sound tag _NACHRICHTEN_NEU_05. Every other holder gets -20 and, if a player, text 0x1e0b with _NACHRICHTEN_NEU_06. Then bit 0x80000 is set on the actor.
- On the player path the picked character is not tested for holding an office in this function. The effect function then looks up the group of office byte 0, which is group 0 and yields no holders, so only the used bit is set.
- No code that clears bit 0x80000 was found in this slice.
- The form name privillegien\verhoer is shared with the interrogation dialog.
