# Questions to a human in court

Generated from [`data/cutscenes/cut-prozess-prompt.json`](../../data/cutscenes/cut-prozess-prompt.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Court trial (Prozess)](cut-prozess-trial.md)

Shows the decision dialog that fits the current phase of the trial to the human player who has to decide. A bar counts down 1500 ticks; when it runs out the default answer counts.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-prozess-prompt)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 10 | 24 | `action[0]` |

Reviewed: a second reader compared every transition with the code.

![Questions to a human in court](../../svg/cutscenes/cut-prozess-prompt.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not asked" as s0
    state "Is it my decision?" as s1
    state "Guilty or not guilty" as s2
    state "Pay for torture?" as s3
    state "Which instrument?" as s4
    state "Go easy?" as s5
    state "Guilty or not?" as s6
    state "Which sentence?" as s7
    state "Unknown question" as s8
    state "Answer given" as s9
    [*] --> s0
    s0 --> s1: ask
    s1 --> s2: [phase == 0 && role == 0]
    s1 --> s3: [phase == 1 && role == 1]
    s1 --> s4: [phase == 2 && role == 1]
    s1 --> s5: [phase == 3 && role == 4]
    s1 --> s6: [phase == 4 && (role == 2 || role == 3)]
    s1 --> s7: [phase == 5 && role == 2]
    s1 --> s8: [phase == 6 && role == 0]
    s1 --> s9
    s2 --> s9: click
    s3 --> s9: click
    s4 --> s9: click
    s5 --> s9: click [pick == 2]
    s5 --> s9: click
    s6 --> s9: click
    s7 --> s9: click
    s8 --> s9: click
    s2 --> s9: timeout
    s3 --> s9: timeout
    s4 --> s9: timeout
    s5 --> s9: timeout
    s6 --> s9: timeout
    s7 --> s9: timeout
    s8 --> s9: timeout
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not asked |  | initial | The player listens to the trial. |  |
| Is it my decision? |  | choice | Only the person concerned sees a dialog. |  |
| Guilty or not guilty | `0` | normal | The defendant chooses his plea. Saying nothing counts as not guilty. Entry: `answer = 0`. |  |
| Pay for torture? | `1` | normal | The accuser decides about the torture fee. The default is no. Entry: `answer = 0`. |  |
| Which instrument? | `2` | normal | The accuser sees three random instruments with prices that depend on the wealth of both parties. The default is one of them at random. Entry: `answer = drawn`. |  |
| Go easy? | `3` | normal | The torturer may spare the defendant. The default is no. Entry: `answer = 0`. |  |
| Guilty or not? | `4` | normal | Judge or assessor votes. Silence counts as not guilty. Entry: `answer = 1`. |  |
| Which sentence? | `5` | normal | The judge chooses between three levels. Sentences that make no sense for this person are greyed out. The default is the middle one. Entry: `answer = base + 1`. |  |
| Unknown question | `6` | normal | The defendant is asked something with text 0x1512. The trial never reaches this phase. Entry: `answer = 0`. |  |
| Answer given |  | final | The decision is on its way to the court. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not asked | ask |  | Is it my decision? | The court waits for an answer. | `answer = -1` |  | `cut_PromptProzessChoice.c:60` |
| 1 | Is it my decision? | automatic | `phase == 0 && role == 0` | Guilty or not guilty | The player is the defendant. |  | `d2_LoadForm` | `cut_PromptProzessChoice.c:66` |
| 2 | Is it my decision? | automatic | `phase == 1 && role == 1` | Pay for torture? | The player is the accuser. |  | `d2_LoadForm` | `cut_PromptProzessChoice.c:95` |
| 3 | Is it my decision? | automatic | `phase == 2 && role == 1` | Which instrument? | The player is the accuser and has paid. |  | `gm_GenerateShuffledIndices` `gm_CalcPersonWealth` | `cut_PromptProzessChoice.c:126` |
| 4 | Is it my decision? | automatic | `phase == 3 && role == 4` | Go easy? | The player is the torturer. |  | `d2_LoadForm` | `cut_PromptProzessChoice.c:163` |
| 5 | Is it my decision? | automatic | `phase == 4 && (role == 2 \|\| role == 3)` | Guilty or not? | The player sits on the bench. |  | `d2_LoadForm` | `cut_PromptProzessChoice.c:223` |
| 6 | Is it my decision? | automatic | `phase == 5 && role == 2` | Which sentence? | The player is the judge. |  | `gm_CalcProzessBasePenalty` `gm_ValidateProzessCharge` | `cut_PromptProzessChoice.c:258` |
| 7 | Is it my decision? | automatic | `phase == 6 && role == 0` | Unknown question | The player is the defendant. |  |  | `cut_PromptProzessChoice.c:193` |
| 8 | Is it my decision? | automatic |  | Answer given | Somebody else has to decide. |  |  | `cut_PromptProzessChoice.c:62` |
| 9 | Guilty or not guilty | click |  | Answer given | Button 1 denies, button 2 confesses. | `answer = pick == 2 ? 1 : 0` |  | `cut_PromptProzessChoice.c:81` |
| 10 | Pay for torture? | click |  | Answer given | Button 1 refuses, button 2 pays. | `answer = pick == 2 ? 1 : 0` |  | `cut_PromptProzessChoice.c:110` |
| 11 | Which instrument? | click |  | Answer given | The player picks one of the three instruments. | `answer = (drawn + pick - 1) % 7` |  | `cut_PromptProzessChoice.c:150` |
| 12 | Go easy? | click | `pick == 2` | Answer given | Button 2 spares the defendant. The relation between the two improves by 35 points. | `answer = 1` | `cm_RequestCopyEntityData` | `cut_PromptProzessChoice.c:181` |
| 13 | Go easy? | click |  | Answer given | Button 1 shows no mercy. | `answer = 0` |  | `cut_PromptProzessChoice.c:178` |
| 14 | Guilty or not? | click |  | Answer given | Button 1 says not guilty, button 2 guilty. | `answer = pick == 2 ? 0 : 1` |  | `cut_PromptProzessChoice.c:240` |
| 15 | Which sentence? | click |  | Answer given | The judge picks the mild, middle or hard sentence. | `answer = base + pick - 1` |  | `cut_PromptProzessChoice.c:292` |
| 16 | Unknown question | click |  | Answer given | Button 1 means yes, button 2 no. | `answer = pick == 1 ? 1 : 0` |  | `cut_PromptProzessChoice.c:208` |
| 17 | Guilty or not guilty | timeout |  | Answer given | The player took too long and the default answer counts. |  |  | `cut_PromptProzessChoice.c:76` |
| 18 | Pay for torture? | timeout |  | Answer given | The player took too long and the default answer counts. |  |  | `cut_PromptProzessChoice.c:105` |
| 19 | Which instrument? | timeout |  | Answer given | The player took too long and the default answer counts. |  |  | `cut_PromptProzessChoice.c:144` |
| 20 | Go easy? | timeout |  | Answer given | The player took too long and the default answer counts. |  |  | `cut_PromptProzessChoice.c:173` |
| 21 | Guilty or not? | timeout |  | Answer given | The player took too long and the default answer counts. |  |  | `cut_PromptProzessChoice.c:235` |
| 22 | Which sentence? | timeout |  | Answer given | The player took too long and the default answer counts. |  |  | `cut_PromptProzessChoice.c:287` |
| 23 | Unknown question | timeout |  | Answer given | The player took too long and the default answer counts. |  |  | `cut_PromptProzessChoice.c:203` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `ask` | Question to everybody | The court starts a turn round and this player is called. |
| `click` | Button clicked | The player picks an answer. |
| `timeout` | Time is up | The countdown bar is empty. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `phase` | input | int | 0 | 0 = plea of the defendant, 1 = accuser may pay for torture, 2 = accuser picks the instrument, 3 = torturer may go easy, 4 = vote of the three judges, 5 = sentence by the judge, 6 = unused question to the defendant | Phase of the trial. |
| `role` | input | int | 0 | 0 = defendant, 1 = accuser, 2 = judge, 3 = assessor, 4 = torturer | Part of the player in this trial. |
| `pick` | input | int | 1 | 1..3 | Number of the button or list line the player clicks. |
| `base` | input | int | 2 | 0..7 | Mildest of the three sentences the judge may choose. |
| `drawn` | input | int | 4 | 0..6 | First of the three instruments offered; the list is shuffled each time. |
| `answer` | output | int | -1 | -1 = not asked | Answer handed to the court. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_PromptProzessChoice` | C source | RELOC | GOLDTL `0x004df1b0` | [`cut_PromptProzessChoice.c`](../../../../src/Develop/DieGildeAddOn/game/cut_PromptProzessChoice.c) |

## Notes

- In the GOLD edition the second button has the number 0 instead of 2 (cut_PromptProzessChoice.c:26).
- The offered instruments are a shuffled list; the model continues from the first one instead.
- The plea also stores the health of the defendant for the torture that may follow (line 64).
