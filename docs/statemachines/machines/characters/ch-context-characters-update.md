# Context character update (Gold combat scene)

Generated from [`data/characters/ch-context-characters-update.json`](../../data/characters/ch-context-characters-update.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md)

ch_UpdateContextCharacters (GOLD; cut_UpdateCombatEffects in GOLDTL and GOLDDETL) runs once per frame over the 32 entries of ch_ContextCharacters. Every 350 game ticks it steps a per character counter, then for each character it updates the visibility of a special gear effect and turns the character toward its current target, and it ends with the floating damage popups. Read from the native body because the C body is a STUB.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-context-characters-update)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Context character update (Gold combat scene)](../../svg/characters/ch-context-characters-update.svg)

```mermaid
stateDiagram-v2
    state "Between calls" as s0
    state "Step the +8 counters" as s1
    state "Gear 0x172 visibility" as s2
    state "Turn toward target" as s3
    state "Floating damage popups" as s4
    [*] --> s0
    s0 --> s1: update [local_is_active && period_tick]
    s0 --> s2: update
    s1 --> s2: next
    s2 --> s3: next
    s3 --> s2: next [more_chars && has_target && !target_close && !w…]
    s3 --> s2: next [more_chars]
    s3 --> s4: next [has_target && !target_close && !walking && yaw_…]
    s3 --> s4: next
    s4 --> s0: next
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Between calls |  | initial | The context character update is not running. |  |
| Step the +8 counters |  | normal | Every 350 game ticks each context character's countdown byte is stepped. | [Context character counter (+8)](ch-context-counter-e8.md) |
| Gear 0x172 visibility |  | normal | The visibility of a character that wears the special gear is recomputed. | [Gear 0x172 visibility](ch-context-stealth-visibility.md) |
| Turn toward target |  | normal | A character that has a target is turned a little toward it. |  |
| Floating damage popups |  | normal | The floating damage numbers above the characters are advanced. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Between calls | update | `local_is_active && period_tick` | Step the +8 counters | The local player is the active one and the period has come round, so the countdowns are stepped first. |  |  | `0x004cf023` |
| 1 | Between calls | update |  | Gear 0x172 visibility | No countdown step is due, so the pass starts directly with the characters. |  |  | `0x004cf0d4` |
| 2 | Step the +8 counters | next |  | Gear 0x172 visibility | The countdowns are stepped and the per character pass begins. |  | `gm_LookupWeaponSpec` `cut_RandMod` `cm_RequestReduceLifespan` | `0x004cf0a7` |
| 3 | Gear 0x172 visibility | next |  | Turn toward target | The gear effect of this character is settled and the pass looks at its target. | `turned = 0` | `gm_GetEquippedCombatGear` `gm_GetEntityControlMask` `d3_SetSubtreeVisible` `d3_ChangeObjectTransparency` | `0x004cf260` |
| 4 | Turn toward target | next | `more_chars && has_target && !target_close && !walking && yaw_large` | Gear 0x172 visibility | The character stands away from its target and looks elsewhere, so it turns toward it. Then the next character follows. | `turned = 1` | `gm_FindEntitySlot` `gm_LookupEntityRecordIn32SlotTable` `d3_ComputeYawToTarget` `d3_SetObjectEulerRotation` | `0x004cf343` |
| 5 | Turn toward target | next | `more_chars` | Gear 0x172 visibility | The character needs no turn and the next character follows. |  |  | `0x004cf260` |
| 6 | Turn toward target | next | `has_target && !target_close && !walking && yaw_large` | Floating damage popups | The last character turns toward its target and the pass goes on to the damage numbers. | `turned = 1` | `d3_SetObjectEulerRotation` `d2_UpdateFloatingDamagePopups` | `0x004cf343` |
| 7 | Turn toward target | next |  | Floating damage popups | The last character needs no turn and the pass goes on to the damage numbers. |  | `d2_UpdateFloatingDamagePopups` | `0x004cf260` |
| 8 | Floating damage popups | next |  | Between calls | d2_UpdateFloatingDamagePopups (0x004cee20) is reached by a tail call. |  |  | `0x004cf000` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | ch_UpdateContextCharacters() | The per frame update of the characters that take part in the current fight or scene context. |
| `next` | next step | The update moves on to its next step or its next character. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `local_is_active` | input | bool | 1 |  | Entity id of cut_ActivePlayerEntity equals the local id at 0x60cb3c. |
| `period_tick` | input | bool | 0 |  | gm_GameTicks modulo 350 is 0. |
| `has_target` | input | bool | 0 |  | The character's entity slot has kind 2, a set byte at +0x1d and a target record. |
| `target_close` | input | bool | 0 |  | Character and target are within 10 units. |
| `walking` | input | bool | 0 |  | Head action kind is 0x2d or 0x3a. |
| `yaw_large` | input | bool | 0 |  | Absolute yaw to the target is above 0.08. |
| `more_chars` | input | bool | 0 |  | The loop has not reached entry 32. |
| `turned` | output | bool | 0 |  | The character was rotated by a quarter of the yaw. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_UpdateContextCharacters` | native disassembly | SIZE_MISMATCH | GOLD `0x004cf000` | [`ch_UpdateContextCharacters.c`](../../../../src/Develop/DieGildeAddOn/game/ch_UpdateContextCharacters.c) |
| `cut_UpdateCombatEffects` | native disassembly | RELOC | GOLDTL `0x004d0070` | [`cut_UpdateCombatEffects.c`](../../../../src/Develop/DieGildeAddOn/game/cut_UpdateCombatEffects.c) |

## Sub-machines

- [Context character counter (+8)](ch-context-counter-e8.md): Byte +8 of a context character counts down from 4 once per 350 game ticks while the local player is the active one. Each step except the last requests a lifespan reduction; at 1 the byte is replaced by 100, which stops the countdown.
- [Gear 0x172 visibility](ch-context-stealth-visibility.md): A context character whose equipped combat gear has kind 0x172 is drawn half transparent for a player who controls it, fades in for others as an opposing character comes closer than 100 units, and is invisible otherwise. The state is recomputed on every call.

## Notes

- The feature is not GOLD only. GOLDTL cut_UpdateCombatEffects (0x004d0070, 877 bytes) has the same instruction sequence and callees, with gm_CalcEntityFlatDistance in place of gm_GetCharacterDistFromTarget and a tail call to d2_UpdateFloatingStatTexts. GOLDDETL has it at 0x004bd360 (877 bytes, not compared). The cutscenes slice documents that body as cut-combat-poison-countdown and cut-combat-cloak-visibility.
- Native evidence: Europa1400Gold.exe 0x004cf000, 877 bytes, decompiler output plus the call list of the disassembly. Its GOLDTL and GOLDDETL counterpart is cut_UpdateCombatEffects at another address.
- The table spans 0x007603a0 to 0x00760420 in GOLD, 32 pointers.
