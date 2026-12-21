# Council session cutscene sequence

Generated from [`data/ui/ui-cut-office-sessions.json`](../../data/ui/ui-cut-office-sessions.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Office, title and council screens](map-ui-office.md)

Plays the yearly council sessions (Sitzungen) for the six office groups in the fixed order 6, 5, 4, 3, 2, 1 with the scenes Wohnsitz, Kirche, Rat, Diebe, Wache and Zunft. A group without human office holders is resolved silently. Otherwise the scene is flown in, every open dismissal motion (slot kind 2) is presented and voted on, then every vacant office (slot kind 3) is filled by acclamation, by lot or by vote. Results are sent as office commands by the machine that hosts the event.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-cut-office-sessions)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 27 | 37 |  |

Reviewed: a second reader compared every transition with the code.

![Council session cutscene sequence](../../svg/ui/ui-cut-office-sessions.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "No session running" as s0
    state "Collect office slots of the group" as s1
    state "Human holders in this group?" as s2
    state "Silent resolution" as s3
    state "Build participant list and session form" as s4
    state "Fly into the session room" as s5
    state "More dismissal motions?" as s6
    state "Present the motion" as s7
    state "Voting round" as s8
    state "Count the votes" as s9
    state "Office holder dismissed" as s10
    state "Office holder stays" as s11
    state "More vacant offices?" as s12
    state "Fly into the session room (late)" as s13
    state "Present the candidates" as s14
    state "How is the office filled?" as s15
    state "Single candidate takes the office" as s16
    state "Decided by lot" as s17
    state "Voting round" as s18
    state "Count the votes" as s19
    state "Clear winner" as s20
    state "Tie broken by lot" as s21
    state "Close the vacancy forms" as s22
    state "Leave the session room" as s23
    state "More groups?" as s24
    state "Finish" as s25
    state "Sessions over" as s26
    [*] --> s0
    s0 --> s1: start
    s1 --> s2: step
    s2 --> s3: [!has_humans]
    s2 --> s4
    s3 --> s24: step
    s4 --> s5: step [motions_left ＞ 0]
    s4 --> s12: step
    s5 --> s6: step
    s6 --> s7: [motions_left ＞ 0]
    s6 --> s12
    s7 --> s8: step
    s8 --> s9: step
    s9 --> s10: [votes_a ＞ votes_b]
    s9 --> s11
    s10 --> s6: step
    s11 --> s6: step
    s12 --> s13: [vacancies_left ＞ 0 && !scene_on]
    s12 --> s14: [vacancies_left ＞ 0]
    s12 --> s23
    s13 --> s14: step
    s14 --> s15: step
    s15 --> s12: [candidates == 0]
    s15 --> s16: [candidates == 1]
    s15 --> s17: [voters == 0]
    s15 --> s18
    s16 --> s22: step
    s17 --> s22: step
    s18 --> s19: step
    s19 --> s20: [!tie]
    s19 --> s21
    s20 --> s22: step
    s21 --> s22: step
    s22 --> s12
    s23 --> s24: step
    s24 --> s1: [group ＜ 5]
    s24 --> s25
    s25 --> s26: step
    s26 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No session running |  | initial | The yearly session event has not started on this client. |  |
| Collect office slots of the group |  | normal | The six office slots of the current group are read and the holders who are not jailed (byte +0x1b1 is 0) become the participants. A network sync banner may show. |  |
| Human holders in this group? |  | choice | Sessions are only staged for groups in which a human player holds an office. |  |
| Silent resolution |  | normal | No human sits in this group. Applications are resolved by rule without any scene. |  |
| Build participant list and session form |  | normal | Participant ids are written into the event record and the hidden session text window is created. |  |
| Fly into the session room |  | normal | The room scene loads, session music starts once, each participant gets a seat script and the camera flight script plays. |  |
| More dismissal motions? |  | choice | Loops over the kind 2 slots of the group. |  |
| Present the motion |  | normal | The accused office holder is shown on a person card with vote tally icons, the voice line _ABSETZEN_KAMMERN plays and text 0x12c5 names the group, the accuser and the accused. Each text waits 2.5 s (0x9c4 ms). |  |
| Voting round |  | normal | The council votes on whether the office holder is dismissed. cut_RunTurnRound lets every participant vote; human voters get a timed prompt. |  |
| Count the votes |  | choice | The per voter choices were shown one by one with voice lines. Now the two counters are compared. |  |
| Office holder dismissed |  | normal | The yes votes win. The voice line _ABSETZEN_ERGEBNIS_ABGESETZT plays and text 0x12d6 shows both counts for 4 s. The host changes relations and sends office command 3, which empties the office and opens it for applications (slot status 3, applicant count 0). |  |
| Office holder stays |  | normal | Yes votes do not exceed no votes. The voice line _ABSETZEN_ERGEBNIS_NICHT_ABGESETZT plays and text 0x12d7 is shown for 4 s. The host changes relations and sends office command 1 with the holder, who keeps the office, or command 4 without an entity when the holder's record no longer exists. |  |
| More vacant offices? |  | choice | Loops over the kind 3 slots of the group. Starts the scene first if no motion did. |  |
| Fly into the session room (late) |  | normal | Same room, music, seat scripts and camera flight as the first intro, used when the group had no motion. |  |
| Present the candidates |  | normal | Up to four candidates are shown as person cards with the office name (text 0x12d8 and 0x12d9), with voice lines for the group and the candidate count. |  |
| How is the office filled? |  | choice | Depends on the number of candidates and of voters. |  |
| Single candidate takes the office |  | normal | Voice line _ERGEBNIS 0 and text 0x12e0 name the only candidate and the office. The host sends office command 1 with the candidate as the new holder. |  |
| Decided by lot |  | normal | Nobody may vote, so cut_RandMod picks one of the candidates. Voice line _ERGEBNIS 1 and text 0x12e1 announce the draw, text 0x12e2 names the winner, and the host sends office command 1 with that candidate. |  |
| Voting round |  | normal | The council votes on who gets the vacant office. cut_RunTurnRound collects the votes, then each vote is shown with a seat marker on the council form. |  |
| Count the votes |  | choice | The highest vote count is searched from a start of -1; a strictly higher count takes the lead and clears the tie mark, an equal count sets it. |  |
| Clear winner |  | normal | Voice line _ERGEBNIS 3 and text 0x12e5 name the winner and the office. The host sends office command 1 with the winner. |  |
| Tie broken by lot |  | normal | Several candidates share the most votes, so chance decides. cut_RandMod picks a start index and the walk forward modulo the candidate count stops at the first tied candidate. Voice line _ERGEBNIS 2, texts 0x12e3 and 0x12e4, then office command 1 with that candidate. |  |
| Close the vacancy forms |  | choice | The candidate forms are removed after a 1 s pause and the next vacancy is looked at. |  |
| Leave the session room |  | normal | If a scene ran, the screen fades to black, the exit script plays and the cutscene is cleaned up. The session form is destroyed. |  |
| More groups? |  | choice | Six groups are processed in total. |  |
| Finish |  | normal | The host syncs all office slots to the other machines, sample banks and ambient music are released and normal music returns. |  |
| Sessions over |  | final | The event record is restored and the tutorial is told that the sessions ended (input 0x30). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No session running | start |  | Collect office slots of the group | The session event begins: two voice banks are loaded and the session music mode is entered. | `group = 0`<br>`commands = 0` | `sb_LoadLocalizedSampleBankIfAllowed` `msx_StartMusicIfAllowed` | `0x004da9b0` |
| 1 | Collect office slots of the group | step |  | Human holders in this group? | The slots of office group order[group] are read and the clients wait until they are in sync. |  | `amt_FindOfficeSlotsByKind` `cm_WaitNetworkSyncBanner` | `0x004daa42` |
| 2 | Human holders in this group? | automatic | `!has_humans` | Silent resolution | Only computer characters hold offices here, so no scene is staged. |  | `amt_GetOfficeGroupHumanFlags` | `0x004daaa6` |
| 3 | Human holders in this group? | automatic |  | Build participant list and session form | At least one human holds an office in this group, so the session is staged. | `motions_left = motions`<br>`vacancies_left = vacancies`<br>`scene_on = 0` | `cm_WaitNetworkSyncBanner` `d2_LoadForm` `d2_SetFormVisibility` `d2_CenterForm` | `0x004dac59` |
| 4 | Silent resolution | step |  | More groups? | The host decides all applications of this group at once. Other machines do nothing. |  | `amt_ResolveOfficeApplications` | `0x004daae4` |
| 5 | Build participant list and session form | step | `motions_left > 0` | Fly into the session room | There is a dismissal motion to hear, so the session room is entered now. | `scene_on = 1` | `cut_StartSceneCutscene` `msx_StartAmbientTrack` `evt_StartGfxScript` | `0x004dacc0` |
| 6 | Build participant list and session form | step |  | More vacant offices? | No motion in this group. The vacancies come next. |  |  | `0x004dadd8` |
| 7 | Fly into the session room | step |  | More dismissal motions? | The camera flight into the room has finished. |  | `cut_WaitForScript` `cm_WaitNetworkSyncBanner` | `0x004dadc6` |
| 8 | More dismissal motions? | automatic | `motions_left > 0` | Present the motion | The next slot is opened if amt_IsCandidateInOffice accepts it: slot status 2, the accused holder alive, and the accuser alive, not jailed and still holding an office of this group. Other slots are skipped; that skip is not modelled as its own branch. |  | `amt_IsCandidateInOffice` `d2_LoadForm` `d2_DrawPersonCard` `d2_UpdateVoteTallyIcons` | `0x004dae26` |
| 9 | More dismissal motions? | automatic |  | More vacant offices? | No dismissal motion of this office group is left to vote on. The session moves on to the vacant offices. |  |  | `0x004db5c5` |
| 10 | Present the motion | step |  | Voting round | After the introduction texts the vote is called. |  | `cut_WaitSeconds` `d2_SetFormVisibility` `cut_RunTurnRound` | `0x004db0a8` |
| 11 | Voting round | step |  | Count the votes | Each holder's vote is shown in turn: text 0x12c7 with the voter's name for 1 s, then for yes the voice _ABSETZEN_JA and text 0x12c8, plus text 0x12cb or 0x12cc (voter record field +4 equal to 1) or 0x12cf or 0x12d0 (field +4 equal to 2) with the accuser's name; for no _ABSETZEN_NEIN and text 0x12ca, plus 0x12cd or 0x12ce (field +4 equal to 1, both names) or 0x12d1 or 0x12d2 (field +4 equal to 2, the holder's name); for 2 _ABSETZEN_ENTHALTUNG and text 0x12c9. Each shown vote then waits 4 s and 1 s. A voter whose choice is 3 or more (unsigned, so -1 included) is skipped entirely. |  | `cut_WaitSeconds` `cut_RandMod` `d2_UpdateVoteTallyIcons` | `0x004db0e0` |
| 12 | Count the votes | automatic | `votes_a > votes_b` | Office holder dismissed | The yes votes are more than the no votes. Each other holder's relation to the accused changes by -40 for a yes vote, +10 for a no vote and -20 for an abstention. | `commands += is_host` | `cut_RandMod` `cut_WaitSeconds` `cm_RequestCopyEntityData` `amt_SendOfficeCommand` `cm_GetCommandStatus` | `0x004db33a` |
| 13 | Count the votes | automatic |  | Office holder stays | The dismissal fails. Each other holder's relation to the accused changes by -40 for a yes vote, +10 for a no vote and +5 for an abstention. | `commands += is_host` | `cut_RandMod` `cut_WaitSeconds` `cm_RequestCopyEntityData` `amt_SendOfficeCommand` `cm_GetCommandStatus` | `0x004db44e` |
| 14 | Office holder dismissed | step |  | More dismissal motions? | The motion forms are removed and the next motion is looked at. | `motions_left--` | `d2_DestroyForm` `cut_WaitSeconds` `cm_WaitNetworkSyncBanner` | `0x004db5a7` |
| 15 | Office holder stays | step |  | More dismissal motions? | The motion forms are removed and the next motion is looked at. | `motions_left--` | `d2_DestroyForm` `cut_WaitSeconds` `cm_WaitNetworkSyncBanner` | `0x004db5a7` |
| 16 | More vacant offices? | automatic | `vacancies_left > 0 && !scene_on` | Fly into the session room (late) | There are offices to fill and the room has not been entered yet. |  | `cut_StartSceneCutscene` `msx_StartAmbientTrack` `evt_StartGfxScript` | `0x004db64c` |
| 17 | More vacant offices? | automatic | `vacancies_left > 0` | Present the candidates | The next vacant office is opened. Voters are the participants for whom this office is the next career step and who are not jailed. |  | `amt_IsNextOfficeStep` `d2_LoadForm` `d2_DrawPersonCard` | `0x004db817` |
| 18 | More vacant offices? | automatic |  | Leave the session room | No vacancy is left in this group. |  |  | `0x004dc11e` |
| 19 | Fly into the session room (late) | step |  | Present the candidates | The camera flight has finished and the first vacancy is presented. | `scene_on = 1` | `cut_WaitForScript` `cm_WaitNetworkSyncBanner` `d2_LoadForm` | `0x004db756` |
| 20 | Present the candidates | step |  | How is the office filled? | The candidates were introduced for about 2.5 s. |  | `cut_WaitSeconds` | `0x004dba05` |
| 21 | How is the office filled? | automatic | `candidates == 0` | More vacant offices? | Nobody applied for this office. The session goes straight to the next slot: no announcement, no wait, and the two candidate forms loaded for this office are not destroyed. | `vacancies_left--` |  | `0x004db921` |
| 22 | How is the office filled? | automatic | `candidates == 1` | Single candidate takes the office | One candidate needs no vote. |  |  | `0x004dbb07` |
| 23 | How is the office filled? | automatic | `voters == 0` | Decided by lot | Several candidates but nobody entitled to vote. |  | `cut_RandMod` | `0x004dbbe5` |
| 24 | How is the office filled? | automatic |  | Voting round | Several candidates and at least one voter: a vote is held. |  | `d2_SetFormVisibility` `cut_RunTurnRound` | `0x004dbce1` |
| 25 | Single candidate takes the office | step |  | Close the vacancy forms | After 4 s the host appoints the candidate and waits for the command to complete. | `commands += is_host` | `cut_WaitSeconds` `amt_SendOfficeCommand` `cm_GetCommandStatus` | `0x004dbbb6` |
| 26 | Decided by lot | step |  | Close the vacancy forms | After the announcement the host appoints the drawn candidate. | `commands += is_host` | `cut_WaitSeconds` `amt_SendOfficeCommand` `cm_GetCommandStatus` | `0x004dbcb2` |
| 27 | Voting round | step |  | Count the votes | Each holder's vote is matched against the candidate ids: text 0x12de names the voter for 1 s, the candidate gets a seat marker and text 0x12df names the candidate for 4 s. A voter whose choice is -1 or matches no candidate is skipped. |  | `cut_WaitSeconds` `d2_AddCouncilSeatMarker` | `0x004dbd3a` |
| 28 | Count the votes | automatic | `!tie` | Clear winner | One candidate has more votes than all others. |  |  | `0x004dbed9` |
| 29 | Count the votes | automatic |  | Tie broken by lot | The maximum is shared, so chance decides among the tied candidates. |  | `cut_RandMod` | `0x004dbfd5` |
| 30 | Clear winner | step |  | Close the vacancy forms | After 4 s the host appoints the winner. | `commands += is_host` | `cut_WaitSeconds` `amt_SendOfficeCommand` `cm_GetCommandStatus` | `0x004dbfa6` |
| 31 | Tie broken by lot | step |  | Close the vacancy forms | The drawn candidate is announced and appointed by the host. | `commands += is_host` | `cut_WaitSeconds` `amt_SendOfficeCommand` `cm_GetCommandStatus` | `0x004dc0bb` |
| 32 | Close the vacancy forms | automatic |  | More vacant offices? | The vote on this office is over. After a short pause its candidate forms are removed and the session looks for the next vacant office of the group. | `vacancies_left--` | `d2_DestroyForm` `cut_WaitSeconds` `cm_WaitNetworkSyncBanner` | `0x004dc100` |
| 33 | Leave the session room | step |  | More groups? | The room is left. Fade and exit script run only if the scene was started. |  | `cut_FadeToBlack` `cut_WaitSeconds` `evt_StartGfxScript` `cut_WaitForScriptExit` `cut_CleanupCutscene` `d2_DestroyForm` | `0x004dc14e` |
| 34 | More groups? | automatic | `group < 5` | Collect office slots of the group | The next office group is processed. | `group++` |  | `0x004daa42` |
| 35 | More groups? | automatic |  | Finish | The yearly sessions of all six office groups are over, so the closing steps follow. |  |  | `0x004dc1bf` |
| 36 | Finish | step |  | Sessions over | Resources are released and the game returns to the normal round flow. |  | `amt_SyncAllOfficeSlots` `cut_UnloadSampleBank` `msx_StopAmbientTrack` `msx_RestoreMusicIfAllowed` `d2_DispatchTutorialInput` | `0x004dc20e` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | cut_RunOfficeSessions(event) | The yearly council session event fires for this client at the start of the session phase. |
| `step` | Next blocking step returns | A script wait, cut_WaitSeconds, a vote round or a command wait finished. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_humans` | input | bool | 1 |  | amt_GetOfficeGroupHumanFlags(group) is nonzero. |
| `is_host` | input | bool | 1 |  | event +0xc equals the entity id of the local player. Only this machine sends commands. |
| `motions` | input | int | 1 | 0..6 | Office slots of the group with kind 2. |
| `vacancies` | input | int | 1 | 0..6 | Office slots of the group with kind 3 and a nonzero field +0x4. |
| `votes_a` | input | int | 2 | 0.. | v1[0], voters who chose 0, yes to the dismissal (voice line _ABSETZEN_JA, text 0x12c8). |
| `votes_b` | input | int | 1 | 0.. | v1[1], voters who chose 1, no to the dismissal (voice line _ABSETZEN_NEIN, text 0x12ca). A choice of 2 is an abstention (_ABSETZEN_ENTHALTUNG, text 0x12c9) and counts in v1[2]. A choice of 3 or more, compared unsigned so -1 included, is skipped without a line, text or count (0x004db0e0). |
| `candidates` | input | int | 2 | 0..4 | numSel, entities in the slot table (0x7f4ca0 to 0x85a0a0, stride 0x21c) whose byte +0x168, the office they applied for, equals the office byte of the slot. At most 4, and at most the element count of the candidate form. |
| `voters` | input | int | 2 | 0.. | rs20, office holders of the group who are not jailed (byte +0x1b1 is 0) and for whom this office is the next career step (amt_IsNextOfficeStep). |
| `tie` | input | bool | 0 |  | Two candidates share the highest vote count. |
| `group` | internal | int | 0 | 0..5 | s30, index into the order table {6,5,4,3,2,1}. |
| `motions_left` | internal | int | 0 |  | Motions of the current group not yet shown. |
| `vacancies_left` | internal | int | 0 |  | Vacancies of the current group not yet filled. |
| `scene_on` | internal | bool | 0 |  | s3C, the session scene of this group was started. |
| `commands` | output | int | 0 |  | amt_SendOfficeCommand calls made by this machine. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_RunOfficeSessions` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004da690` | [`cut_RunOfficeSessions.c`](../../../../src/Develop/DieGildeAddOn/game/cut_RunOfficeSessions.c) |

## Sub-machines

- [Vote of one council member](../cutscenes/cut-office-session-turn.md): Asks one council member for his vote during an Aemtersitzung (office session). Human members see a dialog, computer characters follow their sympathies. A session first votes on motions to remove an office holder and then fills vacant offices.

## Notes

- The C body is SIZE_MISMATCH in GOLD (0x004d8e20, 7089 bytes), GOLDDETL (0x004c7160) and GOLDTL (0x004da690, 7057 bytes). Evidence is the GOLDTL listing: the order of all 224 calls was compared with the C body and matches.
- Read from the GOLDTL listing: the vote compare (0x004db33a, signed, yes > no), the candidate scan (0x004db87e to 0x004db91b), the voter count (0x004db7dc to 0x004db833), the route on candidates == 1 (0x004dbb07) and voters == 0 (0x004dbbe5), the per voter texts (0x004db0e0 to 0x004db32c and 0x004dbd3a to 0x004dbea5), the maximum and tie search (0x004dbeab to 0x004dbed9) and every amt_SendOfficeCommand call. Still unknown: what the voter record field +4 (values 1 and 2, written by cut_RunTurnRound, which was not read) stands for.
- Slot status 2 is a pending dismissal motion (amt_IsCandidateInOffice accepts only status 2) and status 3 an office open for applications. Office command x1 is the new slot status written by amt_ApplyOfficeAssignment (aemter.c, SERVER EXACT): 3 vacates the office (amt_VacateOfficeSlot sends the same 3 with no entity), 1 sets the holder (amt_AssignOfficeHolder sends 1 with the entity as the second argument), 4 is the empty status that function also writes when an office loses its holder or its last applicant.
- cut_WaitSeconds takes milliseconds: it waits until gm_GameTicks reaches start + value / 14 (cut_WaitSeconds.c:27), and gm_GameTicks advances once per call of the 14 ms periodic timer (tb_StartTimer(0xe, 0) in main_InitRuntime.c:34, tb_TimerCallback.c:67). 0x3e8, 0x9c4 and 0xfa0 are 1 s, 2.5 s and 4 s. The wait is skipped when cut_SkipMode is set, and slow motion stretches it 20 times.
