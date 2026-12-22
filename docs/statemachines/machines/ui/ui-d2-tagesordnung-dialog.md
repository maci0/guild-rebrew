# Tagesordnung (council agenda) dialog

Generated from [`data/ui/ui-d2-tagesordnung-dialog.json`](../../data/ui/ui-d2-tagesordnung-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Read only agenda of an office meeting. It lists pending dismissal votes (slot state 2) and vacant offices (slot state 3) or, for office level 8 and above, the holders of the special office. Only a right click closes it.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-tagesordnung-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Tagesordnung (council agenda) dialog](../../svg/ui/ui-d2-tagesordnung-dialog.svg)

```mermaid
stateDiagram-v2
    state "Count office slots" as s0
    state "Returned∶ no slots" as s1
    state "Form special\tagesordnung open" as s2
    state "Form destroyed" as s3
    [*] --> s0
    s0 --> s1: call [slots ≤ 0]
    s0 --> s2: call [level ＜ 8]
    s0 --> s2: call
    s2 --> s3: rmb
    s1 --> [*]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Count office slots |  | initial | The player asks to see the agenda of the next council meeting. |  |
| Returned: no slots |  | final | This office level has no seats, so there is no agenda to show. |  |
| Form special\tagesordnung open |  | normal | The player reads the agenda: window 2 lists the dismissal votes (text 0x139f per vote), window 3 the vacancies or the special office holders; both windows have scroll buttons. Loop flags 0x657c7. The loop is registered under d2_OpenTagesordnungDialog. |  |
| Form destroyed |  | final | The Tagesordnung (council agenda) is put away and the player is back in the game. main_RunFrameLoop returned 0 after d2_DialogCloseRequested was set; d2_DestroyForm ran. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Count office slots | call | `slots <= 0` | Returned: no slots | No office seats exist for this level. |  |  | `d2_RunTagesordnungDialog.c:193` |
| 1 | Count office slots | call | `level < 8` | Form special\tagesordnung open | Window 3 lists each vacant office with up to 4 applicants whose byte +0x168 equals the office id. | `page = 1` | `d2_LoadForm` `io_AppendText` | `d2_RunTagesordnungDialog.c:231` |
| 2 | Count office slots | call |  | Form special\tagesordnung open | Window 3 lists up to 4 holders of the special office: id 0x24 selects mask 0x8000, 0x25 mask 0x10000, any other nonzero id mask 0x4000 in entity field +0x1cc. Id 0 matches nobody and shows text 0x139d. | `page = 2` | `d2_LoadForm` `amt_GetSpecialOfficeId` `io_AppendText` | `d2_RunTagesordnungDialog.c:259` |
| 3 | Form special\tagesordnung open | rmb |  | Form destroyed | The player right clicks to put the agenda away. |  | `d2_DestroyForm` | `d2_RunTagesordnungDialog.c:306` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | Dialog function called | The function is called. |
| `rmb` | Right mouse button released | io_RightButtonReleased is nonzero in a frame. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `slots` | input | int | 1 | 0..6 | amt_FindOfficeSlotsByKind(a0, 6, rec). |
| `level` | input | int | 0 | 0..9 | First argument a0, the office level. |
| `page` | output | int | 0 |  | 1 when the vacancy list was written, 2 when the special office list was written. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunTagesordnungDialog` | C source | RELOC | GOLDTL `0x005ce110` | [`d2_RunTagesordnungDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunTagesordnungDialog.c) |

## Notes

- Text 0x139d is appended when a list is empty.
