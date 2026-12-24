# Placeholder ids for records created in the same batch

Generated from [`data/commands/cm-last-created-id-slots.json`](../../data/commands/cm-last-created-id-slots.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Three remembered ids let a later command refer to a record that an earlier command just created. A packet field of -2, -3 or -4 is replaced by the last created Spieler, Gebaeude or Objekt id before the handler uses it. The server keeps the three ids per connection slot.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-last-created-id-slots)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 4 (Micro) | 2 | 5 | `srv_ConnectionSlots[slot] + 0x264200 / +0x264204 / +0x264208` |

Reviewed: a second reader compared every transition with the code.

![Placeholder ids for records created in the same batch](../../svg/commands/cm-last-created-id-slots.svg)

```mermaid
stateDiagram-v2
    state "Nothing created yet" as s0
    state "At least one id remembered" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: alloc-spieler
    any_state --> s1: alloc-gebaeude
    any_state --> s1: alloc-objekt
    s0 --> s0: resolve
    s1 --> s1: resolve
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Nothing created yet |  | initial | No record has been created through this connection yet. The placeholders have no useful value. |  |
| At least one id remembered |  | normal | A placeholder now stands for a record created earlier in the batch. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | alloc-spieler |  | At least one id remembered | A new person was created. Later commands can call it -2. Also SERVER.cm_ExAllocClientSpieler:40 (client Spieler) and SERVER.cm_ExAllocCharacter:57 (character). | `last_spieler = new_id` |  | `SERVER.cm_ExAllocSpieler:50` |
| 1 | any state | alloc-gebaeude |  | At least one id remembered | A new building or room was created. Later commands can call it -3. Also SERVER.cm_ExCreateGeb:24 (cm_ExCreateGeb). | `last_gebaeude = new_id` |  | `cm_ExAllocRaum:37` |
| 2 | any state | alloc-objekt |  | At least one id remembered | A new object was created. Later commands can call it -4. Also cm_ExSellObjekt:355 (object created at the destination by cm_ExSellObjekt), SERVER.cm_ExAllocThemaPredigt:25 (sermon topic object) and cm_ExAllocWarEvent:34 (war event object). | `last_objekt = new_id` |  | `cm_ExAllocObjekt:16` |
| 3 | Nothing created yet | resolve |  | Nothing created yet | A command refers to a record by placeholder before anything was created. It gets a stale value. | `resolved = field == -2 ? last_spieler : field == -3 ? last_gebaeude : field == -4 ? last_objekt : field` |  | `SERVER.cm_ResolveSpecialEntityId:6` |
| 4 | At least one id remembered | resolve |  | At least one id remembered | A command refers to 'the one just created' and gets the real id. Ordinary ids pass through. | `resolved = field == -2 ? last_spieler : field == -3 ? last_gebaeude : field == -4 ? last_objekt : field` |  | `SERVER.cm_ResolveSpecialEntityId:6` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `alloc-spieler` | a Spieler or character is allocated | A command of the batch creates a person. |
| `alloc-gebaeude` | a Gebaeude is allocated | A command of the batch creates a building or room. |
| `alloc-objekt` | an Objekt is allocated | A command of the batch creates an object. |
| `resolve` | a handler reads an id field | A later command names a record by id or placeholder. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `new_id` | input | int | 1000 |  | Id of the record an allocation just created. |
| `field` | input | int | -2 | -4.. | Packet field to resolve. |
| `last_spieler` | internal | int | 0 |  | Slot +0x264200 (client cm_LastEntityId). |
| `last_gebaeude` | internal | int | 0 |  | Slot +0x264204 (client cm_LastBuildingId). |
| `last_objekt` | internal | int | 0 |  | Slot +0x264208 (client cm_LastObjectId). |
| `resolved` | output | int | 0 |  | Value the handler works with. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ResolveSpecialEntityId` | C source | RELOC | SERVER `0x1000ca90` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ResolveSpecialEntityId` | C source | RELOC | GOLDTL `0x004c4dc0` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ExAllocSpieler` | C source | RELOC | SERVER `0x1000d460` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ExAllocRaum` | C source | EXACT | SERVER `0x1000d350` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |
| `cm_ExAllocObjekt` | C source | EXACT | SERVER `0x1000e750` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- The server indexes the slot by packet byte 3, the sender's connection slot (SERVER.cm_ResolveSpecialEntityId:7-14).
- The client twin uses three globals instead (cm_ResolveSpecialEntityId:1-13).
- cm_DistributeStartingWares relies on this: it sends the credit transfer for a new figure with target -2 right after the allocation request.
- The server slots are never cleared. Before the first allocation they hold whatever the slot memory holds, 0 after a connection reset. The client keeps its three globals in the saved command queue: ls_LoadCommandQueue sets cm_LastEntityId to 0 and then reads all three from the save (GOLDTL 0x00525563 to 0x0052559d).
