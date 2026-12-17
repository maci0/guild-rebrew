# Player ranking dialog

Generated from [`data/ui/ui-d2-player-ranking-dialog.json`](../../data/ui/ui-d2-player-ranking-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Modal read only ranking of the players from gm_RankPlayers. It needs at least one ranked player and tutorial permission 4. The form and row spacing depend on the player count. A right click closes it. Tutorial input 10 is dispatched on open and on close.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-player-ranking-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 7 |  |

![Player ranking dialog](../../svg/ui/ui-d2-player-ranking-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Prechecks" as s1
    state "Dialog loop" as s2
    state "Closed" as s3
    state "Rejected" as s4
    [*] --> s0
    s0 --> s1: enter
    s1 --> s4: [count == 0]
    s1 --> s4: [!tutorial_allows]
    s1 --> s2
    s2 --> s2: right-click
    s2 --> s3: frame [close_requested]
    s2 --> s2: frame
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The ranking is not on screen. |  |
| Prechecks |  | choice | Checks that there is someone to rank and that the tutorial allows the screen. |  |
| Dialog loop |  | normal | The ranking is on screen under heading text 0x1f35: one row per player with coat of arms, name, a score bar in the house color and a number. Frame mask 0x657c7. |  |
| Closed |  | final | The ranking was dismissed; the tutorial is told that screen 10 was closed. |  |
| Rejected |  | final | Nothing was shown: no ranked players or the tutorial forbids it. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Prechecks | The ranking is requested and the players are ranked. | `close_requested = 0` | `gm_RankPlayers` | `d2_RunPlayerRankingDialog.c:75` |
| 1 | Prechecks | automatic | `count == 0` | Rejected | There is no player to rank, so the screen does not open. |  |  | `d2_RunPlayerRankingDialog.c:76` |
| 2 | Prechecks | automatic | `!tutorial_allows` | Rejected | The tutorial does not allow the ranking at this point. |  |  | `d2_RunPlayerRankingDialog.c:79` |
| 3 | Prechecks | automatic |  | Dialog loop | The ranking opens. The tutorial is told that screen 10 opened, a form sized for the player count is loaded and one row per player is drawn. | `big_form = count > 6`<br>`row_step = count <= 4 ? 0x50 : 0x3a` | `d2_DispatchTutorialInput` `d2_LoadForm` `d2_SetOverlayAnimation` `d2_CenterDialogWindows` `d2_AddElementToWindow` `d2_ShowCenteredText` `d2_AddWindowValueGauge` `d2_SetElementValue` | `d2_RunPlayerRankingDialog.c:82` |
| 4 | Dialog loop | right-click |  | Dialog loop | The player dismisses the ranking with the right mouse button. | `close_requested = 1` |  | `d2_RunPlayerRankingDialog.c:124` |
| 5 | Dialog loop | frame | `close_requested` | Closed | The ranking disappears and the tutorial is notified. |  | `d2_DestroyForm` `d2_DispatchTutorialInput` | `d2_RunPlayerRankingDialog.c:128` |
| 6 | Dialog loop | frame |  | Dialog loop | An idle frame: the ranking stays on screen unchanged. |  |  | `d2_RunPlayerRankingDialog.c:127` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunPlayerRankingDialog() | The player asks for the ranking of all dynasties. |
| `right-click` | Right mouse button released | The player dismisses the ranking. |
| `frame` | main_RunFrameLoop returns | One rendered frame has passed. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `count` | input | int | 4 | 0..8 | How many players gm_RankPlayers ranked. |
| `tutorial_allows` | input | bool | 1 |  | The tutorial script permits opening this screen (d2_TutorialAllowsFlag(4)). Always true outside the tutorial is assumed, not verified. |
| `close_requested` | internal | bool | 0 |  | The ranking was asked to close (d2_DialogCloseRequested). |
| `big_form` | output | bool | 0 |  | The larger form for more than 6 players is used. |
| `row_step` | output | int | 0 |  | Vertical spacing of the rows in pixels: wide for up to 4 players, tight for more. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunPlayerRankingDialog` | C source | RELOC | GOLDTL `0x005d46d0` | [`d2_RunPlayerRankingDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunPlayerRankingDialog.c) |

## Notes

- The C file records only the GOLDDETL address. functions.tsv lists RELOC for GOLDDETL and GOLDTL.
- What the bar value (entry field +0x1c times 100) and the number (entry field +0x20) measure is decided inside gm_RankPlayers, which was not read.
