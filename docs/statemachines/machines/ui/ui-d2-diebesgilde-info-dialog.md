# Diebesgilde info list

Generated from [`data/ui/ui-d2-diebesgilde-info-dialog.json`](../../data/ui/ui-d2-diebesgilde-info-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

List in the Diebesgilde (thieves' guild) of up to eight linked objects of kind 0xca, each shown with its target building and loot value. The button removes the selected entry and rebuilds the list.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-diebesgilde-info-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 4 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Diebesgilde info list](../../svg/ui/ui-d2-diebesgilde-info-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "List needs rebuild" as s1
    state "List shown" as s2
    state "Closed" as s3
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: frame
    s2 --> s1: click-remove [entries ＞ 0 && selected]
    s2 --> s3: right-click
    s1 --> s3: right-click
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| List needs rebuild |  | normal | The list is out of date: at start and after a removal. The next frame rebuilds it. |  |
| List shown |  | normal | The player sees one radio row per entry (text 0x19fc) with the building type and name, the entry name, the two gm_EvalEntityInventoryValue figures and entry bytes +0x37 and +0x36. |  |
| Closed |  | final | The dialog is gone; the radio group is cleared and the camera mode ends. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | List needs rebuild | The guild master opens the list; header text 0x19fb. |  | `d2_LoadForm` `d2_ResetSelectionAndInput` `d2_AddWindowScrollButtons` | `d2_RunDiebesgildeInfoDialog:21` |
| 1 | List needs rebuild | frame |  | List shown | The rows are rebuilt from the building's linked objects, at most eight. An entry whose target building is missing or has slot 0xffff is skipped, not freed: the cm_RequestFreeEntity branch at d2_RunDiebesgildeInfoDialog:91 runs only if the target vanishes between the two searches of the same pass, which the first filter already excludes. |  | `gm_QueryEntities` `gm_StartFilteredEntitySearch` `gm_EvalEntityInventoryValue` `d2_CreateRadioGroup` `cm_RequestFreeEntity` | `d2_RunDiebesgildeInfoDialog:34` |
| 2 | List shown | click-remove | `entries > 0 && selected` | List needs rebuild | The player removes the selected entry. The dialog waits for the server and then rebuilds the list. | `removed++` | `d2_GetRadioGroupSelection` `cm_SendRemoveLinkedObject` `cm_GetCommandStatus` `cm_StepCommandQueue` | `d2_RunDiebesgildeInfoDialog:100` |
| 3 | List shown | right-click |  | Closed | The player right clicks, which dismisses the dialog. |  | `d2_ClearRadioGroup` `d3_EndCameraAndUiMode` `d2_DestroyForm` | `d2_RunDiebesgildeInfoDialog:31` |
| 4 | List needs rebuild | right-click |  | Closed | The player right clicks, which dismisses the dialog. |  | `d3_EndCameraAndUiMode` `d2_DestroyForm` | `d2_RunDiebesgildeInfoDialog:31` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunDiebesgildeInfoDialog(p) | The game calls this function. |
| `frame` | Next frame | One more pass of the frame loop without player input. |
| `click-remove` | List item with text 0x1ba6 | The player presses the button below the list. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `entries` | input | int | 2 | 0..8 | Linked objects of kind 0xca whose target building still has an owner. |
| `selected` | input | bool | 1 |  | d2_GetRadioGroupSelection returns an index of 0 or more. |
| `removed` | output | int | 0 |  | Number of cm_SendRemoveLinkedObject requests sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunDiebesgildeInfoDialog` | C source | RELOC | GOLDTL `0x005ada30` | [`d2_RunDiebesgildeInfoDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunDiebesgildeInfoDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The 0xca objects are entries the guild holds on target buildings: each links to a target building (+0x2a) and holds a percent value (+0x37). he_RunEinbruch looks up the entry for the burgled building (GOLDTL native 0x0056a794 to 0x0056a7f7), uses value * 0.01 (at least 0.001) in its success roll and removes the entry afterwards with cm_SendRemoveLinkedObject (0x0056ad02); he_RunAngriff:96-100 uses (value + 100) / 100 and also removes it (he_RunAngriff:199). No client code that creates them was found; they come from the server.
- GOLD uses other control field offsets through the GUILD_ macros. Loop flags 0x677c7.
