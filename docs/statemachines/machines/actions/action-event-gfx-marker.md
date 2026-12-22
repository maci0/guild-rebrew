# Action info marker over a building (event_gfx_slot)

Generated from [`data/actions/action-event-gfx-marker.json`](../../data/actions/action-event-gfx-marker.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Controls the small animated icon shown in the town view over the object an action concerns (coin for a sale, hammer for repair or upgrade, spyglass for spying, exclamation mark for a notice). The timed dispatch pass creates the icon once per record when the building info option is on; a prune pass and the action handlers remove it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-event-gfx-marker)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 3 | 7 | `((HE_ACTION_RECORD*) action)->event_gfx_slot` |

Reviewed: a second reader compared every transition with the code.

![Action info marker over a building (event_gfx_slot)](../../svg/actions/action-event-gfx-marker.svg)

```mermaid
stateDiagram-v2
    state "No icon" as s0
    state "Icon shown" as s1
    state "Icon removed, pointer kept" as s2
    [*] --> s0
    s0 --> s1: due-pass [show_info && kind_has_icon && target_ok && mark…]
    s0 --> s0: due-pass
    s1 --> s2: prune [!show_info]
    s1 --> s0: prune [!record_alive]
    s1 --> s1: prune
    s1 --> s0: handler-release
    s2 --> s0: handler-release
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No icon | `0` | initial | The record has no marker. This is the state after creation and after a handler released the icon. |  |
| Icon shown |  | normal | An animated icon floats over the action's target object in the town scene and the record points at its marker entry. |  |
| Icon removed, pointer kept |  | normal | The prune pass destroyed the icon because the option was switched off, but the record still points at the marker entry, so no new icon is created until a handler clears the field. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No icon | due-pass | `show_info && kind_has_icon && target_ok && marker_free` | Icon shown | The player has building info switched on and this action has something to point at, so an icon is attached: coin (he_muenze) for a building offered for sale 0x1b, golden hammer for repair 0x1c, saw and hammer for 0x1e, plus and hammer for extensions 0x1f and 2, spyglass for the local player's own building spying 0x40, blows icon for a beating 0x1a, exclamation mark at the notice board (SCHWARZES_BRETT) for a pamphlet 0x35 against the local player, at the stage (TRIBUENE) for a bard performance 0x6b in state 2 while the local player's flag 0x20000 is clear, and at the workshop for a production 4 with field +0xc8 set. |  | `gm_SearchTable67` `he_CreateGfxInfo` `he_CreateAnimatedEntityMarker` | `he_CreateEventGfxInfo.c:43` |
| 1 | No icon | due-pass |  | No icon | No icon is created: the option is off, the kind has no icon, the target is not visible to this player, or all 64 marker entries are used. |  |  | `he_CreateEventGfxInfo.c:40` |
| 2 | Icon shown | prune | `!show_info` | Icon removed, pointer kept | The player switched building info off. The icon object is destroyed and the remaining icons over that building are rearranged. |  | `d3_FreeEventGfxSlot` `he_ArrangeEntityMarkers` `d3_DestroyObject` | `d3_PruneEventGfxSlots.c:19` |
| 3 | Icon shown | prune | `!record_alive` | No icon | The action record was freed or reused (its serial no longer matches), so its orphaned icon is removed. The freed record is zeroed, which also clears the field. |  | `d3_FreeEventGfxSlot` | `d3_PruneEventGfxSlots.c:19` |
| 4 | Icon shown | prune |  | Icon shown | The record is still the same and the option is on: the icon stays. |  |  | `d3_PruneEventGfxSlots.c:18` |
| 5 | Icon shown | handler-release |  | No icon | The action itself takes the icon away, for example the bard event once the local player has seen the performance or when it ends. |  | `d3_FreeEventGfxSlot` | `he_RunBardeEvent.c:122` |
| 6 | Icon removed, pointer kept | handler-release |  | No icon | A handler clears the leftover pointer. d3_FreeEventGfxSlot resets the entry again; if the option was switched back on and another record has taken that entry meanwhile, this call removes the other record's icon. |  | `d3_FreeEventGfxSlot` | `he_RunBardeEvent.c:144` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `due-pass` | he_RunDueActions() visits the record | Every timed pass calls he_CreateEventGfxInfo for each live record without flags 8 or 0x10, before the due test. |
| `prune` | d3_PruneEventGfxSlots() | First step of every timed pass: drop markers whose record changed or when the option is off. |
| `handler-release` | handler frees the marker | An action handler calls d3_FreeEventGfxSlot and clears the record field, for example when the action finishes. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `show_info` | input | bool | 1 |  | io_OptShowGebInfo: the player's option to show building info icons. |
| `kind_has_icon` | input | bool | 1 |  | The action kind is one of 2, 4, 0x1a, 0x1b, 0x1c, 0x1e, 0x1f, 0x35, 0x40, 0x6b. |
| `target_ok` | input | bool | 1 |  | The kind's own condition holds: the building or scene object was found (for 0x1c, 0x1e, 0x1f, 2, 0x40, 0x1a and 4 also with a scene object); for 4 and 0x40 the action's house is the local player, for 0x35 the target person is the local player; 0x35 and 0x6b also need scene context 0, and 0x6b needs action_state 2 and flag 0x20000 of the local player's entity record clear. |
| `marker_free` | input | bool | 1 |  | One of the 0x40 entries of he_EntityMarkerSlots is unused and the parent scene object exists. |
| `record_alive` | input | bool | 1 |  | The record the marker points at still has the serial stored in the marker. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_CreateEventGfxInfo` | C source | RELOC | GOLDTL `0x00546850` | [`he_CreateEventGfxInfo.c`](../../../../src/Develop/DieGildeAddOn/game/he_CreateEventGfxInfo.c) |
| `he_CreateGfxInfo` | C source | RELOC | GOLDTL `0x00546720` | [`he_CreateGfxInfo.c`](../../../../src/Develop/DieGildeAddOn/game/he_CreateGfxInfo.c) |
| `d3_PruneEventGfxSlots` | C source | RELOC | GOLDTL `0x00546b40` | [`d3_PruneEventGfxSlots.c`](../../../../src/Develop/Units/d3/d3_PruneEventGfxSlots.c) |
| `d3_FreeEventGfxSlot` | C source | RELOC | GOLDTL `0x005467e0` | [`d3_FreeEventGfxSlot.c`](../../../../src/Develop/Units/d3/d3_FreeEventGfxSlot.c) |
| `he_RunDueActions` | C source | RELOC | GOLDTL `0x00546d10` | [`he_RunDueActions.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunDueActions.c) |
| `he_RunBardeEvent` | C source | RELOC | GOLDTL `0x00555d30` | [`he_RunBardeEvent.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunBardeEvent.c) |

## Notes

- he_RunBardeEvent is cited as one example of a handler that releases the marker; other handlers do the same with d3_FreeEventGfxSlot.
- The 'stale' state follows from the code: d3_FreeEventGfxSlot (also called from d3_PruneEventGfxSlots 0x00546b40 and d3_ReleaseSceneSlotById) resets the marker entry but never the record, and he_CreateEventGfxInfo.c:40 returns while event_gfx_slot is nonzero. Only he_RunBardeEvent.c:120-123/143-145 and he_RunProduktion.c:381-383 read the field, and only to free it and zero it, so no handler depends on the stale pointer. A record of any other kind left stale gets no new icon until it is freed.
- Marker entry layout (16 bytes): +0 record serial, +4 record pointer, +8 parent object, +0xc icon object.
