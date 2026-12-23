# Resource Meister setup latch

Generated from [`data/ai/ai-run-resource-master-setup-latch.json`](../../data/ai/ai-run-resource-master-setup-latch.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [Meister production planning pass](ai-master-production.md) / [Raw material Meister production pass](ai-run-resource-master.md)

Bit 0x10 of meister->f_1c8 records that a raw material Meister outside category 0xb has run his setup step. The step looks for a raw material entry (object kind 0x17) with quantity (+0xe) equal to 1 under the production list and, if one exists, sends a single kind 9 message. The round change clears the bit, so the search is ordered once per round.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-resource-master-setup-latch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 5 | `meister->f_1c8 & 0x10` |

Reviewed: a second reader compared every transition with the code.

![Resource Meister setup latch](../../svg/ai/ai-run-resource-master-setup-latch.svg)

```mermaid
stateDiagram-v2
    state "Bit 0x10 clear" as s0
    state "Bit 0x10 set" as s1
    [*] --> s0
    s0 --> s0: pass [category_b]
    s0 --> s1: pass [setup_item == 2]
    s0 --> s1: pass
    s1 --> s0: round-change
    s1 --> s1: pass
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Bit 0x10 clear | `0` | initial | The Meister has not run the setup yet. |  |
| Bit 0x10 set | `0x10` | normal | The setup ran this round. Later passes skip it. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Bit 0x10 clear | pass | `category_b` | Bit 0x10 clear | Category 0xb buildings never run the setup. | `message_sent = 0`<br>`wish_allowed = 1` |  | `0x0047f850` |
| 1 | Bit 0x10 clear | pass | `setup_item == 2` | Bit 0x10 set | The entry exists. The message with the building id, the production list id and the third store id is sent. | `message_sent = 1`<br>`wish_allowed = 1` | `cm_SendCopyEntityData` | `0x0047f938` |
| 2 | Bit 0x10 clear | pass |  | Bit 0x10 set | No matching entry. The bit is set anyway, so the setup is not tried again, and the owner's wish is skipped in this pass. | `message_sent = 0`<br>`wish_allowed = 0` |  | `0x0047f890` |
| 3 | Bit 0x10 set | round-change |  | Bit 0x10 clear | The new round clears the bit; the Meister may order the search again. | `message_sent = 0` |  | `gm_RunRoundUpdate.c:112` |
| 4 | Bit 0x10 set | pass |  | Bit 0x10 set | The master has already sent out the search for a new deposit in this round, or had no reason to, so he does not do it again. | `message_sent = 0`<br>`wish_allowed = 1` |  | `0x0047f829` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `pass` | ai_RunResourceMaster pass | One planning pass of the raw material Meister. |
| `round-change` | gm_RunRoundUpdate() | A new round (game year turn) begins. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `category_b` | input | bool | 0 |  | The building prototype category is 0xb. Such buildings skip the setup and leave the bit alone. |
| `setup_item` | input | int | 2 | 0 = no raw material entry, 1 = raw material entries, none with quantity 1, 2 = a raw material entry with quantity 1 | What the query for object kind 0x17 under the production list returns. |
| `message_sent` | output | bool | 0 |  | cm_SendCopyEntityData sent the kind 9 message in this pass. |
| `wish_allowed` | output | bool | 1 |  | The owner's production wish is honoured later in this pass. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunResourceMaster` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0047f6b0` | [`ai_RunResourceMaster.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunResourceMaster.c) |
| `gm_RunRoundUpdate` | C source | RELOC | GOLDTL `0x00543080` | [`gm_RunRoundUpdate.c`](../../../../src/Develop/DieGildeAddOn/game/gm_RunRoundUpdate.c) |

## Notes

- The skipped wish is a side effect of register reuse: the query result stays in esi and the wish check at 0x0047f9cb tests esi for zero. An empty query result (0x0047f874) also leaves esi at zero.
- gm_RunRoundUpdate clears bit 0x10 of f_1c8 at each round change (see round-entity-flag-reset), so the setup runs once per round.
- The query gm_QueryEntities(list, 1, 4, 0x17) (GOLDTL 0x0047f85a..0x0047f868) uses filter 4, which compares the object prototype kind byte (spiel.c:1825, A_Obj.dat +0). Kind 0x17 marks the 29 raw material objects in A_Obj.dat: 0xfe Rohstoffvorkommen (deposit), woods 0x1b7..0x1b9, clay, raw stones, ores and gems 0x1ba..0x1c0, the alchemist ingredients 0x1c1..0x1c7, barley and rye 0x1c8, 0x1c9, the graveyard goods 0x225..0x227, 0x293..0x295, wool, flax and dye 0x2ae..0x2b0. Field +0xe is OBJECT_INSTANCE.quantity (object_instance.h:21). ai_CollectBuildingGoodsPlan only plans entries with quantity above 1, so a raw material with quantity 1 gets no plan row; for it the kind 9 message (HE_NEUE_VORKOMMEN_SUCHEN) then orders a search for new deposits.
