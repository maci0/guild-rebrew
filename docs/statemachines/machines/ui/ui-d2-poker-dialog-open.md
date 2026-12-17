# Poker dialog form slot

Generated from [`data/ui/ui-d2-poker-dialog-open.json`](../../data/ui/ui-d2-poker-dialog-open.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Opens the form of the poker (card game) dialog once. The form id is kept in a global (0x6ad568) that is -1 while the dialog is closed, so a second open while it is shown is refused.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-poker-dialog-open)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 3 | `g_6ad568` |

Not yet reviewed by a second reader.

![Poker dialog form slot](../../svg/ui/ui-d2-poker-dialog-open.svg)

```mermaid
stateDiagram-v2
    state "No poker dialog" as s0
    state "Poker dialog loaded" as s1
    [*] --> s0
    s0 --> s1: open [load_ok]
    s0 --> s0: open
    s1 --> s1: open
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No poker dialog | `-1` | initial | The form id global is -1. The card table UI is not on screen. |  |
| Poker dialog loaded |  | normal | The form id global holds the loaded form. The card game draws into it. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No poker dialog | open | `load_ok` | Poker dialog loaded | The form is loaded at position 0, 0 and its id stored. A second global (0x6ad580) is reset to -1 and the dialog content is set up by callees whose names are not resolved in this file. | `ret = 1` | `d2_LoadForm` | `d2_OpenPokerDialog.c:62` |
| 1 | No poker dialog | open |  | No poker dialog | The form cannot be loaded. The id stays -1 and the card game gets 0. | `ret = 0` | `d2_LoadForm` | `d2_OpenPokerDialog.c:71` |
| 2 | Poker dialog loaded | open |  | Poker dialog loaded | The dialog is already on screen, so the call is refused with 0. | `ret = 0` |  | `d2_OpenPokerDialog.c:30` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_OpenPokerDialog() | The card game asks for its dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `load_ok` | input | bool | 1 |  | d2_LoadForm returned a form id other than -1. |
| `ret` | output | int | 0 | 0..1 | Return value. 1 when the dialog was opened by this call. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenPokerDialog` | C source | EXACT | GOLDTL `0x005e6ba0` | [`d2_OpenPokerDialog.c`](../../../../src/Develop/Units/d2.v1/d2_OpenPokerDialog.c) |

## Notes

- The C file is a byte transcription of the native code (naked function with _emit). Line numbers point at the transcribed instructions.
- Which function resets the form id to -1 is outside this candidate list.
