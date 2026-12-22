# Start of a court trial (Prozess)

Generated from [`data/offices/gs-court-trial-start.json`](../../data/offices/gs-court-trial-start.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md)

Turns an accusation into a trial request. It needs a court building, picks the judge, adds the holder of office 0x11 when neither party holds it, finds two further participants near the accuser and sends the trial message (type 0x2c) that starts the court cutscene.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/gs-court-trial-start)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 8 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Start of a court trial (Prozess)](../../svg/offices/gs-court-trial-start.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Court building" as s1
    state "Pick the judge" as s2
    state "Holder of office 0x11" as s3
    state "Find two participants" as s4
    state "No court building" as s5
    state "Not enough participants" as s6
    state "Trial requested" as s7
    [*] --> s0
    s0 --> s1: accuse
    s1 --> s5: [!court_exists]
    s1 --> s2
    s2 --> s3: [!alt_mode && judge_office_held]
    s2 --> s3: [!alt_mode]
    s2 --> s3
    s3 --> s4: [!party_holds_0x11 && office_0x11_held && eviden…]
    s3 --> s4
    s4 --> s6: [!first_found || !second_found]
    s4 --> s7
    s5 --> [*]
    s6 --> [*]
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No accusation is being filed. |  |
| Court building |  | choice | A trial needs a court building in town. |  |
| Pick the judge |  | choice | The town judge presides if the office is held, otherwise a church judge. |  |
| Holder of office 0x11 |  | choice | The holder of city office 0x11 takes part unless he is a party himself. |  |
| Find two participants |  | choice | Two more characters within range 100 of the accuser are needed, excluding those already chosen. |  |
| No court building |  | final | Returns 0x10 without sending anything, the same code as success. |  |
| Not enough participants |  | final | Returns 0x40. No trial is started. |  |
| Trial requested |  | final | The trial message is sent and the court cutscene will follow. Returns 0x10. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | accuse |  | Court building | The town is searched for a court building. | `judge = 0`<br>`extra_seat = 0` | `gm_StartFilteredEntitySearch` `gm_FindNextFilteredEntity` | `gs_StartCourtTrial.c:60` |
| 1 | Court building | automatic | `!court_exists` | No court building | Without a court the accusation is silently dropped. | `ret = 0x10`<br>returns `0x10` |  | `gs_StartCourtTrial.c:66` |
| 2 | Court building | automatic |  | Pick the judge | The trial message is prepared with accuser, accused and the local player as recipient. |  |  | `gs_StartCourtTrial.c:72` |
| 3 | Pick the judge | automatic | `!alt_mode && judge_office_held` | Holder of office 0x11 | The holder of city office 13, the Judge, presides. | `judge = 1` |  | `gs_StartCourtTrial.c:82` |
| 4 | Pick the judge | automatic | `!alt_mode` | Holder of office 0x11 | Nobody holds the judge's office, so gm_RichterKatholisch or gm_RichterEvangelisch (catholic or protestant judge) is drawn at random. | `judge = 2` | `gm_RandomMod` | `gs_StartCourtTrial.c:89` |
| 5 | Pick the judge | automatic |  | Holder of office 0x11 | In the alternative mode the church judge follows the accuser's byte at +0xc: 0 gives the catholic judge, otherwise the protestant one. The C body names the byte female. Its use here suggests confession. | `judge = 3` |  | `gs_StartCourtTrial.c:100` |
| 6 | Holder of office 0x11 | automatic | `!party_holds_0x11 && office_0x11_held && evidence_count > 2` | Find two participants | With more than two charges the holder of office 0x11 gets the fourth seat of the trial. | `extra_seat = 1` |  | `gs_StartCourtTrial.c:106` |
| 7 | Holder of office 0x11 | automatic |  | Find two participants | The holder of office 0x11, if any and not a party, is only excluded from the participant search and gets no seat. |  |  | `gs_StartCourtTrial.c:104` |
| 8 | Find two participants | automatic | `!first_found \|\| !second_found` | Not enough participants | Too few characters are near the accuser to hold a trial. | `ret = 0x40`<br>returns `0x40` | `gm_FindFilteredEntity` | `gs_StartCourtTrial.c:115` |
| 9 | Find two participants | automatic |  | Trial requested | Two participants were found and the trial request goes out. | `ret = 0x10`<br>returns `0x10` | `gm_FindFilteredEntity` `cm_SendCopyEntityData` | `gs_StartCourtTrial.c:128` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `accuse` | gs_StartCourtTrial(accuser, accused, charges, mode) | The player confirms an accusation in one of the evidence dialogs. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `court_exists` | input | bool | 1 |  | A building whose prototype category is 15 exists. |
| `alt_mode` | input | bool | 0 |  | Fourth argument. 0 for the normal evidence dialogs, 1 for the alternative trial dialogs. |
| `judge_office_held` | input | bool | 1 |  | Some character holds city office 13 (0xd), the Judge. |
| `party_holds_0x11` | input | bool | 0 |  | Accuser or accused holds city office 0x11. |
| `office_0x11_held` | input | bool | 1 |  | Some character holds city office 0x11. |
| `evidence_count` | input | int | 3 | 0..32 | Third argument, the number of charges. |
| `first_found` | input | bool | 1 |  | The first search for a participant near the accuser succeeded. |
| `second_found` | input | bool | 1 |  | The second search succeeded. |
| `judge` | output | int | 0 | 0 = none, 1 = holder of office 13 (Judge), 2 = random church judge, 3 = church judge by accuser byte +0xc | How the judge was chosen. |
| `extra_seat` | output | bool | 0 |  | 1 when the holder of office 0x11 was added as fourth participant. |
| `ret` | output | int | 0 |  | Result code: 0x10 finished, 0x40 no participants found. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gs_StartCourtTrial` | C source | RELOC | GOLDTL `0x005d9ca0` | [`gs_StartCourtTrial.c`](../../../../src/Develop/DieGildeAddOn/game/gs_StartCourtTrial.c) |

## Notes

- Callers: d2_RunBeweiseSichtenDialog and d2_RunBeweiseDetailsTrialDialog with mode 0, d2_RunBeweiseSichtenAltDialog and d2_RunBeweiseDetailsAltTrialDialog with mode 1.
- Office 0x11 is the jailer (Kerkermeister, 'Dungeon Master' in the English text): d2_RunKerkermeisterBribeDialog looks up the holder of office 0x11 and sends action 0x39, HE_KERKER_MEISTER_BESTECHEN (bribe the jailer) in he_ActionNames (d2_RunKerkermeisterBribeDialog.c:71-101), and gm_HandleKerkermeisterPrivilege requires office 0x11 (line 18). Office 13 presides as judge here, and gm_RichterKatholisch or gm_RichterEvangelisch replaces it when vacant. The displayed office names come from the game text through amt_OfficeNames (text 0x253 + office): 13 is 'Judge' and 0x11 'Dungeon Master', read from the game's text data; what the jailer does during the trial is decided in cut_RunProzess (cutscenes slice).
- The second participant search always excludes the first result: it goes to exclusion list entry 2 when no holder of office 0x11 was entered there, otherwise to entry 3 (gs_StartCourtTrial.c:117-122).
- The trial itself is cut_RunProzess in the cutscenes slice and he-start-court-trial in the actions slice.
