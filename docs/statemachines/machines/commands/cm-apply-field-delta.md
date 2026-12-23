# Apply attribute descriptors

Generated from [`data/commands/cm-apply-field-delta.json`](../../data/commands/cm-apply-field-delta.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Handler loop of commands 0x16 and 0x17. Resolves the target record, then walks the descriptor list and switches on the element width. Command 0x16 adds each value to the field, command 0x17 overwrites the field.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-apply-field-delta)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 9 | 14 |  |

Reviewed: a second reader compared every transition with the code.

![Apply attribute descriptors](../../svg/commands/cm-apply-field-delta.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Resolve target" as s1
    state "Unknown id, returns 1" as s2
    state "Next descriptor" as s3
    state "Width 1∶ bytes" as s4
    state "Width 2∶ 16 bit values" as s5
    state "Width 4∶ 32 bit values" as s6
    state "Other width∶ nothing applied" as s7
    state "Done, status 1" as s8
    [*] --> s0
    s0 --> s1: exec
    s1 --> s2: [!found]
    s1 --> s3
    s3 --> s8: [i ≥ count]
    s3 --> s4: [width == 1]
    s3 --> s5: [width == 2]
    s3 --> s6: [width == 4]
    s3 --> s7
    s4 --> s3: next
    s5 --> s3: next
    s6 --> s3: next
    s7 --> s3: next
    s2 --> s0: next
    s8 --> s0: next
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No attribute command is being applied. |  |
| Resolve target |  | choice | Finds the person, building or object the command is about. Base record: the Gebaeude if the id is a building, else the Objekt, else the Spieler record. |  |
| Unknown id, returns 1 |  | normal | The record does not exist (any more). Nothing changes. |  |
| Next descriptor |  | choice | Takes the next field from the list. |  |
| Width 1: bytes | `1` | normal | A one byte field changes, for example a skill value. |  |
| Width 2: 16 bit values | `2` | normal | A two byte field changes. |  |
| Width 4: 32 bit values | `4` | normal | A four byte field changes, for example an id link or a money amount. |  |
| Other width: nothing applied |  | normal | A malformed entry. No case matches. The cursor is not advanced past the values, so later descriptors are misread. |  |
| Done, status 1 |  | normal | All listed fields have their new values. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | exec |  | Resolve target | An attribute command arrives. | `i = 0` | `cm_ResolveSpecialEntityId` `gm_ResolveEntityById` | `cm_ApplyFieldDeltaPacket.c:22` |
| 1 | Resolve target | automatic | `!found` | Unknown id, returns 1 | The person, building or object to change does not exist, so nothing is changed. The server logs "Invalid Id"; the client returns silently. | `ret = 1` | `LogMessageInternal` | `cm_ApplyFieldDeltaPacket.c:32` |
| 2 | Resolve target | automatic |  | Next descriptor | The target exists. Start with the first field. |  |  | `cm_ApplyFieldDeltaPacket.c:45` |
| 3 | Next descriptor | automatic | `i >= count` | Done, status 1 | Every listed field has its new value. | `ret = 0` |  | `cm_ApplyFieldDeltaPacket.c:76` |
| 4 | Next descriptor | automatic | `width == 1` | Width 1: bytes | The entry describes byte values. |  |  | `cm_ApplyFieldDeltaPacket.c:53` |
| 5 | Next descriptor | automatic | `width == 2` | Width 2: 16 bit values | The entry describes 16 bit values. |  |  | `cm_ApplyFieldDeltaPacket.c:60` |
| 6 | Next descriptor | automatic | `width == 4` | Width 4: 32 bit values | The entry describes 32 bit values. |  |  | `cm_ApplyFieldDeltaPacket.c:67` |
| 7 | Next descriptor | automatic |  | Other width: nothing applied | The entry has a size the handler does not know. |  |  | `cm_ApplyFieldDeltaPacket.c:52` |
| 8 | Width 1: bytes | next |  | Next descriptor | The byte values are applied. On to the next field. | `i++` |  | `cm_ApplyFieldDeltaPacket.c:46` |
| 9 | Width 2: 16 bit values | next |  | Next descriptor | The 16 bit values are applied. On to the next field. | `i++` |  | `cm_ApplyFieldDeltaPacket.c:46` |
| 10 | Width 4: 32 bit values | next |  | Next descriptor | The 32 bit values are applied. On to the next field. | `i++` |  | `cm_ApplyFieldDeltaPacket.c:46` |
| 11 | Other width: nothing applied | next |  | Next descriptor | The entry is skipped. Later entries are read from the wrong place. | `i++` |  | `cm_ApplyFieldDeltaPacket.c:46` |
| 12 | Unknown id, returns 1 | next |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ApplyFieldDeltaPacket.c:32` |
| 13 | Done, status 1 | next |  | Idle | The handler returns and the queue walker goes on to the next queued command. |  |  | `cm_ApplyFieldDeltaPacket.c:79` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `exec` | handler called | The command reaches the front of the execute queue and its handler is called. |
| `next` | descriptor applied | The current step is finished and the loop moves on. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `found` | input | bool | 1 |  | gm_ResolveEntityById succeeded. |
| `count` | input | int | 2 | 0..255 | Descriptor count, the unsigned byte at +0x14. |
| `width` | input | int | 1 | -128..127 | Width byte of the current descriptor. |
| `i` | internal | int | 0 |  | Descriptor index. |
| `ret` | output | int | 0 |  | Handler return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ApplyFieldDeltaPacket` | C source | RELOC | GOLDTL `0x004c8a30` | [`cm_ApplyFieldDeltaPacket.c`](../../../../src/Develop/DieGildeAddOn/command/cm_ApplyFieldDeltaPacket.c) |
| `cm_ExSetAttribute` | C source | RELOC | GOLDTL `0x004c8b10` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ExChangeAttribute` | C source | EXACT | SERVER `0x1000e7d0` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ExSetAttribute` | C source | RELOC | SERVER `0x1000e8d0` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- Line references follow the client handler of command 0x16. The other three functions have the same structure: cm_ExSetAttribute client at command.c:4958, server cm_ExChangeAttribute at command.c:4775 and server cm_ExSetAttribute at command.c:4870.
- The id is first passed through cm_ResolveSpecialEntityId (client) or gm_GetFieldByType (server), so -2, -3 and -4 refer to the record created earlier in the same batch.
- The value count of a descriptor is a signed byte compared as unsigned: a count of 0x80 or more becomes a loop of about four billion steps (cm_ApplyFieldDeltaPacket.c:48,54; command.c:4818,4824).
- The handler return value matters only on the server: 0 relays the packet to all players, 1 sends it back to the sender as type 0x02. The client ignores it; *done = 1 marks the request's status slot.
