# Start movement request (packet 0x35)

Generated from [`data/characters/ch-start-movement-request.json`](../../data/characters/ch-start-movement-request.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md)

ch_StartMovement builds the client packet 0x35 that asks the server to move an entity. For mode 0 without a target it first resolves the target from the destination record and falls back to mode 1 when nothing is found.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-start-movement-request)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| protocol | 3 (Component) | 4 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Start movement request (packet 0x35)](../../svg/characters/ch-start-movement-request.svg)

```mermaid
stateDiagram-v2
    state "No request" as s0
    state "Rejected locally" as s1
    state "Resolve target" as s2
    state "Packet 0x35 queued" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: request [entity_dead]
    any_state --> s2: request [mode == 0 && target == -1]
    any_state --> s3: request
    s2 --> s3: [record_found && query_found]
    s2 --> s3
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No request |  | initial | No move order is being sent. |  |
| Rejected locally |  | normal | The order was dropped on the client and nothing was sent. |  |
| Resolve target |  | choice | The client looks up the concrete target that belongs to the destination. |  |
| Packet 0x35 queued |  | normal | The move order is on its way to the server. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | request | `entity_dead` | Rejected locally | The person's entity record has byte +8 cleared, so the order is dropped and nothing is sent. The meaning of that byte is not verified. A person without any record is not rejected here. | `ret = -1` | `gm_LookupEntityRecordById` | `ch_StartMovement.c:64` |
| 1 | any state | request | `mode == 0 && target == -1` | Resolve target | The order names a destination without a target, so the target is looked up first. |  | `gm_LookupEntityRecordById` `gm_SearchTable67` | `ch_StartMovement.c:66` |
| 2 | any state | request |  | Packet 0x35 queued | The order is complete and is sent to the server as it is. | `out_mode = mode`<br>`out_target_set = target != -1`<br>`ret = 0` | `gm_LookupEntityRecordById` `cm_EnqueueClientPacket` | `ch_StartMovement.c:88` |
| 3 | Resolve target | automatic | `record_found && query_found` | Packet 0x35 queued | The person is sent to the exact object found at its destination. The target comes from gm_QueryEntities(record +0x5d, 1, 0, 0xfd) for records that pass gm_CheckEntityType, and from gm_SetupEntityQuery otherwise. | `out_mode = 0`<br>`out_target_set = 1`<br>`ret = 0` | `gm_CheckEntityType` `gm_QueryEntities` `gm_SetupEntityQuery` `cm_EnqueueClientPacket` | `ch_StartMovement.c:72` |
| 4 | Resolve target | automatic |  | Packet 0x35 queued | No target was found for the destination, so the order is sent in the plain move mode. | `out_mode = 1`<br>`out_target_set = 0`<br>`ret = 0` | `cm_EnqueueClientPacket` | `ch_StartMovement.c:84` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `request` | ch_StartMovement() | The player or the game logic orders a person to move somewhere. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `entity_dead` | input | bool | 0 |  | The entity record exists and its byte +8 is 0. |
| `mode` | input | int | 0 |  | Mode argument. |
| `target` | input | int | -1 |  | Target argument, -1 for none. |
| `record_found` | input | bool | 1 |  | gm_SearchTable67(key) returned a record. |
| `query_found` | input | bool | 1 |  | The entity query on that record returned a match. |
| `out_mode` | output | int | 0 |  | Mode byte of the packet. |
| `out_target_set` | output | bool | 0 |  | The packet carries a target other than -1. |
| `ret` | output | int | 0 |  | -1 when rejected, otherwise the result of cm_EnqueueClientPacket (shown as 0). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_StartMovement` | C source | RELOC | GOLDTL `0x004c5da0` | [`ch_StartMovement.c`](../../../../src/Develop/DieGildeAddOn/game/ch_StartMovement.c) |

## Notes

- Packet layout (0x99 bytes): type 0x35, who, key, target, mode, name[0x20], text[0x20].
- The name is copied up to its terminator with no length limit (ch_StartMovement.c:53), so a name of 0x20 bytes or more runs past name[] into the following packet bytes.
- The server side handling of packet 0x35 is outside this slice.
