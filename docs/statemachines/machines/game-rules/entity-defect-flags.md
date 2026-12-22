# Entity defect levels

Generated from [`data/game-rules/entity-defect-flags.json`](../../data/game-rules/entity-defect-flags.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [People and dynasties](map-game-rules-people.md)

Four bit fields in the dword at +0x2c of a person hold the levels of four illnesses (modes 2 to 5: Dysentery, Pneumonia, Cough, Hair Loss). gm_ApplyRandomEntityDefect picks one that is still zero, gives it a random level and takes level times the mode's health factor off health (15 for mode 2, 20 for mode 3, 10 for mode 4, 0 for mode 5, so Hair Loss costs no health). gm_GetEntitySkill reads the levels as skill penalties. A cure clears one field, and the aging update halves every level.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/entity-defect-flags)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 3 | 13 | `ENTITY_RECORD dword +0x2c: bits 4..7 mode 2 Dysentery, bits 8..11 mode 3 Pneumonia, bits 12..13 mode 4 Cough, bits 14..16 mode 5 Hair Loss` |

Reviewed: a second reader compared every transition with the code.

![Entity defect levels](../../svg/game-rules/entity-defect-flags.svg)

```mermaid
stateDiagram-v2
    state "No defect" as s0
    state "Some defects" as s1
    state "All four defects" as s2
    [*] --> s0
    s2 --> s2: afflict
    s0 --> s0: afflict [!kind_ok || level == 0]
    s1 --> s1: afflict [!kind_ok || level == 0]
    s0 --> s1: afflict
    s1 --> s1: afflict [defects ＜ 3]
    s1 --> s2: afflict
    s2 --> s1: cure
    s1 --> s0: cure [defects == 1]
    s1 --> s1: cure
    s1 --> s0: age [defects - faded ≤ 0]
    s1 --> s1: age
    s2 --> s0: age [faded ≥ 4]
    s2 --> s1: age [faded ＞ 0]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No defect |  | initial | All four fields are zero. The person is unimpaired. |  |
| Some defects |  | normal | One to three of the fields hold a level. The person's skills are reduced accordingly. |  |
| All four defects |  | normal | Every field holds a level. No further defect can be added. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | All four defects | afflict |  | All four defects | The person already has all four defects. Nothing is added. | `ret = 0` |  | `gm_ApplyRandomEntityDefect.c:68` |
| 1 | No defect | afflict | `!kind_ok \|\| level == 0` | No defect | The defect table has no record for the chosen kind or the level roll came up 0. The person is spared. | `ret = 0` |  | `gm_ApplyRandomEntityDefect.c:76` |
| 2 | Some defects | afflict | `!kind_ok \|\| level == 0` | Some defects | The level roll came up 0 or no record exists. The person is spared this time. | `ret = 0` |  | `gm_ApplyRandomEntityDefect.c:80` |
| 3 | No defect | afflict |  | Some defects | A first defect is set to the rolled level and the person loses level times the record's factor in health. ret stands for the chosen mode 2 to 5. | `defects = 1`<br>`ret = 2` | `gm_RandomMod` `gm_GetKindRecord` `cm_RequestChangeAttribute` `gm_ApplyEntityHealthDelta` | `gm_ApplyRandomEntityDefect.c:99` |
| 4 | Some defects | afflict | `defects < 3` | Some defects | A further defect of a kind the person does not have yet is added, again with a health loss. | `defects++`<br>`ret = 2` | `gm_RandomMod` `gm_GetKindRecord` `cm_RequestChangeAttribute` `gm_ApplyEntityHealthDelta` | `gm_ApplyRandomEntityDefect.c:99` |
| 5 | Some defects | afflict |  | All four defects | The fourth and last kind of defect is added. | `defects = 4`<br>`ret = 2` | `gm_RandomMod` `gm_GetKindRecord` `cm_RequestChangeAttribute` `gm_ApplyEntityHealthDelta` | `gm_ApplyRandomEntityDefect.c:99` |
| 6 | All four defects | cure |  | Some defects | One defect is cured completely; three remain. | `defects = 3` |  | `gm_ConsumeRandomEntitySlotBit.c:49` |
| 7 | Some defects | cure | `defects == 1` | No defect | The last defect is cured. The person is unimpaired again. | `defects = 0` |  | `gm_ConsumeRandomEntitySlotBit.c:49` |
| 8 | Some defects | cure |  | Some defects | One of several defects is cured completely. | `defects--` |  | `gm_ConsumeRandomEntitySlotBit.c:49` |
| 9 | Some defects | age | `defects - faded <= 0` | No defect | Every remaining defect was at level 1 and fades with age. | `defects = 0` |  | `gm_AgeAndUpdateEntity.c:96` |
| 10 | Some defects | age |  | Some defects | Each defect loses half its level; those at level 1 disappear. | `defects -= faded` |  | `gm_AgeAndUpdateEntity.c:96` |
| 11 | All four defects | age | `faded >= 4` | No defect | All four defects were at level 1 and fade with age. | `defects = 0` |  | `gm_AgeAndUpdateEntity.c:96` |
| 12 | All four defects | age | `faded > 0` | Some defects | Each defect loses half its level; those at level 1 disappear. | `defects -= faded` |  | `gm_AgeAndUpdateEntity.c:96` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `afflict` | gm_ApplyRandomEntityDefect(entity) | A random turn event (message 0x3e, gm_HandleMsg3eGrantBonus) inflicts a lasting defect on a person, unless the person has special object 0x290. |
| `cure` | gm_ConsumeRandomEntitySlotBit(entity) or gm_CureRandomAffliction(entity) | A cure clears one nonzero field completely. gm_ConsumeRandomEntitySlotBit picks one of these four (turn event message 0x40); gm_CureRandomAffliction, used by the Medicus (physician) dialog, picks one of all eight fields of the word, which may be one of these four. |
| `age` | gm_AgeAndUpdateEntity(entity) | The aging update of a living person halves the level in every field of the word; a level of 1 drops to 0. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `defects` | internal | int | 0 | 0..4 | How many of the four fields are nonzero. |
| `kind_ok` | input | bool | 1 |  | gm_GetKindRecord(mode) returns the record with the maximum level and the health factor. It fails only for an index of 10 or more, so for modes 2 to 5 it always succeeds and the !kind_ok paths cannot occur. |
| `level` | input | int | 1 | 0..7 | gm_RandomMod(max level * 0.5), the level rolled for the new defect: 0 to 7 for modes 2 and 3 (max 16), 0 to 1 for mode 4 (max 4), 0 to 3 for mode 5 (max 8). |
| `ret` | output | int | 0 |  | The mode (2 to 5) that was set, or 0. |
| `faded` | input | int | 0 | 0..4 | How many of the four fields hold level 1 when the aging update runs; those drop to 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_ApplyRandomEntityDefect` | C source | RELOC | GOLDTL `0x00508540` | [`gm_ApplyRandomEntityDefect.c`](../../../../src/Develop/DieGildeAddOn/game/gm_ApplyRandomEntityDefect.c) |
| `gm_GetEntitySkill` | C source | RELOC | GOLDTL `0x00507f10` | [`gm_GetEntitySkill.c`](../../../../src/Develop/DieGildeAddOn/game/gm_GetEntitySkill.c) |
| `gm_ConsumeRandomEntitySlotBit` | C source | RELOC | GOLDTL `0x00508a20` | [`gm_ConsumeRandomEntitySlotBit.c`](../../../../src/Develop/DieGildeAddOn/game/gm_ConsumeRandomEntitySlotBit.c) |
| `gm_AgeAndUpdateEntity` | C source | RELOC | GOLDTL `0x004fe5f0` | [`gm_AgeAndUpdateEntity.c`](../../../../src/Develop/DieGildeAddOn/game/gm_AgeAndUpdateEntity.c) |

## Notes

- The kind is chosen with gm_RandomMod(4) and then the next free one in the order 2, 3, 4, 5 with wrap around (lines 58 to 69).
- Names: the person info dialog shows one text per nonzero field of +0x2c (d2_ShowSpielerInfoDialog.c:233-291, GoldTL RELOC), read from the game's text data (keys _GESUNDHEIT_KRANKHEITEN_*): bits 0..3 0x161e Plague, 4..7 0x161f Dysentery, 8..11 0x1620 Pneumonia, 12..13 0x1621 Cough, 14..16 0x1622 Hair Loss, 17..19 0x1623 Fear of the Dark, 20..22 0x1624 Forgetfulness, 23..24 0x1625 Laughing Fits, 25..28 0x1626 Bone Fracture. The modes index gm_SeasonKindRecords (kind, health factor, maximum level; client_tables.c:1755). gm_GetEntitySkill subtracts per level 1/30 for bits 4..7, 8..11 and 25..28, 1/6 for bits 12..13 and 0.0555 for bits 17..19 and 20..22, each from particular skills (lines 69 to 89); Hair Loss (bits 14..16) costs no skill. Bits 20..22 belong to the second group of four fields at +0x2c (bits 17 to 28), which gm_ApplyRandomAffliction fills.
- Healing: gm_ConsumeRandomEntitySlotBit (GoldTL 0x00508a20, RELOC) clears one random nonzero field of these four and returns its mode (gm_ConsumeRandomEntitySlotBit.c:49-68); gm_CureRandomAffliction (GoldTL 0x00508890) does the same over all eight fields for the Medicus dialog (d2_ShowMedicusDialog.c:60, 83); gm_ObjCureFirstAffliction (object 0x17e, offer_tables.c:59) clears the high bits of the first nonzero field; gm_AgeAndUpdateEntity halves every field (gm_AgeAndUpdateEntity.c:96-178). The trigger of gm_AgeAndUpdateEntity was not traced here, so the age event is modelled without its period.
- The file lists only GoldTL and GoldDETL addresses; functions.tsv also has Gold 0x005054f0.
