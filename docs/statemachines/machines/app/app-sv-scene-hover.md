# Scene hover target and cursor (sv_UpdateSceneHover)

Generated from [`data/app/app-sv-scene-hover.json`](../../data/app/app-sv-scene-hover.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md) / [Frame loop body (main_RunFrameLoop)](app-frame-loop.md)

Each frame the object under the mouse in the 3D view is found and classified by its kind byte (+0x4b): 1 Objekt (item or fitting), 2 Gebaeude (building), 3 character. The result fills the hover pointers used by click handling, the tooltip text and the cursor shape (d2_CursorStateId).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-sv-scene-hover)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 5 | 14 |  |

Reviewed: a second reader compared every transition with the code.

![Scene hover target and cursor (sv_UpdateSceneHover)](../../svg/app/app-sv-scene-hover.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Nothing hovered" as s0
    state "Objekt hovered" as s1
    state "Gebaeude hovered" as s2
    state "Character hovered" as s3
    state "Other scene object hovered" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: frame [!cursor_busy && (!in_view || kind == 0)]
    any_state --> s1: frame [!cursor_busy && pick_on && kind == 1 && usable]
    any_state --> s1: frame [!cursor_busy && pick_on && kind == 1]
    any_state --> s2: frame [!cursor_busy && pick_on && kind == 2 && usable]
    any_state --> s2: frame [!cursor_busy && pick_on && kind == 2]
    any_state --> s3: frame [!cursor_busy && pick_on && kind == 3 && patrol_…]
    any_state --> s3: frame [!cursor_busy && pick_on && kind == 3]
    any_state --> s4: frame [!cursor_busy && pick_on && kind == 4 && is_door…]
    any_state --> s4: frame [!cursor_busy && pick_on && kind == 4]
    s0 --> s0: frame
    s1 --> s1: frame
    s2 --> s2: frame
    s3 --> s3: frame
    s4 --> s4: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Nothing hovered |  | initial | No scene object is under the mouse. Hover pointers, tooltip text and cursor are reset and a running hover highlight animation is stopped. |  |
| Objekt hovered | `1` | normal | An item or fitting is under the mouse. The tooltip shows its name. |  |
| Gebaeude hovered | `2` | normal | A building is under the mouse. The tooltip shows the building type and, if it has one, its own name in >...<. |  |
| Character hovered | `3` | normal | A person is under the mouse. The tooltip shows title and name. |  |
| Other scene object hovered |  | normal | A door, gate or named hotspot is under the mouse. Tooltip and cursor come from the door target or from the hotspot table at 0x7e46c0 (32 entries with their own text and cursor id). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | frame | `!cursor_busy && (!in_view \|\| kind == 0)` | Nothing hovered | The mouse left the scene or points at empty space, so the player sees the default cursor and no tooltip. | `cursor = 0` | `d3_FindSceneObjectAtScreenPoint` `d2_ClearAnimationSlot` | `0x0052fecd` |
| 1 | any state | frame | `!cursor_busy && pick_on && kind == 1 && usable` | Objekt hovered | The item can be entered or used by the player. The tooltip adds the hint text g_14a552c and the cursor changes to the use shape. | `cursor = 0x0b` | `gm_GetEntityUiFlags` | `0x00530193` |
| 2 | any state | frame | `!cursor_busy && pick_on && kind == 1` | Objekt hovered | An item the player can only look at or pick as a target; the cursor takes the item shape. | `cursor = 0x16` | `gm_GetEntityUiFlags` | `0x005301bd` |
| 3 | any state | frame | `!cursor_busy && pick_on && kind == 2 && usable` | Gebaeude hovered | The hovered building is the selected one and may be entered, so the cursor shows the enter shape. | `cursor = 0x0b` | `gm_GetEntityUiFlags` | `0x00530214` |
| 4 | any state | frame | `!cursor_busy && pick_on && kind == 2` | Gebaeude hovered | A building the player can select but not enter right now. | `cursor = 0` | `gm_GetEntityUiFlags` | `0x00530073` |
| 5 | any state | frame | `!cursor_busy && pick_on && kind == 3 && patrol_target` | Character hovered | A person of role 0x1c that the player may act on: the tooltip switches to text 0x414c and the cursor to shape 0x2e. Role 0x1c is the job Gatherer (text 0x229 in the game's text data), the apprentice job (prototype byte +0x230) of Graveyard, God's Acre and Churchyard in A_Geb.dat. | `cursor = 0x2e` | `gm_GetEntityUiFlags` `gm_FormatEntityTitleAndName` `io_FormatTextBuffer` | `0x00530047` |
| 6 | any state | frame | `!cursor_busy && pick_on && kind == 3` | Character hovered | A person the player can click to select or address. | `cursor = 0` | `gm_GetEntityUiFlags` `gm_FormatEntityTitleAndName` | `0x0052ffd2` |
| 7 | any state | frame | `!cursor_busy && pick_on && kind == 4 && is_door && usable` | Other scene object hovered | A door or gate the player may walk through; the tooltip names the building or room behind it. | `cursor = 0x0b` | `gm_QueryEntities` `gm_GetEntityUiFlags` | `0x005303d0` |
| 8 | any state | frame | `!cursor_busy && pick_on && kind == 4` | Other scene object hovered | A door the player may not use, or a hotspot that brings its own tooltip and cursor. | `cursor = 0` |  | `0x00530494` |
| 9 | Nothing hovered | frame |  | Nothing hovered | A fixed cursor is active or picking is off; the hover state is left as it is. |  |  | `0x0052fdfd` |
| 10 | Objekt hovered | frame |  | Objekt hovered | A fixed cursor is active or picking is off; the hover state is left as it is. |  |  | `0x0052ff40` |
| 11 | Gebaeude hovered | frame |  | Gebaeude hovered | A fixed cursor is active or picking is off; the hover state is left as it is. |  |  | `0x0052ff40` |
| 12 | Character hovered | frame |  | Character hovered | A fixed cursor is active or picking is off; the hover state is left as it is. |  |  | `0x0052ff40` |
| 13 | Other scene object hovered | frame |  | Other scene object hovered | A fixed cursor is active or picking is off; the hover state is left as it is. |  |  | `0x0052ff40` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | sv_UpdateSceneHover() | The frame loop updates the hover target once per frame from the current mouse position. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cursor_busy` | input | bool | 0 |  | d2_CursorStateId is 1 to 8 on entry: a fixed cursor is being shown and hover is skipped. |
| `in_view` | input | bool | 1 |  | The mouse is inside the 3D viewport and over no window or scene dialog. |
| `kind` | input | int | 2 | 0 = nothing, 1 = Objekt, 2 = Gebaeude, 3 = character, 4 = other | Kind byte of the object found under the mouse, 0 when nothing was hit. |
| `pick_on` | input | bool | 1 |  | main_LoopFlags bit 0x10 is set and sv_HoverHighlightEnabled is 0. |
| `usable` | input | bool | 0 |  | gm_GetEntityUiFlags reports that the local player may use the target: bit 0x4000 for an Objekt of prototype class 6 or 2, bit 1 for the selected building, a door or a gate. |
| `patrol_target` | input | bool | 0 |  | Character whose byte +0x165 is 0x1c (job Gatherer, the apprentice job of the graveyards) with bit 0 of +0x1b4 set (idling) and UI flag 0x800, while d3_CurrentContextIndex (0x6b8010) is nonzero. The hover text becomes 0x414c 'Clout X one...' and the cursor 0x2e: a click thrashes him back to work (see character-script-flag). |
| `is_door` | input | bool | 0 |  | The object name starts with tp_TUER (Tuer, door) or contact_gate_ and it leads to a building or room. |
| `cursor` | output | int | 0 | 0 = default, 11 = 0x0b enter or use, 22 = 0x16 item, 46 = 0x2e character action | d2_CursorStateId. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `sv_UpdateSceneHover` | native disassembly | RELOC | GOLDTL `0x0052fde0` | [`sv_UpdateSceneHover.c`](../../../../src/Develop/DieGildeAddOn/game/sv_UpdateSceneHover.c) |

## Sub-machines

- [Interior hotspot status text slots](../ui/ui-d2-status-text-hotspot-cache.md): d2_StatusTextObjectCache holds 32 slots of 0xc8 bytes, each binding a named 3D scene object of a building interior to a hover text and a cursor shape. RegisterStatusText fills a slot and makes the object pickable, sv_UpdateSceneHover shows the slot's text and cursor while the mouse is over the object, d2_DrawBuildingUpgradeLabels draws the text above it, and d2_ClearStatusTextSlots or d3_ClearSceneObjectCache empties all slots when an interior menu closes. The model follows one slot.

## Notes

- Read from the GoldTL bytes at 0x52fde0 (SIZE_MISMATCH in all three client editions). The native control flow agrees with the C source.
- The pick tries object class mask 0x20 first and 0x40 second (d3_FindSceneObjectAtScreenPoint).
- Inside a building a contact_gate_ object is matched by name against the building's fittings (gm_QueryEntities with class 6 inside, 2 when visiting); fitting type 0xfd is the fallback exit.
- With picking switched off the function returns after the pick, so d2_HoveredSceneObject is updated but the typed hover pointers keep their old values. The simulator keeps the state in that case.
- Cursor ids are passed to the cursor code as numbers; their pictures are not defined in this function.
- The door and gate checks run after the kind switch for every hovered object, so they can also change the cursor of an Objekt, Gebaeude or character hover. The gate branch sets cursor 0x0b at 0x530327.
- GoldDETL 0x518760 has the same size (1830 bytes); Gold 0x52a6b0 is 3 bytes longer. Neither was compared.
- With a fixed cursor (d2_CursorStateId 1 to 8) the function zeroes d2_HoveredSceneObject before it returns (0x0052fdf1), so sv_HandleObjects sees no hovered object in that frame; the typed hover pointers keep their values.
- The tp_TUER door test reads bit 1 of the UI flag word left by the kind switch or the gate branch (0x005303c4). For an object of kind 4 that is not a contact_gate_ object that word is 0, so such a door gets the tooltip without the use cursor.
