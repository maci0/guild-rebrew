# Office command round trip

Generated from [`data/offices/amt-office-command.json`](../../data/offices/amt-office-command.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md)

Every change of an office holder goes through one command. The sender builds a 11 byte request for a slot, the command layer validates it and applies it on all machines, and callers that need the result poll the command status while stepping the command queue.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-office-command)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 2 (Feature) | 8 | 10 |  |

Reviewed: a second reader compared every transition with the code.

![Office command round trip](../../svg/offices/amt-office-command.svg)

```mermaid
stateDiagram-v2
    state "No command" as s0
    state "Find slot by id" as s1
    state "Not sent" as s2
    state "Request queued" as s3
    state "Validation" as s4
    state "Apply assignment" as s5
    state "Applied" as s6
    state "Rejected" as s7
    [*] --> s0
    s0 --> s1: send
    s1 --> s2: [!slot_known]
    s1 --> s3
    s3 --> s4: validate
    s4 --> s5: [mode == 0xff]
    s4 --> s7: [slot_status != 1 || slot_has_setter]
    s4 --> s7: [!ids_exist]
    s4 --> s5
    s5 --> s7: execute [!ids_exist || !slot_known]
    s5 --> s6: execute
    s2 --> [*]
    s6 --> [*]
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No command |  | initial | No office change is in flight. |  |
| Find slot by id |  | choice | The sender checks that the office id exists before building the request. |  |
| Not sent |  | final | Returns -1. No slot has the id. |  |
| Request queued |  | normal | Request layout: byte 0 slot id, bytes 1 to 4 first character id or -1, byte 5 new status, byte 6 mode, bytes 7 to 10 second character id or -1. |  |
| Validation |  | choice | The request is tested against the current state of the office. |  |
| Apply assignment |  | normal | The office change is being carried out by amt_ApplyOfficeAssignment. | [Apply office assignment](amt-office-assignment-apply.md) |
| Applied |  | final | The office table now shows the new holder, challenger and status. The reply code is 1. |  |
| Rejected |  | final | The office stays as it was. The reply code is 2 and a waiting caller sees a failed command. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No command | send |  | Find slot by id | A caller starts an office change for one office id. |  |  | `amt_SendOfficeCommand:16` |
| 1 | Find slot by id | automatic | `!slot_known` | Not sent | The office id is unknown, so no command is sent and the caller gets -1. | `handle = -1`<br>returns `-1` |  | `amt_SendOfficeCommand:22` |
| 2 | Find slot by id | automatic |  | Request queued | The 11 byte request is handed to the command layer and the caller gets a handle to poll. | `handle = 1` | `cm_SendExecuteOffice` | `amt_SendOfficeCommand:29` |
| 3 | Request queued | validate |  | Validation | The command reaches its validation step. |  | `amt_ValidateOfficeRequest` | `amt_ValidateOfficeRequest:1` |
| 4 | Validation | automatic | `mode == 0xff` | Apply assignment | System commands are always valid. |  |  | `amt_ValidateOfficeRequest:5` |
| 5 | Validation | automatic | `slot_status != 1 \|\| slot_has_setter` | Rejected | A user command needs a held slot without a pending motion. | `reply = 2` |  | `amt_ValidateOfficeRequest:16` |
| 6 | Validation | automatic | `!ids_exist` | Rejected | A character named in the request no longer exists, so the change is refused. | `reply = 2` |  | `amt_ValidateOfficeRequest:22` |
| 7 | Validation | automatic |  | Apply assignment | A player's dismissal motion against a held, unchallenged office is accepted for execution. |  |  | `amt_ValidateOfficeRequest:28` |
| 8 | Apply assignment | execute | `!ids_exist \|\| !slot_known` | Rejected | The office or a person named in the command does not exist, so nobody gets or loses an office. amt_ApplyOfficeAssignment returned 0. | `reply = 2` | `amt_ApplyOfficeAssignment` | `cm_ClientExExecuteOffice:4` |
| 9 | Apply assignment | execute |  | Applied | The change was carried out and the sender is told that it succeeded. | `reply = 1` | `amt_ApplyOfficeAssignment` | `cm_ClientExExecuteOffice:4` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `send` | amt_SendOfficeCommand(id, a, b, status, mode) | Game code asks for a change of an office: appoint, challenge, vacate or close. |
| `validate` | Command validation | The command layer checks the request before it is executed on all machines. |
| `execute` | cm_ClientExExecuteOffice() | The accepted command runs and changes the office table. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `slot_known` | input | bool | 1 |  | A slot with the given id exists among the 42 slots. |
| `mode` | input | int | 255 |  | Request byte 6. 0xff marks a system command that skips validation. amt_AssignEntityOfficeDefault sends 1. |
| `slot_status` | input | int | 1 | 0..4 | Current status of the slot. |
| `slot_has_setter` | input | bool | 0 |  | A dismissal motion is already pending on the office (msetter is not -1). |
| `ids_exist` | input | bool | 1 |  | Both character ids in the request are -1 or resolve to a record. |
| `handle` | output | int | 0 |  | Return value of amt_SendOfficeCommand: -1 or the command handle (shown as 1). |
| `reply` | output | int | 0 |  | Reply code written by cm_ClientExExecuteOffice: 1 success, 2 failure. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `amt_SendOfficeCommand` | C source | RELOC | GOLDTL `0x004e8240` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_VacateOfficeSlot` | C source | RELOC | GOLDTL `0x004e81a0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_AssignEntityOfficeDefault` | C source | RELOC | GOLDTL `0x004e81c0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_AssignOfficeHolder` | C source | RELOC | GOLDTL `0x004e8210` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_ValidateOfficeRequest` | C source | RELOC | GOLDTL `0x004e82d0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_ValidateCommand` | C source | EXACT | SERVER `0x1000b440` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `cm_ClientExExecuteOffice` | C source | RELOC | GOLDTL `0x004cc450` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Sub-machines

- [Apply office assignment](amt-office-assignment-apply.md): Executes one office command. It first strips the office from the previous holder of the slot, then updates the new holder according to the class of the office (city office, council office, title), and finally writes holder, setter and status into the slot.

## Notes

- Wrappers: amt_VacateOfficeSlot(id) sends status 3 with mode 0xff. amt_AssignOfficeHolder(id, character, mode) sends status 1. amt_AssignEntityOfficeDefault(holder, challenger) looks up the holder's slot and sends status 2 with mode 1, which is the dismissal motion.
- Senders that need the result loop on cm_GetCommandStatus(handle) and call cm_StepCommandQueue until the status is nonzero. This pattern appears in amt_ResolveOfficeApplications, amt_ProcessOfficeElections, amt_SyncAllOfficeSlots, amt_UpdateAllOffices and amt_InitOfficeHolders.
- cm_ValidateGeneric (command/command.c:6402) is the client validation entry that calls amt_ValidateOfficeRequest. The server uses amt_ValidateCommand with the same tests (amt_ValidateCommand:1).
- In the validation the mode test comes first, so a system command is accepted even for an unknown slot id. The apply step then fails on the slot lookup.
