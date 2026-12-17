# Marktstand (market stall) trade panel loop

Generated from [`data/ui/ui-d2-marktstand-panel.json`](../../data/ui/ui-d2-marktstand-panel.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Opens the trade panel of a market stall. The stall is looked up in the market by its type id and becomes the selected building. The trade inventory panel is run again and again until the selection is cleared, then an info panel, if one exists again by then, is made visible.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-marktstand-panel)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Marktstand (market stall) trade panel loop](../../svg/ui/ui-d2-marktstand-panel.svg)

```mermaid
stateDiagram-v2
    state "Not trading" as s0
    state "Find the stall" as s1
    state "Trade panel running" as s2
    state "Left the stall" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s3: [!stall_found]
    s1 --> s2
    s2 --> s2: panel-returned [still_selected]
    s2 --> s3: panel-returned
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not trading |  | initial | The player is on the market without a stall panel. |  |
| Find the stall |  | choice | The old selection and its panel are dropped before the stall is looked up. d2_DestroySelectionPanel has already set d2_InfoPanelFormId to -1, so the following hide test finds no panel and hides nothing. |  |
| Trade panel running |  | normal | The player sees the stall's goods and can buy and sell. Mode 9 is passed to the trade panel. |  |
| Left the stall |  | final | The tutorial was told and the selection is cleared. An info panel is made visible only if one was created again while the trade panel ran. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not trading | enter |  | Find the stall | The player clicked a stall. Any selected building or person is deselected first. |  | `d2_DestroySelectionPanel` `sv_ClearObjectSelection` `d2_SetFormVisibility` `gm_QueryEntities` | `d2_OpenMarktstandPanel.c:18` |
| 1 | Find the stall | automatic | `!stall_found` | Left the stall | The market has no stall of this type. Nothing opens and the info panel comes back. |  | `d2_DispatchTutorialInput` `d2_SetFormVisibility` | `d2_OpenMarktstandPanel.c:34` |
| 2 | Find the stall | automatic |  | Trade panel running | The stall exists. The tutorial is told that a stall was opened (input 0x17) and the trade panel starts. |  | `d2_DispatchTutorialInput` `d2_RunTradeInventoryPanel` | `d2_OpenMarktstandPanel.c:28` |
| 3 | Trade panel running | panel-returned | `still_selected` | Trade panel running | The trade panel returned but the stall is still selected, for example after a refresh. The panel is opened again. |  | `d2_RunTradeInventoryPanel` | `d2_OpenMarktstandPanel.c:31` |
| 4 | Trade panel running | panel-returned |  | Left the stall | The player closed the panel, which cleared the selection. The tutorial is told (inputs 0x18 and 0x17) and the info panel comes back. |  | `d2_DispatchTutorialInput` `d2_SetFormVisibility` | `d2_OpenMarktstandPanel.c:34` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_OpenMarktstandPanel(building, typeId) | The player clicks a market stall. |
| `panel-returned` | d2_RunTradeInventoryPanel returns | The trade panel loop ended for one pass. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `stall_found` | input | bool | 1 |  | gm_QueryEntities found a stall of the requested type in the market. |
| `still_selected` | input | bool | 0 |  | sv_SelectedBuilding is still nonzero after the trade panel returned. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenMarktstandPanel` | C source | RELOC | GOLDTL `0x005a3a40` | [`d2_OpenMarktstandPanel.c`](../../../../src/Develop/Units/d2.v1/d2_OpenMarktstandPanel.c) |
