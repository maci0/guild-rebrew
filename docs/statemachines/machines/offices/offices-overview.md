# Offices and court overview

Generated from [`data/offices/offices-overview.json`](../../data/offices/offices-overview.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md)

City offices, council offices and title offices: applying, electing, dismissing and using the privileges of an office, and the crime records and trials that belong to the court.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/offices-overview)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 1 (Slice overview) | 16 | 30 |  |

![Offices and court overview](../../svg/offices/offices-overview.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Offices unchanged" as s0
    state "Crime record state" as s1
    state "Daily office election round" as s2
    state "Guild master privileges" as s3
    state "Historical rulers of slots 0x26 and 0x27" as s4
    state "Office application" as s5
    state "Office bytes and title bits of a character" as s6
    state "Office command round trip" as s7
    state "Office slot status" as s8
    state "Office support privilege" as s9
    state "Office swap between two holders" as s10
    state "Office table lifecycle" as s11
    state "Outside candidates for unwanted offices" as s12
    state "Round update of the council offices" as s13
    state "Start of a court trial" as s14
    state "Title offices 0x23 to 0x25∶ nominate," as s15
    [*] --> s0
    s0 --> s1: to-gs-straftat-record-state
    s1 --> s0: done
    s0 --> s2: to-amt-office-election-round
    s2 --> s0: done
    s0 --> s3: to-amt-zunft-privileges
    s3 --> s0: done
    s0 --> s4: to-amt-historical-ruler-lifecycle
    s4 --> s0: done
    s0 --> s5: to-amt-office-application
    s5 --> s0: done
    s0 --> s6: to-amt-office-holder-flags
    s6 --> s0: done
    s0 --> s7: to-amt-office-command
    s7 --> s0: done
    s0 --> s8: to-amt-office-slot-status
    s8 --> s0: done
    s0 --> s9: to-amt-office-support-privilege
    s9 --> s0: done
    s0 --> s10: to-amt-office-swap
    s10 --> s0: done
    s0 --> s11: to-amt-office-table-lifecycle
    s11 --> s0: done
    s0 --> s12: to-amt-office-npc-candidate
    s12 --> s0: done
    s0 --> s13: to-amt-council-office-reconcile
    s13 --> s0: done
    s0 --> s14: to-gs-court-trial-start
    s14 --> s0: done
    s0 --> s15: to-amt-title-office-cycle
    s15 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Offices unchanged |  | initial | Every office keeps its holder and no trial is being prepared. |  |
| Crime record state |  | normal | State of one of the 512 crime records. A record is created when a crime is committed, counts down while it is active, can be held by a running court action, and is freed when it expires, is pardoned or was tried. | [Crime record state (Straftat)](gs-straftat-record-state.md) |
| Daily office election round |  | normal | Runs once per day from the game loop. It walks the six city office groups from 6 down to 1, drops dismissal motions whose parties are gone, and decides per group whether a human player is involved. Groups without humans are resolved at once by AI votes. | [Daily office election round](amt-office-election-round.md) |
| Guild master privileges |  | normal | A guild master (council offices 0x1e to 0x21) has three privileges of rising strength. Each has an eligibility check that the menus and the AI call first, and an execution function that marks the privilege as used. | [Guild master privileges (three tiers)](amt-zunft-privileges.md) |
| Historical rulers of slots 0x26 and 0x27 |  | normal | The two ruler slots (roles 0x26 and 0x27) are filled from a list of historical persons. When a slot is empty and the start year of the next entry is reached a ruler character is created. | [Historical rulers of slots 0x26 and 0x27](amt-historical-ruler-lifecycle.md) |
| Office application |  | normal | A character applies for a city office. The client picks the open seat or seats of the role and sends an assign office command. The command check counts the applicant on the seat and stores the applied role in the character. | [Office application (Amtsbewerbung)](amt-office-application.md) |
| Office bytes and title bits of a character |  | normal | Office related fields of one character record: held city office, highest office reached, applied office, council office, and title bits. | [Office bytes and title bits of a character](amt-office-holder-flags.md) |
| Office command round trip |  | normal | Every change of an office holder goes through one command. The sender builds a 11 byte request for a slot, the command layer validates it and applies it on all machines, and callers that need the result poll the command status while stepping the command queue. | [Office command round trip](amt-office-command.md) |
| Office slot status |  | normal | Status byte of one office slot (Amt). It tells whether the office is held, under a dismissal motion, vacant and open for applications, or vacant and closed. | [Office slot status](amt-office-slot-status.md) |
| Office support privilege |  | normal | A privilege used once per character: the actor publicly backs one office holder. The relation between the actor and that holder rises by 100 and the relation with every other holder of the same office group drops by 20. | [Office support privilege](amt-office-support-privilege.md) |
| Office swap between two holders |  | normal | A third character makes two office holders of the same group and level exchange their seats. The request costs the initiator 6 of his action points. For the local player the caller waits for the command result. | [Office swap between two holders](amt-office-swap.md) |
| Office table lifecycle |  | normal | Lifecycle of the 42 entry office table (Aemter). It is reset to empty slots, filled once at game start or from a savegame, and written back on save. Each slot is 0x18 bytes: id, holder id, office role, applicant count, status, setter id. | [Office table lifecycle (reset, populate, save, load)](amt-office-table-lifecycle.md) |
| Outside candidates for unwanted offices |  | normal | Office side of the daily council event: when a low or middle city office is vacant and has at most one applicant, one or two outside candidates are spawned. Each is given a starting sum and applies for the office, so that elections do not run dry. | [Outside candidates for unwanted offices](amt-office-npc-candidate.md) |
| Round update of the council offices |  | normal | Runs once per round from gm_RunRoundUpdate. It checks the seven council offices (roles 0x1c to 0x22): a holder who died, no longer carries the office or changed to a profession outside the range of the office is removed. | [Round update of the council offices](amt-council-office-reconcile.md) |
| Start of a court trial |  | normal | Turns an accusation into a trial request. | [Start of a court trial (Prozess)](gs-court-trial-start.md) |
| Title offices 0x23 to 0x25: nominate, |  | normal | Cycle that awards one of the three title offices per year. In years not divisible by 4 one title is selected by year modulo 4. | [Title offices 0x23 to 0x25: nominate, vacate, assign](amt-title-office-cycle.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Offices unchanged | to-gs-straftat-record-state |  | Crime record state | A crime is recorded, expires or goes to court. |  |  |  |
| 1 | Crime record state | done |  | Offices unchanged | Crime record state has finished its step and control returns to the caller. |  |  |  |
| 2 | Offices unchanged | to-amt-office-election-round |  | Daily office election round | The day ends and the open city offices are decided. |  |  |  |
| 3 | Daily office election round | done |  | Offices unchanged | Daily office election round has finished its step and control returns to the caller. |  |  |  |
| 4 | Offices unchanged | to-amt-zunft-privileges |  | Guild master privileges | A guild master uses a privilege. |  |  |  |
| 5 | Guild master privileges | done |  | Offices unchanged | Guild master privileges has finished its step and control returns to the caller. |  |  |  |
| 6 | Offices unchanged | to-amt-historical-ruler-lifecycle |  | Historical rulers of slots 0x26 and 0x27 | A ruler slot is empty and the next historical ruler is due. |  |  |  |
| 7 | Historical rulers of slots 0x26 and 0x27 | done |  | Offices unchanged | Historical rulers of slots 0x26 and 0x27 has finished its step and control returns to the caller. |  |  |  |
| 8 | Offices unchanged | to-amt-office-application |  | Office application | A person applies for a city office. |  |  |  |
| 9 | Office application | done |  | Offices unchanged | Office application has finished its step and control returns to the caller. |  |  |  |
| 10 | Offices unchanged | to-amt-office-holder-flags |  | Office bytes and title bits of a character | An office command changes the record of a person. |  |  |  |
| 11 | Office bytes and title bits of a character | done |  | Offices unchanged | Office bytes and title bits of a character has finished its step and control returns to the caller. |  |  |  |
| 12 | Offices unchanged | to-amt-office-command |  | Office command round trip | Someone requests a change of an office holder. |  |  |  |
| 13 | Office command round trip | done |  | Offices unchanged | Office command round trip has finished its step and control returns to the caller. |  |  |  |
| 14 | Offices unchanged | to-amt-office-slot-status |  | Office slot status | An office is taken, given up or put to a vote. |  |  |  |
| 15 | Office slot status | done |  | Offices unchanged | Office slot status has finished its step and control returns to the caller. |  |  |  |
| 16 | Offices unchanged | to-amt-office-support-privilege |  | Office support privilege | A person publicly supports an office holder. |  |  |  |
| 17 | Office support privilege | done |  | Offices unchanged | Office support privilege has finished its step and control returns to the caller. |  |  |  |
| 18 | Offices unchanged | to-amt-office-swap |  | Office swap between two holders | Someone makes two office holders exchange their seats. |  |  |  |
| 19 | Office swap between two holders | done |  | Offices unchanged | Office swap between two holders has finished its step and control returns to the caller. |  |  |  |
| 20 | Offices unchanged | to-amt-office-table-lifecycle |  | Office table lifecycle | A world is started, loaded or saved. |  |  |  |
| 21 | Office table lifecycle | done |  | Offices unchanged | Office table lifecycle has finished its step and control returns to the caller. |  |  |  |
| 22 | Offices unchanged | to-amt-office-npc-candidate |  | Outside candidates for unwanted offices | An unpopular office has too few applicants. |  |  |  |
| 23 | Outside candidates for unwanted offices | done |  | Offices unchanged | Outside candidates for unwanted offices has finished its step and control returns to the caller. |  |  |  |
| 24 | Offices unchanged | to-amt-council-office-reconcile |  | Round update of the council offices | The round ends and the council offices are checked. |  |  |  |
| 25 | Round update of the council offices | done |  | Offices unchanged | Round update of the council offices has finished its step and control returns to the caller. |  |  |  |
| 26 | Offices unchanged | to-gs-court-trial-start |  | Start of a court trial | Someone brings an accusation to court. |  |  |  |
| 27 | Start of a court trial | done |  | Offices unchanged | Start of a court trial has finished its step and control returns to the caller. |  |  |  |
| 28 | Offices unchanged | to-amt-title-office-cycle |  | Title offices 0x23 to 0x25: nominate, | A title office is due this year. |  |  |  |
| 29 | Title offices 0x23 to 0x25: nominate, | done |  | Offices unchanged | Title offices 0x23 to 0x25: nominate, has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-gs-straftat-record-state` | Crime record state | A crime is recorded, expires or goes to court: Crime record state (Straftat). |
| `to-amt-office-election-round` | Daily office election round | The day ends and the open city offices are decided: Daily office election round. |
| `to-amt-zunft-privileges` | Guild master privileges | A guild master uses a privilege: Guild master privileges (three tiers). |
| `to-amt-historical-ruler-lifecycle` | Historical rulers of slots 0x26 and 0x27 | A ruler slot is empty and the next historical ruler is due: Historical rulers of slots 0x26 and 0x27. |
| `to-amt-office-application` | Office application | A person applies for a city office: Office application (Amtsbewerbung). |
| `to-amt-office-holder-flags` | Office bytes and title bits of a character | An office command changes the record of a person: Office bytes and title bits of a character. |
| `to-amt-office-command` | Office command round trip | Someone requests a change of an office holder: Office command round trip. |
| `to-amt-office-slot-status` | Office slot status | An office is taken, given up or put to a vote: Office slot status. |
| `to-amt-office-support-privilege` | Office support privilege | A person publicly supports an office holder: Office support privilege. |
| `to-amt-office-swap` | Office swap between two holders | Someone makes two office holders exchange their seats: Office swap between two holders. |
| `to-amt-office-table-lifecycle` | Office table lifecycle | A world is started, loaded or saved: Office table lifecycle (reset, populate, save, load). |
| `to-amt-office-npc-candidate` | Outside candidates for unwanted offices | An unpopular office has too few applicants: Outside candidates for unwanted offices. |
| `to-amt-council-office-reconcile` | Round update of the council offices | The round ends and the council offices are checked: Round update of the council offices. |
| `to-gs-court-trial-start` | Start of a court trial | Someone brings an accusation to court: Start of a court trial (Prozess). |
| `to-amt-title-office-cycle` | Title offices 0x23 to 0x25: nominate, | A title office is due this year: Title offices 0x23 to 0x25: nominate, vacate, assign. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gs_RemoveStraftat` | C source | RELOC | GOLDTL `0x004f5940` | [`gs_RemoveStraftat.c`](../../../../src/Develop/DieGildeAddOn/game/gs_RemoveStraftat.c) |
| `amt_ProcessOfficeElections` | C source | RELOC | GOLDTL `0x004e9ee0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `gm_CheckZunftPreismanipulation` | C source | EXACT | GOLDTL `0x004eb220` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_SpawnHistoricalOfficeHolders` | C source | RELOC | GOLDTL `0x004ad1c0` | [`amt_SpawnHistoricalOfficeHolders.c`](../../../../src/Develop/DieGildeAddOn/game/amt_SpawnHistoricalOfficeHolders.c) |
| `amt_ApplyForOffice` | C source | RELOC | GOLDTL `0x004e7d40` | [`amt_ApplyForOffice.c`](../../../../src/Develop/DieGildeAddOn/game/amt_ApplyForOffice.c) |
| `amt_ApplyOfficeAssignment` | C source | RELOC | GOLDTL `0x004e8360` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_SendOfficeCommand` | C source | RELOC | GOLDTL `0x004e8240` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_HandleOfficeSupport` | C source | RELOC | GOLDTL `0x005dac90` | [`amt_HandleOfficeSupport.c`](../../../../src/Develop/DieGildeAddOn/game/amt_HandleOfficeSupport.c) |
| `amt_SendSameOfficeCommand` | C source | RELOC | GOLDTL `0x004e8760` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_fio_LoadAemter` | C source | RELOC | GOLDTL `0x004ec520` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_FindOfficeWantingApplicants` | C source | RELOC | GOLDTL `0x004e9530` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_UpdateAllOffices` | C source | RELOC | GOLDTL `0x004eafe0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `gs_StartCourtTrial` | C source | RELOC | GOLDTL `0x005d9ca0` | [`gs_StartCourtTrial.c`](../../../../src/Develop/DieGildeAddOn/game/gs_StartCourtTrial.c) |
| `amt_NominateSpecialOfficeCandidates` | C source | RELOC | GOLDTL `0x004ad2e0` | [`amt_NominateSpecialOfficeCandidates.c`](../../../../src/Develop/DieGildeAddOn/game/amt_NominateSpecialOfficeCandidates.c) |

## Sub-machines

- [Crime record state (Straftat)](gs-straftat-record-state.md): State of one of the 512 crime records. A record is created when a crime is committed, counts down while it is active, can be held by a running court action, and is freed when it expires, is pardoned or was tried. Freeing it also drops every evidence link that points to it.
- [Daily office election round](amt-office-election-round.md): Runs once per day from the game loop. It walks the six city office groups from 6 down to 1, drops dismissal motions whose parties are gone, and decides per group whether a human player is involved. Groups without humans are resolved at once by AI votes. If any group involves a human the function returns 1 and the caller starts the council session instead.
- [Guild master privileges (three tiers)](amt-zunft-privileges.md): A guild master (council offices 0x1e to 0x21) has three privileges of rising strength. Each has an eligibility check that the menus and the AI call first, and an execution function that marks the privilege as used. This machine routes a request to the tier and shows the check result.
- [Historical rulers of slots 0x26 and 0x27](amt-historical-ruler-lifecycle.md): The two ruler slots (roles 0x26 and 0x27) are filled from a list of historical persons. When a slot is empty and the start year of the next entry is reached a ruler character is created. He is removed and killed when the end year of the current entry is reached. A ruler who dies earlier frees the slot at once.
- [Office application (Amtsbewerbung)](amt-office-application.md): A character applies for a city office. The client picks the open seat or seats of the role and sends an assign office command. The command check counts the applicant on the seat and stores the applied role in the character. The application ends with an appointment, a release or the daily synchronisation.
- [Office bytes and title bits of a character](amt-office-holder-flags.md): Office related fields of one character record: held city office, highest office reached, applied office, council office, and title bits. They are written by office commands, releases, the daily synchronisation and privileges, and read by salary, favour and election code.
- [Office command round trip](amt-office-command.md): Every change of an office holder goes through one command. The sender builds a 11 byte request for a slot, the command layer validates it and applies it on all machines, and callers that need the result poll the command status while stepping the command queue.
- [Office slot status](amt-office-slot-status.md): Status byte of one office slot (Amt). It tells whether the office is held, under a dismissal motion, vacant and open for applications, or vacant and closed. It changes when an office command is executed, when a character loses all offices, and in the daily synchronisation after the council session.
- [Office support privilege](amt-office-support-privilege.md): A privilege used once per character: the actor publicly backs one office holder. The relation between the actor and that holder rises by 100 and the relation with every other holder of the same office group drops by 20. AI characters apply it directly, the local player picks the target and confirms in a dialog.
- [Office swap between two holders](amt-office-swap.md): A third character makes two office holders of the same group and level exchange their seats. The request costs the initiator 6 of his action points. For the local player the caller waits for the command result.
- [Office table lifecycle (reset, populate, save, load)](amt-office-table-lifecycle.md): Lifecycle of the 42 entry office table (Aemter). It is reset to empty slots, filled once at game start or from a savegame, and written back on save. Each slot is 0x18 bytes: id, holder id, office role, applicant count, status, setter id.
- [Outside candidates for unwanted offices](amt-office-npc-candidate.md): Office side of the daily council event: when a low or middle city office is vacant and has at most one applicant, one or two outside candidates are spawned. Each is given a starting sum and applies for the office, so that elections do not run dry.
- [Round update of the council offices](amt-council-office-reconcile.md): Runs once per round from gm_RunRoundUpdate. It checks the seven council offices (roles 0x1c to 0x22): a holder who died, no longer carries the office or changed to a profession outside the range of the office is removed. Then the guild master offices and the richest citizen offices are filled again.
- [Start of a court trial (Prozess)](gs-court-trial-start.md): Turns an accusation into a trial request. It needs a court building, picks the judge, adds the holder of office 0x11 when neither party holds it, finds two further participants near the accuser and sends the trial message (type 0x2c) that starts the court cutscene.
- [Title offices 0x23 to 0x25: nominate, vacate, assign](amt-title-office-cycle.md): Cycle that awards one of the three title offices per year. In years not divisible by 4 one title is selected by year modulo 4. Up to four holders of the matching top city office are nominated, the current title holder is removed, and the ruler picks the nominee with the best score. The selected index is shared with all machines through a system message.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
