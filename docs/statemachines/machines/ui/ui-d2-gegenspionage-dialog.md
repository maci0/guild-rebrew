# Sessel vertauschen (change seats) privilege

Generated from [`data/ui/ui-d2-gegenspionage-dialog.json`](../../data/ui/ui-d2-gegenspionage-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Orders and intrigue dialogs](map-ui-intrigue.md)

Office privilege "change seats" (form privillegien\sessel_vertauschen): the holders of the two office ranks below the actor swap their seats (see amt-office-swap). The sources call the function d2_RunGegenspionageDialog (counter espionage), which is misleading. The acting office rank must be 15, 21 or 27; the two ranks below it must be filled. A player confirms in a dialog for 6 action points, a computer character orders directly.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-gegenspionage-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 8 | 12 |  |

Reviewed: a second reader compared every transition with the code.

![Sessel vertauschen (change seats) privilege](../../svg/ui/ui-d2-gegenspionage-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not called" as s0
    state "Valid command and rank?" as s1
    state "Player or computer?" as s2
    state "Confirmation shown" as s3
    state "Returned 0x60 or 0x20" as s4
    state "Returned 0x10 or 0x20" as s5
    state "Returned 0" as s6
    state "Returned 1" as s7
    [*] --> s0
    s0 --> s1: open
    s1 --> s4: [!cmd_ok]
    s1 --> s4: [rank != 15 && rank != 21 && rank != 27]
    s1 --> s2
    s2 --> s5: [!is_player && ai_threshold_ok && both_filled &&…]
    s2 --> s5: [!is_player]
    s2 --> s6: [!both_filled]
    s2 --> s3
    s3 --> s7: click-yes [can_act]
    s3 --> s3: click-yes
    s3 --> s7: click-no
    s3 --> s7: right-click
    s4 --> [*]
    s5 --> [*]
    s6 --> [*]
    s7 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not called |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Valid command and rank? |  | choice | Only three office ranks hold this privilege. |  |
| Player or computer? |  | choice | The two subordinate office holders have been searched. |  |
| Confirmation shown |  | normal | Text 0x1dc9 names the cost of 6 and the two officials whose seats would be swapped. |  |
| Returned 0x60 or 0x20 |  | final | The command is malformed or the actor's office has no such privilege. |  |
| Returned 0x10 or 0x20 |  | final | The computer character had the seats swapped, or could not. |  |
| Returned 0 |  | final | A message told the player that the subordinate offices are vacant. |  |
| Returned 1 |  | final | The dialog was shown; whether the swap went through was told in a message box. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not called | open |  | Valid command and rank? | An office holder uses the change seats privilege. |  |  | `d2_RunGegenspionageDialog:19` |
| 1 | Valid command and rank? | automatic | `!cmd_ok` | Returned 0x60 or 0x20 | The command carries neither type 3 nor type 4 with a target. | `ret = 0x60` |  | `d2_RunGegenspionageDialog:26` |
| 2 | Valid command and rank? | automatic | `rank != 15 && rank != 21 && rank != 27` | Returned 0x60 or 0x20 | This office rank has no subordinate ranks whose seats could be swapped. | `ret = 0x20` |  | `d2_RunGegenspionageDialog:41` |
| 3 | Valid command and rank? | automatic |  | Player or computer? | All 768 entity slots are scanned for the two lower ranks. |  |  | `d2_RunGegenspionageDialog:43` |
| 4 | Player or computer? | automatic | `!is_player && ai_threshold_ok && both_filled && order_ok` | Returned 0x10 or 0x20 | The computer character has the two officials swap seats. | `ret = 0x10` | `amt_SendAndWaitOfficeCommand` | `d2_RunGegenspionageDialog:60` |
| 5 | Player or computer? | automatic | `!is_player` | Returned 0x10 or 0x20 | The computer character lacks the points or the officials, or the swap failed. | `ret = 0x20` |  | `d2_RunGegenspionageDialog:58` |
| 6 | Player or computer? | automatic | `!both_filled` | Returned 0 | An office is vacant; text 0x1dcb says the swap cannot be made. | `ret = 0` | `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `d2_RunGegenspionageDialog:63` |
| 7 | Player or computer? | automatic |  | Confirmation shown | The player is asked to confirm. |  | `d2_LoadForm` | `d2_RunGegenspionageDialog:67` |
| 8 | Confirmation shown | click-yes | `can_act` | Returned 1 | The swap is sent. Text 0x1dca reports success, 0x1dcb failure. | `ret = 1` | `d2_CheckActionBlocker` `amt_SendAndWaitOfficeCommand` `d2_ShowModalMessageBox` | `d2_RunGegenspionageDialog:79` |
| 9 | Confirmation shown | click-yes |  | Confirmation shown | The player lacks the 6 action points; nothing happens. |  |  | `d2_RunGegenspionageDialog:78` |
| 10 | Confirmation shown | click-no |  | Returned 1 | The player declines, so the seats stay as they are. | `ret = 1` |  | `d2_RunGegenspionageDialog:89` |
| 11 | Confirmation shown | right-click |  | Returned 1 | The player right clicks, which dismisses the dialog. | `ret = 1` |  | `d2_RunGegenspionageDialog:93` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunGegenspionageDialog(ent, cmd) | The game calls this function. |
| `click-yes` | First item of text 0x1dc9 | The player clicks this control of the dialog. |
| `click-no` | Second item of text 0x1dc9 | The player clicks this control of the dialog. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cmd_ok` | input | bool | 1 |  | Command type is 3, or 4 with a target. |
| `rank` | input | int | 15 | 15 = needs ranks 13 and 14, 21 = needs ranks 19 and 20, 27 = needs ranks 25 and 26 | Office rank byte (role_flags[1]) of the actor or the command target. |
| `both_filled` | input | bool | 1 |  | Both subordinate ranks were found among the entity slots. |
| `is_player` | input | bool | 1 |  | Entity state is 6 or 7. |
| `ai_threshold_ok` | input | bool | 1 |  | Non player path: role_threshold is at least 6. |
| `can_act` | input | bool | 1 |  | d2_CheckActionBlocker(ent, 6) is nonzero. |
| `order_ok` | input | bool | 1 |  | amt_SendAndWaitOfficeCommand returned nonzero: the seat swap was accepted. |
| `ret` | output | int | 0 | 0 = officials missing, 1 = dialog shown, 16 = 0x10 ordered by computer, 32 = 0x20 not possible, 96 = 0x60 bad command | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunGegenspionageDialog` | C source | RELOC | GOLDTL `0x005d7640` | [`d2_RunGegenspionageDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunGegenspionageDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- The rank to subordinate mapping (d2_RunGegenspionageDialog:28-42) is a lookup embedded in this function.
- The frame loop key is gm_HandleGegenspionage, not this function (d2_RunGegenspionageDialog:96). Loop flags 0x657c7.
- The dialog loads the form privillegien\sessel_vertauschen (string at 0x006acd38, loaded at 0x005d7778), so the privilege is the seat swap despite the source name.
