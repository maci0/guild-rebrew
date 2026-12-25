# Fragment chain completion and reassembly

Generated from [`data/commands/cm-fragment-reassembly.json`](../../data/commands/cm-fragment-reassembly.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Client command pipeline](cm-client-command-pipeline.md) / [Execute ready commands (client)](cm-exec-command.md)

Decides whether a queued command may run. A command that names a follow up tick must wait until every type 7 fragment of its chain is in the execute queue. The chain is then copied into cm_IncomingPacketData.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-fragment-reassembly)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 5 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Fragment chain completion and reassembly](../../svg/commands/cm-fragment-reassembly.svg)

```mermaid
stateDiagram-v2
    state "Queued, not yet checked" as s0
    state "Chain incomplete" as s1
    state "Complete, no chain" as s2
    state "Complete, chain present" as s3
    state "Ready for dispatch" as s4
    [*] --> s0
    s0 --> s2: check [type == 7 || next_tick == 0]
    s0 --> s1: check [present ＜ needed]
    s0 --> s3: check
    s0 --> s0: fragment
    s1 --> s1: fragment
    s1 --> s3: check [present ≥ needed]
    s1 --> s1: check
    s2 --> s4: reassemble
    s3 --> s4: reassemble
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Queued, not yet checked |  | initial | A command has arrived but it is not yet known whether its attachment is complete. |  |
| Chain incomplete |  | normal | Pieces of the attachment are still on their way. The command must wait so that it never runs with half of its data. The command stays in the queue and is tested again on the next pass. |  |
| Complete, no chain |  | normal | The command has no attachment and can run as it is. |  |
| Complete, chain present |  | normal | Every piece of the attachment has arrived. |  |
| Ready for dispatch |  | final | The command and its full attachment are available to the handler. With a chain, cm_ReassembledCommandLen holds the payload length and every used fragment has type 0 and a cleared link. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Queued, not yet checked | check | `type == 7 \|\| next_tick == 0` | Complete, no chain | Type 7 nodes report complete but cm_ExecCommand never runs them (cm_ExecCommand:62). | `ret = 1` |  | `cm_IsQueuedCommandComplete:8` |
| 1 | Queued, not yet checked | check | `present < needed` | Chain incomplete | First fragment missing, or a later link missing (cm_IsQueuedCommandComplete:32). | `ret = 0` |  | `cm_IsQueuedCommandComplete:19` |
| 2 | Queued, not yet checked | check |  | Complete, chain present | All pieces are already there on the first look. | `ret = 1` |  | `cm_IsQueuedCommandComplete:36` |
| 3 | Queued, not yet checked | fragment |  | Queued, not yet checked | Another piece of the attachment arrives from the network. | `present++` |  | `cm_EnqueueCommand:14` |
| 4 | Chain incomplete | fragment |  | Chain incomplete | Another piece arrives while the command is waiting. | `present++` |  | `cm_EnqueueCommand:14` |
| 5 | Chain incomplete | check | `present >= needed` | Complete, chain present | The last missing piece has arrived, so the command may run on this pass. | `ret = 1` |  | `cm_IsQueuedCommandComplete:36` |
| 6 | Chain incomplete | check |  | Chain incomplete | Still not all pieces. The command stays in the queue for the next step. | `ret = 0` |  | `cm_IsQueuedCommandComplete:19` |
| 7 | Complete, no chain | reassemble |  | Ready for dispatch | The command has no attachment, so it can run at once. Returns 0 when next_fragment_tick is 0. |  |  | `cm_ReassembleQueuedCommand:8` |
| 8 | Complete, chain present | reassemble |  | Ready for dispatch | Length from the first 2 bytes of the first fragment, 126 bytes from it, then 128 bytes per fragment until the length is covered. |  |  | `cm_ReassembleQueuedCommand:26` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `check` | cm_IsQueuedCommandComplete(cmd) | The queue walker asks whether the command has all its pieces. |
| `fragment` | a type 7 fragment is received | One piece of the attachment arrives from the network. |
| `reassemble` | cm_ReassembleQueuedCommand(cmd) | The queue walker joins the pieces before it calls the handler. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `type` | input | int | 17 | 0..255 | Packet type byte. |
| `next_tick` | input | int | 1 | 0.. | next_fragment_tick of the command. 0 means no payload chain. |
| `needed` | input | int | 3 | 1..8 | Fragments in the chain: 1 for the first 126 bytes, then one per 128. |
| `present` | internal | int | 0 |  | Fragments of the chain already in the execute queue. |
| `ret` | output | int | 0 |  | Return value of cm_IsQueuedCommandComplete. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_IsQueuedCommandComplete` | C source | RELOC | GOLDTL `0x004c41c0` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ReassembleQueuedCommand` | C source | RELOC | GOLDTL `0x004c4250` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_EnqueueCommand` | C source | RELOC | GOLDTL `0x004c49f0` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- Fragments are matched by sender connection slot and command tick, not by queue position.
