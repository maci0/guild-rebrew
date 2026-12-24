# Production settings dialog

Generated from [`data/ui/ui-d2-prod-settings-dialog.json`](../../data/ui/ui-d2-prod-settings-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal dialog (form berufe\_meisterbrief_2) with two pages selected by the global d2_ProdSettingsFocusMode: page 0 holds the budget gauge, four production flag check boxes and the scale gauge, page 1 holds up to seven production share gauges with lock icons. Two buttons switch pages. The mode survives the dialog, so it reopens on the last page. On close the budget is always sent.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-prod-settings-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 5 | 17 | `d2_ProdSettingsFocusMode` |

Reviewed: a second reader compared every transition with the code.

![Production settings dialog](../../svg/ui/ui-d2-prod-settings-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Setup" as s1
    state "Page 0∶ general settings" as s2
    state "Page 1∶ production shares" as s3
    state "Closed" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s2: [!has_settings]
    s1 --> s2: [mode == 0]
    s1 --> s3
    s2 --> s2: right-click
    s3 --> s3: right-click
    s2 --> s2: drag-scale
    s3 --> s3: drag-share
    s3 --> s3: click-lock
    s2 --> s3: press-share-button [has_settings]
    s3 --> s2: press-general-button
    s2 --> s2: press-flag [flag_checked]
    s2 --> s2: press-flag
    s2 --> s4: frame [close_requested]
    s3 --> s4: frame [close_requested]
    s2 --> s2: frame
    s3 --> s3: frame
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The screen is not on display. Nothing runs until the game calls the function. |  |
| Setup |  | choice | The dialog is being built and decides which page to show first. Loads the form and builds the page selected by d2_ProdSettingsFocusMode. |  |
| Page 0: general settings | `0` | normal | The player sees the general page: wage budget, four production options and the capacity scale. d2_InitProdSettingControls built the budget gauge, four flag controls and the scale gauge. |  |
| Page 1: production shares | `1` | normal | The player sees the share page: how the production is split between up to seven wares. d2_PopulateProdSettingBars built up to seven share gauges and lock icons. |  |
| Closed |  | final | The screen is gone and control returns to the caller. d2_DestroyForm. d2_ProdSettingsFocusMode keeps its value. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Setup | The player opens the production settings of a workshop from its Meisterbrief (master certificate). The settings record of the building is looked up or created. | `budget_sent = 0`<br>`close_requested = 0` | `hp_FindProdSetting` `hp_AddProdSetting` `hp_SyncProdSetting` `d2_LoadForm` | `d2_RunProdSettingsDialog:30` |
| 1 | Setup | automatic | `!has_settings` | Page 0: general settings | The building has no settings record, so only the general page can be shown and the page buttons are left out. | `mode = 0` | `d2_InitProdSettingControls` | `d2_RunProdSettingsDialog:36` |
| 2 | Setup | automatic | `mode == 0` | Page 0: general settings | The dialog reopens on the general page, the page the player used last. |  | `d2_InitProdSettingControls` `d2_CreateButtonRow` | `d2_RunProdSettingsDialog:51` |
| 3 | Setup | automatic |  | Page 1: production shares | The dialog reopens on the share page, the page the player used last. |  | `d2_PopulateProdSettingBars` `d2_CreateButtonRow` | `d2_RunProdSettingsDialog:64` |
| 4 | Page 0: general settings | right-click |  | Page 0: general settings | The player backs out with the right mouse button. The budget is still saved when the dialog closes. | `close_requested = 1` |  | `d2_RunProdSettingsDialog:82` |
| 5 | Page 1: production shares | right-click |  | Page 1: production shares | The player backs out with the right mouse button. The budget is still saved when the dialog closes. | `close_requested = 1` |  | `d2_RunProdSettingsDialog:82` |
| 6 | Page 0: general settings | drag-scale |  | Page 0: general settings | The player changes how much of the workshop's capacity is used. Scale is the gauge value times 0.01. Applied every frame while the button is held. |  | `d2_GetControlValue` `hp_SetProdSettingScale` | `d2_RunProdSettingsDialog:117` |
| 7 | Page 1: production shares | drag-share |  | Page 1: production shares | The player changes how much of the production goes to one ware. The other unlocked shares are rebalanced. While held (d2_RunProdSettingsDialog:91) and again on the button action (d2_RunProdSettingsDialog:168): the share is adjusted and all seven gauges are reloaded from the record. |  | `d2_GetControlValue` `gm_AdjustProductionShare` `d2_SetElementValue` | `d2_RunProdSettingsDialog:91` |
| 8 | Page 1: production shares | click-lock |  | Page 1: production shares | The player locks or unlocks one ware share so rebalancing leaves it alone. Toggles the lock byte, sets the icon state and enables the gauge only while unlocked. | `locks ^= 1 << share_index` | `d2_SetElementEnabled` | `d2_RunProdSettingsDialog:129` |
| 9 | Page 0: general settings | press-share-button | `has_settings` | Page 1: production shares | The player switches to the page with the per ware production shares. | `mode = 1` | `d2_GetControlValue` `d2_PopulateProdSettingBars` | `d2_RunProdSettingsDialog:204` |
| 10 | Page 1: production shares | press-general-button |  | Page 0: general settings | The player switches back to the page with budget, options and scale. | `mode = 0` | `d2_InitProdSettingControls` | `d2_RunProdSettingsDialog:160` |
| 11 | Page 0: general settings | press-flag | `flag_checked` | Page 0: general settings | The player switches a production option on. The change is sent to the game at once. The flag word is sent twice, for actor+0x1b4 and for building+0x99, then page 0 is rebuilt. | `flags \|= 1 << flag_index` | `d2_GetControlValue` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `d2_InitProdSettingControls` | `d2_RunProdSettingsDialog:220` |
| 12 | Page 0: general settings | press-flag |  | Page 0: general settings | The player switches a production option off. The change is sent to the game at once. | `flags &= ~(1 << flag_index)` | `d2_GetControlValue` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `d2_InitProdSettingControls` | `d2_RunProdSettingsDialog:236` |
| 13 | Page 0: general settings | frame | `close_requested` | Closed | The dialog closes and the budget the player set is sent to the game. On page 0 the budget gauge is read once more before sending. | `budget_sent = 1` | `d2_GetControlValue` `gm_ConvertUnitsToAmount` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` `d2_DestroyForm` | `d2_RunProdSettingsDialog:284` |
| 14 | Page 1: production shares | frame | `close_requested` | Closed | The dialog closes and the budget is sent to the game. On page 1 the budget read at setup or at the page switch is sent. | `budget_sent = 1` | `gm_ConvertUnitsToAmount` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_AppendPacketFieldValue` `cm_RequestChangeAttribute` `d2_DestroyForm` | `d2_RunProdSettingsDialog:284` |
| 15 | Page 0: general settings | frame |  | Page 0: general settings | Nothing closed the dialog this frame. The general page stays up. |  |  | `d2_RunProdSettingsDialog:284` |
| 16 | Page 1: production shares | frame |  | Page 1: production shares | Nothing closed the dialog this frame. The share page stays up. |  |  | `d2_RunProdSettingsDialog:284` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunProdSettingsDialog(building, actor) | The game opens this screen for the player. The call blocks until the screen is closed. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the game's usual way to back out of a dialog. |
| `press-share-button` | Share settings button pressed | d2_DialogButtonAction is not -1 and d2_CurrentElementId is the second button of the row. |
| `press-general-button` | General settings button pressed | d2_DialogButtonAction is not -1 and d2_CurrentElementId is the first button of the row. |
| `press-flag` | Production flag check box pressed | The player ticks or clears one of the four production option boxes. |
| `drag-scale` | Left button held on the scale gauge | The player drags the production scale slider. |
| `drag-share` | Left button held or released on a share gauge | The player drags one of the ware share sliders. |
| `click-lock` | Left button pressed on a share lock icon | The player clicks the padlock next to a ware share slider. |
| `frame` | main_RunFrameLoop returns | One frame of the modal loop has been drawn and its input collected. Returns 0 once d2_DialogCloseRequested is set. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_settings` | input | bool | 1 |  | hp_FindProdSetting or hp_AddProdSetting returned a record. Without one the mode is forced to 0 and no page buttons exist. |
| `mode` | internal | int | 0 | 0 = general page, 1 = share page | d2_ProdSettingsFocusMode. |
| `flag_index` | input | int | 0 | 0..3 | Index of the clicked flag check box. |
| `flag_checked` | input | bool | 1 |  | d2_GetControlValue of the clicked check box is nonzero. |
| `share_index` | input | int | 0 | 0..6 | Index of the share gauge or lock icon under the cursor. |
| `flags` | output | int | 0 | 0..15 | production_config.flags, the word sent to actor+0x1b4 and building+0x99 (see character-script-flag). |
| `locks` | output | int | 0 | 0..127 | Bit n is the lock byte (+5) of share entry n in the production settings record. |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested. |
| `budget_sent` | output | bool | 0 |  | The budget was written to building+0x39 and the difference added to actor+0x1b8. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunProdSettingsDialog` | C source | RELOC | GOLDTL `0x005ceef0` | [`d2_RunProdSettingsDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunProdSettingsDialog.c) |

## Notes

- d2_ProdSettingsFocusMode is read and written only in this function. It is a global, so the page shown last is the page shown at the next open unless no settings record exists.
- A right click takes priority over the held left button test in the same frame (if / else if at d2_RunProdSettingsDialog:81-84). The lock icon test and the button action test still run in that frame.
- The lock icon loop at d2_RunProdSettingsDialog:125 runs in both modes and reads share_lock_icon_ids, which is only filled by d2_PopulateProdSettingBars. The model offers click-lock on page 1 only.
- The flags output starts at 0 in the simulator. In the game it starts from the word at actor+0x1b4 and is reloaded from there before each flag change.
- GOLD writes the lock icon state to control field +0x28, GOLDTL and GOLDDETL to field value_038 (d2_RunProdSettingsDialog:130-135). The GOLD body is 4 bytes longer.
