# Privileg handler dispatch

Generated from [`data/game-rules/privilege-dispatch.json`](../../data/game-rules/privilege-dispatch.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Crimes, privileges and laws](map-game-rules-law.md)

Routes a Privileg (privilege of rank, office or title) request to one of 58 handlers by index. gm_CheckPrivilege validates the index and the entity, then calls gm_PrivilegeHandlers[index] and returns its result code.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/privilege-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 3 | 63 |  |

Reviewed: a second reader compared every transition with the code.

![Privileg handler dispatch](../../svg/game-rules/privilege-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Validate index and entity" as s1
    state "Handler runs" as s2
    [*] --> s0
    s0 --> s1: check
    s1 --> s0: [index ≥ 0x3a]
    s1 --> s0: [entity_null]
    s1 --> s0: [entity_kind ≥ 0xa]
    s1 --> s2: [index == 0]
    s1 --> s2: [index == 1]
    s1 --> s2: [index == 2]
    s1 --> s2: [index == 3]
    s1 --> s2: [index == 4]
    s1 --> s2: [index == 5]
    s1 --> s2: [index == 6]
    s1 --> s2: [index == 7]
    s1 --> s2: [index == 8]
    s1 --> s2: [index == 9]
    s1 --> s2: [index == 10]
    s1 --> s2: [index == 11]
    s1 --> s2: [index == 12]
    s1 --> s2: [index == 13]
    s1 --> s2: [index == 14]
    s1 --> s2: [index == 15]
    s1 --> s2: [index == 16]
    s1 --> s2: [index == 17]
    s1 --> s2: [index == 18]
    s1 --> s2: [index == 19]
    s1 --> s2: [index == 20]
    s1 --> s2: [index == 21]
    s1 --> s2: [index == 22]
    s1 --> s2: [index == 23]
    s1 --> s2: [index == 24]
    s1 --> s2: [index == 25]
    s1 --> s2: [index == 26]
    s1 --> s2: [index == 27]
    s1 --> s2: [index == 28]
    s1 --> s2: [index == 29]
    s1 --> s2: [index == 30]
    s1 --> s2: [index == 31]
    s1 --> s2: [index == 32]
    s1 --> s2: [index == 33]
    s1 --> s2: [index == 34]
    s1 --> s2: [index == 35]
    s1 --> s2: [index == 36]
    s1 --> s2: [index == 37]
    s1 --> s2: [index == 38]
    s1 --> s2: [index == 39]
    s1 --> s2: [index == 40]
    s1 --> s2: [index == 41]
    s1 --> s2: [index == 42]
    s1 --> s2: [index == 43]
    s1 --> s2: [index == 44]
    s1 --> s2: [index == 45]
    s1 --> s2: [index == 46]
    s1 --> s2: [index == 47]
    s1 --> s2: [index == 48]
    s1 --> s2: [index == 49]
    s1 --> s2: [index == 50]
    s1 --> s2: [index == 51]
    s1 --> s2: [index == 52]
    s1 --> s2: [index == 53]
    s1 --> s2: [index == 54]
    s1 --> s2: [index == 55]
    s1 --> s2: [index == 56]
    s1 --> s2: [index == 57]
    s2 --> s0: handler-returns
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No privilege request is being processed. |  |
| Validate index and entity |  | choice | Checks that the privilege number exists and that the entity is a person who can hold privileges. |  |
| Handler runs |  | normal | One of the 58 table entries runs. Most follow the request protocol in privilege-request. | [Privileg request protocol](privilege-request.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | check |  | Validate index and entity | The privilege menu, an AI routine or an office screen asks about one privilege of one person. |  |  | `gm_CheckPrivilege.c:9` |
| 1 | Validate index and entity | automatic | `index >= 0x3a` | Idle | The index is outside the 58 known privileges. Code 0x40 tells the caller the request itself was invalid. | `ret = 0x40` |  | `gm_CheckPrivilege.c:11` |
| 2 | Validate index and entity | automatic | `entity_null` | Idle | No person was passed. The request is rejected as invalid with code 0x40. | `ret = 0x40` |  | `gm_CheckPrivilege.c:14` |
| 3 | Validate index and entity | automatic | `entity_kind >= 0xa` | Idle | Entity kinds of 10 and above are not persons who can hold privileges, so the answer is 1, not available. | `ret = 1` |  | `gm_CheckPrivilege.c:17` |
| 4 | Validate index and entity | automatic | `index == 0` | Handler runs | Privilege 0 (table slot 0x00) is decided by gm_HandleCourtshipCommand. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleCourtshipCommand` | `0x00690478` |
| 5 | Validate index and entity | automatic | `index == 1` | Handler runs | Privilege 1 (table slot 0x01) is decided by gm_HandleRankBelow3Privilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleRankBelow3Privilege` | `0x0069047c` |
| 6 | Validate index and entity | automatic | `index == 2` | Handler runs | Privilege 2 (table slot 0x02) is decided by he_HandleMedicusRequest. It tests whether this person may use the privilege and may start its action. |  | `he_HandleMedicusRequest` | `0x00690480` |
| 7 | Validate index and entity | automatic | `index == 3` | Handler runs | Privilege 3 (table slot 0x03) is decided by he_HandleBeweiseSichtenRequest. It tests whether this person may use the privilege and may start its action. |  | `he_HandleBeweiseSichtenRequest` | `0x00690484` |
| 8 | Validate index and entity | automatic | `index == 4` | Handler runs | Privilege 4 (table slot 0x04) is decided by he_HandleErpressungRequest. It tests whether this person may use the privilege and may start its action. |  | `he_HandleErpressungRequest` | `0x00690488` |
| 9 | Validate index and entity | automatic | `index == 5` | Handler runs | Privilege 5 (table slot 0x05) is decided by gm_CheckPrivRank3Building. It tests whether this person may use the privilege and may start its action. |  | `gm_CheckPrivRank3Building` | `0x0069048c` |
| 10 | Validate index and entity | automatic | `index == 6` | Handler runs | Privilege 6 (table slot 0x06) is decided by gm_HandleChooseProfessionCommand. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleChooseProfessionCommand` | `0x00690490` |
| 11 | Validate index and entity | automatic | `index == 7` | Handler runs | Privilege 7 (table slot 0x07) is decided by gm_HandleIntimidationPrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleIntimidationPrivilege` | `0x00690494` |
| 12 | Validate index and entity | automatic | `index == 8` | Handler runs | Privilege 8 (table slot 0x08) is decided by gm_HandleDuelChallengeCommand. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleDuelChallengeCommand` | `0x00690498` |
| 13 | Validate index and entity | automatic | `index == 9` | Handler runs | Privilege 9 (table slot 0x09) is decided by gm_HandleResidence3Privilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleResidence3Privilege` | `0x0069049c` |
| 14 | Validate index and entity | automatic | `index == 10` | Handler runs | Privilege 10 (table slot 0x0a) is decided by gm_HandleSkill3Rank4Privilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleSkill3Rank4Privilege` | `0x006904a0` |
| 15 | Validate index and entity | automatic | `index == 11` | Handler runs | Privilege 11 (table slot 0x0b) is decided by gm_CheckPrivRank4Credit. It tests whether this person may use the privilege and may start its action. |  | `gm_CheckPrivRank4Credit` | `0x006904a4` |
| 16 | Validate index and entity | automatic | `index == 12` | Handler runs | Privilege 12 (table slot 0x0c) is decided by gm_HandleRank5DomizilPrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleRank5DomizilPrivilege` | `0x006904a8` |
| 17 | Validate index and entity | automatic | `index == 13` | Handler runs | Privilege 13 (table slot 0x0d) is decided by gm_HandleSkill3Rank5Privilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleSkill3Rank5Privilege` | `0x006904ac` |
| 18 | Validate index and entity | automatic | `index == 14` | Handler runs | Privilege 14 (table slot 0x0e) is decided by he_HandleDivorceRequest. It tests whether this person may use the privilege and may start its action. |  | `he_HandleDivorceRequest` | `0x006904b0` |
| 19 | Validate index and entity | automatic | `index == 15` | Handler runs | Privilege 15 (table slot 0x0f) is decided by gm_HandleLoanCapRank6Privilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleLoanCapRank6Privilege` | `0x006904b4` |
| 20 | Validate index and entity | automatic | `index == 16` | Handler runs | Privilege 16 (table slot 0x10) is decided by gm_CheckPrivRank6Courtship. It tests whether this person may use the privilege and may start its action. |  | `gm_CheckPrivRank6Courtship` | `0x006904b8` |
| 21 | Validate index and entity | automatic | `index == 17` | Handler runs | Privilege 17 (table slot 0x11) is decided by gm_HandleOfficeIncomePrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleOfficeIncomePrivilege` | `0x006904bc` |
| 22 | Validate index and entity | automatic | `index == 18` | Handler runs | Privilege 18 (table slot 0x12) is decided by gm_HandleAbsetzenPrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleAbsetzenPrivilege` | `0x006904c0` |
| 23 | Validate index and entity | automatic | `index == 19` | Handler runs | Privilege 19 (table slot 0x13) is decided by gm_HandlePrimaryLawPrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandlePrimaryLawPrivilege` | `0x006904c4` |
| 24 | Validate index and entity | automatic | `index == 20` | Handler runs | Privilege 20 (table slot 0x14) is decided by gm_HandleSecondaryLawPrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleSecondaryLawPrivilege` | `0x006904c8` |
| 25 | Validate index and entity | automatic | `index == 21` | Handler runs | Privilege 21 (table slot 0x15) is decided by gm_HandleOffice0x0bPrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleOffice0x0bPrivilege` | `0x006904cc` |
| 26 | Validate index and entity | automatic | `index == 22` | Handler runs | Privilege 22 (table slot 0x16) is decided by gm_HandleTrialImmunityPrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleTrialImmunityPrivilege` | `0x006904d0` |
| 27 | Validate index and entity | automatic | `index == 23` | Handler runs | Privilege 23 (table slot 0x17) is decided by gm_HandlePrivilegeSlot23. It tests whether this person may use the privilege and may start its action. |  | `gm_HandlePrivilegeSlot23` | `0x006904d4` |
| 28 | Validate index and entity | automatic | `index == 24` | Handler runs | Privilege 24 (table slot 0x18) is decided by gm_HandlePrivilege24. It tests whether this person may use the privilege and may start its action. |  | `gm_HandlePrivilege24` | `0x006904d8` |
| 29 | Validate index and entity | automatic | `index == 25` | Handler runs | Privilege 25 (table slot 0x19) is decided by gm_HandlePrivilege25. It tests whether this person may use the privilege and may start its action. |  | `gm_HandlePrivilege25` | `0x006904dc` |
| 30 | Validate index and entity | automatic | `index == 26` | Handler runs | Privilege 26 (table slot 0x1a) is decided by gm_HandleImperialRankPrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleImperialRankPrivilege` | `0x006904e0` |
| 31 | Validate index and entity | automatic | `index == 27` | Handler runs | Privilege 27 (table slot 0x1b) is decided by gm_HandleOfficeAppealPrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleOfficeAppealPrivilege` | `0x006904e4` |
| 32 | Validate index and entity | automatic | `index == 28` | Handler runs | Privilege 28 (table slot 0x1c) is decided by gm_HandleBecircenPrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleBecircenPrivilege` | `0x006904e8` |
| 33 | Validate index and entity | automatic | `index == 29` | Handler runs | Privilege 29 (table slot 0x1d) is decided by gm_HandleGegenspionagePrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleGegenspionagePrivilege` | `0x006904ec` |
| 34 | Validate index and entity | automatic | `index == 30` | Handler runs | Privilege 30 (table slot 0x1e) is decided by gm_HandleKerkermeisterPrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleKerkermeisterPrivilege` | `0x006904f0` |
| 35 | Validate index and entity | automatic | `index == 31` | Handler runs | Privilege 31 (table slot 0x1f) is decided by gm_HandleKerkermeisterSecondaryPrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleKerkermeisterSecondaryPrivilege` | `0x006904f4` |
| 36 | Validate index and entity | automatic | `index == 32` | Handler runs | Privilege 32 (table slot 0x20) is decided by gm_HandlePrivilegeSlot32. It tests whether this person may use the privilege and may start its action. |  | `gm_HandlePrivilegeSlot32` | `0x006904f8` |
| 37 | Validate index and entity | automatic | `index == 33` | Handler runs | Privilege 33 (table slot 0x21) is decided by gm_HandleUnterschlagungPrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleUnterschlagungPrivilege` | `0x006904fc` |
| 38 | Validate index and entity | automatic | `index == 34` | Handler runs | Privilege 34 (table slot 0x22) is decided by gm_HandleBaumeisterPrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleBaumeisterPrivilege` | `0x00690500` |
| 39 | Validate index and entity | automatic | `index == 35` | Handler runs | Privilege 35 (table slot 0x23) is decided by gm_HandleBuergermeisterPrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleBuergermeisterPrivilege` | `0x00690504` |
| 40 | Validate index and entity | automatic | `index == 36` | Handler runs | Privilege 36 (table slot 0x24) is decided by gm_HandleSeniorGegenspionagePrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleSeniorGegenspionagePrivilege` | `0x00690508` |
| 41 | Validate index and entity | automatic | `index == 37` | Handler runs | Privilege 37 (table slot 0x25) is decided by the client body filed as lb_ExPlayerRecordBroadcast (lobbycommands.c:379). It requires Amt 0x18 (of the holder, or of the target in modes 2 and 4), returns 9 when flag 0x200 of +0x1c8 is set, and in mode 3 or 4 opens d2_ShowIncitingHatredDialog. |  | `lb_ExPlayerRecordBroadcast` | `0x0069050c` |
| 42 | Validate index and entity | automatic | `index == 38` | Handler runs | Privilege 38 (table slot 0x26) is decided by gm_HandleSpionageDurationPrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleSpionageDurationPrivilege` | `0x00690510` |
| 43 | Validate index and entity | automatic | `index == 39` | Handler runs | Privilege 39 (table slot 0x27) is decided by gm_HandleDrainTargetApPrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleDrainTargetApPrivilege` | `0x00690514` |
| 44 | Validate index and entity | automatic | `index == 40` | Handler runs | Privilege 40 (table slot 0x28) is decided by gm_ObjExpelWorker. It tests whether this person may use the privilege and may start its action. |  | `gm_ObjExpelWorker` | `0x00690518` |
| 45 | Validate index and entity | automatic | `index == 41` | Handler runs | Privilege 41 (table slot 0x29) is decided by gm_DispatchBekehrenAction. It tests whether this person may use the privilege and may start its action. |  | `gm_DispatchBekehrenAction` | `0x0069051c` |
| 46 | Validate index and entity | automatic | `index == 42` | Handler runs | Privilege 42 (table slot 0x2a) is decided by gm_HandleFriedenStiftenPrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleFriedenStiftenPrivilege` | `0x00690520` |
| 47 | Validate index and entity | automatic | `index == 43` | Handler runs | Privilege 43 (table slot 0x2b) is decided by gm_HandleAbbittePrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleAbbittePrivilege` | `0x00690524` |
| 48 | Validate index and entity | automatic | `index == 44` | Handler runs | Privilege 44 (table slot 0x2c) is decided by gm_DispatchCourtTrialAction. It tests whether this person may use the privilege and may start its action. |  | `gm_DispatchCourtTrialAction` | `0x00690528` |
| 49 | Validate index and entity | automatic | `index == 45` | Handler runs | Privilege 45 (table slot 0x2d) is decided by gm_HandleWunderPrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleWunderPrivilege` | `0x0069052c` |
| 50 | Validate index and entity | automatic | `index == 46` | Handler runs | Privilege 46 (table slot 0x2e) is decided by gm_CheckPriv46Rank7. It tests whether this person may use the privilege and may start its action. |  | `gm_CheckPriv46Rank7` | `0x00690530` |
| 51 | Validate index and entity | automatic | `index == 47` | Handler runs | Privilege 47 (table slot 0x2f) is decided by gm_HandleRank8Privilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleRank8Privilege` | `0x00690534` |
| 52 | Validate index and entity | automatic | `index == 48` | Handler runs | Privilege 48 (table slot 0x30) is decided by gm_HandleRank9Privilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleRank9Privilege` | `0x00690538` |
| 53 | Validate index and entity | automatic | `index == 49` | Handler runs | Privilege 49 (table slot 0x31) is decided by gm_HandleOfficeSupportPrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleOfficeSupportPrivilege` | `0x0069053c` |
| 54 | Validate index and entity | automatic | `index == 50` | Handler runs | Privilege 50 (table slot 0x32) is decided by gm_DispatchVerhoerAction. It tests whether this person may use the privilege and may start its action. |  | `gm_DispatchVerhoerAction` | `0x00690540` |
| 55 | Validate index and entity | automatic | `index == 51` | Handler runs | Privilege 51 (table slot 0x33) is decided by gm_HandlePrivilege51. It tests whether this person may use the privilege and may start its action. |  | `gm_HandlePrivilege51` | `0x00690544` |
| 56 | Validate index and entity | automatic | `index == 52` | Handler runs | Privilege 52 (table slot 0x34) is decided by gm_HandlePrivilege52. It tests whether this person may use the privilege and may start its action. |  | `gm_HandlePrivilege52` | `0x00690548` |
| 57 | Validate index and entity | automatic | `index == 53` | Handler runs | Privilege 53 (table slot 0x35) is decided by gm_HandleVerhoerPrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleVerhoerPrivilege` | `0x0069054c` |
| 58 | Validate index and entity | automatic | `index == 54` | Handler runs | Privilege 54 (table slot 0x36) is decided by gm_HandleHighRolePrivilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleHighRolePrivilege` | `0x00690550` |
| 59 | Validate index and entity | automatic | `index == 55` | Handler runs | Privilege 55 (table slot 0x37) is decided by gm_HandleVerhoerMode2Privilege. It tests whether this person may use the privilege and may start its action. |  | `gm_HandleVerhoerMode2Privilege` | `0x00690554` |
| 60 | Validate index and entity | automatic | `index == 56` | Handler runs | Privilege 56 (table slot 0x38) is decided by gm_HandlePrivilegeSlot56. It tests whether this person may use the privilege and may start its action. |  | `gm_HandlePrivilegeSlot56` | `0x00690558` |
| 61 | Validate index and entity | automatic | `index == 57` | Handler runs | Privilege 57 (table slot 0x39) is decided by he_HandleExpelWorkersRequest. It tests whether this person may use the privilege and may start its action. |  | `he_HandleExpelWorkersRequest` | `0x0069055c` |
| 62 | Handler runs | handler-returns |  | Idle | The handler's answer goes back to the caller unchanged: available, not available, blocked, or available through a blackmailed person. | `ret = handler_ret` |  | `gm_CheckPrivilege.c:20` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `check` | gm_CheckPrivilege(index, entity, request) | A caller asks whether a person holds a privilege, or asks to use it. |
| `handler-returns` | handler returns | The selected handler finished. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `index` | input | int | 0 | 0..63 | Privilege index, first argument. |
| `entity_null` | input | bool | 0 |  | Second argument (entity record) is null. |
| `entity_kind` | input | int | 6 | 0..22 | Entity kind byte at +2. 6 is the local player. |
| `handler_ret` | input | int | 2 | 1 = not available, 2 = available, 9 = blocked, the person is being blackmailed, 10 = available by proxy | Result code of the handler: 1 not available, 2 available, 9 blocked because the person is being blackmailed, 10 available through a blackmailed person, plus action bits. |
| `ret` | output | int | 0 |  | Value returned by gm_CheckPrivilege. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_CheckPrivilege` | C source | RELOC | GOLDTL `0x004fa5b0` | [`gm_CheckPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_CheckPrivilege.c) |
| `gm_PrivilegeHandlers` | native disassembly | UNKNOWN | GOLDTL `0x00690478` | [`gm_CheckPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_CheckPrivilege.c) |

## Sub-machines

- [Information only privilege handler](privilege-info-handler.md): Shared behavior of 19 Privileg (privilege) handlers that grant a passive right and no action. They answer mode 1 with a menu label and mode 3 with a description box, and return whether the person holds the privilege.
- [Office privilege handler with per round use flag](privilege-action-handler.md): Flow of eight Privileg (privilege) handlers that start an office action: the two law proposals, Unterschlagung (embezzlement), change seats (named Gegenspionage, counter espionage, in the sources), Wunder (miracle), office support and two Verhoer (interrogation) variants. Modes 1 and 3 act for the office holder, modes 2 and 4 act through the proxy stored at request + 0x21c, a person the actor is blackmailing.
- [Privileg request protocol](privilege-request.md): Shared flow of a Privileg handler. The request mode selects a query or an execution, on the entity's own office or through the office of a person it is blackmailing. The handler returns 1 (not available), 2 (available), 9 (blocked, because the entity itself is being blackmailed) or 10 (available by proxy, the blackmailed person).
- [Verhoer (interrogation) action](verhoer-action.md): gm_HandleVerhoer lets an office holder order a Verhoer (interrogation) of another office holder. It costs 8 action points (entity value +0x194), sends an office command that removes the target from his office seat, and marks the privilege as used for this round (mask 0x40000 of +0x1cc).

## Notes

- The handler table was read from the GoldTL image at 0x00690478 (58 dword entries). The C file only declares it as char[].
- Slot 37 holds the client body filed under the name lb_ExPlayerRecordBroadcast (lobbycommands.c:379, GoldTL 0x004f9300 RELOC). Only the server build at the same position (lobbycommands.c:304, SERVER 0x10014af0) broadcasts a player record; the client body is a privilege handler for Amt 0x18 that opens d2_ShowIncitingHatredDialog and labels the privilege with text 0x1dce.
- The request argument starts with the mode: 1 query own privilege, 3 execute own privilege, 2 query through a blackmailed person, 4 execute through a blackmailed person.
- The handler state links to privilege-request. Two more children of this machine by another author, privilege-action-handler and privilege-info-handler, describe the remaining handler families.
