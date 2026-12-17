# Frieden stiften action

Generated from [`data/game-rules/frieden-stiften-action.json`](../../data/game-rules/frieden-stiften-action.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Crimes, privileges and laws](map-game-rules-law.md) / [Privileg handler dispatch](privilege-dispatch.md) / [Privileg request protocol](privilege-request.md)

Frieden stiften (make peace) costs 3 points and raises the favor between two chosen persons by a random 15 to 54 in each direction.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/frieden-stiften-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 7 | 14 |  |

Reviewed: a second reader compared every transition with the code.

![Frieden stiften action](../../svg/game-rules/frieden-stiften-action.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "NPC or player" as s1
    state "Pick first person" as s2
    state "Pick second person" as s3
    state "Modal dialog open" as s4
    state "Dialog closing" as s5
    state "Returned" as s6
    [*] --> s0
    s0 --> s1: start
    s1 --> s6: [!is_local && ap ＜ 3]
    s1 --> s6: [!is_local && !first_found]
    s1 --> s6: [!is_local && !second_found]
    s1 --> s6: [!is_local]
    s1 --> s2
    s2 --> s6: picker-cancelled
    s2 --> s3: picked
    s3 --> s6: picker-cancelled
    s3 --> s4: picked
    s4 --> s5: ok [blocker_ok]
    s4 --> s5: cancel
    s4 --> s5: right-click
    s5 --> s6
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The action has not been started. |  |
| NPC or player |  | choice | AI persons act at once from the request data. The human player is asked through the interface. |  |
| Pick first person |  | normal | The player chooses the first of the two persons to reconcile. |  |
| Pick second person |  | normal | The player chooses the second person. |  |
| Modal dialog open |  | normal | The player sees the confirmation form. main_RunFrameLoop runs until d2_DialogCloseRequested is set. |  |
| Dialog closing |  | choice | The player closed the form. The result is passed on. |  |
| Returned |  | final | The action function has returned to the privilege handler. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | start |  | NPC or player | An office holder starts Frieden stiften (making peace between two persons). | `result = 0` |  | `gm_HandleFriedenStiften.c:41` |
| 1 | NPC or player | automatic | `!is_local && ap < 3` | Returned | The AI person has fewer than the 3 action points needed. The AI person cannot afford the action. Code 0x20 reports that to the AI caller; the exact meaning of the bit was not established. | `ret = 0x20` |  | `gm_HandleFriedenStiften.c:58` |
| 2 | NPC or player | automatic | `!is_local && !first_found` | Returned | The first person to reconcile no longer exists. The AI sent a request the action cannot carry out. Code 0x60 reports the rejection to the AI caller; the meaning of its two bits was not established. | `ret = 0x60` |  | `gm_HandleFriedenStiften.c:62` |
| 3 | NPC or player | automatic | `!is_local && !second_found` | Returned | The second person to reconcile no longer exists. The AI sent a request the action cannot carry out. Code 0x60 reports the rejection to the AI caller; the meaning of its two bits was not established. | `ret = 0x60` |  | `gm_HandleFriedenStiften.c:66` |
| 4 | NPC or player | automatic | `!is_local` | Returned | The AI person reconciles the two: each gains favor toward the other, and each of them who belongs to a player (kind 6 or 7) gets message 0x1de8. Code 0x10 tells the AI caller the action was carried out. | `ap -= 3`<br>`ret = 0x10` | `cm_RequestCopyEntityData` `cm_RequestModifyHealth` `he_PostEntityMessage` | `gm_HandleFriedenStiften.c:69` |
| 5 | NPC or player | automatic |  | Pick first person | The player is asked for the first person. |  | `d2_OpenTargetPicker` | `gm_HandleFriedenStiften.c:88` |
| 6 | Pick first person | picker-cancelled |  | Returned | The player left the first picker. Nothing is spent. | `ret = 0` |  | `gm_HandleFriedenStiften.c:89` |
| 7 | Pick first person | picked |  | Pick second person | The first person is chosen. The picker opens again for the second. |  | `d2_OpenTargetPicker` | `gm_HandleFriedenStiften.c:93` |
| 8 | Pick second person | picker-cancelled |  | Returned | The player left the second picker. Nothing is spent. | `ret = 0` |  | `gm_HandleFriedenStiften.c:94` |
| 9 | Pick second person | picked |  | Modal dialog open | Both persons are chosen. The player sees a confirmation form. |  | `d2_LoadForm` | `gm_HandleFriedenStiften.c:97` |
| 10 | Modal dialog open | ok | `blocker_ok` | Dialog closing | The player confirms: 3 points are spent, the two persons gain favor toward each other, a box reports the result, and each reconciled person who belongs to a player (kind 6 or 7) gets message 0x1de8. | `ap -= 3`<br>`result = 1` | `cm_RequestCopyEntityData` `cm_RequestModifyHealth` `d2_ShowModalMessageBox` `he_PostEntityMessage` | `gm_HandleFriedenStiften.c:107` |
| 11 | Modal dialog open | cancel |  | Dialog closing | The player backs out with the cancel button. Nothing is spent. |  |  | `gm_HandleFriedenStiften.c:128` |
| 12 | Modal dialog open | right-click |  | Dialog closing | A right click closes the dialog like cancel. Nothing is spent. |  |  | `gm_HandleFriedenStiften.c:132` |
| 13 | Dialog closing | automatic |  | Returned | The form is removed and the privilege handler learns whether the action was carried out. | `ret = result` | `d2_DestroyForm` | `gm_HandleFriedenStiften.c:136` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | gm_HandleFriedenStiften(entity, request) | The privilege handler runs the action. |
| `picked` | target picked | d2_OpenTargetPicker returns nonzero: the player chose a person. |
| `picker-cancelled` | picker cancelled | The player left the target picker without a choice. |
| `ok` | OK button | The player confirms the dialog. |
| `cancel` | Cancel button | The player presses cancel. |
| `right-click` | right mouse button released | The game treats a right click as closing the dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_local` | input | bool | 1 |  | Entity kind byte +2 equals 6 (local player). |
| `ap` | input | int | 9 | 0..20 | Entity field +0x194, the action points the action spends. cm_RequestModifyHealth takes them off. |
| `blocker_ok` | input | bool | 1 |  | d2_CheckActionBlocker(entity, cost) is nonzero: the player has enough action points and nothing blocks the action. |
| `result` | internal | int | 0 |  | Local result variable. |
| `ret` | output | int | 0 |  | Return value. |
| `first_found` | input | bool | 1 |  | NPC: request +0x214 resolves to the first person. |
| `second_found` | input | bool | 1 |  | NPC: request +0x218 resolves to the second person. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_HandleFriedenStiften` | C source | RELOC | GOLDTL `0x005d86a0` | [`gm_HandleFriedenStiften.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleFriedenStiften.c) |

## Notes

- The favor gain is rand(40) + 15 per direction.
