# Building floor plan widget

Generated from [`data/ui/ui-d2-building-groundplan.json`](../../data/ui/ui-d2-building-groundplan.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md)

The small picture at the top right of the HUD. In the town it shows the city's coat of arms. Inside a building it shows the floor plan; each room has its own colour in a hidden mask image, so hovering names the room and clicking walks there.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-building-groundplan)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 2 | 7 | `d2_GroundplanCachedVisitedBldg, d2_GroundplanCachedSelectedBldg` |

Reviewed: a second reader compared every transition with the code.

![Building floor plan widget](../../svg/ui/ui-d2-building-groundplan.svg)

```mermaid
stateDiagram-v2
    state "City coat of arms" as s0
    state "Floor plan" as s1
    [*] --> s0
    s0 --> s1: update [in_building && changed]
    s1 --> s1: update [in_building && changed]
    s1 --> s0: update [!in_building]
    s1 --> s1: update
    s0 --> s0: update
    s1 --> s1: left-press [room_hit && may_enter]
    s1 --> s1: left-press
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| City coat of arms |  | initial | No building is open. The sprite _STADTWAPPEN_<city> is drawn, or the Berlin one when the city has none. |  |
| Floor plan |  | normal | The plan texture of the open building is drawn and the 15 plan elements exist. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | City coat of arms | update | `in_building && changed` | Floor plan | A building was entered: old plan elements are destroyed and the plan and its colour mask are loaded. |  | `d2_DestroyElement` `d2_LoadBuildingGroundplan` | `0x00527a6f` |
| 1 | Floor plan | update | `in_building && changed` | Floor plan | The room or building changed, so the plan is rebuilt. |  | `d2_DestroyElement` `d2_LoadBuildingGroundplan` | `0x00527a6f` |
| 2 | Floor plan | update | `!in_building` | City coat of arms | The building was left. The plan elements are destroyed and the coat of arms returns. |  | `d2_DestroyElement` `d2_DrawSpriteFromSet` | `0x00527a46` |
| 3 | Floor plan | update |  | Floor plan | The plan is drawn. Over a room the mouse tooltip shows the room's name. |  | `d2_QueueTexturedQuad` `gfx_GetPixel` `d2_SetMouseTooltip` | `0x00527daa` |
| 4 | City coat of arms | update |  | City coat of arms | The player is in the town, so the corner of the HUD shows the city's coat of arms. |  | `d2_FindResourceByName` `d2_DrawSpriteFromSet` | `0x00527b39` |
| 5 | Floor plan | left-press | `room_hit && may_enter` | Floor plan | The player clicked another room that may be entered: in a visited building the room is changed, in an own interior the room object is entered. |  | `d2_DispatchTutorialEvent` `gm_GetEntityUiFlags` `lc_ZimmerWechseln` `d2_EnterBuildingObjekt` | `0x00527d8f` |
| 6 | Floor plan | left-press |  | Floor plan | The click hit no room, the current room, or a room that may not be entered. Nothing changes. |  |  | `0x00527d4e` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d2_UpdateBuildingGroundplan(flags) | Per frame HUD update. |
| `left-press` | left mouse button pressed on the plan | The player clicks a room on the plan (only with loop flag 0x2000). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `in_building` | input | bool | 0 |  | d2_VisitedBuilding or d2_InteriorBuilding is set. |
| `changed` | input | bool | 0 |  | The 3D context, the selected room or the visited building differs from the cached values, or the dirty flag is set. |
| `room_hit` | input | bool | 0 |  | The cursor is over a mask colour that maps to one of up to 15 rooms and a room object was found. |
| `may_enter` | input | bool | 1 |  | The room is not the selected room and the tutorial allows it (event 0x19 returns 1), the player is not blocked, and the room's UI flags have mask 0x4000. In an own interior with no selected room (sv_SelectedBuilding is 0) the room compare and the tutorial event are skipped (0x00527e6a). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateBuildingGroundplan` | native disassembly | EXACT | GOLDTL `0x005279f0` | [`hud.c`](../../../../src/Develop/DieGildeAddOn/main/hud.c) |
| `d2_LoadBuildingGroundplan` | native disassembly | EXACT | GOLDTL `0x00527540` | [`hud.c`](../../../../src/Develop/DieGildeAddOn/main/hud.c) |

## Notes

- GOLDTL 0x005279f0, GOLDDETL 0x00510c00, GOLD 0x005229f0. Verified from the GOLDTL native body: the three cache compares and the dirty flag (0x00527a16 to 0x00527a26), the 15 element loop, the mask lookup against 15 RGB triples (table end 0x6a2519), the room object kinds 2 and 6, the excluded object type 0xfd, tutorial event 0x19, the 0x4000 flag test and both room change calls.
- The English DirectDraw loader verifies as RELOC at 0x005224e0. Declaring the ware icon ID at its point of use restores the native order of two stack reloads.
- For buildings of prototype category 2, gm_ff_Objekt starts the room query and gm_fn_Objekt advances it. Other categories use the prototype's component list.
- The dirty flag d2_GroundplanDirtyFlag is cleared at the end of every call (0x00527ef7).
