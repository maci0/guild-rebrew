# Give up, attack or flee (turn-based party AI)

Generated from [`data/cutscenes/cut-combat-team-ai.json`](../../data/cutscenes/cut-combat-team-ai.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Combat cutscene (Kampf) main sequence](cut-combat-cutscene.md)

Older looking party AI. It compares the number of living fighters. An outnumbered party may give up as a whole. Otherwise each fighter attacks the nearest enemy or, when badly wounded, usually runs for an exit. No code refers to it, so it is probably unused.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-combat-team-ai)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Give up, attack or flee (turn-based party AI)](../../svg/cutscenes/cut-combat-team-ai.svg)

```mermaid
stateDiagram-v2
    state "Waiting" as s0
    state "Comparing strength" as s1
    state "Going through the men" as s2
    state "Given up" as s3
    state "Orders given" as s4
    [*] --> s0
    s0 --> s1: think [turn ≥ 1]
    s0 --> s0: think
    s1 --> s3: [own * 2 ≤ foes && roll_team ＞ 20]
    s1 --> s2
    s2 --> s2: next [(health ≥ 20 || roll_man ≤ 30) && found]
    s2 --> s2: next [health ≥ 20 || roll_man ≤ 30]
    s2 --> s2: next [exit_off_map]
    s2 --> s2: next
    s2 --> s4: end
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Waiting |  | initial | The party has no decision to make. |  |
| Comparing strength |  | choice | The party compares both sides. |  |
| Going through the men |  | normal | Each fighter is considered on his own. |  |
| Given up |  | final | The party leaves the fight to the enemy. |  |
| Orders given |  | final | All fighters know what to do. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Waiting | think | `turn >= 1` | Comparing strength | The fight is under way and the party thinks about it. |  |  | `0x004d7fa0` |
| 1 | Waiting | think |  | Waiting | In the opening round nobody fights yet. |  |  | `0x004d7fa0` |
| 2 | Comparing strength | automatic | `own * 2 <= foes && roll_team > 20` | Given up | At most half as many men as the enemy: usually the first fighter on the own list gets the give-up order 5. The slot is changed only on this machine; no update is sent. | `order = 5` | `gm_RandomMod` `gm_LookupEntityRecordIn32SlotTable` `gm_FindOrCreateEntitySlot` | `0x004d80c9` |
| 3 | Comparing strength | automatic |  | Going through the men | The party keeps fighting. |  |  | `0x004d80d8` |
| 4 | Going through the men | next | `(health >= 20 \|\| roll_man <= 30) && found` | Going through the men | The fighter is strong enough, or brave enough, and goes for the nearest enemy. | `order = 2` | `gm_GetEntityHealthRatio` `gm_RandomMod` `cut_FindCombatTarget` `cm_SendUpdateCutsceneEntitySlot` | `0x004d8137` |
| 5 | Going through the men | next | `health >= 20 \|\| roll_man <= 30` | Going through the men | There is nobody to attack, so the fighter keeps his old order. |  | `gm_GetEntityHealthRatio` `gm_RandomMod` `cut_FindCombatTarget` | `0x004d8142` |
| 6 | Going through the men | next | `exit_off_map` | Going through the men | The badly wounded fighter runs for the nearest exit. | `order = 3` | `gm_GetEntityHealthRatio` `gm_RandomMod` `d3_FindNearestEscapeNode` `d3_TransformPoint` `d3sm_3D2SuperMap` `cm_SendUpdateCutsceneEntitySlot` | `0x004d8169` |
| 7 | Going through the men | next |  | Going through the men | The badly wounded fighter wants to flee, but the order is dropped and he keeps his old one. |  | `gm_GetEntityHealthRatio` `gm_RandomMod` `d3_FindNearestEscapeNode` `d3_TransformPoint` `d3sm_3D2SuperMap` | `0x004d81a9` |
| 8 | Going through the men | end |  | Orders given | Everybody has an order. |  |  | `0x004d81e7` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `think` | Think | The party is asked for its decision. |
| `next` | Next fighter | The next fighter of the party is considered. |
| `end` | Last fighter done | Every fighter has his order. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `turn` | input | int | 1 | 0..100 | Finished turn rounds. Nothing happens in the first round. |
| `own` | input | int | 3 | 0..16 | Fighters of the own side whose status byte +8 is neither 0 (dead) nor 4 (just struck by weapon 0x16e). |
| `foes` | input | int | 3 | 0..16 | Fighters of the other side whose status byte +8 is neither 0 (dead) nor 4 (just struck by weapon 0x16e). |
| `roll_team` | input | int | 50 | 0..99 | Random number 0 to 99. Above 20 an outnumbered party gives up. |
| `health` | input | int | 100 | 0..100 | Health of the current fighter in percent. |
| `roll_man` | input | int | 50 | 0..99 | Random number 0 to 99. A badly wounded fighter stays in the fight at 30 or less. |
| `found` | input | bool | 1 |  | An enemy to attack was found. |
| `exit_off_map` | input | bool | 0 |  | The nearest exit lies outside the battle grid. Only then does the code send the escape order, which looks like a reversed test. |
| `order` | output | int | 0 | 0 = none, 2 = attack the nearest enemy, 3 = run for the nearest exit, 5 = give up | Order given last. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_UpdateCombatTeamAI` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004d7fa0` | [`cut_UpdateCombatTeamAI.c`](../../../../src/Develop/DieGildeAddOn/game/cut_UpdateCombatTeamAI.c) |
| `cut_UpdateCombatTeamOrders` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004d4430` | [`cut_UpdateCombatTeamOrders.c`](../../../../src/Develop/DieGildeAddOn/game/cut_UpdateCombatTeamOrders.c) |

## Notes

- The escape order is skipped when d3sm_3D2SuperMap succeeds (0x004d81a7, and 0x004d4579 in cut_UpdateCombatTeamOrders). Success is the normal case, so wounded fighters practically never flee through this code. Native code and C agree here.
- No caller of cut_UpdateCombatTeamAI (0x004d7fa0) or cut_UpdateCombatTeamOrders (0x004d4430) exists: neither the recovered C nor a byte scan of GoldTL finds a call, jump or pointer to them, so this AI is probably unused. The battle screen uses cut-combat-team-mode-assignment instead.
- cut_UpdateCombatTeamOrders (0x004d4430) applies the same attack or flee rule directly to the order slots. After the first round it keeps running escape and conquest orders and attacks on living targets (0x004d4458 to 0x004d4482).
