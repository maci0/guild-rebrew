# Entity defect levels

Generated from [`data/game-rules/entity-defect-flags.json`](../../data/game-rules/entity-defect-flags.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [People and dynasties](map-game-rules-people.md)

Four bit fields in the dword at +0x2c of a person hold the levels of four lasting defects (modes 2 to 5). gm_ApplyRandomEntityDefect picks one that is still zero, gives it a random level and takes health off. gm_GetEntitySkill reads the levels as skill penalties.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/entity-defect-flags)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 3 | 6 | `ENTITY_RECORD dword +0x2c: bits 4..7 mode 2, bits 8..11 mode 3, bits 12..13 mode 4, bits 14..16 mode 5` |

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
| 0 | All four defects | afflict |  | All four defects | The person already has all four defects. Nothing is added. | `ret = 0` |  | `gm_ApplyRandomEntityDefect.c:67` |
| 1 | No defect | afflict | `!kind_ok \|\| level == 0` | No defect | The defect table has no record for the chosen kind or the level roll came up 0. The person is spared. | `ret = 0` |  | `gm_ApplyRandomEntityDefect.c:75` |
| 2 | Some defects | afflict | `!kind_ok \|\| level == 0` | Some defects | The level roll came up 0 or no record exists. The person is spared this time. | `ret = 0` |  | `gm_ApplyRandomEntityDefect.c:79` |
| 3 | No defect | afflict |  | Some defects | A first defect is set to the rolled level and the person loses level times the record's factor in health. ret stands for the chosen mode 2 to 5. | `defects = 1`<br>`ret = 2` | `gm_RandomMod` `gm_GetKindRecord` `cm_RequestChangeAttribute` `gm_ApplyEntityHealthDelta` | `gm_ApplyRandomEntityDefect.c:98` |
| 4 | Some defects | afflict | `defects < 3` | Some defects | A further defect of a kind the person does not have yet is added, again with a health loss. | `defects++`<br>`ret = 2` | `gm_RandomMod` `gm_GetKindRecord` `cm_RequestChangeAttribute` `gm_ApplyEntityHealthDelta` | `gm_ApplyRandomEntityDefect.c:98` |
| 5 | Some defects | afflict |  | All four defects | The fourth and last kind of defect is added. | `defects = 4`<br>`ret = 2` | `gm_RandomMod` `gm_GetKindRecord` `cm_RequestChangeAttribute` `gm_ApplyEntityHealthDelta` | `gm_ApplyRandomEntityDefect.c:98` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `afflict` | gm_ApplyRandomEntityDefect(entity) | Something in the game inflicts a lasting defect on a person. The callers were not found in the C sources. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `defects` | internal | int | 0 | 0..4 | How many of the four fields are nonzero. |
| `kind_ok` | input | bool | 1 |  | gm_GetKindRecord(mode) returns the record with the maximum level and the health factor. |
| `level` | input | int | 1 | 0..7 | gm_RandomMod(max level * 0.5), the level rolled for the new defect. |
| `ret` | output | int | 0 |  | The mode (2 to 5) that was set, or 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_ApplyRandomEntityDefect` | C source | RELOC | GOLDTL `0x00508540` | [`gm_ApplyRandomEntityDefect.c`](../../../../src/Develop/DieGildeAddOn/game/gm_ApplyRandomEntityDefect.c) |
| `gm_GetEntitySkill` | C source | RELOC | GOLDTL `0x00507f10` | [`gm_GetEntitySkill.c`](../../../../src/Develop/DieGildeAddOn/game/gm_GetEntitySkill.c) |

## Notes

- The kind is chosen with gm_RandomMod(4) and then the next free one in the order 2, 3, 4, 5 with wrap around (lines 58 to 69).
- The game names of the four defects were not established. gm_GetEntitySkill uses bits 4..7 and 8..11 with factor 1/30 per level, bits 12..13 with factor 1/6 and bits 20..22 with factor 0.0555 (lines 72 to 88). The last range is not one written by this function.
- Nothing in this file clears a field. Healing was not looked for.
- The file lists only GoldTL and GoldDETL addresses; functions.tsv also has Gold 0x005054f0.
