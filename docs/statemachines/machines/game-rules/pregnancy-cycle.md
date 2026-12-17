# Pregnancy and birth

Generated from [`data/game-rules/pregnancy-cycle.json`](../../data/game-rules/pregnancy-cycle.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [People and dynasties](map-game-rules-people.md) / [Character kind changes](entity-kind-lifecycle.md)

Each time a married woman is aged, gm_UpdateEntityPregnancy rolls a fertility value into the float at character +0x7c. A value above 1.0 means a child is born on the next update; the value then drops below zero.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/pregnancy-cycle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 7 | `entity + 0x7c` |

Not yet reviewed by a second reader.

![Pregnancy and birth](../../svg/game-rules/pregnancy-cycle.svg)

```mermaid
stateDiagram-v2
    state "Not expecting" as s0
    state "Expecting" as s1
    [*] --> s0
    s0 --> s0: age-tick [!eligible || !husband_ok]
    s0 --> s0: age-tick [heir_grown || children ≥ 4]
    s0 --> s1: age-tick [roll ＞ 100]
    s0 --> s0: age-tick
    s1 --> s0: age-tick [eligible && husband_ok]
    s1 --> s0: age-tick [eligible]
    s1 --> s1: age-tick
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not expecting | `+0x7c <= 1.0` | initial | The woman is not expecting. Every eligible tick rolls a new fertility value. |  |
| Expecting | `+0x7c > 1.0` | normal | The last roll went above 1.0. The child is born on the next tick. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not expecting | age-tick | `!eligible \|\| !husband_ok` | Not expecting | Men, the dead, the unmarried, women over 38 and blocked characters are skipped. |  |  | `gm_UpdateEntityPregnancy.c:48` |
| 1 | Not expecting | age-tick | `heir_grown \|\| children >= 4` | Not expecting | Families with a grown heir or four children get no more. |  |  | `gm_UpdateEntityPregnancy.c:179` |
| 2 | Not expecting | age-tick | `roll > 100` | Expecting | The roll is high enough: she is expecting. The table gm_PregnancyAgeWeights makes this less likely with each child. | `fertility = roll` | `cm_RequestChangeFloat` | `gm_UpdateEntityPregnancy.c:200` |
| 3 | Not expecting | age-tick |  | Not expecting | The roll stays at or below 1.0; try again next tick. | `fertility = roll` | `cm_RequestChangeFloat` | `gm_UpdateEntityPregnancy.c:199` |
| 4 | Expecting | age-tick | `eligible && husband_ok` | Not expecting | The child is born into the home of the family and the value is pushed below zero (rand01 * -0.5 minus the old value is added). | `fertility = -25`<br>`births++` | `cm_RequestChangeFloat` `cm_RequestAllocSpieler` | `gm_UpdateEntityPregnancy.c:131` |
| 5 | Expecting | age-tick | `eligible` | Not expecting | The husband record is gone: the value is reset and no child is created. | `fertility = -25` | `cm_RequestChangeFloat` | `gm_UpdateEntityPregnancy.c:66` |
| 6 | Expecting | age-tick |  | Expecting | The woman is no longer eligible (for example dead); nothing happens. |  |  | `gm_UpdateEntityPregnancy.c:45` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `age-tick` | gm_UpdateEntityPregnancy(entity) | Called from gm_AgeAndUpdateEntity for every aged character. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `eligible` | input | bool | 1 |  | Kind below 10, alive, gender byte +9 is 1 (female), block counter +0x1b1 is 0 (not jailed or held hostage) and the engaged flag 0x40000 of +0x1c8 is clear. |
| `husband_ok` | input | bool | 1 |  | The spouse (id at +0x5c) exists and is alive, and the woman is at most 0x26 (38) years old. |
| `children` | input | int | 0 | 0..5 | Living children in the family slots. |
| `heir_grown` | input | bool | 0 |  | One of the children is already a player or dynasty character (kind 5, 6 or 7). |
| `roll` | input | int | 60 | 0..250 | New fertility value times 100: (1 + rand01) * gm_PregnancyAgeWeights[children]. |
| `fertility` | internal | int | 0 | -250..250 | Float +0x7c times 100. |
| `births` | output | int | 0 |  | Children born. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_UpdateEntityPregnancy` | C source | RELOC | GOLDTL `0x004ff490` | [`gm_UpdateEntityPregnancy.c`](../../../../src/Develop/DieGildeAddOn/game/gm_UpdateEntityPregnancy.c) |

## Notes

- The name of the table says "age weights" but it is indexed by the number of living children (0 to 4).
- For a couple with a human player the limit is checked a second time on the husband with slots 3 to 7 and a limit of five.
- Byte +0x1b1 is the block counter changed by cm_SendBlockCharacter (command cmdt_MODIFY_STAMINA, applied by cm_ExModifyStamina command.c:7455): a court sentence sets it to 1, 2, 3 or 0xff (cut_ExecuteProzessPunishment.c:101-119), kidnapping to 5 (he_RunEntfuehren.c:259), ransom or release subtracts it back to 0 (gm_HandleLoesegeld.c:105). Flag 0x40000 of +0x1c8 marks an engaged person: set on both partners by he_StepCourtshipAction.c:188-189, cleared at the wedding (cut_PlayHochzeitCutscene.c:54-55) or when the courtship breaks (he_StepCourtshipAction.c:305, 313).
- The last argument of cm_RequestAllocSpieler is the gender of the child: 2 lets gm_AllocSpieler roll it with gm_RandomMod(2), any other value is written to byte +9 (server gm_AllocSpieler, spiel.c:5667-5671, SERVER 0x10018850 EXACT). The first child of a player family therefore gets the gender of the player parent.
- Kind of the new record: see entity-kind-lifecycle.
