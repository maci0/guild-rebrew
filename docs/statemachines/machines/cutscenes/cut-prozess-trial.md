# Court trial (Prozess)

Generated from [`data/cutscenes/cut-prozess-trial.json`](../../data/cutscenes/cut-prozess-trial.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md)

Runs a whole trial in court, reversed from the native code. The accuser reads the charges, the defendant pleads guilty or not guilty, serious cases may lead to torture, then the Richter (judge) and two Beisitzer (assessors) vote, and the judge chooses the sentence. The losing side pays the court fee to the three judges.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-prozess-trial)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 16 | 21 | `msg.state` |

Reviewed: a second reader compared every transition with the code.

![Court trial (Prozess)](../../svg/cutscenes/cut-prozess-trial.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Before the trial" as s0
    state "Checking the parties" as s1
    state "Opening" as s2
    state "Reading the charges" as s3
    state "Plea" as s4
    state "Court hears the plea" as s5
    state "Torture offered" as s6
    state "Torture" as s7
    state "Judges vote" as s8
    state "Counting the votes" as s9
    state "Choosing the sentence" as s10
    state "Sentence carried out" as s11
    state "Acquittal" as s12
    state "Closing" as s13
    state "Trial over" as s14
    state "Trial abandoned" as s15
    [*] --> s0
    s0 --> s1: start
    s1 --> s15: [parties_ok == 0]
    s1 --> s2
    s2 --> s3: step
    s3 --> s4: step
    s4 --> s5: answered
    s5 --> s8: [plea]
    s5 --> s6: [torturer && charges ＞ 2]
    s5 --> s8
    s6 --> s7: answered [pays_torture]
    s6 --> s8: answered
    s7 --> s8: answered [confesses]
    s7 --> s8: answered
    s8 --> s9: answered
    s9 --> s10: [votes ＜ 2]
    s9 --> s12
    s10 --> s11: answered
    s11 --> s13: step
    s12 --> s13: step
    s13 --> s14: [tortured]
    s13 --> s14
    s14 --> [*]
    s15 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Before the trial |  | initial | The trial is planned and the parties have been summoned. |  |
| Checking the parties |  | choice | The court makes sure that everybody needed is alive. |  |
| Opening |  | normal | The judge opens the session and names the parties. |  |
| Reading the charges |  | normal | The accuser reads the charges. Crimes of the same kind are read once. The law and its strictness decide how heavy they weigh. |  |
| Plea | `0` | normal | The defendant is asked whether he is guilty. | [Questions to a human in court](cut-prozess-prompt.md) |
| Court hears the plea |  | choice | The plea decides whether there is doubt left. |  |
| Torture offered | `1` | normal | The accuser may pay to have the defendant tortured. | [Questions to a human in court](cut-prozess-prompt.md) |
| Torture |  | normal | Accuser and torturer choose the treatment and the defendant holds out or confesses. | [Torture during a trial (Folter)](cut-prozess-torture.md) |
| Judges vote | `4` | normal | Judge and assessors each say guilty or not guilty. | [Questions to a human in court](cut-prozess-prompt.md) |
| Counting the votes |  | choice | The votes are read out one after another. |  |
| Choosing the sentence | `5` | normal | The judge picks one of three neighbouring sentences. | [Questions to a human in court](cut-prozess-prompt.md) |
| Sentence carried out |  | normal | The judge announces the sentence and the host puts it into effect. | [Carrying out a sentence](cut-prozess-punishment.md) |
| Acquittal |  | normal | The defendant leaves the court a free man. |  |
| Closing |  | choice | Fees are settled, torture wounds take effect, and the court empties. |  |
| Trial over |  | final | The trial is finished. |  |
| Trial abandoned |  | final | Somebody needed is missing, so the trial has no result; the court scene was already loaded when the parties were checked. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Before the trial | start |  | Checking the parties | The court scene Gericht.ed3 is loaded and the text form hidden, then the open charges are collected and the parties looked up. |  | `gm_GetLawEntry` `d2_SetFormVisibilityIfAllowed` `cut_StartSceneCutscene` `gs_CollectStraftatenByState` `gm_LookupEntityRecordById` | `0x004dd0c2` |
| 1 | Checking the parties | automatic | `parties_ok == 0` | Trial abandoned | A party is dead or gone. The function returns at once: no fee, no verdict, and the court scene loaded at the start is not cleaned up here. |  |  | `0x004dd0e3` |
| 2 | Checking the parties | automatic |  | Opening | Everybody is present: the court ambience and one of two music tracks start, the court fee is computed and the judge opens the session. |  | `msx_StartAmbientTrack` `cut_RandMod` `msx_StartMusicIfAllowed` `sb_LoadLocalizedSampleBankIfAllowed` `gm_CalcTrialCourtFee` `evt_StartGfxScript` `cut_WaitForScript` | `0x004dd16c` |
| 3 | Opening | step |  | Reading the charges | The accuser steps forward. |  |  | `0x004dd3fc` |
| 4 | Reading the charges | step |  | Plea | All charges are read and the defendant has to answer. |  | `cut_RunTurnRound` | `0x004dd798` |
| 5 | Plea | answered |  | Court hears the plea | The plea is given. The charges are used up and cannot be brought again. |  | `gs_ClearStraftatenByIds` | `0x004dd7d0` |
| 6 | Court hears the plea | automatic | `plea` | Judges vote | The defendant pleads guilty. The case weighs less if accuser and defendant like each other. | `severity = severity - 10` | `gm_CalcEntityFavor` | `0x004dd867` |
| 7 | Court hears the plea | automatic | `torturer && charges > 2` | Torture offered | The defendant denies a serious case and a torturer is at hand. |  | `gm_CalcTrialTortureFee` | `0x004dd91b` |
| 8 | Court hears the plea | automatic |  | Judges vote | The defendant denies, but the case is too small for torture. |  |  | `0x004dd8cb` |
| 9 | Torture offered | answered | `pays_torture` | Torture | The accuser pays the fee, a third to each judge. | `tortured = 1` | `cm_RequestTransferCurrencyNoKill` | `0x004de023` |
| 10 | Torture offered | answered |  | Judges vote | The accuser does without torture. |  |  | `0x004ddb2f` |
| 11 | Torture | answered | `confesses` | Judges vote | The defendant confessed. The case weighs a tenth more. | `severity = severity * 110 / 100` |  | `0x004de689` |
| 12 | Torture | answered |  | Judges vote | The defendant held out. The case weighs a fifth less. | `severity = severity * 80 / 100` |  | `0x004de66c` |
| 13 | Judges vote | answered |  | Counting the votes | All three judges have decided. |  | `cut_RunTurnRound` | `0x004de869` |
| 14 | Counting the votes | automatic | `votes < 2` | Choosing the sentence | At most one judge believes the defendant, so he is guilty. |  | `gm_CalcProzessBasePenalty` | `0x004deb4a` |
| 15 | Counting the votes | automatic |  | Acquittal | At least two judges speak for him. |  |  | `0x004dee4f` |
| 16 | Choosing the sentence | answered |  | Sentence carried out | The judge has chosen the sentence. |  | `cut_FormatProzessPunishment` | `0x004deba9` |
| 17 | Sentence carried out | step |  | Closing | The defendant pays the court fee, a third to each judge. | `fee_payer = 1` | `cut_ExecuteProzessPunishment` `cm_RequestTransferCurrencyNoKill` | `0x004dede1` |
| 18 | Acquittal | step |  | Closing | The accuser has to pay the court fee. | `fee_payer = 2` | `cm_RequestTransferCurrencyNoKill` | `0x004def74` |
| 19 | Closing | automatic | `tortured` | Trial over | The tortured defendant loses the health that torture cost him, and the court closes. |  | `gm_ApplyEntityHealthDelta` `gm_HasActiveSpecialObject` `cm_RequestCopyEntityData` `cut_FadeToBlack` `evt_StartGfxScript` `cut_WaitForScript` `msx_StopAmbientTrack` `msx_RestoreMusicIfAllowed` `d3snd_StopTrackedVoices` `cut_UnloadSampleBank` | `0x004df00b` |
| 20 | Closing | automatic |  | Trial over | The court closes. |  | `gm_HasActiveSpecialObject` `cm_RequestCopyEntityData` `cut_FadeToBlack` `evt_StartGfxScript` `cut_WaitForScript` `msx_StopAmbientTrack` `msx_RestoreMusicIfAllowed` `d3snd_StopTrackedVoices` `cut_UnloadSampleBank` | `0x004df09b` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | Court opens | The trial begins at its planned time. |
| `step` | Continue | The current speech has been heard and the court moves on. |
| `answered` | Decision made | The person who was asked has decided. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `parties_ok` | input | bool | 1 |  | Accuser, defendant, judge and both assessors still exist. In cases with more than two charges a torturer who was named must exist too. |
| `charges` | input | int | 3 | 0..64 | Number of crimes the defendant is charged with. |
| `torturer` | input | bool | 1 |  | A torturer (Folterknecht) takes part in the trial. |
| `plea` | input | bool | 0 |  | Answer of the defendant. 1 means guilty. |
| `pays_torture` | input | bool | 1 |  | The accuser is willing to pay the torture fee. |
| `confesses` | input | bool | 0 |  | The defendant confesses under torture. |
| `votes` | input | int | 1 | 0..3 | Votes for not guilty among the three judges. |
| `sentence` | input | int | 3 | 0 = light public punishment, 1 = small fine, 2 = longer public punishment, 3 = repeated fine, 4 = blocked, shortest term, 5 = loss of office, 6 = blocked, middle term, 7 = lower title, 8 = blocked, longest term, 9 = death | Sentence chosen by the judge. |
| `severity` | internal | int | 100 | 0..200 | Weight of the case as a percentage of the sum of all charges. Pleading guilty lowers it by a share of the sympathy between the parties, torture changes it. |
| `tortured` | internal | bool | 0 |  | The defendant was tortured and will lose health at the end. |
| `fee_payer` | output | int | 0 | 0 = undecided, 1 = defendant, 2 = accuser | Who pays the court fee. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_RunProzess` | native disassembly | RELOC | GOLDTL `0x004dcf50` | [`cut_RunProzess.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunProzess.c) |
| `gm_CalcProzessBasePenalty` | C source | RELOC | GOLDTL `0x00493be0` | [`gm_CalcProzessBasePenalty.c`](../../../../src/Develop/DieGildeAddOn/game/gm_CalcProzessBasePenalty.c) |

## Sub-machines

- [Carrying out a sentence](cut-prozess-punishment.md): Turns the sentence of the judge into consequences for the convicted person. The hosting machine sends the needed commands.
- [Computer decisions in court](cut-prozess-ai-choice.md): Answers the questions of the trial for a computer character. The phase of the trial selects the rule of thumb that is used.
- [Questions to a human in court](cut-prozess-prompt.md): Shows the decision dialog that fits the current phase of the trial to the human player who has to decide. A bar counts down 1500 ticks; when it runs out the default answer counts.
- [Summons to court](cut-prozess-notify.md): One hour before a trial the host checks whether all parties can come. If so, the human players among them get a summons. If not, they learn why the trial is cancelled and the crime returns to its former state.
- [Torture during a trial (Folter)](cut-prozess-torture.md): The accuser picks an instrument, the torturer may secretly go easy on the defendant, and then the pain of each round is added up. The defendant confesses when the total passes his endurance or a single round is too much for him.

## Notes

- The reduction for a guilty plea is severity * sympathy * 0.002 (0x004dd875 to 0x004dd893); the model uses a fixed 10 points instead.
- When a human accuser gets an office holder sentenced to level 4 or more, his mission counter 0x13 goes up (0x004debf1). Sentences 4, 6 and 8 (the three blocking terms) against an office holder also raise field +0x6c of the accuser's per dynasty record (table 0x85a0a0, 0xac bytes per entry, reached through gm_GetEntityTableEntry; 0x004ded07). Nothing in GOLDTL reads that field except the save and load code (ls_SaveDynamicEntities 0x51f398, loader 0x522cf6): a scan of every .text reference into the table and of the code after all 56 calls of gm_GetEntityTableEntry found no other access, so it is a saved statistic without effect on play.
- If the defendant carries special object 0x22e, the relation between him and each of the three judges drops by 26 points, while that between the accuser and each judge rises by 26 (0x004df01b to 0x004df093), and the base sentence is one level lower (gm_CalcProzessBasePenalty:58). Object 0x22e is the Necromancer's Robe (Nekromantenrobe), read from the object prototype data and the game's text data; its help text promises a better standing with judge and assessors and a worse one with the prosecutor during a trial, reversed after it. It is the last product of building type 0x4a Churchyard, the top level of the line 0x48 Graveyard, 0x49 God's Acre, 0x4a Churchyard (gm_ProducerInitDataTable:72, gm_DefaultBuildingItems:28), it is one of the ten protective objects the AI buys (ai_StartUseObjectSicherheit:19), and an AI assessor deciding a vote shifts 0.1 of favour from the accuser to a defendant who carries it (ai_ShouldAcquitTrial:24). gm_HasActiveSpecialObject counts it only while its use counter at +0x21 is nonzero.
- The votes of the assessors are read from the two answer slots directly after the judge (0x004de998, 0x004dea60), so the parties must stay in their usual order.
- The final cleanup releases one sample bank twice and another one never (0x004df19a, cut_RunProzess:907). Native code and C agree.
