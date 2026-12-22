# Duel nobody watches

Generated from [`data/cutscenes/cut-duel-office-loss.json`](../../data/cutscenes/cut-duel-office-loss.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Duel (Duell)](cut-duel.md)

Works out a duel without showing it (cut_MainDuell calls it in skip mode). The duellist with the higher skill 3 wins, and the loser gives up his office.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-duel-office-loss)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 6 |  |

Reviewed: a second reader compared every transition with the code.

![Duel nobody watches](../../svg/cutscenes/cut-duel-office-loss.svg)

```mermaid
stateDiagram-v2
    state "Before the duel" as s0
    state "Comparing skills" as s1
    state "Consequences" as s2
    state "Office lost" as s3
    state "No change" as s4
    [*] --> s0
    s0 --> s1: compute [both_exist]
    s0 --> s4: compute
    s1 --> s2: [skill_a ＞ skill_b]
    s1 --> s2
    s2 --> s3: [loser_office && is_host]
    s2 --> s4
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Before the duel |  | initial | The date is set. |  |
| Comparing skills |  | choice | The duellist with the higher skill 3 wins. At equal skill the first duellist loses. |  |
| Consequences |  | choice | The office of the loser is at stake. |  |
| Office lost |  | final | The office is vacant and all human players read about it. |  |
| No change |  | final | The duel has no lasting consequence. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Before the duel | compute | `both_exist` | Comparing skills | Both are on record. |  | `gm_GetEntitySkill` | `cut_HandleDuellOfficeLoss.c:108` |
| 1 | Before the duel | compute |  | No change | One of them is gone. |  |  | `cut_HandleDuellOfficeLoss.c:108` |
| 2 | Comparing skills | automatic | `skill_a > skill_b` | Consequences | The first duellist is better and the second one loses. | `loser = 2` |  | `cut_HandleDuellOfficeLoss.c:109` |
| 3 | Comparing skills | automatic |  | Consequences | The first duellist loses. | `loser = 1` |  | `cut_HandleDuellOfficeLoss.c:111` |
| 4 | Consequences | automatic | `loser_office && is_host` | Office lost | The loser has to give up his office. |  | `amt_SendOfficeCommand` `he_PostEntityMessage` | `cut_HandleDuellOfficeLoss.c:116` |
| 5 | Consequences | automatic |  | No change | The loser has no office, or another machine takes care of it. |  |  | `cut_HandleDuellOfficeLoss.c:113` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `compute` | Work out the result | The planned time of the duel has come. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `both_exist` | input | bool | 1 |  | Both duellists are on record. |
| `skill_a` | input | int | 5 | 0..100 | Skill 3 (gm_GetEntitySkill index 3) of the first duellist. |
| `skill_b` | input | int | 4 | 0..100 | Fighting skill of the second duellist. |
| `loser_office` | input | bool | 1 |  | The loser holds an office. |
| `is_host` | input | bool | 1 |  | This machine hosts the duel. |
| `loser` | output | int | 0 | 0 = nobody, 1 = first duellist, 2 = second duellist | The duellist who lost the duel and whose office is at stake. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_HandleDuellOfficeLoss` | C source | RELOC | GOLDTL `0x004e04f0` | [`cut_HandleDuellOfficeLoss.c`](../../../../src/Develop/DieGildeAddOn/game/cut_HandleDuellOfficeLoss.c) |
