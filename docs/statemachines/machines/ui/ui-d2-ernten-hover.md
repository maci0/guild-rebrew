# Ernten (harvest) hover and order

Generated from [`data/ui/ui-d2-ernten-hover.json`](../../data/ui/ui-d2-ernten-hover.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md)

Per frame handler of the Holzfaeller (lumberjack) interior for the plant under the mouse. With workers selected, a click on a grown plant orders every selected worker to harvest it. Otherwise a tooltip names the plant or says that it is not ready.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-ernten-hover)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 4 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Ernten (harvest) hover and order](../../svg/ui/ui-d2-ernten-hover.svg)

```mermaid
stateDiagram-v2
    state "No plant under the mouse" as s0
    state "Tooltip with the plant name" as s1
    state "Tooltip∶ not ready" as s2
    state "Harvest ordered" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: frame [!hovered || !is_plant]
    any_state --> s3: frame [workers_selected && (grown || cheat_all) && cli…]
    any_state --> s1: frame [grown]
    any_state --> s2: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No plant under the mouse |  | initial | No tooltip is set by this handler. |  |
| Tooltip with the plant name |  | normal | The plant is grown. The tooltip shows its object name. |  |
| Tooltip: not ready |  | normal | The plant is not grown yet. A fixed tooltip text is shown. |  |
| Harvest ordered |  | normal | Each selected worker got action 0x28 with the plant as target and the worker voice confirmed the order. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | frame | `!hovered \|\| !is_plant` | No plant under the mouse | The mouse is not over a plant of this building. |  |  | `d2_HandleErnten.c:51` |
| 1 | any state | frame | `workers_selected && (grown \|\| cheat_all) && click` | Harvest ordered | The player clicks a harvestable plant with workers selected. One message per selected worker is sent. | `orders++` | `cm_SendCopyEntityData` `d3snd_PlayWorkerOrderVoice` | `d2_HandleErnten.c:59` |
| 2 | any state | frame | `grown` | Tooltip with the plant name | The mouse rests on a grown plant. |  | `d2_SetMouseTooltip` | `d2_HandleErnten.c:89` |
| 3 | any state | frame |  | Tooltip: not ready | The mouse rests on a plant that is still growing. |  | `d2_SetMouseTooltip` | `d2_HandleErnten.c:97` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d2_HandleErnten(building, plant table) | The lumberjack interior calls the handler once per frame with the plants that belong to the building. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `hovered` | input | bool | 1 |  | d2_HoveredSceneObject is not null. |
| `is_plant` | input | bool | 1 |  | plt_FindRecordByOwner found a plant record for the hovered object. |
| `grown` | input | bool | 1 |  | Plant byte +0xd is above 1. |
| `cheat_all` | input | bool | 0 |  | gm_AllEntitiesControllable. |
| `workers_selected` | input | bool | 0 |  | sv_SelectedPersonCount is nonzero. |
| `click` | input | bool | 0 |  | io_LeftButtonClicked. |
| `orders` | output | int | 0 |  | Harvest order batches sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_HandleErnten` | C source | RELOC | GOLDTL `0x005c5990` | [`d2_HandleErnten.c`](../../../../src/Develop/Units/d2.v1/d2_HandleErnten.c) |

## Notes

- RELOC in GOLD (0x005b9f00), GOLDDETL (0x005a7c10) and GOLDTL (382 bytes).
- The handler keeps no variable of its own. The states name what the player sees after each call.
- Plant byte +0xd is the growth stage: plt_UpdatePlantStages (RELOC) raises it by one per call up to the plant prototype's byte +0x44, and he_RegisterActionHandlers.c:211 registers action 0x28 as he_StartErnten / he_UpdateErnten, the harvest. The tooltip format for a grown plant is txt_TextEntries[0x8f] (pointer 0x14a555c) with the plant's object name, the one for an unready plant txt_TextEntries[0x8e] (0x14a5558). In the game's text data 0x8f is '%s were fell' (key _BAUM_FAELLEN, tree felling) and 0x8e 'It still has a bit to grow...' (key _BAUM_ZU_JUNG).
