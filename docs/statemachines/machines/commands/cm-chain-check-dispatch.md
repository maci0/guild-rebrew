# Group check handler dispatch

Generated from [`data/commands/cm-chain-check-dispatch.json`](../../data/commands/cm-chain-check-dispatch.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Client command pipeline](cm-client-command-pipeline.md) / [Command group hold and all-or-nothing check](cm-command-group-check.md)

Routes each member of a command group to its precondition check by command id. Ten ids have a real check, all others map to a no-op. cm_CheckCommandGroup calls the table once per member before any member runs.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-chain-check-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 12 | 33 |  |

Reviewed: a second reader compared every transition with the code.

![Group check handler dispatch](../../svg/commands/cm-chain-check-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "0x0f cmdt_MOVE_CREDITS" as s1
    state "0x11 cmdt_SELL_OBJEKT" as s2
    state "0x16 cmdt_CHANGE_ATTRIBUTE" as s3
    state "0x19 cmdt_CHANGE_BITS" as s4
    state "0x38 cmdt_SET_GEB_BESITZER" as s5
    state "0x44 cmdt_ASSIGN_OFFICE" as s6
    state "0x45 cmdt_EXECUTE_OFFICE" as s7
    state "0x53 cmdt_ELECTION_OR_TRADE" as s8
    state "0x54 cmdt_JOIN_LEAVE_ELECTION" as s9
    state "0x59 cmdt_CUTSCENE_READY" as s10
    state "No check for this id" as s11
    [*] --> s0
    s0 --> s1: check-server [cmd == 0x0f]
    s0 --> s1: check-client [cmd == 0x0f]
    s1 --> s0: return
    s0 --> s2: check-server [cmd == 0x11]
    s0 --> s2: check-client [cmd == 0x11]
    s2 --> s0: return
    s0 --> s3: check-server [cmd == 0x16]
    s0 --> s3: check-client [cmd == 0x16]
    s3 --> s0: return
    s0 --> s4: check-server [cmd == 0x19]
    s0 --> s4: check-client [cmd == 0x19]
    s4 --> s0: return
    s0 --> s5: check-server [cmd == 0x38]
    s0 --> s5: check-client [cmd == 0x38]
    s5 --> s0: return
    s0 --> s6: check-server [cmd == 0x44]
    s0 --> s6: check-client [cmd == 0x44]
    s6 --> s0: return
    s0 --> s7: check-server [cmd == 0x45]
    s0 --> s7: check-client [cmd == 0x45]
    s7 --> s0: return
    s0 --> s8: check-server [cmd == 0x53]
    s0 --> s8: check-client [cmd == 0x53]
    s8 --> s0: return
    s0 --> s9: check-server [cmd == 0x54]
    s0 --> s9: check-client [cmd == 0x54]
    s9 --> s0: return
    s0 --> s10: check-server [cmd == 0x59]
    s0 --> s10: check-client [cmd == 0x59]
    s10 --> s0: return
    s0 --> s11: check-server [!(cmd == 0x0f || cmd == 0x11 || cmd == 0x16 || …]
    s0 --> s11: check-client [!(cmd == 0x0f || cmd == 0x11 || cmd == 0x16 || …]
    s11 --> s0: return
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No group member is being checked. |  |
| 0x0f cmdt_MOVE_CREDITS | `0x0f` | normal | The payer must exist and have the money. Otherwise a batch that spends it (a purchase, a fee) is refused as a whole. Server check: cm_ChkMoveCredits. Client check: cm_ChkMoveCredits. A nonzero return rejects the group. |  |
| 0x11 cmdt_SELL_OBJEKT | `0x11` | normal | The seller must own the wares, the buyer must have storage room and the money. A trade can therefore not half happen. Server check: cm_ChkSellObjekt. Client check: cm_ChkClientSellObjekt. A nonzero return rejects the group. |  |
| 0x16 cmdt_CHANGE_ATTRIBUTE | `0x16` | normal | A person's id may not be changed, and a marriage link may only point at an existing, unmarried partner. Server check: cm_ChkChangeAttribute. Client check: cm_ValidateAttributeDelta. A nonzero return rejects the group. |  |
| 0x19 cmdt_CHANGE_BITS | `0x19` | normal | A person who already has a lover may not get the lover flag set again. Server check: cm_ChkChangeBits. Client check: cm_ChkChangeBits. A nonzero return rejects the group. |  |
| 0x38 cmdt_SET_GEB_BESITZER | `0x38` | normal | The building must exist and have flag mask 2 set in its byte +0x5a before it changes hands. The new owner is not checked. Server check: cm_ChkSetGebBesitzer. Client check: cm_ChkSetGebBesitzer. A nonzero return rejects the group. |  |
| 0x44 cmdt_ASSIGN_OFFICE | `0x44` | normal | The office validator (amt_) must accept the candidate before a character is put into an office. Server check: cm_ChkOfficeCandidate. Client check: cm_ValidateOfficeCandidateCmd. A nonzero return rejects the group. |  |
| 0x45 cmdt_EXECUTE_OFFICE | `0x45` | normal | The office validator (amt_) must accept the use of an office power. Server check: cm_ValidateGeneric. Client check: cm_ValidateGeneric. A nonzero return rejects the group. |  |
| 0x53 cmdt_ELECTION_OR_TRADE | `0x53` | normal | The slots of object 0x12c may only be cleared after more than a year, and a buy needs a matching slot. Server check: cm_ChkElectionOrTrade. Client check: cm_ChkClientElectionOrTrade. A nonzero return rejects the group. |  |
| 0x54 cmdt_JOIN_LEAVE_ELECTION | `0x54` | normal | A candidate can only join an election (object 0x12d) they are not yet in and that has a free slot of four, and only leave one they are in. The 'cler' action is allowed only when the election object exists and the building's slot owner is the city, empty or of type 0xf. Server check: cm_ChkJoinLeaveElection. Client check: cm_ChkJoinLeaveElection. A nonzero return rejects the group. |  |
| 0x59 cmdt_CUTSCENE_READY | `0x59` | normal | The cutscene id must not be -1, and none of the up to 16 characters in state 6 or 7 may already be reserved for a different cutscene. Server check: cm_ChkCutsceneReady. Client check: cm_ChkCutsceneReady. A nonzero return rejects the group. |  |
| No check for this id |  | normal | This command has no condition to check, so it never makes its group fail. The handler is cm_ChainNoop on the server and cm_ExNoop on the client; both return 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | check-server | `cmd == 0x0f` | 0x0f cmdt_MOVE_CREDITS | The server tests this member before anything in the group runs. The payer must exist and have the money. Otherwise a batch that spends it (a purchase, a fee) is refused as a whole. |  | `cm_ChkMoveCredits` | `SERVER.cm_CommandChainHandlerTable:17` |
| 1 | Idle | check-client | `cmd == 0x0f` | 0x0f cmdt_MOVE_CREDITS | Each client repeats the test when the group arrives, so all machines reach the same verdict. The payer must exist and have the money. Otherwise a batch that spends it (a purchase, a fee) is refused as a whole. |  | `cm_ChkMoveCredits` | `0x0068abc4` |
| 2 | 0x0f cmdt_MOVE_CREDITS | return |  | Idle | The verdict goes back to cm_CheckCommandGroup, which stops at the first refusal. |  |  | `cm_CheckCommandGroup:16` |
| 3 | Idle | check-server | `cmd == 0x11` | 0x11 cmdt_SELL_OBJEKT | The server tests this member before anything in the group runs. The seller must own the wares, the buyer must have storage room and the money. A trade can therefore not half happen. |  | `cm_ChkSellObjekt` | `SERVER.cm_CommandChainHandlerTable:19` |
| 4 | Idle | check-client | `cmd == 0x11` | 0x11 cmdt_SELL_OBJEKT | Each client repeats the test when the group arrives, so all machines reach the same verdict. The seller must own the wares, the buyer must have storage room and the money. A trade can therefore not half happen. |  | `cm_ChkClientSellObjekt` | `0x0068abcc` |
| 5 | 0x11 cmdt_SELL_OBJEKT | return |  | Idle | The verdict goes back to cm_CheckCommandGroup, which stops at the first refusal. |  |  | `cm_CheckCommandGroup:16` |
| 6 | Idle | check-server | `cmd == 0x16` | 0x16 cmdt_CHANGE_ATTRIBUTE | The server tests this member before anything in the group runs. A person's id may not be changed, and a marriage link may only point at an existing, unmarried partner. |  | `cm_ChkChangeAttribute` | `SERVER.cm_CommandChainHandlerTable:24` |
| 7 | Idle | check-client | `cmd == 0x16` | 0x16 cmdt_CHANGE_ATTRIBUTE | Each client repeats the test when the group arrives, so all machines reach the same verdict. A person's id may not be changed, and a marriage link may only point at an existing, unmarried partner. |  | `cm_ValidateAttributeDelta` | `0x0068abe0` |
| 8 | 0x16 cmdt_CHANGE_ATTRIBUTE | return |  | Idle | The verdict goes back to cm_CheckCommandGroup, which stops at the first refusal. |  |  | `cm_CheckCommandGroup:16` |
| 9 | Idle | check-server | `cmd == 0x19` | 0x19 cmdt_CHANGE_BITS | The server tests this member before anything in the group runs. A person who already has a lover may not get the lover flag set again. |  | `cm_ChkChangeBits` | `SERVER.cm_CommandChainHandlerTable:27` |
| 10 | Idle | check-client | `cmd == 0x19` | 0x19 cmdt_CHANGE_BITS | Each client repeats the test when the group arrives, so all machines reach the same verdict. A person who already has a lover may not get the lover flag set again. |  | `cm_ChkChangeBits` | `0x0068abec` |
| 11 | 0x19 cmdt_CHANGE_BITS | return |  | Idle | The verdict goes back to cm_CheckCommandGroup, which stops at the first refusal. |  |  | `cm_CheckCommandGroup:16` |
| 12 | Idle | check-server | `cmd == 0x38` | 0x38 cmdt_SET_GEB_BESITZER | The server tests this member before anything in the group runs. The building must exist and have flag mask 2 set in its byte +0x5a before it changes hands. The new owner is not checked. |  | `cm_ChkSetGebBesitzer` | `SERVER.cm_CommandChainHandlerTable:58` |
| 13 | Idle | check-client | `cmd == 0x38` | 0x38 cmdt_SET_GEB_BESITZER | Each client repeats the test when the group arrives, so all machines reach the same verdict. The building must exist and have flag mask 2 set in its byte +0x5a before it changes hands. The new owner is not checked. |  | `cm_ChkSetGebBesitzer` | `0x0068ac68` |
| 14 | 0x38 cmdt_SET_GEB_BESITZER | return |  | Idle | The verdict goes back to cm_CheckCommandGroup, which stops at the first refusal. |  |  | `cm_CheckCommandGroup:16` |
| 15 | Idle | check-server | `cmd == 0x44` | 0x44 cmdt_ASSIGN_OFFICE | The server tests this member before anything in the group runs. The office validator (amt_) must accept the candidate before a character is put into an office. |  | `cm_ChkOfficeCandidate` | `SERVER.cm_CommandChainHandlerTable:70` |
| 16 | Idle | check-client | `cmd == 0x44` | 0x44 cmdt_ASSIGN_OFFICE | Each client repeats the test when the group arrives, so all machines reach the same verdict. The office validator (amt_) must accept the candidate before a character is put into an office. |  | `cm_ValidateOfficeCandidateCmd` | `0x0068ac98` |
| 17 | 0x44 cmdt_ASSIGN_OFFICE | return |  | Idle | The verdict goes back to cm_CheckCommandGroup, which stops at the first refusal. |  |  | `cm_CheckCommandGroup:16` |
| 18 | Idle | check-server | `cmd == 0x45` | 0x45 cmdt_EXECUTE_OFFICE | The server tests this member before anything in the group runs. The office validator (amt_) must accept the use of an office power. |  | `cm_ValidateGeneric` | `SERVER.cm_CommandChainHandlerTable:71` |
| 19 | Idle | check-client | `cmd == 0x45` | 0x45 cmdt_EXECUTE_OFFICE | Each client repeats the test when the group arrives, so all machines reach the same verdict. The office validator (amt_) must accept the use of an office power. |  | `cm_ValidateGeneric` | `0x0068ac9c` |
| 20 | 0x45 cmdt_EXECUTE_OFFICE | return |  | Idle | The verdict goes back to cm_CheckCommandGroup, which stops at the first refusal. |  |  | `cm_CheckCommandGroup:16` |
| 21 | Idle | check-server | `cmd == 0x53` | 0x53 cmdt_ELECTION_OR_TRADE | The server tests this member before anything in the group runs. The slots of object 0x12c may only be cleared after more than a year, and a buy needs a matching slot. |  | `cm_ChkElectionOrTrade` | `SERVER.cm_CommandChainHandlerTable:85` |
| 22 | Idle | check-client | `cmd == 0x53` | 0x53 cmdt_ELECTION_OR_TRADE | Each client repeats the test when the group arrives, so all machines reach the same verdict. The slots of object 0x12c may only be cleared after more than a year, and a buy needs a matching slot. |  | `cm_ChkClientElectionOrTrade` | `0x0068acd4` |
| 23 | 0x53 cmdt_ELECTION_OR_TRADE | return |  | Idle | The verdict goes back to cm_CheckCommandGroup, which stops at the first refusal. |  |  | `cm_CheckCommandGroup:16` |
| 24 | Idle | check-server | `cmd == 0x54` | 0x54 cmdt_JOIN_LEAVE_ELECTION | The server tests this member before anything in the group runs. A candidate can only join an election (object 0x12d) they are not yet in and that has a free slot of four, and only leave one they are in. The 'cler' action is allowed only when the election object exists and the building's slot owner is the city, empty or of type 0xf. |  | `cm_ChkJoinLeaveElection` | `SERVER.cm_CommandChainHandlerTable:86` |
| 25 | Idle | check-client | `cmd == 0x54` | 0x54 cmdt_JOIN_LEAVE_ELECTION | Each client repeats the test when the group arrives, so all machines reach the same verdict. A candidate can only join an election (object 0x12d) they are not yet in and that has a free slot of four, and only leave one they are in. The 'cler' action is allowed only when the election object exists and the building's slot owner is the city, empty or of type 0xf. |  | `cm_ChkJoinLeaveElection` | `0x0068acd8` |
| 26 | 0x54 cmdt_JOIN_LEAVE_ELECTION | return |  | Idle | The verdict goes back to cm_CheckCommandGroup, which stops at the first refusal. |  |  | `cm_CheckCommandGroup:16` |
| 27 | Idle | check-server | `cmd == 0x59` | 0x59 cmdt_CUTSCENE_READY | The server tests this member before anything in the group runs. The cutscene id must not be -1, and none of the up to 16 characters in state 6 or 7 may already be reserved for a different cutscene. |  | `cm_ChkCutsceneReady` | `SERVER.cm_CommandChainHandlerTable:91` |
| 28 | Idle | check-client | `cmd == 0x59` | 0x59 cmdt_CUTSCENE_READY | Each client repeats the test when the group arrives, so all machines reach the same verdict. The cutscene id must not be -1, and none of the up to 16 characters in state 6 or 7 may already be reserved for a different cutscene. |  | `cm_ChkCutsceneReady` | `0x0068acec` |
| 29 | 0x59 cmdt_CUTSCENE_READY | return |  | Idle | The verdict goes back to cm_CheckCommandGroup, which stops at the first refusal. |  |  | `cm_CheckCommandGroup:16` |
| 30 | Idle | check-server | `!(cmd == 0x0f \|\| cmd == 0x11 \|\| cmd == 0x16 \|\| cmd == 0x19 \|\| cmd == 0x38 \|\| cmd == 0x44 \|\| cmd == 0x45 \|\| cmd == 0x53 \|\| cmd == 0x54 \|\| cmd == 0x59)` | No check for this id | This command type has no precondition the server tests in advance. It can never make a group fail. |  | `cm_ChainNoop` | `SERVER.cm_CommandChainHandlerTable:2` |
| 31 | Idle | check-client | `!(cmd == 0x0f \|\| cmd == 0x11 \|\| cmd == 0x16 \|\| cmd == 0x19 \|\| cmd == 0x38 \|\| cmd == 0x44 \|\| cmd == 0x45 \|\| cmd == 0x53 \|\| cmd == 0x54 \|\| cmd == 0x59)` | No check for this id | Same on the client: no advance test for this command type. |  | `cm_ExNoop` | `0x0068ab88` |
| 32 | No check for this id | return |  | Idle | The loop in cm_CheckCommandGroup moves on to the next member of the group. |  |  | `cm_CheckCommandGroup:16` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `check-server` | server check | The server tests a group member before the group may run. |
| `check-client` | client check | A client tests a group member when the group arrives. |
| `return` | check returns | The function has finished and control goes back to its caller. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cmd` | input | int | 15 | 0..105 | Command id of the group member. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_CheckCommandGroup` | C source | RELOC | GOLDTL `0x004c4d30` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_CommandChainHandlerTable` | C source | UNKNOWN | SERVER `0x1002c5a0` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `client group check table (data, 106 handler pointers)` | native disassembly | UNKNOWN | GOLDTL `0x0068ab88` |  |

## Sub-machines

- [Group check for CHANGE_ATTRIBUTE](cm-validate-attribute-delta.md): Precondition check for command 0x16 inside a group. Walks the same descriptor list as the handler and rejects writes to a Spieler record's id field and spouse links that point at a missing or already married partner.

## Notes

- The client table address 0x0068ab88 comes from the call at GOLDTL 0x004c4d4e inside cm_CheckCommandGroup. Its ten non-default slots are the same ids as the server table.
- cm_ChkOfficeCandidate (0x44) and cm_ValidateGeneric (0x45) return 1 when the amt_ validator returns 0.
