# Desire packet builder

Generated from [`data/commands/cm-desire-delta-packet.json`](../../data/commands/cm-desire-delta-packet.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Client command pipeline](cm-client-command-pipeline.md) / [Attribute packet builder](cm-attribute-delta-packet.md)

Second builder with its own buffer, used for CHANGE_DESIRE (0x18). Each entry is a one byte desire index and a four byte value, so an append costs 5 bytes under the same 0x77 limit.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-desire-delta-packet)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 3 | 4 | `cm_SecondaryPacketDelta, cm_SecondaryPacketBytes` |

Reviewed: a second reader compared every transition with the code.

![Desire packet builder](../../svg/commands/cm-desire-delta-packet.svg)

```mermaid
stateDiagram-v2
    state "No packet started" as s0
    state "Collecting desire entries" as s1
    state "Sent" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: begin
    s1 --> s1: append [bytes + 5 ＜ 0x77]
    s1 --> s1: append
    s1 --> s2: send
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No packet started |  | initial | No desire change is being prepared. |  |
| Collecting desire entries |  | normal | Game code lists which desires (needs) of one character go up or down. |  |
| Sent |  | normal | The request is on its way and takes effect when the command comes back. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | begin |  | Collecting desire entries | Game code starts describing desire changes for one character. | `bytes = 0`<br>`count = 0` |  | `cm_BeginSecondaryPacketDelta.c:20` |
| 1 | Collecting desire entries | append | `bytes + 5 < 0x77` | Collecting desire entries | One more desire and amount is added. | `bytes += 5`<br>`count++`<br>`err = 0` |  | `cm_AppendDesireDelta.c:15` |
| 2 | Collecting desire entries | append |  | Collecting desire entries | The packet is full. The entry is left out and the caller is told. | `err = 1` |  | `cm_AppendDesireDelta.c:12` |
| 3 | Collecting desire entries | send |  | Sent | The collected changes of the character's desires are sent as one command. |  | `cm_EnqueueClientPacket` | `cm_SendChangeDesire.c:18` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `begin` | cm_BeginSecondaryPacketDelta(entity) | Game code starts a list of desire changes for one character. |
| `append` | cm_AppendDesireDelta(kind, value) | Game code adds one desire and amount. |
| `send` | cm_SendChangeDesire() | The list is sent as command 0x18. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `bytes` | internal | int | 0 |  | cm_SecondaryPacketBytes. |
| `count` | internal | int | 0 |  | cm_SecondaryPacketDelta.count. |
| `err` | output | int | 0 |  | Return value of the last append. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_BeginSecondaryPacketDelta` | C source | RELOC | GOLDTL `0x004c47e0` | [`cm_BeginSecondaryPacketDelta.c`](../../../../src/Develop/DieGildeAddOn/command/cm_BeginSecondaryPacketDelta.c) |
| `cm_AppendDesireDelta` | C source | RELOC | GOLDTL `0x004c4820` | [`cm_AppendDesireDelta.c`](../../../../src/Develop/DieGildeAddOn/command/cm_AppendDesireDelta.c) |
| `cm_SendChangeDesire` | C source | RELOC | GOLDTL `0x004c53e0` | [`cm_SendChangeDesire.c`](../../../../src/Develop/DieGildeAddOn/command/cm_SendChangeDesire.c) |

## Notes

- The handler cm_ExChangeDesire adds each value to the float at entity + 0x90 + index * 12 and clamps the result to 0..1000 (command.c:5134-5140).
