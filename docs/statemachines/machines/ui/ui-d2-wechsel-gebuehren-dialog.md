# Wechselgebuehren (exchange fee) dialog

Generated from [`data/ui/ui-d2-wechsel-gebuehren-dialog.json`](../../data/ui/ui-d2-wechsel-gebuehren-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Edits the two fee values of a building (fields +0x69 and +0x6d). Accept sends both as a field delta; cancel or right click closes without sending.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-wechsel-gebuehren-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 2 | 3 |  |

Reviewed: a second reader compared every transition with the code.

![Wechselgebuehren (exchange fee) dialog](../../svg/ui/ui-d2-wechsel-gebuehren-dialog.svg)

```mermaid
stateDiagram-v2
    state "Form open with two value controls" as s0
    state "Form destroyed" as s1
    [*] --> s0
    s0 --> s1: rmb
    s0 --> s1: btn-cancel
    s0 --> s1: btn-accept
    s1 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Form open with two value controls |  | initial | Loop flags 0x677c7. Texts 0x1908 and 0x1907. |  |
| Form destroyed |  | final | The dialog for the Wechselgebuehren (exchange fees) is gone and the player is back in the game. main_RunFrameLoop returned 0 after d2_DialogCloseRequested was set; d2_DestroyForm ran. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Form open with two value controls | rmb |  | Form destroyed | The player right clicks to back out. The dialog closes and nothing is sent or changed. |  | `d2_DestroyForm` | `d2_RunWechselGebuehrenDialog.c:55` |
| 1 | Form open with two value controls | btn-cancel |  | Form destroyed | The player declines. The dialog closes without doing anything. |  | `d2_DestroyForm` | `d2_RunWechselGebuehrenDialog.c:55` |
| 2 | Form open with two value controls | btn-accept |  | Form destroyed | The player accepts the two fee values and they are stored on the building. | `sent = 1` | `d2_GetControlValue` `cm_BeginPacketFieldDelta` `cm_AppendPacketFieldDelta` `cm_RequestChangeAttribute` `d2_DestroyForm` | `d2_RunWechselGebuehrenDialog.c:58` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |
| `btn-cancel` | Button action 1 | The player presses the cancel button. |
| `btn-accept` | Accept button action | The player presses the accept button. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `sent` | output | bool | 0 |  | A change attribute request with fields 0x69 and 0x6d was sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunWechselGebuehrenDialog` | C source | RELOC | GOLDTL `0x005a6570` | [`d2_RunWechselGebuehrenDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunWechselGebuehrenDialog.c) |

## Notes

- The accept action code and the form name are macros (WECHSEL_ACCEPT, WECHSEL_FORM) that differ per edition; GOLD is 310 bytes, GOLDTL and GOLDDETL 311.
