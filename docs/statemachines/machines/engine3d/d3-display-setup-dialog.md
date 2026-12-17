# Display setup dialog procedure

Generated from [`data/engine3d/d3-display-setup-dialog.json`](../../data/engine3d/d3-display-setup-dialog.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Display device and options](map-engine3d-device.md) / [Direct3D device creation with fallbacks](d3-graphics-device-create.md)

Dialog procedure of the display setup dialog. It fills the adapter list on WM_INITDIALOG, refills the mode list when the adapter selection changes and saves both selections to the registry on WM_CLOSE.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-display-setup-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 2 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Display setup dialog procedure](../../svg/engine3d/d3-display-setup-dialog.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Dialog not shown" as s0
    state "Dialog open" as s1
    [*] --> s0
    s0 --> s1: wm-initdialog
    s1 --> s1: adapter-changed [sel == last_adapter]
    s1 --> s1: adapter-changed
    s1 --> s1: ok
    s1 --> s0: wm-close
    s1 --> s1: other
    s0 --> s0: other
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Dialog not shown |  | initial | No setup dialog is on screen. |  |
| Dialog open |  | normal | The player sees two drop-down lists: graphics adapters (control 0x66) and screen modes (control 0x67). The mouse cursor is forced visible. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Dialog not shown | wm-initdialog |  | Dialog open | The dialog is set up: title and labels from the string table, one list entry per adapter with its name and driver version. In windowed mode the mode list is disabled and, if there is at most one adapter, the dialog closes itself at once because there is nothing to choose. | `ret = 1`<br>`close_posted = windowed && adapters <= 1` |  | `0x0041af56` |
| 1 | Dialog open | adapter-changed | `sel == last_adapter` | Dialog open | The same adapter was picked again, so the mode list is left alone. | `ret = 1` |  | `0x0041ae2c` |
| 2 | Dialog open | adapter-changed |  | Dialog open | A different card was picked: the mode list is emptied and refilled with that adapter's modes as 'width x height x bits', first entry selected. | `last_adapter = sel`<br>`ret = 1` | `d3_GetFormatName` `d3_GetFormatBpp` | `0x0041ae32` |
| 3 | Dialog open | ok |  | Dialog open | The OK button only posts WM_CLOSE; saving happens in the close handler. | `close_posted = 1`<br>`ret = 1` |  | `0x0041af3e` |
| 4 | Dialog open | wm-close |  | Dialog not shown | The selected adapter GUID is stored as 'd8_Guid' and the selected mode as 'd8_Mode' under the 'd8_vesa' key, the cursor is hidden again and EndDialog returns 0 to the caller. | `ret = 1`<br>`close_posted = 0` | `io_OpenRegistryKey` `d3_FormatGuid` `d3_FormatDisplayMode` `io_WriteRegistryString` `io_CloseRegistryKey` | `0x0041b0c6` |
| 5 | Dialog open | other |  | Dialog open | Unhandled messages go back to the default dialog handling. | `ret = 0` |  | `0x0041adfd` |
| 6 | Dialog not shown | other |  | Dialog not shown | Messages before WM_INITDIALOG are not handled. | `ret = 0` |  | `0x0041adfd` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `wm-initdialog` | WM_INITDIALOG (0x110) | Windows created the setup dialog and asks it to fill its controls. |
| `adapter-changed` | WM_COMMAND (0x111) from control 0x66 | The player touched the graphics adapter drop-down list. |
| `ok` | WM_COMMAND (0x111) with id 1 | The player pressed the OK button or Enter. |
| `wm-close` | WM_CLOSE (0x10) | The dialog is asked to close, by the OK button, the window close box or its own automatic close. |
| `other` | any other message | Any other Windows message sent to the dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `windowed` | input | bool | 0 |  | d3_WindowedModeFlag. |
| `adapters` | input | int | 1 | 0..8 | d3_DisplayAdapterCount. |
| `sel` | input | int | 0 | 0..7 | Selected adapter index in the combo box. |
| `last_adapter` | internal | int | -1 |  | d3_DisplaySetupLastAdapter. |
| `close_posted` | output | bool | 0 |  | A WM_CLOSE was posted to the dialog. |
| `ret` | output | int | 0 |  | Dialog procedure result (1 handled, 0 not handled). |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_DisplaySetupDlgProc` | native disassembly | NEAR_MATCHING | GOLDTL `0x0041adc0` | [`d3_DisplaySetupDlgProc.c`](../../../../src/Develop/Units/d3/d3_DisplaySetupDlgProc.c) |

## Notes

- Read from GOLDTL 0x0041adc0 (NEAR_MATCHING in GOLDTL and GOLDDETL). The message dispatch is the subtract chain at 0x0041adca-0x0041adfb.
- d3_DisplaySetupLastAdapter (0x006777a8) is -1 in the GOLDTL .data image. Its only accesses are the read at 0x0041ae25 and the store at 0x0041ae42, so it is not reset when the dialog opens again and keeps the adapter of the previous showing.
- Combo box messages used: 0x147 get selection, 0x14b reset, 0x143 add string, 0x151 set item data, 0x150 get item data, 0x14e set selection.
