# Attribute packet builder

Generated from [`data/commands/cm-attribute-delta-packet.json`](../../data/commands/cm-attribute-delta-packet.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Client command pipeline](cm-client-command-pipeline.md)

Builds the payload of a CHANGE_ATTRIBUTE (0x16) or SET_ATTRIBUTE (0x17) command in a global buffer. Begin clears it, each append adds one field descriptor while the payload stays under 0x77 bytes, and a send call copies it into a packet.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-attribute-delta-packet)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 5 | `cm_AttributePacketData, cm_AttributePacketBytes` |

Reviewed: a second reader compared every transition with the code.

![Attribute packet builder](../../svg/commands/cm-attribute-delta-packet.svg)

```mermaid
stateDiagram-v2
    state "No packet started" as s0
    state "Collecting field descriptors" as s1
    state "Sent" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: begin
    s1 --> s1: append [(width == 1 || width == 2 || width == 4) && byt…]
    s1 --> s1: append
    s1 --> s2: send-set
    s1 --> s2: send-change
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No packet started |  | initial | No attribute change is being prepared. |  |
| Collecting field descriptors |  | normal | Game code lists the fields of one person, building or object that should change. Descriptor layout: width byte, count byte, 16 bit field offset, then count values of that width. |  |
| Sent |  | normal | The change request is on its way. It takes effect when the command comes back. The buffer keeps its contents until the next begin. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | begin |  | Collecting field descriptors | Game code starts describing changes to one record. | `bytes = 0`<br>`count = 0` | `gm_ResolveEntityById` | `cm_BeginPacketFieldDelta.c:20` |
| 1 | Collecting field descriptors | append | `(width == 1 \|\| width == 2 \|\| width == 4) && bytes + width * n + 4 < 0x77` | Collecting field descriptors | One more field is added to the list. | `bytes += width * n + 4`<br>`count++`<br>`err = 0` |  | `cm_AppendPacketFieldDelta.c:27` |
| 2 | Collecting field descriptors | append |  | Collecting field descriptors | The field does not fit into the packet or has an unsupported size. It is left out and the caller is told. Bad width (cm_AppendPacketFieldDelta.c:20) or payload would reach 0x77 bytes. | `err = 1` |  | `cm_AppendPacketFieldDelta.c:24` |
| 3 | Collecting field descriptors | send-set |  | Sent | The list is sent as 'set these fields to these values'. |  | `cm_EnqueueClientPacket` | `cm_SendSetAttribute.c:16` |
| 4 | Collecting field descriptors | send-change |  | Sent | The list is sent as 'add these amounts to these fields'. |  | `cm_EnqueueClientPacket` | `cm_RequestChangeAttribute.c:16` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `begin` | cm_BeginPacketFieldDelta(base, id) | Game code starts a list of field changes for one record. |
| `append` | append one field | Game code adds one field to the list. |
| `send-set` | cm_SendSetAttribute() | The list is sent as command 0x17, set values. |
| `send-change` | cm_RequestChangeAttribute() | The list is sent as command 0x16, add amounts. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `width` | input | int | 4 | 0..8 | Element size in bytes: 1, 2 or 4. |
| `n` | input | int | 1 | 0..255 | Element count. |
| `bytes` | internal | int | 0 |  | cm_AttributePacketBytes. |
| `count` | internal | int | 0 |  | cm_AttributePacketData.count, the number of descriptors. |
| `err` | output | int | 0 |  | Return value of the last append. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_BeginPacketFieldDelta` | C source | RELOC | GOLDTL `0x004c4510` | [`cm_BeginPacketFieldDelta.c`](../../../../src/Develop/DieGildeAddOn/command/cm_BeginPacketFieldDelta.c) |
| `cm_AppendPacketFieldDelta` | C source | RELOC | GOLDTL `0x004c4570` | [`cm_AppendPacketFieldDelta.c`](../../../../src/Develop/DieGildeAddOn/command/cm_AppendPacketFieldDelta.c) |
| `cm_AppendPacketFieldValue` | C source | RELOC | GOLDTL `0x004c4670` | [`cm_AppendPacketFieldValue.c`](../../../../src/Develop/DieGildeAddOn/command/cm_AppendPacketFieldValue.c) |
| `cm_AppendCommandSyncField` | C source | RELOC | GOLDTL `0x004c4700` | [`cm_AppendCommandSyncField.c`](../../../../src/Develop/DieGildeAddOn/command/cm_AppendCommandSyncField.c) |
| `cm_SendSetAttribute` | C source | RELOC | GOLDTL `0x004c53a0` | [`cm_SendSetAttribute.c`](../../../../src/Develop/DieGildeAddOn/command/cm_SendSetAttribute.c) |
| `cm_RequestChangeAttribute` | C source | RELOC | GOLDTL `0x004c5360` | [`cm_RequestChangeAttribute.c`](../../../../src/Develop/DieGildeAddOn/command/cm_RequestChangeAttribute.c) |

## Sub-machines

- [Desire packet builder](cm-desire-delta-packet.md): Second builder with its own buffer, used for CHANGE_DESIRE (0x18). Each entry is a one byte desire index and a four byte value, so an append costs 5 bytes under the same 0x77 limit.

## Notes

- Three append functions share the same size test and header. cm_AppendPacketFieldDelta stores current minus previous value, reading the previous value at cm_PacketDeltaBase + offset. cm_AppendPacketFieldValue and cm_AppendCommandSyncField store the given values.
- cm_BeginPacketFieldDelta only updates cm_PacketDeltaBase when the entity id resolves (cm_BeginPacketFieldDelta.c:24). With an unknown id the previous base stays in use.
- Nothing stops an append or a send without a begin. The states describe the intended call order.
