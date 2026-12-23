# Pregnancy and birth

Generated from [`data/game-rules/pregnancy-cycle.json`](../../data/game-rules/pregnancy-cycle.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [People and dynasties](map-game-rules-people.md) / [Character kind changes](entity-kind-lifecycle.md)

Each time a married woman is aged, gm_UpdateEntityPregnancy adds a fertility step to the float at character +0x7c (cm_RequestChangeFloat adds its value). Once the sum is above 1.0 a child is born on the next update and the value drops to between -0.5 and 0.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/pregnancy-cycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 10 | `entity + 0x7c` |

Reviewed: a second reader compared every transition with the code.

![Pregnancy and birth](../../svg/game-rules/pregnancy-cycle.svg)

```mermaid
stateDiagram-v2
    state "Not expecting" as s0
    state "Expecting" as s1
    [*] --> s0
    s0 --> s0: age-tick [!eligible || !husband_ok]
    s0 --> s0: age-tick [heir_grown || children == 4]
    s0 --> s1: age-tick [fertility + roll ＞ 100]
    s0 --> s0: age-tick
    s1 --> s0: age-tick [eligible && spouse_exists && !alloc_failed && d…]
    s1 --> s0: age-tick [eligible && spouse_exists && !alloc_failed && h…]
    s1 --> s0: age-tick [eligible && spouse_exists && !alloc_failed]
    s1 --> s0: age-tick [eligible && spouse_exists && alloc_failed]
    s1 --> s0: age-tick [eligible && !spouse_exists]
    s1 --> s1: age-tick
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not expecting | `+0x7c <= 1.0` | initial | The woman is not expecting. Every eligible update adds a fertility step. |  |
| Expecting | `+0x7c > 1.0` | normal | The accumulated value went above 1.0. The child is born on the next update. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not expecting | age-tick | `!eligible \|\| !husband_ok` | Not expecting | Men, the dead, the unmarried, women over 38 and blocked characters are skipped. |  |  | `gm_UpdateEntityPregnancy.c:46` |
| 1 | Not expecting | age-tick | `heir_grown \|\| children == 4` | Not expecting | Families with a child of kind 5, 6 or 7 or exactly four living children get no step. A dynasty husband with five living children in his own slots also stops it. |  |  | `gm_UpdateEntityPregnancy.c:177` |
| 2 | Not expecting | age-tick | `fertility + roll > 100` | Expecting | The step brings the sum above 1.0: she is expecting. With no children this takes three or four updates; the table makes each further child slower. | `fertility += roll` | `cm_RequestChangeFloat` | `gm_UpdateEntityPregnancy.c:198` |
| 3 | Not expecting | age-tick |  | Not expecting | The sum stays at or below 1.0; the next update adds another step. | `fertility += roll` | `cm_RequestChangeFloat` | `gm_UpdateEntityPregnancy.c:197` |
| 4 | Expecting | age-tick | `eligible && spouse_exists && !alloc_failed && dynasty` | Not expecting | A dynasty child is born: the value is set to between -0.5 and 0 (rand01 * -0.5 minus the old value is added), the child record is created at the family home, and a packet of type 7 with the dynasty parent and the child is queued for 8 to 11 o'clock. The update ends here. | `fertility = -25`<br>`births++` | `cm_RequestChangeFloat` `cm_RequestAllocSpieler` `cm_StepCommandQueue` `cm_RequestChangeAttribute` `cm_EnqueueStagedPacket` | `gm_UpdateEntityPregnancy.c:129` |
| 5 | Expecting | age-tick | `eligible && spouse_exists && !alloc_failed && husband_ok && !(heir_grown \|\| children == 4)` | Not expecting | A child of a non dynasty family is born and the same update goes on to add the next fertility step. | `fertility = -25 + roll`<br>`births++` | `cm_RequestChangeFloat` `cm_RequestAllocSpieler` `cm_StepCommandQueue` | `gm_UpdateEntityPregnancy.c:164` |
| 6 | Expecting | age-tick | `eligible && spouse_exists && !alloc_failed` | Not expecting | A child of a non dynasty family is born; no step follows because the husband is dead, she is over 38 or the family is full. | `fertility = -25`<br>`births++` | `cm_RequestChangeFloat` `cm_RequestAllocSpieler` `cm_StepCommandQueue` | `gm_UpdateEntityPregnancy.c:129` |
| 7 | Expecting | age-tick | `eligible && spouse_exists && alloc_failed` | Not expecting | Creating the child failed (command status 2): the value is already lowered, no child exists and the update ends. | `fertility = -25` | `cm_RequestChangeFloat` `cm_RequestAllocSpieler` `cm_StepCommandQueue` | `gm_UpdateEntityPregnancy.c:133` |
| 8 | Expecting | age-tick | `eligible && !spouse_exists` | Not expecting | The spouse record is gone: the value is lowered and no child is created. | `fertility = -25` | `cm_RequestChangeFloat` | `gm_UpdateEntityPregnancy.c:64` |
| 9 | Expecting | age-tick |  | Expecting | The woman is no longer eligible (for example dead); nothing happens. |  |  | `gm_UpdateEntityPregnancy.c:43` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `age-tick` | gm_UpdateEntityPregnancy(entity) | Called from gm_AgeAndUpdateEntity for every aged character. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `eligible` | input | bool | 1 |  | Kind below 10, alive, gender byte +9 is 1 (female), block counter +0x1b1 is 0 (not jailed or held hostage) and the engaged flag 0x40000 of +0x1c8 is clear. |
| `husband_ok` | input | bool | 1 |  | The spouse record (id at +0x5c) exists, its health byte is not 0, and the woman is at most 0x26 (38) years old. Only the fertility step needs this; the birth only needs the record to exist. |
| `children` | input | int | 0 | 0..5 | Children in family slots 3 to 7 of +0x68 whose kind is not 0xf. Exactly 4 stops further steps; with 5 the table entry is 0.0. |
| `heir_grown` | input | bool | 0 |  | One of the children is already a player or dynasty character (kind 5, 6 or 7). |
| `spouse_exists` | input | bool | 1 |  | gm_LookupEntityRecordById finds the spouse record at +0x5c. |
| `dynasty` | input | bool | 0 |  | The husband or the woman is of kind 6 or 7 (dynasty character). Then a birth also sends a family packet and the update ends; otherwise the fertility step of the same update follows the birth. |
| `alloc_failed` | input | bool | 0 |  | The cm_RequestAllocSpieler command for the child ended with status 2. |
| `roll` | input | int | 60 | 0..250 | Fertility step times 100: (1 + rand01) * gm_PregnancyAgeWeights[children]. The table (GoldTL 0x00696444) holds 0.24, 0.2222, 0.125, 0.05555, 0.01385 and 0.0, so a step is 24 to 48 with no children and 1 to 3 with four. |
| `fertility` | internal | int | 0 | -250..250 | Float +0x7c times 100. Every change is added through cm_RequestChangeFloat (cm_ExChangeFloat adds the delta), so the steps accumulate. |
| `births` | output | int | 0 |  | Children born. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_UpdateEntityPregnancy` | C source | RELOC | GOLDTL `0x004ff490` | [`gm_UpdateEntityPregnancy.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateEntityPregnancy.c) |

## Notes

- The name of the table says "age weights" but it is indexed by the number of living children (0 to 4).
- When the husband is of kind 6 or 7 the limit is checked a second time on his family slots 3 to 7 with a limit of five.
- Byte +0x1b1 is the block counter changed by cm_SendBlockCharacter (command cmdt_MODIFY_STAMINA, applied by cm_ExModifyStamina command.c:7511): a court sentence sets it to 1, 2, 3 or 0xff (cut_ExecuteProzessPunishment.c:101-119), kidnapping to 5 (he_RunEntfuehren.c:259), ransom or release subtracts it back to 0 (gm_HandleLoesegeld.c:106). Flag 0x40000 of +0x1c8 marks an engaged person: set on both partners by he_StepCourtshipAction.c:193-194, cleared at the wedding (cut_PlayHochzeitCutscene.c:55-56) or when the courtship breaks (he_StepCourtshipAction.c:330, 338).
- The last argument of cm_RequestAllocSpieler is the gender of the child: 2 lets gm_AllocSpieler roll it with gm_RandomMod(2), any other value is written to byte +9 (server gm_AllocSpieler, spiel.c:5918-5922, SERVER 0x10018850 EXACT). The first child of a player family therefore gets the gender of the player parent.
- Kind of the new record: see entity-kind-lifecycle.
- fertility = -25 stands for the random result rand01 * -0.5 (between -0.5 and 0).
