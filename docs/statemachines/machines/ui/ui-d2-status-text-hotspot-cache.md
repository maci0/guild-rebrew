# Interior hotspot status text slots

Generated from [`data/ui/ui-d2-status-text-hotspot-cache.json`](../../data/ui/ui-d2-status-text-hotspot-cache.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [Client program overview](../app/app-overview.md) / [Frame loop body (main_RunFrameLoop)](../app/app-frame-loop.md) / [Scene hover target and cursor (sv_UpdateSceneHover)](../app/app-sv-scene-hover.md)

d2_StatusTextObjectCache holds 32 slots of 0xc8 bytes, each binding a named 3D scene object of a building interior to a hover text and a cursor shape. RegisterStatusText fills a slot and makes the object pickable, sv_UpdateSceneHover shows the slot's text and cursor while the mouse is over the object, d2_DrawBuildingUpgradeLabels draws the text above it, and d2_ClearStatusTextSlots or d3_ClearSceneObjectCache empties all slots when an interior menu closes. The model follows one slot.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-status-text-hotspot-cache)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 5 | `d2_StatusTextObjectCache[i].obj` |

Reviewed: a second reader compared every transition with the code.

![Interior hotspot status text slots](../../svg/ui/ui-d2-status-text-hotspot-cache.svg)

```mermaid
stateDiagram-v2
    state "obj 0" as s0
    state "obj set" as s1
    [*] --> s0
    s1 --> s1: register [same_name]
    s0 --> s1: register [free_slot && found]
    s0 --> s0: register [!free_slot || !found]
    s1 --> s0: clear
    s1 --> s0: clear-cache
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| obj 0 | `0` | initial | The slot binds nothing. |  |
| obj set |  | normal | A scene object of the interior has a hover text and cursor. Hovering it shows the text; the text is also drawn as a label above the object while the object is visible. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | obj set | register | `same_name` | obj set | A name already registered is only made pickable again; its old text and cursor stay. | `pickable = 1` |  | `RegisterStatusText.c:39` |
| 1 | obj 0 | register | `free_slot && found` | obj set | The object is found in the scene, the text (up to 0x7f chars), name (up to 0x3f chars) and cursor are stored and the object becomes clickable. | `pickable = 1` | `d3_FindSceneObjectByName` | `RegisterStatusText.c:62` |
| 2 | obj 0 | register | `!free_slot \|\| !found` | obj 0 | With all 32 slots taken, or no object of that name in the scene, the call formats a debug message that is never shown and returns 0. |  |  | `RegisterStatusText.c:50` |
| 3 | obj set | clear |  | obj 0 | Leaving the interior makes the object inert again and frees the slot. | `pickable = 0` |  | `d2_ClearStatusTextSlots.c:30` |
| 4 | obj set | clear-cache |  | obj 0 | The slot is emptied together with the scene; the object's pick mask is not reset. |  |  | `d3_ClearSceneObjectCache.c:26` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `register` | RegisterStatusText(name, text, cursor) | An interior menu declares a clickable object with its hover text and cursor shape. |
| `clear` | d2_ClearStatusTextSlots() | The interior menu closes and every slot is emptied, with the pick mask reset. |
| `clear-cache` | d3_ClearSceneObjectCache() | The scene is unloaded; the slots are zeroed without touching the objects. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `same_name` | input | bool | 0 |  | The registered name equals the name stored in this slot. |
| `free_slot` | input | bool | 1 |  | One of the 32 slots is empty (obj 0). |
| `found` | input | bool | 1 |  | d3_FindSceneObjectByName(name, 2) finds the object in the current scene. |
| `pickable` | output | bool | 0 |  | The object's pick mask: 1 lets the mouse hover and click it, 0 makes it inert. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `RegisterStatusText` | C source | RELOC | GOLDTL `0x005338d0` | [`RegisterStatusText.c`](../../../../src/Develop/Units/d2.v1/RegisterStatusText.c) |
| `d2_ClearStatusTextSlots` | C source | RELOC | GOLDTL `0x005338a0` | [`d2_ClearStatusTextSlots.c`](../../../../src/Develop/Units/d2.v1/d2_ClearStatusTextSlots.c) |
| `d3_ClearSceneObjectCache` | C source | EXACT | GOLDTL `0x00533880` | [`d3_ClearSceneObjectCache.c`](../../../../src/Develop/Units/d3/d3_ClearSceneObjectCache.c) |
| `d2_DrawBuildingUpgradeLabels` | C source | RELOC | GOLDTL `0x00532900` | [`d2_DrawBuildingUpgradeLabels.c`](../../../../src/Develop/Units/d2.v1/d2_DrawBuildingUpgradeLabels.c) |

## Notes

- RegisterStatusText's local struct names the field at +0x44 arg and the one at +0x48 path. sv_UpdateSceneHover copies +0x48 into d2_HoverTextBuffer and +0x44 into d2_CursorStateId, so they are the hover text and the cursor shape.
- d2_DrawBuildingUpgradeLabels draws the slot text only when the object field +0x1cc is nonzero or +0x218 is zero and the object has a screen rectangle; the GOLD build also marks the text rectangle dirty. The meaning of those two object fields is not established.
- sv_UpdateSceneHover is SIZE_MISMATCH; its loop over the 32 slots was read from C only.
