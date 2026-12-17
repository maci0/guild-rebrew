# Character debug dialog

Generated from [`data/ui/ui-d2-character-debug-dialog.json`](../../data/ui/ui-d2-character-debug-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Debug message box for one character with four text buttons: kill, show, marry and get child. Each button runs its action; only kill and a right click close the box.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-character-debug-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 3 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Character debug dialog](../../svg/ui/ui-d2-character-debug-dialog.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not open" as s0
    state "Buttons shown" as s1
    state "Closed" as s2
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-kill
    s1 --> s1: click-show
    s1 --> s1: click-marriage [!married && target_picked]
    s1 --> s1: click-marriage
    s1 --> s1: click-child [married && child_slot_free]
    s1 --> s1: click-child
    s1 --> s2: right-click
    s2 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Buttons shown |  | normal | Form misc\Messagebox_BIG. Header shows the entity index and its state name. |  |
| Closed |  | final | The debug box is gone. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Buttons shown | The game calls the function, which starts this dialog. | `last_action = 0` | `d2_LoadForm` `d2_GetWindowListItem` `d2_CenterDialogWindows` | `d2_RunCharacterDebugDialog.c:57` |
| 1 | Buttons shown | click-kill |  | Closed | The kill button takes 2000 health from the character, which is meant to kill it, and closes the box. | `last_action = 1` | `gm_ApplyEntityHealthDelta` | `d2_RunCharacterDebugDialog.c:68` |
| 2 | Buttons shown | click-show |  | Buttons shown | Hides and shows the form. No other call remains in the body. |  | `d2_SetFormVisibility` | `d2_RunCharacterDebugDialog.c:72` |
| 3 | Buttons shown | click-marriage | `!married && target_picked` | Buttons shown | Picker filter 0x5409 when the character's gender byte is nonzero, 0x540a when it is 0 (which value is male was not traced). Writes each partner's id into the other's field 0x5c. | `last_action = 2` | `d2_OpenTargetPicker` `cm_SendLogAction` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `cm_SendTraceEnd` | `d2_RunCharacterDebugDialog.c:80` |
| 4 | Buttons shown | click-marriage |  | Buttons shown | The character is already married or no partner was picked, so nothing is sent. |  | `d2_SetFormVisibility` | `d2_RunCharacterDebugDialog.c:77` |
| 5 | Buttons shown | click-child | `married && child_slot_free` | Buttons shown | The married character gets a child request. | `last_action = 3` | `cm_RequestAllocSpieler` | `d2_RunCharacterDebugDialog.c:108` |
| 6 | Buttons shown | click-child |  | Buttons shown | No spouse or no free child slot, so nothing is sent. |  | `d2_SetFormVisibility` | `d2_RunCharacterDebugDialog.c:96` |
| 7 | Buttons shown | right-click |  | Closed | The player right clicks, which dismisses the dialog. |  | `d2_DestroyForm` | `d2_RunCharacterDebugDialog.c:116` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunCharacterDebugDialog(e) | The game calls this function. |
| `click-kill` | [Kill player] | The player clicks this control of the dialog. |
| `click-show` | [Show He] | The player clicks this control of the dialog. |
| `click-marriage` | [Marriage] | The player clicks this control of the dialog. |
| `click-child` | [Get Child] | The player clicks this control of the dialog. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `married` | input | bool | 0 |  | e->spouse_entity_id != -1. |
| `target_picked` | input | bool | 1 |  | d2_OpenTargetPicker returned a character. |
| `child_slot_free` | input | bool | 1 |  | One of the relation slots 3 to 7 holds -1. |
| `last_action` | output | int | 0 | 0 = none, 1 = kill, 2 = marriage, 3 = child | Last request sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunCharacterDebugDialog` | C source | RELOC | GOLDTL `0x005b4660` | [`d2_RunCharacterDebugDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunCharacterDebugDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The function table binds GOLD 0x0043bc20 to this file, but that function is the GOLD 3D engine start, not this dialog (see d3-engine-init). No GOLD copy of this dialog was identified; this machine follows the GoldTL body (RELOC).
- The loop flags are main_LoopFlags with mask 0x38 cleared (line 56).
