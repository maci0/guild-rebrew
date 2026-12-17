# Book style paged panel

Generated from [`data/ui/ui-d2-paged-panel.json`](../../data/ui/ui-d2-paged-panel.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Books and lists](map-ui-books.md)

A panel that shows two pages of a book at a time. Pages outside the open pair are hidden, clicks on the two corner elements turn pages, and to save time only one of the two visible pages is rendered to its texture per call, alternating.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-paged-panel)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 6 | `d2_PagedPanelParityToggle` |

Not yet reviewed by a second reader.

![Book style paged panel](../../svg/ui/ui-d2-paged-panel.svg)

```mermaid
stateDiagram-v2
    state "0 Render left page next" as s0
    state "1 Render right page next" as s1
    state "any state" as any_state
    [*] --> s0
    s0 --> s1: update
    s1 --> s0: update
    any_state --> any_state: click-back [first - 2 ≥ 0 && !turning]
    any_state --> any_state: click-back
    any_state --> any_state: click-forward [first + 2 ＜ count && !turning]
    any_state --> any_state: click-forward
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Render left page next | `0` | initial | d2_PagedPanelParityToggle is 0: this call renders the left page of the pair. |  |
| 1 Render right page next | `1` | normal | d2_PagedPanelParityToggle is 1: this call renders the right page of the pair. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Render left page next | update |  | 1 Render right page next | The left page is rendered to its texture and the toggle flips. |  | `d2_SetGroupVisibility` `d2_RenderFormToTextures` | `d2_UpdatePagedPanel.c:41` |
| 1 | 1 Render right page next | update |  | 0 Render left page next | The right page is rendered, if it exists, and the toggle flips. |  | `d2_SetGroupVisibility` `d2_RenderFormToTextures` | `d2_UpdatePagedPanel.c:41` |
| 2 | any state | click-back | `first - 2 >= 0 && !turning` | same state | The player leafs back: the page turns with its sound and the previous pair is shown. | `first -= 2` | `d2_SetFormTextures` `d3_ApplyObjectAnimation` `d2_HandleBookPageButton` `sb_PlayVoice` | `d2_TurnBookPages.c:188` |
| 3 | any state | click-back |  | same state | The book is at its first pair or a page is still turning, so the click does nothing. |  |  | `d2_TurnBookPages.c:143` |
| 4 | any state | click-forward | `first + 2 < count && !turning` | same state | The player leafs forward: the page turns with its sound and the next pair is shown. | `first += 2` | `d2_SetFormTextures` `d3_ApplyObjectAnimation` `d2_HandleBookPageButton` `sb_PlayVoice` | `d2_TurnBookPages.c:188` |
| 5 | any state | click-forward |  | same state | The book is at its last pair or a page is still turning, so the click does nothing. |  |  | `d2_TurnBookPages.c:139` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d2_UpdatePagedPanel(panel) | Per frame update of an open book. |
| `click-back` | click on the back corner | The player clicks the element that turns pages back. |
| `click-forward` | click on the forward corner | The player clicks the element that turns pages forward. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `first` | internal | int | 0 |  | Index of the left visible page. |
| `count` | input | int | 6 | 0..16 | Number of pages. |
| `turning` | input | bool | 0 |  | A page turn animation is still playing on the book model. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdatePagedPanel` | C source | RELOC | GOLDTL `0x005350d0` | [`d2_UpdatePagedPanel.c`](../../../../src/Develop/Units/d2.v1/d2_UpdatePagedPanel.c) |
| `d2_TurnBookPages` | C source | RELOC | GOLDTL `0x00535270` | [`d2_TurnBookPages.c`](../../../../src/Develop/Units/d2.v1/d2_TurnBookPages.c) |

## Notes

- The page turn clicks are handled inside the same update call and do not change the render toggle.
- The toggle is one global byte shared by all paged panels.
- An unfinished animation blocks any turn (d2_TurnBookPages.c:165). While turning, up to five neighbouring pages keep their textures bound.
