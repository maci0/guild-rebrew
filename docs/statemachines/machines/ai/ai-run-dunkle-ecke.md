# Run: Dunkle Ecke (shady corner dealings)

Generated from [`data/ai/ai-run-dunkle-ecke.json`](../../data/ai/ai-run-dunkle-ecke.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes method 0x32. In the dark corner of the tavern the character either sends an informant out from its own tavern to hunt for evidence of crimes (action kind 0x74, costs 1 action point), buys the evidence of a crime offered in another owner's tavern, or just marks that it has been there. The visit flag is bit 0x2000000 of flags_1cc.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-dunkle-ecke)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 5 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Run: Dunkle Ecke (shady corner dealings)](../../svg/ai/ai-run-dunkle-ecke.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Informant hired" as s1
    state "Evidence bought" as s2
    state "Rejected" as s3
    state "Visit noted" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run [o1_kind == 4 && o2_kind == 1]
    any_state --> s2: run [o1_kind == 0x13 && o2_kind == 4 && goods_ok]
    any_state --> s3: run [o1_kind == 0x13 && o2_kind == 4]
    any_state --> s4: run [o1_kind == 0]
    any_state --> s3: run
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Informant hired |  | normal | Evidence hunt 0x74 sent with actor, its own tavern and the dark corner object; the actor lost 1 action point. |  |
| Evidence bought |  | normal | The visit flag was set and ai_RequestBuyGood bought the crime evidence: cm_RequestLinkEvidence gives it to the actor, who pays the tavern owner. |  |
| Rejected |  | normal | The order does not fit this routine or its target no longer exists. No action was sent and the turn is wasted; on a failed evidence purchase the visit flag was already set. |  |
| Visit noted |  | normal | Only the visit flag was set. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run | `o1_kind == 4 && o2_kind == 1` | Informant hired | The character sends an informant out from the dark corner of its own tavern. The action reports up to three crime records. | `ret = 0x32`<br>`msg = 0x74`<br>returns `0x32` | `ai_DispatchDunkleEcke` `cm_SendCopyEntityData` `gm_ModifyHealth` | `ai_RunDunkleEcke.c:10` |
| 1 | any state | run | `o1_kind == 0x13 && o2_kind == 4 && goods_ok` | Evidence bought | The character buys the evidence of a crime that the dark corner offers. | `ret = 0x32`<br>`visited = 1`<br>`msg = 0`<br>returns `0x32` | `cm_RequestChangeBits` `ai_RequestBuyGood` | `ai_RunDunkleEcke.c:15` |
| 2 | any state | run | `o1_kind == 0x13 && o2_kind == 4` | Rejected | The purchase failed, but the visit flag is already set. | `ret = 0`<br>`visited = 1`<br>`msg = 0`<br>returns `0` | `cm_RequestChangeBits` `ai_RequestBuyGood` | `ai_RunDunkleEcke.c:17` |
| 3 | any state | run | `o1_kind == 0` | Visit noted | There was nothing to do in the corner today; the character will not come back at once. | `ret = 0x32`<br>`visited = 1`<br>`msg = 0`<br>returns `0x32` | `cm_RequestChangeBits` | `ai_RunDunkleEcke.c:21` |
| 4 | any state | run |  | Rejected | The orders match none of the three cases. | `ret = 0`<br>returns `0` |  | `ai_RunDunkleEcke.c:25` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | ai_RunDunkleEcke() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `o1_kind` | input | int | 4 | 0..32 | Kind of the first order: 4 a building, 0x13 a goods offer, 0 nothing. |
| `o2_kind` | input | int | 1 | 0..32 | Kind of the second order: 1 an owned object, 4 a building. |
| `goods_ok` | input | bool | 1 |  | ai_RequestBuyGood succeeded. |
| `visited` | output | bool | 0 |  | Bit 0x2000000 of flags_1cc was set. |
| `msg` | output | int | 0 |  | Kind byte (+4) of the action message sent with cm_SendCopyEntityData, 0 when none was sent. |
| `ret` | output | int | 0 |  | Value returned to ai_RunSelectedMethod: the id of the method that was executed, or 0 when nothing was done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunDunkleEcke` | C source | RELOC | GOLDTL `0x0049e860` | [`ai_RunDunkleEcke.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunDunkleEcke.c) |
| `ai_DispatchDunkleEcke` | C source | RELOC | GOLDTL `0x004ab0d0` | [`ai_DispatchDunkleEcke.c`](../../../../src/Develop/DieGildeAddOn/game/ai_DispatchDunkleEcke.c) |

## Notes

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- ai_DispatchDunkleEcke always returns 1 (ai_DispatchDunkleEcke.c:95).
- Bit 0x2000000 of flags_1cc limits the evidence purchase to once per round: ai_FindDunkleEckeStraftat (called by ai_StartDunkleEcke) reads it, the informant path does not check it, and gm_RunRoundUpdate clears it at every round change (see round-entity-flag-reset).
