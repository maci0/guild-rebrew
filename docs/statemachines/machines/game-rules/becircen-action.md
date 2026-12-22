# Becircen action

Generated from [`data/game-rules/becircen-action.json`](../../data/game-rules/becircen-action.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Crimes, privileges and laws](map-game-rules-law.md) / [Privileg handler dispatch](privilege-dispatch.md) / [Privileg request protocol](privilege-request.md)

Becircen (charm) raises a target's favor toward the actor for 1 to 5 points. NPCs apply it from the request. The player opens a target picker whose callback d2_ShowBecircenDialog finishes the action.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/becircen-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 5 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Becircen action](../../svg/game-rules/becircen-action.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "NPC or player" as s1
    state "Target picker open" as s2
    state "Becircen dialog" as s3
    state "Returned" as s4
    [*] --> s0
    s0 --> s1: start
    s1 --> s4: [!is_player && (ap ＜ amount || amount ＜ 1 || amo…]
    s1 --> s4: [!is_player && !target_found]
    s1 --> s4: [!is_player]
    s1 --> s2
    s2 --> s3: picked
    s3 --> s4: [same_gender]
    s3 --> s4: ok [blocker_ok]
    s3 --> s4: cancel
    s3 --> s4: right-click
    s2 --> s4: picker-cancelled
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The action has not been started. |  |
| NPC or player |  | choice | AI persons act at once from the request data. The human player is asked through the interface. |  |
| Target picker open |  | normal | The player chooses whom to charm. Query kind 6, mask gm_TargetPersonTypeMask, title text 0x1dae. |  |
| Becircen dialog |  | normal | The picker's callback d2_ShowBecircenDialog runs for the chosen person. It refuses persons of the player's own gender, otherwise it opens the form privillegien\becircen with a slider from 1 to 5 action points (text 0x1db4). |  |
| Returned |  | final | The action function has returned to the privilege handler. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | start |  | NPC or player | An office holder starts Becircen (charm). |  |  | `gm_HandleBecircen.c:26` |
| 1 | NPC or player | automatic | `!is_player && (ap < amount \|\| amount < 1 \|\| amount > 5)` | Returned | The AI asked for fewer than 1, more than 5, or more action points than the person has. Nothing is spent and 0x60 is returned. The only caller, gm_HandleBecircenPrivilege (lines 26 and 38), discards the value and returns 2 or 10. | `ret = 0x60` |  | `gm_HandleBecircen.c:36` |
| 2 | NPC or player | automatic | `!is_player && !target_found` | Returned | The person the AI wanted to charm no longer exists. Nothing is spent and 0x60 is returned. The only caller, gm_HandleBecircenPrivilege (lines 26 and 38), discards the value and returns 2 or 10. | `ret = 0x60` |  | `gm_HandleBecircen.c:40` |
| 3 | NPC or player | automatic | `!is_player` | Returned | The AI person charms the target: the points are spent and the favor between the two rises by the computed amount (effective role level difference + 10, times the points). 0x10 is returned. The only caller, gm_HandleBecircenPrivilege (lines 26 and 38), discards the value and returns 2 or 10. | `ap -= amount`<br>`ret = 0x10` | `gm_CalcBecircenFavor` `cm_RequestModifyHealth` `cm_RequestCopyEntityData` | `gm_HandleBecircen.c:44` |
| 4 | NPC or player | automatic |  | Target picker open | The human player is shown the list of persons to pick a target. |  | `d2_OpenTargetPicker` | `gm_HandleBecircen.c:63` |
| 5 | Target picker open | picked |  | Becircen dialog | The player chose a target and the picker calls d2_ShowBecircenDialog for it. gm_HandleBecircen returns 1 when the picker returns nonzero. | `ret = 1` | `d2_ShowBecircenDialog` | `gm_HandleBecircen.c:64` |
| 6 | Becircen dialog | automatic | `same_gender` | Returned | The chosen person has the player's gender. A message box (text 0x1db1 with 0x1db2 or 0x1db3 by gender) refuses the charm and nothing is spent. |  | `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `d2_ShowBecircenDialog.c:116` |
| 7 | Becircen dialog | ok | `blocker_ok` | Returned | The player confirms: the chosen points are spent, the target's favor toward the player rises by the amount gm_CalcBecircenFavor computes, and a message (text 0x1db5) names the target. | `ap -= amount` | `gm_CalcBecircenFavor` `cm_RequestModifyHealth` `cm_RequestCopyEntityData` `d2_ShowModalMessageBox` | `d2_ShowBecircenDialog.c:135` |
| 8 | Becircen dialog | cancel |  | Returned | The player backs out with the cancel button. Nothing is spent. |  |  | `d2_ShowBecircenDialog.c:162` |
| 9 | Becircen dialog | right-click |  | Returned | A right click closes the dialog like cancel. Nothing is spent. |  |  | `d2_ShowBecircenDialog.c:166` |
| 10 | Target picker open | picker-cancelled |  | Returned | The player left the picker. Nothing happens. | `ret = 0` |  | `gm_HandleBecircen.c:67` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | gm_HandleBecircen(entity, request) | The Becircen privilege handler runs the action. |
| `picked` | target picked | d2_OpenTargetPicker returns nonzero: the player chose a person. |
| `picker-cancelled` | picker cancelled | The player left the target picker without a choice. |
| `ok` | accept button | The player confirms the slider value (button action 2 in GoldTL and GoldDETL, 0 in Gold). |
| `cancel` | cancel button | The player presses the cancel button (button action 1). |
| `right-click` | right mouse button released | The game treats a right click as closing the dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_player` | input | bool | 1 |  | Entity kind byte +2 is 6 or 7 (human player, local or remote). |
| `ap` | input | int | 9 | 0..20 | Entity field +0x194, action points. |
| `amount` | input | int | 1 | 0..8 | Action points to spend: request field +4 for the AI, the slider value (1 to 5) for the player. |
| `target_found` | input | bool | 1 |  | gm_LookupEntityRecordById(request +0x214) is not null: the person to charm exists. |
| `same_gender` | input | bool | 0 |  | The picked person has the same gender byte (+9) as the local player. Becircen only works on the other gender. |
| `blocker_ok` | input | bool | 1 |  | d2_CheckActionBlocker(player, points) is nonzero: the player has enough action points and nothing blocks the action. |
| `ret` | output | int | 0 |  | Return value of gm_HandleBecircen: 0x60 rejected AI request, 0x10 AI action done, 1 or 0 for the player path. gm_HandleBecircenPrivilege discards it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_HandleBecircen` | C source | RELOC | GOLDTL `0x005d70c0` | [`gm_HandleBecircen.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleBecircen.c) |
| `d2_ShowBecircenDialog` | C source | RELOC | GOLDTL `0x005d6ea0` | [`d2_ShowBecircenDialog.c`](../../../../src/Develop/Units/d2.v1/d2_ShowBecircenDialog.c) |

## Notes

- d2_ShowBecircenDialog (GoldTL 0x005d6ea0, RELOC) was read. OK with a failing d2_CheckActionBlocker leaves the dialog open (d2_ShowBecircenDialog.c:137). Whether d2_OpenTargetPicker (SIZE_MISMATCH) passes the callback's result back as its return value was not traced, so ret = 1 is set when the picker reports a pick.
