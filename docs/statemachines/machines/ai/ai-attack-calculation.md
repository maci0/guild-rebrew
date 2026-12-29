# Attack calculation of a guard master (ai_CalcAngriff)

Generated from [`data/ai/ai-attack-calculation.json`](../../data/ai/ai-attack-calculation.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [Upkeep pass of a service master (Wache, Diebe, Raeuber)](ai-meister-upkeep.md) / [Duty choice of the guard master (Wache)](ai-wache-duty.md)

ai_CalcAngriff prepares and launches a raid on a rival building over several calls. The master keeps one target (ai_target_entity_id). It first sends up to eight men to spy on it (Gebaeude-Spionage, action 0x40). Once the guard house has a good enough spy report on it and at least three men are free, it sends the attack (action 0x49) and forgets the target.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-attack-calculation)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 4 | 13 | `meister->ai_target_entity_id` |

Reviewed: a second reader compared every transition with the code.

![Attack calculation of a guard master (ai_CalcAngriff)](../../svg/ai/ai-attack-calculation.svg)

```mermaid
stateDiagram-v2
    state "No target" as s0
    state "Target chosen" as s1
    state "Spies under way" as s2
    state "Attack launched" as s3
    [*] --> s0
    s1 --> s0: calc [!target_valid]
    s2 --> s0: calc [!target_valid]
    s0 --> s0: calc [!candidate]
    s0 --> s1: calc
    s1 --> s2: calc [(!report || !report_good) && !busy]
    s1 --> s1: calc [busy && (!report || !report_good || men ≥ 3)]
    s2 --> s2: calc [busy && (!report || !report_good || men ≥ 3)]
    s2 --> s2: calc [!report || !report_good]
    s2 --> s2: calc [men ＜ 3]
    s1 --> s1: calc [men ＜ 3]
    s2 --> s3: calc
    s1 --> s3: calc
    s3 --> s0: calc
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No target |  | initial | The guard master has no building to raid. ai_target_entity_id is -1, and the next calculation looks for a rival building. |  |
| Target chosen |  | normal | A rival building is stored as target; nothing has been sent yet or the last spy mission brought no good report. |  |
| Spies under way |  | normal | Action 0x40 runs against the target. |  |
| Attack launched |  | normal | Action 0x49 was sent. The target id is cleared, so the next calculation picks a new one. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Target chosen | calc | `!target_valid` | No target | The target was torn down or now belongs to the attacker's own owner; it is dropped and a new one is chosen in the same call. | `msg = 0`<br>`ret = 0` | `gm_SearchTable67` | `0x00480c9c` |
| 1 | Spies under way | calc | `!target_valid` | No target | The target vanished while spies were out. | `msg = 0`<br>`ret = 0` | `gm_SearchTable67` | `0x00480c9c` |
| 2 | No target | calc | `!candidate` | No target | No rival building qualifies. Only owned, enabled buildings of type category 0x13, 4 or 0x10 that are not the town's and not already under action 0x62 are considered. | `msg = 0`<br>`ret = 0`<br>returns `0` | `he_HasNoActiveAction0x62` | `0x00480f44` |
| 3 | No target | calc |  | Target chosen | The most attractive rival building becomes the target. Attractive means: low protection level, a quarter with low values on the crime grid, and a rich owner with full stores; a random factor is mixed in. The same call goes on with the report test, so the return value is the one of the following step (1 for the usual spy mission); ret = 1 here stands for that case. | `msg = 0`<br>`ret = 1`<br>returns `1` | `sim_Supermap2Tile` `gm_GetBuildingProtLevel` `gm_RandomMod` `gm_CalcOwnerAndStockValue` | `0x00480eb5` |
| 4 | Target chosen | calc | `(!report \|\| !report_good) && !busy` | Spies under way | There is no usable spy report and no mission is running: up to eight free men are sent to spy ('spioniert bei'). The message goes out even with no free man; its member list is then all -1. | `msg = 0x40`<br>`ret = 1`<br>returns `1` | `gm_ff_Objekt` `he_ff_Handlung` `cm_SendCopyEntityData` | `0x00481058` |
| 5 | Target chosen | calc | `busy && (!report \|\| !report_good \|\| men >= 3)` | Target chosen | A mission against the target is already running ('hat schon eine Spionage laufen'); the master waits. | `msg = 0`<br>`ret = 1`<br>returns `1` | `he_ff_Handlung` `he_fn_Handlung` | `0x0048138d` |
| 6 | Spies under way | calc | `busy && (!report \|\| !report_good \|\| men >= 3)` | Spies under way | The spies are still out, or the earlier mission is not finished ('hat aber noch eine Spionage nicht beendet'). | `msg = 0`<br>`ret = 1`<br>returns `1` | `he_ff_Handlung` `he_fn_Handlung` | `0x0048138d` |
| 7 | Spies under way | calc | `!report \|\| !report_good` | Spies under way | The spies are back but the report is missing or too poor: they are sent again. | `msg = 0x40`<br>`ret = 1`<br>returns `1` | `gm_RandomMod` `cm_SendCopyEntityData` | `0x00481058` |
| 8 | Spies under way | calc | `men < 3` | Spies under way | The report is good but fewer than three men are free; the attack has to wait. | `msg = 0`<br>`ret = 0`<br>returns `0` |  | `0x0048117e` |
| 9 | Target chosen | calc | `men < 3` | Target chosen | A good report exists but fewer than three men are free. | `msg = 0`<br>`ret = 0`<br>returns `0` |  | `0x0048117e` |
| 10 | Spies under way | calc |  | Attack launched | Good report, enough men, nothing else running: up to eight men attack the building ('greift an'). | `msg = 0x49`<br>`ret = 1`<br>returns `1` | `cm_SendCopyEntityData` | `0x00481260` |
| 11 | Target chosen | calc |  | Attack launched | A good report from an earlier mission is still there: the attack starts at once. | `msg = 0x49`<br>`ret = 1`<br>returns `1` | `cm_SendCopyEntityData` | `0x00481260` |
| 12 | Attack launched | calc |  | No target | The target was cleared when the attack was sent. | `msg = 0`<br>`ret = 0` |  | `0x00481345` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `calc` | ai_CalcAngriff(meister, men) | The guard master considers an attack. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `target_valid` | input | bool | 1 |  | The stored target still exists and does not belong to the attacker's own owner. |
| `candidate` | input | bool | 1 |  | The scan of all 256 buildings found a rival building. |
| `report` | input | bool | 0 |  | The guard house holds an object of type 0xca whose field +0x2a is the target: a spy report. |
| `report_good` | input | bool | 0 |  | The report's quality byte (+0x37) is at least 50 plus a random 0..49. |
| `busy` | input | bool | 0 |  | The guard house already runs a building spy mission (0x40), burglary (0x3f) or attack (0x49) against this target. |
| `men` | input | int | 4 | 0..12 | Free men passed in by the caller. |
| `msg` | output | int | 0 | 0 = none, 64 = 0x40 spy on building, 73 = 0x49 attack building | Action kind sent: 0x40 spy, 0x49 attack, 0 none. |
| `ret` | output | bool | 0 |  | 1 when the master's men are committed to the target (the caller then skips its other duties). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_CalcAngriff` | native disassembly | EXACT | GOLDTL `0x00480c60` | [`ai_meister.c`](../../../../src/Develop/DieGildeAddOn/ai/ai_meister.c) |

## Notes

- ai_CalcAngriff: GOLDTL 0x00480c60, 1861 bytes. The whole native body was read and agrees with the C: scoring, report quality test (byte +0x37 below gm_RandomMod(50) + 50 means spy again), limits of 8 and 3 men, message kinds and the places that write ai_target_entity_id (0x00480f06 sets it, 0x0048134d clears it).
- The DirectDraw editions initialize both tile coordinates to eight before scanning the crime grid. Their remaining byte differences are in the ordering of these stores and the grid pointer load.
- When no rival building qualifies at all, the original reads the id through a null pointer at 0x00480f06 and would crash. A town normally has rival buildings, so the case stays hidden. The model shows it as 'no target'.
- After choosing a new target the same call continues with the report test; the model stops at 'targeted' and needs a second event for the spy mission.
- The attack is only sent, and the target only cleared, when at least one man was found. Otherwise the function returns 1 without a message (0x00481395). The spy message has no such test and is sent with an empty member list (0x0048113b).
- With a good report the free-men test (men < 3, return 0 at 0x0048117e) runs before the search for running missions, so a running mission only yields 1 when the men suffice.
- Action 0x62, whose targets are skipped in the scan, is HE_SCHUTZGELD (protection money). he_HasNoActiveAction0x62 rejects a building while such an action names it (+0xb0) and its field +0xb8 is 1.
