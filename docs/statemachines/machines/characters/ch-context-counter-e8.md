# Context character counter (+8)

Generated from [`data/characters/ch-context-counter-e8.json`](../../data/characters/ch-context-counter-e8.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Context character update (Gold combat scene)](ch-context-characters-update.md)

Byte +8 of a context character counts down from 4 once per 350 game ticks while the local player is the active one. Each step except the last requests a lifespan reduction; at 1 the byte is replaced by 100, which stops the countdown.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-context-counter-e8)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 6 | 12 |  |

Reviewed: a second reader compared every transition with the code.

![Context character counter (+8)](../../svg/characters/ch-context-counter-e8.svg)

```mermaid
stateDiagram-v2
    state "0" as s0
    state "1" as s1
    state "2" as s2
    state "3" as s3
    state "4" as s4
    state "100 (countdown off)" as s5
    state "any state" as any_state
    [*] --> s5
    s4 --> s3: period
    s3 --> s2: period
    s2 --> s5: period
    s1 --> s0: period
    s5 --> s5: period
    s0 --> s0: period
    any_state --> s4: set [set_value == 4]
    any_state --> s3: set [set_value == 3]
    any_state --> s2: set [set_value == 2]
    any_state --> s1: set [set_value == 1]
    any_state --> s0: set [set_value == 0]
    any_state --> s5: set
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 | `0` | normal | Skipped by the countdown. Other code treats 0 as not alive. |  |
| 1 | `1` | normal | Not produced by this function. |  |
| 2 | `2` | normal | The countdown has one more step before it switches itself off. |  |
| 3 | `3` | normal | The countdown is one step in and has sent one lifespan reduction. |  |
| 4 | `4` | normal | The countdown was just started by code outside this function. |  |
| 100 (countdown off) | `100` | initial | Any value above 4 is left alone. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 4 | period |  | 3 | A period passed, so the character loses lifespan and the countdown steps down. | `damage = 1` | `gm_LookupWeaponSpec` `cut_RandMod` `cm_RequestReduceLifespan` | `0x004cf0a7` |
| 1 | 3 | period |  | 2 | A period passed, so the character loses lifespan again and the countdown steps down. | `damage = 1` | `gm_LookupWeaponSpec` `cut_RandMod` `cm_RequestReduceLifespan` | `0x004cf0a7` |
| 2 | 2 | period |  | 100 (countdown off) | The decremented value 1 is overwritten with 100 and no request is sent. | `damage = 0` |  | `0x004cf054` |
| 3 | 1 | period |  | 0 | Follows from the code for a start value of 1: stored as 0 and a request with stage 0 is sent. | `damage = 1` | `cm_RequestReduceLifespan` | `0x004cf04f` |
| 4 | 100 (countdown off) | period |  | 100 (countdown off) | The countdown is switched off, so the period passes without effect. | `damage = 0` |  | `0x004cf023` |
| 5 | 0 | period |  | 0 | The byte is 0, which the countdown skips, so the period passes without effect. | `damage = 0` |  | `0x004cf023` |
| 6 | any state | set | `set_value == 4` | 4 | External write. The source address is the gate that reads the byte. |  |  | `0x004cf023` |
| 7 | any state | set | `set_value == 3` | 3 | Code outside this function stores 3 in the byte. |  |  | `0x004cf023` |
| 8 | any state | set | `set_value == 2` | 2 | Code outside this function stores 2 in the byte. |  |  | `0x004cf023` |
| 9 | any state | set | `set_value == 1` | 1 | Code outside this function stores 1 in the byte. |  |  | `0x004cf023` |
| 10 | any state | set | `set_value == 0` | 0 | Code outside this function stores 0 in the byte. |  |  | `0x004cf023` |
| 11 | any state | set |  | 100 (countdown off) | Code outside this function stores a value above 4, which leaves the countdown off. |  |  | `0x004cf023` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `period` | 350 tick period | Only while cut_ActivePlayerEntity is the local player. |
| `set` | counter written elsewhere | Byte +8 is written outside this function; a Poison Dagger hit writes 4 (GOLD 0x004d38d9). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `damage` | output | int | 0 |  | 1 when cm_RequestReduceLifespan was sent in this step. |
| `set_value` | input | int | 4 | 0..255 | Value written by code outside this function: 4 when a Poison Dagger hit lands (GOLD 0x004d38d9). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_UpdateContextCharacters` | native disassembly | SIZE_MISMATCH | GOLD `0x004cf000` | [`ch_UpdateContextCharacters.c`](../../../../src/Develop/DieGildeAddOn/game/ch_UpdateContextCharacters.c) |
| `cut_UpdateCombatEffects` | native disassembly | RELOC | GOLDTL `0x004d0070` | [`cut_UpdateCombatEffects.c`](../../../../src/Develop/DieGildeAddOn/game/cut_UpdateCombatEffects.c) |

## Notes

- The feature is not GOLD only. GOLDTL cut_UpdateCombatEffects (0x004d0070, 877 bytes) has the same instruction sequence and callees, with gm_CalcEntityFlatDistance in place of gm_GetCharacterDistFromTarget and a tail call to d2_UpdateFloatingStatTexts. GOLDDETL has it at 0x004bd360 (877 bytes, not compared). The cutscenes slice documents that body as cut-combat-poison-countdown.
- The request amount is (rand(spec[6] - spec[5]) + spec[5]) * float at +0x1c of the character * the constant at 0x005ece60, with spec = gm_LookupWeaponSpec(0x16e). The third argument is the new counter value.
- The counter is the poison countdown: weapon spec 0x16e is the Poison Dagger (A_Obj.dat Giftdolch, text 0xc84 "Poison Dagger"), the hit sets the byte to 4 and each step requests a lifespan reduction.
- The start value 4 is written when a Poison Dagger (object 0x16e, A_Obj.dat Giftdolch) hit lands: GOLD 0x004d38d9 stores 4 at byte +8 of the hit character right after cmp [esi], 0x16e and pushes text 0x1188 "%1s %1N1 is poisoned!" (Text_K_Kampf.res). The GOLD function has no functions.tsv row; its GOLDTL counterpart is gm_ResolveDuelHit (0x004d4950, RELOC, gm_ResolveDuelHit.c:145). No other writer of value 4 was found; the set event keeps any value for the other cases.
