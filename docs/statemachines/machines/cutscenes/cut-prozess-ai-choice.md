# Computer decisions in court

Generated from [`data/cutscenes/cut-prozess-ai-choice.json`](../../data/cutscenes/cut-prozess-ai-choice.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Court trial (Prozess)](cut-prozess-trial.md)

Answers the questions of the trial for a computer character. The phase of the trial selects the rule of thumb that is used.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-prozess-ai-choice)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 10 | `ev[0]` |

Reviewed: a second reader compared every transition with the code.

![Computer decisions in court](../../svg/cutscenes/cut-prozess-ai-choice.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Listening" as s0
    state "Is it my decision?" as s1
    state "Answer given" as s2
    [*] --> s0
    s0 --> s1: ask
    s1 --> s2: [concerned == 0]
    s1 --> s2: [phase == 0]
    s1 --> s2: [phase == 1]
    s1 --> s2: [phase == 2]
    s1 --> s2: [phase == 3]
    s1 --> s2: [phase == 4]
    s1 --> s2: [phase == 5]
    s1 --> s2: [phase == 6]
    s1 --> s2
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Listening |  | initial | The character follows the trial. |  |
| Is it my decision? |  | choice | The phase shows who is meant. |  |
| Answer given |  | final | The character has decided, or somebody else was meant. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Listening | ask |  | Is it my decision? | The court waits for an answer. | `answer = -1` |  | `cut_HandleProzessEvent.c:21` |
| 1 | Is it my decision? | automatic | `concerned == 0` | Answer given | Somebody else has to decide. |  |  | `cut_HandleProzessEvent.c:66` |
| 2 | Is it my decision? | automatic | `phase == 0` | Answer given | The defendant denies light charges, confesses very heavy ones, and otherwise weighs his strength and the mood of the court. | `answer = decision` | `ai_ShouldConfessTrialTorture` | `cut_HandleProzessEvent.c:27` |
| 3 | Is it my decision? | automatic | `phase == 1` | Answer given | The accuser decides by chance whether to pay for torture. | `answer = decision` | `IsRandomSecondChoice` | `cut_HandleProzessEvent.c:32` |
| 4 | Is it my decision? | automatic | `phase == 2` | Answer given | The accuser picks any instrument. | `answer = decision` | `ai_SelectRandomTorture` | `cut_HandleProzessEvent.c:37` |
| 5 | Is it my decision? | automatic | `phase == 3` | Answer given | The torturer goes easy if he likes the defendant clearly better than the accuser. Their relation then improves by 35 points. | `answer = decision` | `ai_ShouldSpareTrialTorture` `cm_RequestCopyEntityData` | `cut_HandleProzessEvent.c:42` |
| 6 | Is it my decision? | automatic | `phase == 4` | Answer given | A judge votes guilty (0) when trial field +0x48 or +0x8 is 1; that these fields mean a confession was not traced. Otherwise the judge's own favour toward defendant and accuser, their skill 4 duel scores against him and the square of the severity (times 0.0025, added to the accuser) decide, with a 0.1 shift for a defendant carrying object 0x22e. | `answer = decision` | `ai_ShouldAcquitTrial` | `cut_HandleProzessEvent.c:57` |
| 7 | Is it my decision? | automatic | `phase == 5` | Answer given | The judge gives a milder sentence to people he likes and avoids sentences that would have no effect. | `answer = decision` | `ai_ChooseProzessSentence` | `cut_HandleProzessEvent.c:63` |
| 8 | Is it my decision? | automatic | `phase == 6` | Answer given | The unused question is answered by chance. | `answer = decision` | `gm_RandomMod` | `cut_HandleProzessEvent.c:50` |
| 9 | Is it my decision? | automatic |  | Answer given | No such phase exists. |  |  | `cut_HandleProzessEvent.c:22` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `ask` | Question to everybody | The court starts a turn round and this character is called. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `phase` | input | int | 0 | 0 = plea of the defendant, 1 = accuser may pay for torture, 2 = accuser picks the instrument, 3 = torturer may go easy, 4 = vote of the three judges, 5 = sentence by the judge, 6 = unused question to the defendant | Phase of the trial. |
| `concerned` | input | bool | 1 |  | This character is the one who has to decide in this phase. |
| `decision` | input | int | 0 | 0..9 | Result of the rule of thumb. |
| `answer` | output | int | -1 | -1 = not asked | Answer handed to the court. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_HandleProzessEvent` | C source | RELOC | GOLDTL `0x004dfba0` | [`cut_HandleProzessEvent.c`](../../../../src/Develop/DieGildeAddOn/game/cut_HandleProzessEvent.c) |
| `ai_ShouldConfessTrialTorture` | C source | RELOC | GOLDTL `0x00493640` | [`ai_ShouldConfessTrialTorture.c`](../../../../src/Develop/DieGildeAddOn/game/ai_ShouldConfessTrialTorture.c) |
| `ai_ShouldSpareTrialTorture` | C source | RELOC | GOLDTL `0x00493800` | [`ai_ShouldSpareTrialTorture.c`](../../../../src/Develop/DieGildeAddOn/game/ai_ShouldSpareTrialTorture.c) |
| `ai_ShouldAcquitTrial` | C source | RELOC | GOLDTL `0x00493a30` | [`ai_ShouldAcquitTrial.c`](../../../../src/Develop/DieGildeAddOn/game/ai_ShouldAcquitTrial.c) |
| `ai_ChooseProzessSentence` | C source | RELOC | GOLDTL `0x00493ce0` | [`ai_ChooseProzessSentence.c`](../../../../src/Develop/DieGildeAddOn/game/ai_ChooseProzessSentence.c) |
| `IsRandomSecondChoice` | C source | RELOC | GOLDTL `0x004937d0` | [`IsRandomSecondChoice.c`](../../../../src/Develop/DieGildeAddOn/game/IsRandomSecondChoice.c) |
