# Torture during a trial (Folter)

Generated from [`data/cutscenes/cut-prozess-torture.json`](../../data/cutscenes/cut-prozess-torture.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Court trial (Prozess)](cut-prozess-trial.md)

The accuser picks an instrument, the torturer may secretly go easy on the defendant, and then the pain of each round is added up. The defendant confesses when the total passes his endurance or a single round is too much for him.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-prozess-torture)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 7 | 8 |  |

![Torture during a trial (Folter)](../../svg/cutscenes/cut-prozess-torture.svg)

```mermaid
stateDiagram-v2
    state "Choosing the instrument" as s0
    state "Torturer decides" as s1
    state "Torture chamber" as s2
    state "Round after round" as s3
    state "Breaking point" as s4
    state "Confession" as s5
    state "Innocence sworn" as s6
    [*] --> s0
    s0 --> s1: answered
    s1 --> s2: answered
    s2 --> s3: step
    s3 --> s4: round
    s4 --> s5: [total + pain ≥ endurance]
    s4 --> s5: [pain ＞ limit]
    s4 --> s6: [round + 1 ≥ rounds]
    s4 --> s3
    s5 --> [*]
    s6 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Choosing the instrument | `2` | initial | The accuser is shown three of the seven instruments and their prices. | [Questions to a human in court](cut-prozess-prompt.md) |
| Torturer decides | `3` | normal | The torturer may go easy on the defendant. | [Questions to a human in court](cut-prozess-prompt.md) |
| Torture chamber |  | normal | The scene changes to the torture chamber and the torture is shown. |  |
| Round after round |  | normal | The pain adds up. |  |
| Breaking point |  | choice | Each round decides anew whether the defendant breaks. |  |
| Confession |  | final | The defendant confesses everything. |  |
| Innocence sworn |  | final | The defendant still swears that he is innocent. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Choosing the instrument | answered |  | Torturer decides | The instrument is fetched and the length of the torture is set. | `rounds = max(2, min(6, severity / 4))` | `cut_RunTurnRound` `gm_CalcTrialTortureRounds` | `0x004de167` |
| 1 | Torturer decides | answered |  | Torture chamber | The torturer has made up his mind and the court moves to the chamber. | `limit = endurance / 3` | `cut_RunTurnRound` `cut_StartSceneCutscene` | `0x004de34f` |
| 2 | Torture chamber | step |  | Round after round | The torture begins. |  | `cut_EvaluateTortureStep` | `0x004de4bc` |
| 3 | Round after round | round |  | Breaking point | The defendant suffers one more round. |  |  | `cut_EvaluateTortureStep.c:34` |
| 4 | Breaking point | automatic | `total + pain >= endurance` | Confession | The pain is more than the defendant can bear in total. | `total = (total + pain) * (lucky ? 3 : 4) / 4`<br>`confessed = 1` |  | `cut_EvaluateTortureStep.c:36` |
| 5 | Breaking point | automatic | `pain > limit` | Confession | This one round was too much for him. | `total = total + limit`<br>`confessed = 1` |  | `cut_EvaluateTortureStep.c:44` |
| 6 | Breaking point | automatic | `round + 1 >= rounds` | Innocence sworn | He has survived all rounds without a word. | `total = total + pain`<br>`round++` |  | `cut_EvaluateTortureStep.c:52` |
| 7 | Breaking point | automatic |  | Round after round | He grits his teeth, but the next round will be harder to bear. | `total = total + pain`<br>`round++`<br>`limit = limit * 4 / 5` |  | `cut_EvaluateTortureStep.c:49` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `answered` | Decision made | The person who was asked has decided. |
| `round` | Next round | The torturer sets to work again. |
| `step` | Continue | The scene has been watched. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `instrument` | input | int | 0 | 0 = Daumenschrauben (thumbscrews), 1 = Spanische Stiefel (Spanish boots), 2 = Neunschwaenzige Peitsche (cat o' nine tails), 3 = Esse und Brandeisen (branding irons), 4 = Eiswassertropfer (dripping ice water), 5 = Haengender Kaefig (hanging cage), 6 = Streckbank (rack) | Instrument chosen by the accuser. |
| `severity` | input | int | 12 | 0..100 | Weight of the case. A quarter of it is the number of rounds, at least 2 and at most 6. |
| `spares` | input | bool | 0 |  | The torturer goes easy on the defendant, which halves the random part of the pain. |
| `pain` | input | int | 20 | 0..1000 | Pain of the next round: a fixed part and a random part, both from the table of instruments. |
| `endurance` | input | int | 100 | 1..1000 | Health of the defendant when he pleaded, the most he can bear. |
| `lucky` | input | bool | 1 |  | Three times out of four the damage of a breaking round is reduced to three quarters. |
| `rounds` | internal | int | 0 | 0..6 | Rounds of torture ordered. |
| `round` | internal | int | 0 | 0..6 | Rounds already suffered. |
| `total` | internal | int | 0 | 0..2000 | Pain suffered so far. It is taken from the health of the defendant at the end of the trial. |
| `limit` | internal | int | 0 | 0..1000 | The most pain the defendant bears in one round. It starts at a third of his endurance and shrinks by a fifth each round. |
| `confessed` | output | bool | 0 |  | The defendant has confessed. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_RunProzess` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004dcf50` | [`cut_RunProzess.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunProzess.c) |
| `cut_EvaluateTortureStep` | C source | RELOC | GOLDTL `0x00493920` | [`cut_EvaluateTortureStep.c`](../../../../src/Develop/DieGildeAddOn/game/cut_EvaluateTortureStep.c) |
| `gm_CalcTrialTortureRounds` | C source | RELOC | GOLDTL `0x004938c0` | [`gm_CalcTrialTortureRounds.c`](../../../../src/Develop/DieGildeAddOn/game/gm_CalcTrialTortureRounds.c) |

## Findings

Native code differs from the recovered C source here.

- cut_RunProzess.c:538 reads the decision to go easy from the slot of the judge, native 0x004de2b5 from the slot of the torturer.

## Notes

- In the game all rounds are computed in one call; the player sees one scene. The model steps through the rounds.
- The reply to the instrument question is cut to its low four bits and at most 6 (0x004de13e to 0x004de15a).
- Severity changes and the return to the court are described in cut-prozess-trial.
