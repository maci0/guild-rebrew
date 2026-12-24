# Apply office assignment

Generated from [`data/offices/amt-office-assignment-apply.json`](../../data/offices/amt-office-assignment-apply.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md) / [Office command round trip](amt-office-command.md)

Executes one office command. It first strips the office from the previous holder of the slot, then updates the new holder according to the class of the office (city office, council office, title), and finally writes holder, setter and status into the slot.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-office-assignment-apply)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 10 | 15 |  |

Reviewed: a second reader compared every transition with the code.

![Apply office assignment](../../svg/offices/amt-office-assignment-apply.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Resolve ids and slot" as s1
    state "Failed" as s2
    state "Previous holder" as s3
    state "Class of the office" as s4
    state "City office (roles 1 to 0x1b)" as s5
    state "Council office (roles 0x1c to 0x22)" as s6
    state "Title or ruler slot (roles 0x23 to 0x27)" as s7
    state "Write slot" as s8
    state "Done" as s9
    [*] --> s0
    s0 --> s1: execute
    s1 --> s2: [!ids_exist]
    s1 --> s2: [!slot_known]
    s1 --> s3
    s3 --> s4: [old_holder_other]
    s3 --> s4
    s4 --> s8: [!has_entity]
    s4 --> s5: [role ≤ 0x1b]
    s4 --> s6: [role ≤ 0x22]
    s4 --> s7
    s5 --> s8
    s6 --> s8
    s7 --> s8
    s8 --> s9: [has_setter && has_entity && local_player]
    s8 --> s9
    s2 --> [*]
    s9 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No office command is being executed. |  |
| Resolve ids and slot |  | choice | The characters and the office named in the request are looked up. |  |
| Failed |  | final | Returns 0, nothing changed. |  |
| Previous holder |  | choice | The character who held the office so far loses its marks before the new holder is entered. |  |
| Class of the office |  | choice | The office class decides which fields of the new holder are updated. |  |
| City office (roles 1 to 0x1b) |  | normal | Slots 0 to 29. Six groups: groups 1 to 3 have three ranks, groups 4 to 6 have three ranks of higher level. |  |
| Council office (roles 0x1c to 0x22) |  | normal | Slots 30 to 36, office group 7. Held in the separate byte +0x169. |  |
| Title or ruler slot (roles 0x23 to 0x27) |  | normal | Slots 37 to 41, office group 8. Stored as bits in +0x1cc. |  |
| Write slot |  | choice | Holder, challenger and status are written into the office and the player is told if needed. |  |
| Done |  | final | The office shows the new holder and status on this machine. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | execute |  | Resolve ids and slot | Execution of the office command starts by resolving its ids. |  |  | `amt_ApplyOfficeAssignment:16` |
| 1 | Resolve ids and slot | automatic | `!ids_exist` | Failed | A named character does not exist any more, so the command does nothing. | `ret = 0`<br>returns `0` |  | `amt_ApplyOfficeAssignment:19` |
| 2 | Resolve ids and slot | automatic | `!slot_known` | Failed | The office id does not exist, so the command does nothing. | `ret = 0`<br>returns `0` |  | `amt_ApplyOfficeAssignment:36` |
| 3 | Resolve ids and slot | automatic |  | Previous holder | All ids are valid. The previous holder of the office is handled next. |  |  | `amt_ApplyOfficeAssignment:38` |
| 4 | Previous holder | automatic | `old_holder_other` | Class of the office | Previous holder: if his city office byte equals the role it is set to 0, else if his council byte equals the role it is set to 0, else for roles 0x23, 0x24, 0x25 the title bit 0x200, 0x400 or 0x800 is cleared. |  |  | `amt_ApplyOfficeAssignment:39` |
| 5 | Previous holder | automatic |  | Class of the office | The office was empty or the same character keeps it, so nobody loses the office. |  |  | `amt_ApplyOfficeAssignment:57` |
| 6 | Class of the office | automatic | `!has_entity` | Write slot | No new holder: only the slot is written. |  |  | `amt_ApplyOfficeAssignment:57` |
| 7 | Class of the office | automatic | `role <= 0x1b` | City office (roles 1 to 0x1b) | The office is one of the 30 elected city offices. |  |  | `amt_ApplyOfficeAssignment:58` |
| 8 | Class of the office | automatic | `role <= 0x22` | Council office (roles 0x1c to 0x22) | The office is one of the 7 council seats given by wealth or guild rank. |  |  | `amt_ApplyOfficeAssignment:115` |
| 9 | Class of the office | automatic |  | Title or ruler slot (roles 0x23 to 0x27) | The office is a title granted by a ruler or a ruler slot. |  |  | `amt_ApplyOfficeAssignment:130` |
| 10 | City office (roles 1 to 0x1b) | automatic |  | Write slot | If the character already holds a city office, his old slot is emptied (holder -1, setter -1, status 4, count 0). The highest office byte +0x167 takes the role when its rank is not lower than the old one. +0x166 takes the role. +0x168 is cleared when it equals the role. Roles 0xf, 0x15 and 0x1b set bits 0x40, 0x80 and 0x100. For a role with two seats the other seat, if it has status 3 and a nonzero count, loses one applicant and closes (status 4) when its count reaches 0. | `set_bits = role == 0xf ? 0x40 : (role == 0x15 ? 0x80 : (role == 0x1b ? 0x100 : 0))` |  | `amt_ApplyOfficeAssignment:80` |
| 11 | Council office (roles 0x1c to 0x22) | automatic |  | Write slot | If the character holds a council office, every council slot with that role and his id loses its holder. +0x169 takes the new role. |  |  | `amt_ApplyOfficeAssignment:128` |
| 12 | Title or ruler slot (roles 0x23 to 0x27) | automatic |  | Write slot | Bits 0xe00 are cleared, then the bit of the new title is set. The matching nomination bit is cleared on every character. Roles 0x26 and 0x27 set no bit here. | `set_bits = role == 0x23 ? 0x200 : (role == 0x24 ? 0x400 : (role == 0x25 ? 0x800 : 0))`<br>`nomination_cleared = role == 0x23 ? 0x4000 : (role == 0x24 ? 0x8000 : (role == 0x25 ? 0x10000 : 0))` |  | `amt_ApplyOfficeAssignment:131` |
| 13 | Write slot | automatic | `has_setter && has_entity && local_player` | Done | Slot holder, setter and status are written. Status 3 also zeroes the applicant count. The local player is told when the request named a second character. | `ret = 1`<br>returns `1` | `he_NotifyOfficeAction` | `amt_ApplyOfficeAssignment:162` |
| 14 | Write slot | automatic |  | Done | The office is updated without a notification, for example when it is vacated or filled by the system. | `ret = 1`<br>returns `1` |  | `amt_ApplyOfficeAssignment:156` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `execute` | amt_ApplyOfficeAssignment(request) | An accepted office command is carried out. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `ids_exist` | input | bool | 1 |  | Both ids in the request are -1 or resolve to a record. |
| `slot_known` | input | bool | 1 |  | The office id in the request exists among the 42 offices. |
| `has_entity` | input | bool | 1 |  | The request names a new holder. |
| `has_setter` | input | bool | 0 |  | The request names a second character. |
| `old_holder_other` | input | bool | 0 |  | The slot has a holder record whose id differs from the new holder. |
| `role` | input | int | 1 | 1..39 | Office role of the slot (mamt, +0x08). |
| `prev_office` | input | int | 0 | 0..27 | City office the new holder held before (+0x166). |
| `rank_not_lower` | input | bool | 1 |  | Rank of the new role is greater than or equal to the rank of the previous office. |
| `twin_role` | input | bool | 0 |  | Template field +0x10 of the role is nonzero: the role has two seats (roles 1, 4 and 7). |
| `status_byte` | input | int | 1 | 1..4 | Request byte 5. |
| `local_player` | input | bool | 0 |  | The new holder is the local player character. |
| `set_bits` | output | int | 0 |  | Bits set in the holder flags at +0x1cc. |
| `nomination_cleared` | output | int | 0 |  | Nomination bit cleared on all 768 characters. |
| `ret` | output | int | 0 |  | 1 when the office was changed, 0 when the request was dropped. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `amt_ApplyOfficeAssignment` | C source | RELOC | GOLDTL `0x004e8360` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_ApplyOfficeAssignment` | C source | RELOC | SERVER `0x1000b4d0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |

## Notes

- The server body (SERVER 0x1000b4d0, SERVER.amt_ApplyOfficeAssignment:1) performs the same updates and never calls he_NotifyOfficeAction.
- The old holder is found through the slot before the new holder is written. If the old holder's id equals the first id of the request, nothing is stripped.
- The emptied old city slot gets status 4, not 3, so it does not accept applications until the next daily synchronisation.
- Ruler flags 0x1000 and 0x2000 are set by amt_InitRulerEntity, not here.
