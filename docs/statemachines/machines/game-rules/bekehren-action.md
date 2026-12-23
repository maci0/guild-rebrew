# Bekehren action

Generated from [`data/game-rules/bekehren-action.json`](../../data/game-rules/bekehren-action.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Crimes, privileges and laws](map-game-rules-law.md) / [Privileg handler dispatch](privilege-dispatch.md) / [Privileg request protocol](privilege-request.md)

Bekehren (convert) costs 6 points and 6 percent of the actor's wealth and switches the faith byte of other characters to the actor's faith when the actor's skill beats a random roll plus theirs.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/bekehren-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 5 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Bekehren action](../../svg/game-rules/bekehren-action.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "NPC or player" as s1
    state "Modal dialog open" as s2
    state "Dialog closing" as s3
    state "Returned" as s4
    [*] --> s0
    s0 --> s1: start
    s1 --> s4: [!is_local && ap ＜ 6]
    s1 --> s4: [!is_local && !funds_ok]
    s1 --> s4: [!is_local]
    s1 --> s2
    s2 --> s3: ok [blocker_ok && funds_ok]
    s2 --> s2: ok [!(blocker_ok && funds_ok)]
    s2 --> s3: cancel
    s2 --> s3: right-click
    s3 --> s4
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The action has not been started. |  |
| NPC or player |  | choice | AI persons act at once from the request data. The human player is asked through the interface. |  |
| Modal dialog open |  | normal | The player sees the confirmation form. main_RunFrameLoop runs until d2_DialogCloseRequested is set. |  |
| Dialog closing |  | choice | The player closed the form. The result is passed on. |  |
| Returned |  | final | The action function has returned to the privilege handler. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | start |  | NPC or player | A church office holder starts Bekehren (conversion of others to the own faith). | `result = 0` |  | `gm_HandleBekehren.c:46` |
| 1 | NPC or player | automatic | `!is_local && ap < 6` | Returned | The AI person has fewer than the 6 action points needed. The AI person cannot afford the action. Code 0x20 reports that to the AI caller; the exact meaning of the bit was not established. | `ret = 0x20` |  | `gm_HandleBekehren.c:57` |
| 2 | NPC or player | automatic | `!is_local && !funds_ok` | Returned | The AI person cannot pay 6 percent of its wealth. The AI person cannot afford the action. Code 0x20 reports that to the AI caller; the exact meaning of the bit was not established. | `ret = 0x20` |  | `gm_HandleBekehren.c:61` |
| 3 | NPC or player | automatic | `!is_local` | Returned | The AI person pays and preaches: every AI character of another faith whose resistance roll fails takes the actor's faith. Human players are skipped. Code 0x10 tells the AI caller the action was carried out. | `ap -= 6`<br>`ret = 0x10` | `gm_CalcPersonWealth` `gm_AccumulateTyped2` `cm_RequestMoveCredits` `cm_RequestModifyHealth` `gm_RandomMod` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` | `gm_HandleBekehren.c:64` |
| 4 | NPC or player | automatic |  | Modal dialog open | The player sees a confirmation form whose text 0x1de1 names the price. |  | `gm_CalcPersonWealth` `d2_LoadForm` `io_AppendText` `d2_GetWindowListItem` | `gm_HandleBekehren.c:97` |
| 5 | Modal dialog open | ok | `blocker_ok && funds_ok` | Dialog closing | The player confirms and can pay: money and 6 action points are spent, characters who fail the roll take the player's faith and message 0x1de2 reports how many converted. | `ap -= 6`<br>`result = 1` | `d2_CheckActionBlocker` `gm_CheckEntityStock` `cm_RequestMoveCredits` `cm_RequestModifyHealth` `gm_RandomMod` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `gm_HandleBekehren.c:107` |
| 6 | Modal dialog open | ok | `!(blocker_ok && funds_ok)` | Modal dialog open | The player confirms but has fewer than 6 action points or not enough money: a message box says so (text 0x74 or 0x75), nothing is spent and the form stays open. |  | `d2_CheckActionBlocker` `gm_CheckEntityStock` `d2_ShowModalMessageBox` | `gm_HandleBekehren.c:111` |
| 7 | Modal dialog open | cancel |  | Dialog closing | The player backs out with the cancel button. Nothing is spent. |  |  | `gm_HandleBekehren.c:132` |
| 8 | Modal dialog open | right-click |  | Dialog closing | A right click closes the dialog like cancel. Nothing is spent. |  |  | `gm_HandleBekehren.c:136` |
| 9 | Dialog closing | automatic |  | Returned | The form is removed and the privilege handler learns whether the action was carried out. | `ret = result` | `d2_DestroyForm` | `gm_HandleBekehren.c:140` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | gm_HandleBekehren(entity) | The Bekehren privilege handler runs the action. |
| `ok` | OK button | The player confirms the dialog. |
| `cancel` | Cancel button | The player presses cancel. |
| `right-click` | right mouse button released | The game treats a right click as closing the dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_local` | input | bool | 1 |  | Entity kind byte +2 equals 6 (local player). |
| `ap` | input | int | 9 | 0..20 | Entity field +0x194, the action points the action spends. cm_RequestModifyHealth takes them off. |
| `blocker_ok` | input | bool | 1 |  | d2_CheckActionBlocker(entity, 6) is nonzero: the player has at least 6 action points (entity +0x194). Otherwise it shows text 0x74 in a message box. |
| `result` | internal | int | 0 |  | Local result variable. |
| `ret` | output | int | 0 |  | Return value. |
| `funds_ok` | input | bool | 1 |  | The actor can pay the cost. NPC: gm_AccumulateTyped2 >= cost. Player: gm_CheckEntityStock(cost) is nonzero; when it fails it shows text 0x75 in a message box. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_HandleBekehren` | C source | RELOC | GOLDTL `0x005d8af0` | [`gm_HandleBekehren.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleBekehren.c) |

## Notes

- The player path does not exclude kinds 6 and 7 from conversion (gm_HandleBekehren.c:117), the NPC path does (line 68).
- Both paths loop over all 768 entity slots and only touch kinds below 10.
