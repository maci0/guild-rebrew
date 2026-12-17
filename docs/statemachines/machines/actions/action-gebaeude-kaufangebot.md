# Gebaeude Kaufangebot (building purchase offer) action, kind 0x21 (HE_GEB_KAUFANGEBOT)

Generated from [`data/actions/action-gebaeude-kaufangebot.json`](../../data/actions/action-gebaeude-kaufangebot.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Handles an offer of the amount at +0xb0 by the bidder (+0xb4) for the building at +0xac. If the building owner is a player (slot state 6 or 7) a popup asks for accept or reject and state 1 waits for the button. For other owners the decision is computed once the time at +0x52 has passed: the offer is accepted when it exceeds the building value times a factor that depends on the building category, the owner's other buildings and the favor between both parties. On acceptance the bidder pays the owner and becomes the new owner.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-gebaeude-kaufangebot)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 11 | `((HE_ACTION_RECORD*) action)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Gebaeude Kaufangebot (building purchase offer) action, kind 0x21 (HE_GEB_KAUFANGEBOT)](../../svg/actions/action-gebaeude-kaufangebot.svg)

```mermaid
stateDiagram-v2
    state "0 Offer pending" as s0
    state "1 Popup open" as s1
    state "-1 / -2 Cancelled" as s2
    state "Freed" as s3
    state "any state" as any_state
    [*] --> s0
    s0 --> s3: tick [!lookups_ok]
    s0 --> s1: tick [lookups_ok && owner_is_player]
    s0 --> s0: tick [lookups_ok && !owner_is_player && !due]
    s0 --> s3: tick [lookups_ok && !owner_is_player && due && offer_…]
    s0 --> s3: tick [lookups_ok && !owner_is_player && due && !offer…]
    s1 --> s1: tick [!popup_active || button == -1]
    s1 --> s3: tick [popup_active && button == 2]
    s1 --> s3: tick [popup_active && button == 1]
    s1 --> s1: tick [popup_active && button != -1 && button != 1 && …]
    s2 --> s3: tick
    any_state --> s2: cancel
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Offer pending | `0` | initial | The offer was made and is undecided. A player owner gets a popup on the next call; an AI owner decides when the time at +0x52 has passed. |  |
| 1 Popup open | `1` | normal | Waits for the owner's button in popup "misc\EventMessagebox_NULL" (text 0x17e8). |  |
| -1 / -2 Cancelled | `-1` | normal | Next call: clears building flag 0x200 in the 2-byte field +0x5a when the building exists, closes the popup and frees the record. |  |
| Freed |  | final | The purchase offer is accepted, rejected or withdrawn. he_FreeAction released the record. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Offer pending | tick | `!lookups_ok` | Freed | The bidder or the building no longer exists, so the offer is dropped without a message. Only he_FreeAction runs (0x0056479f): if the building still exists, the offer flag 0x200 that he_StartGebaeudeKaufangebot set in its field +0x5a is not cleared on this path. | `result = 3` | `gm_LookupEntityRecordById` `gm_SearchTable67` `he_FreeAction` | `0x005647a0` |
| 1 | 0 Offer pending | tick | `lookups_ok && owner_is_player` | 1 Popup open | d2_CreateActionPopupSlot(action, 0, 0, "misc\EventMessagebox_NULL", 0x5ec), d2_SetForm, io_AppendText(0x17e8, bidder, building, offer), action_state++ (0x5647f3). |  | `d2_CreateActionPopupSlot` `d2_SetForm` `io_AppendText` | `0x005647b2` |
| 2 | 0 Offer pending | tick | `lookups_ok && !owner_is_player && !due` | 0 Offer pending | The AI owner has not reached its decision time yet, so the offer stays open. |  | `gm_CompareGameTime` | `0x005644ee` |
| 3 | 0 Offer pending | tick | `lookups_ok && !owner_is_player && due && offer_high_enough` | Freed | The AI owner sells. Text 0x17e9 to the bidder, cm_RequestChangeBits(building, 0x5a, 2, 2, 0x200), the bidder pays the offer to the owner with cm_RequestTransferCurrencyNoKill(owner id, bidder id, town, offer), cm_SendSetGebBesitzer(building, bidder, bidder or -1), cm_RequestChangeBits(building, 0x5a, 2, 0, 2), he_FreeAction (0x564730). | `result = 1` | `gm_CalculateGebaeudeValue` `gm_StartFilteredEntitySearch` `gm_FindNextFilteredEntity` `gm_CalcEntityFavor` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `cm_RequestChangeBits` `cm_RequestTransferCurrencyNoKill` `cm_SendSetGebBesitzer` `he_FreeAction` | `0x00564680` |
| 4 | 0 Offer pending | tick | `lookups_ok && !owner_is_player && due && !offer_high_enough` | Freed | Text 0x17ea to the bidder, clears building flag 0x200, d2_CloseActionPopup, then he_FreeAction is called twice (0x564797 and 0x5647a0). | `result = 2` | `gm_CalculateGebaeudeValue` `gm_CalcEntityFavor` `io_FormatTextBuffer` `he_MessageBoxQuickjump` `cm_RequestChangeBits` `d2_CloseActionPopup` `he_FreeAction` | `0x0056474d` |
| 5 | 1 Popup open | tick | `!popup_active \|\| button == -1` | 1 Popup open | The owning player has not pressed a button in this action's popup yet, so the offer stays open. |  |  | `0x0056480c` |
| 6 | 1 Popup open | tick | `popup_active && button == 2` | Freed | Same accept sequence as for an AI owner, then d2_CloseActionPopup and he_FreeAction (0x56490b). | `result = 1` | `io_FormatTextBuffer` `he_MessageBoxQuickjump` `cm_RequestChangeBits` `cm_RequestTransferCurrencyNoKill` `cm_SendSetGebBesitzer` `d2_CloseActionPopup` `he_FreeAction` | `0x00564858` |
| 7 | 1 Popup open | tick | `popup_active && button == 1` | Freed | Text 0x17ea to the bidder, clears building flag 0x200, d2_CloseActionPopup, he_FreeAction (0x5649a8). | `result = 2` | `io_FormatTextBuffer` `he_MessageBoxQuickjump` `cm_RequestChangeBits` `d2_CloseActionPopup` `he_FreeAction` | `0x00564932` |
| 8 | 1 Popup open | tick | `popup_active && button != -1 && button != 1 && button != 2` | 1 Popup open | Other button values: return. |  |  | `0x00564920` |
| 9 | -1 / -2 Cancelled | tick |  | Freed | The cancelled offer is withdrawn: the building's offer flag 0x200 is cleared, the popup is closed and the record is released. | `result = 3` | `gm_SearchTable67` `cm_RequestChangeBits` `d2_CloseActionPopup` `he_FreeAction` | `0x00564977` |
| 10 | any state | cancel |  | -1 / -2 Cancelled | Jump table entries for -2 and -1 both point to 0x564977. |  |  | `0x005649bc` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `tick` | he_RunGebaeudeKaufangebot(action) | One call from he_RunQueuedActions through the handler table. |
| `cancel` | action_state = -1 / -2 | Code outside this function marks the action as cancelled. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `lookups_ok` | input | bool | 1 |  | State 0: bidder entity (+0xb4) and building (gm_SearchTable67(+0xac)) both exist. |
| `owner_is_player` | input | bool | 0 |  | State byte of the owner slot (building +0x25) is 6 or 7. |
| `due` | input | bool | 0 |  | gm_CompareGameTime(action+0x52, gm_GameTime) < 0. |
| `offer_high_enough` | input | bool | 0 |  | Offer (+0xb0) > (1.5 - favor * 0.01) * factor * building value. factor starts at 15.0; category 2: 5.0 when the building is the owner's current building, 1.2 when the owner's current building has a lower type byte; other categories: 8.0 when the owner has at most one building of that category and is in state 5, 6 or 7, else 1.6. |
| `popup_active` | input | bool | 0 |  | State 1: he_ActivePromptActorId equals the id of this action's popup (slot +8). |
| `button` | input | int | -1 | 1 = reject, 2 = accept (GOLDTL), -1 = none | d2_DialogButtonAction ([0x100f1dc]). |
| `result` | output | int | 0 | 0 = open, 1 = accepted, text 0x17e9, 2 = rejected, text 0x17ea, 3 = cancelled | The building owner's answer to the purchase offer. Accepting moves the money from the bidder to the owner and the building to the bidder; cancelled means one of the parties or the building no longer exists. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunGebaeudeKaufangebot` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00564460` | [`he_RunGebaeudeKaufangebot.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunGebaeudeKaufangebot.c) |
| `he_StartGebaeudeKaufangebot` | C source | RELOC | GOLDTL `0x005643e0` | [`he_StartGebaeudeKaufangebot.c`](../../../../src/Develop/DieGildeAddOn/game/he_StartGebaeudeKaufangebot.c) |

## Notes

- Status is SIZE_MISMATCH in GOLDTL (0x00564460, 1388 bytes) and GOLD (0x0055c220, 1392 bytes). There is no GOLDDETL row in functions.tsv. The machine was read from the GOLDTL disassembly; the C body shows the same control flow.
- Edition difference recorded in the C source and confirmed in both binaries: GOLD 0x0055c220 tests d2_DialogButtonAction (0xf8a668) with test eax, eax at 0x0055c603 (0 accepts), GOLDTL with cmp eax, 2 at 0x564843 (2 accepts). Both then compare with 1 for decline (GOLD 0x0055c6dc). Apart from addresses, the d2 popup helpers and 4 bytes of trailing nop padding, the two dumps have the same instructions.
- The AI reject path frees the record twice in the native code (calls at 0x564797 and 0x5647a0). The player reject path frees it once.
- In state 1 the bidder and building lookups are not null-checked before use.
- he_StartGebaeudeKaufangebot sets +0x52 to now + gm_RandomMod(10) + 10 and sets building flag 0x200 in field +0x5a (he_StartGebaeudeKaufangebot.c:23).
- The dispatch is a 4-entry jump table at 0x5649bc indexed by action_state + 2. cm_RequestTransferCurrencyNoKill(owner id, bidder id, town, offer) names the receiver first, so the bidder pays the owner.
