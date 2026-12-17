# Player statistics panel tabs

Generated from [`data/ui/ui-d2-player-stats-tabs.json`](../../data/ui/ui-d2-player-stats-tabs.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal player statistics panel with three radio tabs: money, buildings and masters. The selected radio index decides which of three sub forms is visible each frame. The tab is saved in d2_PlayerStatsActiveTab on close and restored on the next open.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-player-stats-tabs)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 7 | 22 | `d2_RadioGroupItems[group].selected` |

Reviewed: a second reader compared every transition with the code.

![Player statistics panel tabs](../../svg/ui/ui-d2-player-stats-tabs.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Tutorial gate" as s1
    state "Restore saved tab" as s2
    state "0 Geld (money) form visible" as s3
    state "1 Gebaeude (buildings) list visible" as s4
    state "2 Meister (masters) list visible" as s5
    state "Building detail dialog" as s6
    [*] --> s0
    s0 --> s1: enter
    s1 --> s0: [!tutorial_allows]
    s1 --> s2
    s2 --> s3: [saved_tab == 0]
    s2 --> s4: [saved_tab == 1]
    s2 --> s5
    s4 --> s3: tab-geld
    s5 --> s3: tab-geld
    s3 --> s4: tab-gebaeude
    s5 --> s4: tab-gebaeude
    s3 --> s5: tab-meister [meister_ok]
    s4 --> s5: tab-meister [meister_ok]
    s4 --> s6: building-row
    s6 --> s4: detail-closed
    s5 --> s5: scroll-down
    s5 --> s5: scroll-up
    s3 --> s3: right-click
    s4 --> s4: right-click
    s5 --> s5: right-click
    s3 --> s0: [close_requested]
    s4 --> s0: [close_requested]
    s5 --> s0: [close_requested]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen. The game waits for the caller to open it. |  |
| Tutorial gate |  | choice | The tutorial may forbid opening the statistics panel at this point. The game asks it before building the panel. |  |
| Restore saved tab |  | choice | The panel reopens on the tab the player used last time. |  |
| 0 Geld (money) form visible | `0` | normal | The player sees the money overview of the dynasty. |  |
| 1 Gebaeude (buildings) list visible | `1` | normal | The player sees the list of owned buildings. Each row is a button that opens the building's detail view. |  |
| 2 Meister (masters) list visible | `2` | normal | Each frame the wage gauges are compared with their cached values and changes are sent with cm_RequestChangeAttribute (lines 186-207). |  |
| Building detail dialog |  | normal | The panel group is hidden while d2_ShowBuildingStatsDetail runs. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Tutorial gate | The player opens the statistics panel from the HUD. |  |  | `d2_OpenPlayerStats.c:94` |
| 1 | Tutorial gate | automatic | `!tutorial_allows` | Not running | The tutorial does not allow the statistics panel right now, so the request is ignored. |  |  | `d2_OpenPlayerStats.c:94` |
| 2 | Tutorial gate | automatic |  | Restore saved tab | The panel is allowed. The tutorial is told, the frame and the three sub pages are built and the saved tab is preselected. Without a masters list form the masters button is disabled. |  | `d2_DispatchTutorialInput` `d2_LoadForm` `d2_CreateButtonRow` `d2_RunGeldInfoDialog` `d2_CreateGebaeudeListPanel` `d2_RunMeisterListeDialog` `d2_CreateRadioGroup` `d2_SelectRadioGroup` `d2_SetElementEnabled` | `d2_OpenPlayerStats.c:97` |
| 3 | Restore saved tab | automatic | `saved_tab == 0` | 0 Geld (money) form visible | Last time the player left the panel on the money tab, so it is shown first. |  |  | `d2_OpenPlayerStats.c:119` |
| 4 | Restore saved tab | automatic | `saved_tab == 1` | 1 Gebaeude (buildings) list visible | Last time the player left the panel on the buildings tab, so it is shown first. |  |  | `d2_OpenPlayerStats.c:119` |
| 5 | Restore saved tab | automatic |  | 2 Meister (masters) list visible | Last time the player left the panel on the masters tab, so it is shown first. |  |  | `d2_OpenPlayerStats.c:119` |
| 6 | 1 Gebaeude (buildings) list visible | tab-geld |  | 0 Geld (money) form visible | The player clicks the money tab. The buildings list is hidden and the money page appears. |  | `d2_SetFormVisibility` | `d2_OpenPlayerStats.c:128` |
| 7 | 2 Meister (masters) list visible | tab-geld |  | 0 Geld (money) form visible | The player clicks the money tab. The masters list is hidden and the money page appears. |  | `d2_SetFormVisibility` | `d2_OpenPlayerStats.c:128` |
| 8 | 0 Geld (money) form visible | tab-gebaeude |  | 1 Gebaeude (buildings) list visible | The player clicks the buildings tab. The money page is hidden and the buildings list appears. |  | `d2_SetFormVisibility` | `d2_OpenPlayerStats.c:133` |
| 9 | 2 Meister (masters) list visible | tab-gebaeude |  | 1 Gebaeude (buildings) list visible | The player clicks the buildings tab. The masters list is hidden and the buildings list appears. |  | `d2_SetFormVisibility` | `d2_OpenPlayerStats.c:133` |
| 10 | 0 Geld (money) form visible | tab-meister | `meister_ok` | 2 Meister (masters) list visible | The player clicks the masters tab. The money page is hidden and the masters list with wage gauges appears. |  | `d2_SetFormVisibility` | `d2_OpenPlayerStats.c:138` |
| 11 | 1 Gebaeude (buildings) list visible | tab-meister | `meister_ok` | 2 Meister (masters) list visible | The player clicks the masters tab. The buildings list is hidden and the masters list with wage gauges appears. |  | `d2_SetFormVisibility` | `d2_OpenPlayerStats.c:138` |
| 12 | 1 Gebaeude (buildings) list visible | building-row |  | Building detail dialog | The player clicks a building row. The panel is hidden and the detail statistics of that building open on top. |  | `d2_SetGroupVisibility` `d2_ShowBuildingStatsDetail` | `d2_OpenPlayerStats.c:153` |
| 13 | Building detail dialog | detail-closed |  | 1 Gebaeude (buildings) list visible | The player closed the building detail view. The statistics panel becomes visible again on the buildings tab. |  | `d2_SetGroupVisibility` | `d2_OpenPlayerStats.c:166` |
| 14 | 2 Meister (masters) list visible | scroll-down |  | 2 Meister (masters) list visible | The player presses the scrollbar down arrow. The masters list moves one step down. |  | `d2_ScrollWindow` | `d2_OpenPlayerStats.c:176` |
| 15 | 2 Meister (masters) list visible | scroll-up |  | 2 Meister (masters) list visible | The player presses the scrollbar up arrow. The masters list moves one step up. |  | `d2_ScrollWindow` | `d2_OpenPlayerStats.c:180` |
| 16 | 0 Geld (money) form visible | right-click |  | 0 Geld (money) form visible | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `d2_OpenPlayerStats.c:124` |
| 17 | 1 Gebaeude (buildings) list visible | right-click |  | 1 Gebaeude (buildings) list visible | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `d2_OpenPlayerStats.c:124` |
| 18 | 2 Meister (masters) list visible | right-click |  | 2 Meister (masters) list visible | The player right-clicks to dismiss the dialog. It closes at the end of this frame. | `close_requested = 1` |  | `d2_OpenPlayerStats.c:124` |
| 19 | 0 Geld (money) form visible | automatic | `close_requested` | Not running | The panel closes while the money tab is shown. That tab is remembered for the next opening and the tutorial is told. | `saved_tab = 0`<br>`close_requested = 0` | `d2_ClearRadioGroup` `d2_DestroyForm` `d2_DispatchTutorialInput` | `d2_OpenPlayerStats.c:208` |
| 20 | 1 Gebaeude (buildings) list visible | automatic | `close_requested` | Not running | The panel closes while the buildings tab is shown. That tab is remembered for the next opening and the tutorial is told. | `saved_tab = 1`<br>`close_requested = 0` | `d2_ClearRadioGroup` `d2_DestroyForm` `d2_DispatchTutorialInput` | `d2_OpenPlayerStats.c:208` |
| 21 | 2 Meister (masters) list visible | automatic | `close_requested` | Not running | The panel closes while the masters tab is shown. That tab is remembered for the next opening and the tutorial is told. | `saved_tab = 2`<br>`close_requested = 0` | `d2_ClearRadioGroup` `d2_DestroyForm` `d2_DispatchTutorialInput` | `d2_OpenPlayerStats.c:208` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_OpenPlayerStats() | Another part of the game calls this function, which starts the dialog or menu. |
| `right-click` | Right mouse button released | io_RightButtonReleased is nonzero. |
| `tab-geld` | Radio button 0 selected | d2_ProcessMouseInput stores the index in the radio group. |
| `tab-gebaeude` | Radio button 1 selected | Player input: radio button 1 selected. |
| `tab-meister` | Radio button 2 selected | Player input: radio button 2 selected. |
| `building-row` | Building row button pressed | d2_CurrentElementId is one of the d2_PlayerStatsBuildingCount row ids. |
| `detail-closed` | d2_ShowBuildingStatsDetail returns | The nested dialog ended and control is back in this loop. |
| `scroll-down` | Scrollbar down button pressed | Player input: scrollbar down button pressed. |
| `scroll-up` | Scrollbar up button pressed | Player input: scrollbar up button pressed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `tutorial_allows` | input | bool | 1 |  | d2_TutorialAllowsFlag(0x800) returned nonzero. |
| `meister_ok` | input | bool | 1 |  | d2_RunMeisterListeDialog returned a form id other than -1. Otherwise the masters radio button is disabled. |
| `saved_tab` | internal | int | 0 | 0 = Geld, 1 = Gebaeude, 2 = Meister | d2_PlayerStatsActiveTab: the tab the player had open when the panel was last closed. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. main_RunFrameLoop returns 0 once it is set. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenPlayerStats` | C source | RELOC | GOLDTL `0x005c8c40` | [`d2_OpenPlayerStats.c`](../../../../src/Develop/Units/d2.v1/d2_OpenPlayerStats.c) |

## Notes

- The row and scroll buttons are tested in every tab as long as their form exists. They are modeled only in the tab where the form is visible.
- When the masters list form is -1 but the saved tab is 2, tab 2 is still preselected and no sub form is visible (d2_SetFormVisibility is called with -1). The masters button is disabled at line 121.
- While the money form exists it is refilled every frame with d2_PopulateInventoryGrid (lines 143-152), whatever tab is shown. On close the three sub forms are destroyed as well (lines 212-220).
- The file header comment describes a scripted scene driver. The code is the statistics panel described here.
