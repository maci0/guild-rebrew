# Geliebte (lover) room HUD

Generated from [`data/ui/ui-d2-geliebte-hud.json`](../../data/ui/ui-d2-geliebte-hud.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Residence rooms](map-ui-residence.md)

Room HUD with a single hotspot that opens the lover list of the residence.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-geliebte-hud)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 4 | 4 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Geliebte (lover) room HUD](../../svg/ui/ui-d2-geliebte-hud.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "d2_ShowGeliebteDialog" as s2
    state "Loop ended" as s3
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-geliebte
    s2 --> s1: sub-closed
    s1 --> s3: leave
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Menu loop |  | normal | Each frame registers the contact texts, then tests sv_ClickedObjekt. |  |
| d2_ShowGeliebteDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| Loop ended |  | final | The player has left the room of the Geliebte (lover). main_RunFrameLoop returned 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | open |  | Menu loop | The game calls the function, which starts this dialog. The status text slots are not cleared first. |  |  | `d2_RunGeliebteHud.c:14` |
| 1 | Menu loop | click-geliebte |  | d2_ShowGeliebteDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_ShowGeliebteDialog` | `d2_RunGeliebteHud.c:21` |
| 2 | d2_ShowGeliebteDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunGeliebteHud.c:14` |
| 3 | Menu loop | leave |  | Loop ended | The frame loop ends, for example because the player left the room. |  |  | `d2_RunGeliebteHud.c:14` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunGeliebteHud() | The menu function is called. |
| `click-geliebte` | Click contact_GELIEBTE | The player clicks the room object registered under this contact name. |
| `sub-closed` | Nested dialog returns | The dialog opened from the menu has returned. |
| `leave` | main_RunFrameLoop returns 0 | The frame loop ends, for example when the player leaves the building or a close is requested. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunGeliebteHud` | C source | RELOC | GOLDTL `0x005a0250` | [`d2_RunGeliebteHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunGeliebteHud.c) |

## Notes

- Loop flags 0x67fff.
