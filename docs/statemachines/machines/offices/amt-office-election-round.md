# Daily office election round

Generated from [`data/offices/amt-office-election-round.json`](../../data/offices/amt-office-election-round.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md)

Runs once per day from the game loop. It walks the six city office groups from 6 down to 1, drops dismissal motions whose parties are gone, and decides per group whether a human player is involved. Groups without humans are resolved at once by AI votes. If any group involves a human the function returns 1 and the caller starts the council session instead.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-office-election-round)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 6 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![Daily office election round](../../svg/offices/amt-office-election-round.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Scanning slots of the group" as s1
    state "Group result" as s2
    state "AI resolution" as s3
    state "Next group" as s4
    state "Done" as s5
    [*] --> s0
    s0 --> s1: start
    s1 --> s1: scan-slot [slot_status == 2 && setter_alive && holder_alive]
    s1 --> s1: scan-slot [slot_status == 2 && setter_alive]
    s1 --> s1: scan-slot [slot_status == 2]
    s1 --> s1: scan-slot [slot_status == 3 && pcount ＞ 0 && applicant_fou…]
    s1 --> s1: scan-slot [slot_status == 3 && pcount ＞ 0 && applicant_fou…]
    s1 --> s1: scan-slot
    s1 --> s2: end-group [(flags & 1) && human_holder]
    s1 --> s2: end-group
    s2 --> s4: [flags & 2]
    s2 --> s3: [(flags & 1) && result == 0]
    s2 --> s4
    s3 --> s4: resolved
    s4 --> s5: [group == 1]
    s4 --> s1
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No election round is running. |  |
| Scanning slots of the group |  | normal | The game looks for dismissals and vacant offices to decide in this group of city offices. amt_FindOfficeSlotsByKind(group, 6) returns copies of up to 6 slots. |  |
| Group result |  | choice | Decides whether the group needs the council session, an AI vote, or nothing. |  |
| AI resolution |  | normal | Only reached while result is still 0. | [AI resolution of one office group](amt-office-application-resolve.md) |
| Next group |  | choice | Moves to the next lower office group or ends the round. |  |
| Done |  | final | result 1: the caller queues the council session packet (type 0x61). result 0: the caller runs amt_SyncAllOfficeSlots. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | start |  | Scanning slots of the group | The daily election round begins with the highest office group. | `group = 6`<br>`flags = 0`<br>`result = 0`<br>`resolved_groups = 0` |  | `amt_ProcessOfficeElections:17` |
| 1 | Scanning slots of the group | scan-slot | `slot_status == 2 && setter_alive && holder_alive` | Scanning slots of the group | Someone wants an office holder dismissed, and both are alive, so the group has to vote. | `flags \|= 1` |  | `amt_ProcessOfficeElections:25` |
| 2 | Scanning slots of the group | scan-slot | `slot_status == 2 && setter_alive` | Scanning slots of the group | Holder dead or missing: status 4 command empties and closes the slot. The function waits for the command. |  | `amt_SendOfficeCommand` `cm_GetCommandStatus` `cm_StepCommandQueue` | `amt_ProcessOfficeElections:28` |
| 3 | Scanning slots of the group | scan-slot | `slot_status == 2` | Scanning slots of the group | The person who asked for the dismissal is dead or missing, so the motion is dropped and the holder stays. Sends a status 1 command with the holder. |  | `amt_SendOfficeCommand` `cm_GetCommandStatus` `cm_StepCommandQueue` | `amt_ProcessOfficeElections:34` |
| 4 | Scanning slots of the group | scan-slot | `slot_status == 3 && pcount > 0 && applicant_found && human_applicant` | Scanning slots of the group | A vacant office has a human applicant, so the players must attend the session for this group. | `flags \|= 3` |  | `amt_ProcessOfficeElections:44` |
| 5 | Scanning slots of the group | scan-slot | `slot_status == 3 && pcount > 0 && applicant_found` | Scanning slots of the group | A vacant office has only AI applicants and can be decided without the players. | `flags \|= 1` |  | `amt_ProcessOfficeElections:44` |
| 6 | Scanning slots of the group | scan-slot |  | Scanning slots of the group | Held, closed or empty of applicants: nothing to do. |  |  | `amt_ProcessOfficeElections:40` |
| 7 | Scanning slots of the group | end-group | `(flags & 1) && human_holder` | Group result | Something is to be decided and a human holder of the group can vote. | `flags \|= 2` |  | `amt_ProcessOfficeElections:54` |
| 8 | Scanning slots of the group | end-group |  | Group result | No human can vote in this group, so its decisions stay with the AI. |  |  | `amt_ProcessOfficeElections:63` |
| 9 | Group result | automatic | `flags & 2` | Next group | A human player applies or votes in this group: the council session must be played. | `result = 1` |  | `amt_ProcessOfficeElections:64` |
| 10 | Group result | automatic | `(flags & 1) && result == 0` | AI resolution | Only AI characters are involved and no session is needed so far: the group is decided at once. | `resolved_groups++` | `amt_ResolveOfficeApplications` | `amt_ProcessOfficeElections:67` |
| 11 | Group result | automatic |  | Next group | Nothing to decide, or a higher group already needs a session: the group is left for the session. |  |  | `amt_ProcessOfficeElections:66` |
| 12 | AI resolution | resolved |  | Next group | The group's seats were decided by AI votes and the round goes on. |  |  | `amt_ProcessOfficeElections:67` |
| 13 | Next group | automatic | `group == 1` | Done | All six groups were handled. The caller either starts the council session or runs the daily clean-up. | `group = 0`<br>returns `result` |  | `amt_ProcessOfficeElections:70` |
| 14 | Next group | automatic |  | Scanning slots of the group | The round continues with the next lower office group. | `group--`<br>`flags = 0` |  | `amt_ProcessOfficeElections:17` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `start` | amt_ProcessOfficeElections() | Called from main_RunGameLoop when the game is not a network client or the host flag is set, and from d2_SendTutorialTownMsgA0. |
| `scan-slot` | Scan one slot of the group | The next office of the group is inspected for a motion or applicants. |
| `end-group` | All slots of the group scanned | All offices of the group were inspected and the group is judged. |
| `resolved` | amt_ResolveOfficeApplications() returned | The AI votes for the group are finished and their commands were executed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `group` | internal | int | 6 | 0..6 | Office group being processed (order[i]). |
| `flags` | internal | int | 0 |  | Bit 1: the group has something to decide. Bit 2: a human player is involved. |
| `slot_status` | input | int | 3 | 0..4 | Status of the slot being scanned. |
| `setter_alive` | input | bool | 1 |  | Status 2: setter record exists and its byte +8 is nonzero. |
| `holder_alive` | input | bool | 1 |  | Status 2: holder record exists and its byte +8 is nonzero. |
| `pcount` | input | int | 1 | 0..4 | Status 3: applicant count of the slot. |
| `applicant_found` | input | bool | 1 |  | Status 3: some character has the role in +0x168. |
| `human_applicant` | input | bool | 0 |  | Status 3: an applicant has type 6 or 7 and byte +0x1b1 is 0. |
| `human_holder` | input | bool | 0 |  | A holder in the group has type 6 or 7 and byte +0x1b1 is 0. |
| `result` | output | int | 0 |  | Return value. 1 means a council session with human players is needed. |
| `resolved_groups` | output | int | 0 |  | Number of groups handed to amt_ResolveOfficeApplications. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `amt_ProcessOfficeElections` | C source | RELOC | GOLDTL `0x004e9ee0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_GetOfficeGroupHumanFlags` | native disassembly | RELOC | GOLDTL `0x004ea130` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_IsCandidateInOffice` | C source | RELOC | GOLDTL `0x004ea2b0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |

## Sub-machines

- [AI resolution of one office group](amt-office-application-resolve.md): Resolves all open decisions of one office group without a council session. Pass 1 votes on every dismissal motion, pass 2 fills every vacant seat that has applicants. Each decision sends an office command and waits for it.

## Notes

- Groups are processed in the fixed order 6, 5, 4, 3, 2, 1. Once one group needs a session, lower groups are no longer resolved by AI in this call, even if no human is involved in them.
- The applicant scan walks the character table from its type byte (+2), so the tested byte is +0x168 (applied office) and the blocking byte is +0x1b1. Byte +0x1b1 is the block counter of a jailed or kidnapped character, changed by cm_SendBlockCharacter and applied by cm_ExModifyStamina (cm_ExModifyStamina:1; set by cut_ExecuteProzessPunishment:72-90 and he_RunEntfuehren:181). A nonzero value excludes the character from voting and from the human test.
- amt_GetOfficeGroupHumanFlags (GoldTL 0x004ea130, verified in the native code) computes the same two bits for one group and returns bit 2. It is stricter for motions: the setter must be alive with +0x1b1 zero, the holder alive, and the setter must hold a slot of the same group. cut_RunOfficeSessions uses it to skip groups without humans. The source also has a server-only twin amt_GetGroupVacancyFlags (amt_GetGroupVacancyFlags:1) without an address. Neither server.dll nor the German server.dll contains it: a byte search for the displacement 0x1b1 finds only cm_ExModifyStamina, ls_LoadEntities and srv_RecvGame (SERVER 0x10010030, 0x10013888, 0x100143bc), and 0x1af occurs only in ls_LoadGraveyardData. No transition here cites it.
- amt_IsCandidateInOffice(group, slot) applies that motion test to a single slot.
- amt_ProcessOfficeElections: GOLD 0x004e8160, GOLDDE 0x004e8160, GOLDTL 0x004e9ee0 and GOLDDETL 0x004d6330.
