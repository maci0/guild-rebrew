# AI entity decision turn

Generated from [`data/ai/ai-entity-turn.json`](../../data/ai/ai-entity-turn.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI entity turn scheduler](ai-entity-turn-scheduler.md)

One decision turn of a computer-run entity. It hires a Meister (workshop manager) for every own workshop that lacks one, updates the feud target, builds the action candidates, selects a method and runs it when the method changed or is flagged as repeatable.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-entity-turn)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 8 | 14 | `entity+0x132 (saved_method)` |

Reviewed: a second reader compared every transition with the code.

![AI entity decision turn](../../svg/ai/ai-entity-turn.svg)

```mermaid
stateDiagram-v2
    state "Not this entity's turn" as s0
    state "Is this entity ours to run?" as s1
    state "Flags 0x3000 clear?" as s2
    state "Hire missing Meisters" as s3
    state "Alive?" as s4
    state "Update feud target" as s5
    state "Select a method" as s6
    state "Run it now?" as s7
    [*] --> s0
    s0 --> s1: turn
    s1 --> s0: [!npc_kind || !my_shard]
    s1 --> s2
    s2 --> s0: [flags_3000]
    s2 --> s3
    s3 --> s4
    s4 --> s0: [health ≤ 0]
    s4 --> s5
    s5 --> s6
    s6 --> s0: [busy != 0]
    s6 --> s0: [picked == 0]
    s6 --> s7
    s7 --> s0: [method_changed || repeatable]
    s7 --> s0
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not this entity's turn |  | initial | The callback has not been evaluated for this entity in the current AI turn. |  |
| Is this entity ours to run? |  | choice | Only computer-run kinds take turns. In multiplayer each machine runs only the entities whose id falls on its shard. |  |
| Flags 0x3000 clear? |  | choice | Entities with either bit set at +0x1cc take no decisions (the bits' names are not established; the scheduler also uses them to select entities for the wound healing step on +0x24). |  |
| Hire missing Meisters |  | choice | All 0x100 building records are scanned for workshops of the entity that no entity of kind 1 or 2 is linked to through its +0x16c pointer; the hiring log text calls the missing person the Meister. |  |
| Alive? |  | choice | A dead entity (health 0) manages its workshops no further and takes no action. |  |
| Update feud target |  | choice | The entity reviews whom it is feuding with. The result is published in g_6f0468 (ai_FeudTargetEntity) for the pick callbacks of this turn. | [Computer character feud (Fehde) life cycle](ai-entity-feud.md) |
| Select a method |  | choice | Unless the entity is busy, every registered method is scored and its pick callback asked. The best one and its request records are stored on the entity. |  |
| Run it now? |  | choice | A newly chosen method runs at once. The same method as before runs again only when it carries flag 0x200. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not this entity's turn | turn |  | Is this entity ours to run? | The scheduler hands the entity its turn. | `hired = 0`<br>`ran = 0` |  | `ai_UpdateEntityTurn.c:38` |
| 1 | Is this entity ours to run? | automatic | `!npc_kind \|\| !my_shard` | Not this entity's turn | A human player's character, or an entity another machine is responsible for. |  | `ai_IsEntityTurnActive` | `ai_UpdateEntityTurn.c:53` |
| 2 | Is this entity ours to run? | automatic |  | Flags 0x3000 clear? | This machine runs the entity. |  |  | `ai_UpdateEntityTurn.c:55` |
| 3 | Flags 0x3000 clear? | automatic | `flags_3000` | Not this entity's turn | The entity is excluded from decisions. |  |  | `ai_UpdateEntityTurn.c:56` |
| 4 | Flags 0x3000 clear? | automatic |  | Hire missing Meisters | Neither of the two bits that exclude a character from decisions is set, so it first looks whether one of its workshops lacks a Meister (workshop manager). |  |  | `ai_UpdateEntityTurn.c:58` |
| 5 | Hire missing Meisters | automatic |  | Alive? | For each unmanned workshop a Meister is requested with the two prototype values at +0x230 and +0x223. The log line '%s stellt Meister fuer '%s' ein' (hires a Meister for) is formatted but not shown. | `hired = unmanned` | `gm_GetBuildingTypeCategory` `cm_RequestAssignWorker` | `ai_UpdateEntityTurn.c:91` |
| 6 | Alive? | automatic | `health <= 0` | Not this entity's turn | The character is dead, so it feuds with nobody and plans no deed. Missing masters were still requested before this test. |  |  | `ai_UpdateEntityTurn.c:107` |
| 7 | Alive? | automatic |  | Update feud target | The entity lives and reviews its feud. |  | `ai_UpdateEntityFeud` | `ai_UpdateEntityTurn.c:109` |
| 8 | Update feud target | automatic |  | Select a method | With the feud target known the action candidates are rebuilt. |  | `ai_BuildActionCandidates` | `ai_UpdateEntityTurn.c:110` |
| 9 | Select a method | automatic | `busy != 0` | Not this entity's turn | The entity is busy with something, so no method is scored at all. The feud global is cleared. |  |  | `ai_UpdateEntityTurn.c:112` |
| 10 | Select a method | automatic | `picked == 0` | Not this entity's turn | No method is worth doing. The feud global is cleared. |  | `ai_SelectEntityMethod` | `ai_UpdateEntityTurn.c:112` |
| 11 | Select a method | automatic |  | Run it now? | The character has found a deed worth doing. The last test is whether it differs from the deed of the turn before. |  | `ai_SelectEntityMethod` | `ai_UpdateEntityTurn.c:113` |
| 12 | Run it now? | automatic | `method_changed \|\| repeatable` | Not this entity's turn | The method is executed and its desire effects are applied. The feud global is cleared afterwards. | `ran = 1` | `ai_RunSelectedMethod` | `ai_UpdateEntityTurn.c:115` |
| 13 | Run it now? | automatic |  | Not this entity's turn | The same method as last turn and not repeatable: nothing runs. The feud global is cleared. |  |  | `ai_UpdateEntityTurn.c:118` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `turn` | ai_UpdateEntityTurn() | The scheduler visits the entity's slot. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `npc_kind` | input | bool | 1 |  | gm_IsNpcEntityState: entity kind is 2, 3, 4 or 5. |
| `my_shard` | input | bool | 1 |  | Single player (gm_PlayerCount == 0), or entity id % gm_PlayerCount equals this machine's shard or turn index. |
| `flags_3000` | input | bool | 0 |  | Bits 0x3000 of entity+0x1cc. |
| `unmanned` | input | int | 0 | 0.. | Number of own workshops (category in the mask gm_ResidenceBuildingMaskLo/gm_ResidenceBuildingMaskHi, flag 1 at +0x5a clear, building category group not 6) without an employee of role 1 or 2. |
| `health` | input | int | 50 | 0..100 | Entity byte +8. |
| `busy` | input | int | 0 |  | Entity byte +0x1b1. Nonzero blocks method selection. |
| `picked` | input | int | 1 |  | ai_SelectEntityMethod returns nonzero (saved_method). |
| `method_changed` | input | bool | 1 |  | entity+0x132 differs from its value before the selection. |
| `repeatable` | input | bool | 0 |  | Flag 0x200 in the flags of the method now at +0x132. |
| `hired` | output | int | 0 |  | Number of Meister hiring requests sent this turn. |
| `ran` | output | bool | 0 |  | 1 when ai_RunSelectedMethod was called. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_UpdateEntityTurn` | C source | RELOC | GOLDTL `0x0047d810` | [`ai_UpdateEntityTurn.c`](../../../../src/Develop/DieGildeAddOn/game/ai_UpdateEntityTurn.c) |
| `ai_IsEntityTurnActive` | C source | RELOC | GOLDTL `0x0047d240` | [`gm_IsNpcEntityState.c`](../../../../src/Develop/DieGildeAddOn/game/gm_IsNpcEntityState.c) |

## Sub-machines

- [Computer character feud (Fehde) life cycle](ai-entity-feud.md): Once per turn a computer character checks its feud (Fehde). Without one it may declare a feud on the character it likes least. A declared feud first builds up for a few turns, then is active (the routine returns the enemy so the turn can pick hostile methods) until the method runs of the turn raise its counter to its length, and ends after a cool-down or when either side stops qualifying.

## Notes

- ai_SelectEntityMethod and ai_RunSelectedMethod form the decision loop documented by the other part of this slice (ai-decision-cycle).
- ai_IsEntityTurnActive: GOLD 0x0047dd80, GOLDDE 0x0047dd90, GOLDTL 0x0047d240 and GOLDDETL 0x0046c200.
- The scan flagged a state write in this file: g_6f0468 is set to the feud target for the duration of the turn and cleared at the end (lines 107 and 116).
