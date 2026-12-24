# Computer character feud (Fehde) life cycle

Generated from [`data/ai/ai-entity-feud.json`](../../data/ai/ai-entity-feud.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI entity turn scheduler](ai-entity-turn-scheduler.md) / [AI entity decision turn](ai-entity-turn.md)

Once per turn a computer character checks its feud (Fehde). Without one it may declare a feud on the character it likes least. A declared feud first builds up for a few turns, then is active (the routine returns the enemy so the turn can pick hostile methods) until the method runs of the turn raise its counter to its length, and ends after a cool-down or when either side stops qualifying.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-entity-feud)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 6 | 19 | `entity+0x210 (enemy id, -1 none), entity+0x215 (counter) against entity+0x216 (length)` |

Reviewed: a second reader compared every transition with the code.

![Computer character feud (Fehde) life cycle](../../svg/ai/ai-entity-feud.svg)

```mermaid
stateDiagram-v2
    state "No feud" as s0
    state "Feud declared, building up" as s1
    state "Feud active" as s2
    state "Feud running out" as s3
    state "Declare a feud?" as s4
    state "Build-up finished?" as s5
    [*] --> s0
    s0 --> s0: turn [!self_qualifies]
    s0 --> s4: turn
    s4 --> s0: [!enemy_found || !hate_enough]
    s4 --> s1
    s1 --> s0: turn [!self_qualifies || !enemy_valid || counter ＞ le…]
    s1 --> s3: turn [counter ≥ length]
    s1 --> s3: turn [reconciled]
    s2 --> s0: turn [!self_qualifies || !enemy_valid || counter ＞ le…]
    s2 --> s3: turn [counter ≥ length]
    s2 --> s3: turn [reconciled]
    s3 --> s0: turn [!self_qualifies || !enemy_valid || counter ＞ le…]
    s3 --> s3: turn [counter ≥ length]
    s3 --> s3: turn [reconciled]
    s2 --> s2: turn
    s2 --> s3: method-run [counter + run_inc ≥ length]
    s2 --> s2: method-run
    s1 --> s5: turn
    s5 --> s2: [counter ＞ 3]
    s5 --> s1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No feud | `+0x210 == -1` | initial | The character has no enemy. Each turn it may pick one. |  |
| Feud declared, building up | `+0x215 <= 3` | normal | A feud was declared and both sides were told, but the character does not act on it yet. The counter rises by 1 or 2 per turn. |  |
| Feud active | `3 < +0x215 < +0x216` | normal | The feud is on. Every turn the routine hands the enemy to the turn logic, which can then choose hostile methods against that character. |  |
| Feud running out | `+0x215 >= +0x216` | normal | The feud has run its length or the two reconciled. The counter rises by 1 per turn for up to five more turns, then the feud ends. |  |
| Declare a feud? |  | choice | The character looks for the rival it likes least and checks whether the dislike is strong enough. |  |
| Build-up finished? |  | choice | The build-up counter was raised by 1 or 2. Above 3 the feud becomes active. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No feud | turn | `!self_qualifies` | No feud | Only office holders and similar characters of standing start feuds. Others do nothing. | `ret = 0` |  | `0x0047d2a0` |
| 1 | No feud | turn |  | Declare a feud? | The character scans the first 256 entity slots for the rival with the lowest relation score, weighted by how close their ranks are. |  | `gm_IsNpcEntityState` `amt_GetEffectiveRoleLevel` `gm_CalcEntityFavor` | `0x0047d2a0` |
| 2 | Declare a feud? | automatic | `!enemy_found \|\| !hate_enough` | No feud | Nobody is disliked enough this turn. A random part of the threshold makes the moment of declaration vary. | `ret = 0` | `gm_RandomMod` | `0x0047d2a0` |
| 3 | Declare a feud? | automatic |  | Feud declared, building up | The feud is declared: the enemy id, the current relation delta and the feud length are stored and both parties are notified. Harder difficulty gives longer feuds. | `counter = 0`<br>`length = new_length`<br>`ret = 0` | `cm_RequestCopyEntityData` `he_NotifyFeudDeclared` | `0x0047d2a0` |
| 4 | Feud declared, building up | turn | `!self_qualifies \|\| !enemy_valid \|\| counter > length + 5` | No feud | The feud ends: one side lost its standing or is gone, or the cool-down ran out. All feud fields are cleared, and if the enemy still exists both are told the feud is over. | `counter = 0`<br>`length = 0`<br>`ret = 0` | `cm_RequestCopyEntityData` `he_NotifyFeudEnded` | `0x0047d2a0` |
| 5 | Feud declared, building up | turn | `counter >= length` | Feud running out | The feud has run its length. The counter keeps rising through the cool-down and the enemy is no longer handed to the turn logic. | `counter = counter + 1`<br>`ret = 0` |  | `0x0047d2a0` |
| 6 | Feud declared, building up | turn | `reconciled` | Feud running out | The relation improved since the declaration, so the feud is cut short and jumps straight into the cool-down. | `counter = length + 1`<br>`ret = 0` |  | `0x0047d2a0` |
| 7 | Feud active | turn | `!self_qualifies \|\| !enemy_valid \|\| counter > length + 5` | No feud | The feud ends: one side lost its standing or is gone, or the cool-down ran out. All feud fields are cleared, and if the enemy still exists both are told the feud is over. | `counter = 0`<br>`length = 0`<br>`ret = 0` | `cm_RequestCopyEntityData` `he_NotifyFeudEnded` | `0x0047d2a0` |
| 8 | Feud active | turn | `counter >= length` | Feud running out | The feud has run its length. The counter keeps rising through the cool-down and the enemy is no longer handed to the turn logic. | `counter = counter + 1`<br>`ret = 0` |  | `0x0047d2a0` |
| 9 | Feud active | turn | `reconciled` | Feud running out | The relation improved since the declaration, so the feud is cut short and jumps straight into the cool-down. | `counter = length + 1`<br>`ret = 0` |  | `0x0047d2a0` |
| 10 | Feud running out | turn | `!self_qualifies \|\| !enemy_valid \|\| counter > length + 5` | No feud | The feud ends: one side lost its standing or is gone, or the cool-down ran out. All feud fields are cleared, and if the enemy still exists both are told the feud is over. | `counter = 0`<br>`length = 0`<br>`ret = 0` | `cm_RequestCopyEntityData` `he_NotifyFeudEnded` | `0x0047d2a0` |
| 11 | Feud running out | turn | `counter >= length` | Feud running out | The feud has run its length. The counter keeps rising through the cool-down and the enemy is no longer handed to the turn logic. | `counter = counter + 1`<br>`ret = 0` |  | `0x0047d2a0` |
| 12 | Feud running out | turn | `reconciled` | Feud running out | The relation improved since the declaration, so the feud is cut short and jumps straight into the cool-down. | `counter = length + 1`<br>`ret = 0` |  | `0x0047d2a0` |
| 13 | Feud active | turn |  | Feud active | The feud stays active and the enemy is returned. This routine does not raise the counter here; ai_RunSelectedMethod does in the same turn (event method-run). | `ret = 1` |  | `0x0047d2a0` |
| 14 | Feud active | method-run | `counter + run_inc >= length` | Feud running out | The character carried out (or failed to carry out) a method while the feud was active. The counter rises by 1, 2 or 3 and reaches the feud length, so from the next turn the feud cools down. | `counter = counter + run_inc` | `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` | `ai_RunSelectedMethod.c:46-74` |
| 15 | Feud active | method-run |  | Feud active | The character carried out (or failed to carry out) a method while the feud was active. The counter rises by 1, 2 or 3 and the feud stays active. | `counter = counter + run_inc` | `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` | `ai_RunSelectedMethod.c:46-74` |
| 16 | Feud declared, building up | turn |  | Build-up finished? | The feud builds up by one or two steps this turn. | `counter = counter + roll` | `gm_RandomMod` | `0x0047d2a0` |
| 17 | Build-up finished? | automatic | `counter > 3` | Feud active | The build-up is over. The feud escalates, the parties are notified, and the enemy is returned for the first time. Byte +0x217 is copied to +0x218 at this point. | `ret = 1` | `he_NotifyFeudEscalated` | `0x0047d2a0` |
| 18 | Build-up finished? | automatic |  | Feud declared, building up | Still building up. Nothing hostile happens this turn. | `ret = 0` |  | `0x0047d2a0` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `turn` | ai_UpdateEntityFeud(entity) | Called from the character's turn update (ai_UpdateEntityTurn). |
| `method-run` | ai_RunSelectedMethod(entity) | Called from ai_UpdateEntityTurn after ai_UpdateEntityFeud when the entity selected a method (+0x1b1 clear, ai_SelectEntityMethod nonzero, and the method changed or has flag 0x200). ai_FeudTargetEntity holds the value this routine returned and is cleared after the turn. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `counter` | internal | int | 0 | 0..80 | Byte at entity+0x215: feud progress counter. 0..3 build-up, 4 up to length-1 active, length and above cool-down. |
| `length` | internal | int | 0 | 0..60 | Byte at entity+0x216: feud length, set at declaration to \|score\|/3 + 1 clamped to 2*difficulty+0xf .. 2*difficulty+0x23. |
| `self_qualifies` | input | bool | 1 |  | The character holds an office (+0x166), has byte +0x169 set, or is of kind 5. |
| `enemy_found` | input | bool | 1 |  | The scan of 256 entity slots found a rival: a kind 6 or 7 entity or a computer character with +0x164 or +0x167 set, whose relation score is below 128 and whose favor value (gm_CalcEntityFavor) is below 34. |
| `hate_enough` | input | bool | 1 |  | relation[enemy][self]/2 + delta[enemy][self] is below -50 - rand(0x20). |
| `new_length` | input | int | 20 | 15..45 | Length computed at declaration. |
| `enemy_valid` | input | bool | 1 |  | The stored enemy still exists and holds an office, has +0x169 set, or is of kind 5, 6 or 7. |
| `reconciled` | input | bool | 0 |  | delta[enemy][self] plus the base favour stored at +0x214 at declaration is above 0: the relation improved since the feud began. |
| `roll` | input | int | 1 | 1..2 | gm_RandomMod(2) + 1, the build-up step. |
| `run_inc` | input | int | 2 | 1 = 1 method ran, current and saved method differ, 2 = 2 method ran, current method equals saved method, 3 = 3 no saved method or its run callback returned 0 | Amount ai_RunSelectedMethod adds to the counter +0x215 when it is called in a turn where this routine returned the enemy (ai_FeudTargetEntity, GOLDTL 0x77261c, set by ai_UpdateEntityTurn) and the enemy id equals +0x210. |
| `ret` | output | int | 0 |  | Return value: 1 stands for the enemy entity pointer (feud active this turn), 0 for NULL. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_UpdateEntityFeud` | native disassembly | SIZE_MISMATCH | GOLDTL `0x0047d2a0` | [`ai_UpdateEntityFeud.c`](../../../../src/Develop/DieGildeAddOn/game/ai_UpdateEntityFeud.c) |
| `ai_RunSelectedMethod` | C source | RELOC | GOLDTL `0x00495690` | [`ai_RunSelectedMethod.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunSelectedMethod.c) |

## Notes

- GOLDTL status is SIZE_MISMATCH. Transitions were read from the GOLDTL decompile at 0x0047d2a0; ai_UpdateEntityFeud.c agrees with it.
- Field writes go through the packet helpers (begin at 0x004c4510, set 0x004c4570, add 0x004c4670, commit 0x004c5360), so they replicate to network peers.
- Byte +0x218 (method_eligibility_mask) filters which methods the character may choose: ai_SelectEntityMethod (RELOC, ai_SelectEntityMethod.c:77) and ai_CalculateMatchingMethodEffects (RELOC, line 28) skip a method when (method flags & +0x218) is 0, and ai_SelectBestMethod turns 0 into 1. The method flags come from am_RegisterGameMethods (RELOC): almost every method has bit 1, hostile ones add bits 0x40, 0x80 or 0x100 (Sabotieren 0x1c3, Verpruegeln 0x1c9, Beleidigen 0xc9, Erpressen 0xc9, UseObject (Gemeinheit) 0xc9). So 1 means ordinary behaviour. Byte +0x217 is the character's personal feud mask, drawn at creation from 0x3c, 0x3e, 0x4e, 0x56, 0x58, 0x5c and 0xc2 (gm_CreateCharacterEntity.c:224..440), none with bit 1. On escalation +0x218 takes that mask, so while the feud lasts the character only considers the methods of its own feud style, and when the feud ends or cools down it returns to 1.
- The candidate score is delta[candidate][self] (row candidate * 0x300 + self index, 0x0047d372) * (10 - 0.5 * |rank difference|) * 0.1, lower is worse. The rank values come from the function at 0x00508eb0.
- During the active phase this routine does not raise the counter. ai_RunSelectedMethod (RELOC, ai_RunSelectedMethod.c:46-74, native 0x004957c5..0x00495878) does: when ai_FeudTargetEntity is set and its id equals +0x210 it adds 2 (method ran, current equals saved method), 1 (ran, methods differ) or 3 (no saved method or run returned 0). The active phase therefore lasts until those adds reach the length.
