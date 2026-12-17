# Status banner text

Generated from [`data/ui/ui-d2-status-banner.json`](../../data/ui/ui-d2-status-banner.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md)

One line of announcement text near the bottom of the screen. Any code can set it; it is drawn every frame and erases itself after 0x15e game ticks. The tutorial uses it for lesson completion messages.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-status-banner)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 4 (Micro) | 2 | 4 | `d2_StatusBannerText[0]` |

Reviewed: a second reader compared every transition with the code.

![Status banner text](../../svg/ui/ui-d2-status-banner.svg)

```mermaid
stateDiagram-v2
    state "No banner" as s0
    state "Banner shown" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s0: show [text_empty]
    any_state --> s1: show
    s1 --> s0: frame [expired]
    s1 --> s1: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No banner |  | initial | The text buffer is empty and the player sees no announcement. |  |
| Banner shown |  | normal | The announcement is drawn centred in a 0x258 wide box, higher up when mask 0x8000 of main_LoopFlags is set. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | show | `text_empty` | No banner | An empty text replaces the announcement, so the banner disappears at once. |  |  | `d2_ShowStatusBanner.c:26` |
| 1 | any state | show |  | Banner shown | The new announcement replaces any older one and its display time starts again. |  |  | `d2_ShowStatusBanner.c:26` |
| 2 | Banner shown | frame | `expired` | No banner | The announcement is drawn one last time and then removed because its display time is over. |  | `d2_SelectFont` `d2_DrawWordWrappedText` | `d2_DrawStatusBannerText.c:34` |
| 3 | Banner shown | frame |  | Banner shown | The player can read the announcement. |  | `d2_SelectFont` `d2_DrawWordWrappedText` | `d2_DrawStatusBannerText.c:30` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `show` | d2_ShowStatusBanner(text) | Game code announces something or clears the current announcement. |
| `frame` | d2_DrawStatusBannerText() | The frame loop draws the HUD texts. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `text_empty` | input | bool | 0 |  | The text passed in is an empty string, which is how callers take the banner down early. |
| `expired` | input | bool | 0 |  | At least 0x15e game ticks passed since the banner was set. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_ShowStatusBanner` | C source | RELOC | GOLDTL `0x00533a40` | [`d2_ShowStatusBanner.c`](../../../../src/Develop/Units/d2.v1/d2_ShowStatusBanner.c) |
| `d2_DrawStatusBannerText` | C source | RELOC | GOLDTL `0x005337f0` | [`d2_DrawStatusBannerText.c`](../../../../src/Develop/Units/d2.v1/d2_DrawStatusBannerText.c) |

## Notes

- There is no queue: a second announcement overwrites the first one.
