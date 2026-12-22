# Gilde info room HUD

Generated from [`data/ui/ui-d2-gilde-info-hud.json`](../../data/ui/ui-d2-gilde-info-hud.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Public places and guild houses](map-ui-places.md)

Room HUD of the Diebesgilde (thieves guild) office with three hotspots: information, Meisterbrief (master craftsman certificate) and Personalbuch (staff book).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-gilde-info-hud)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 6 | 8 | `sv_ClickedObjekt` |

Reviewed: a second reader compared every transition with the code.

![Gilde info room HUD](../../svg/ui/ui-d2-gilde-info-hud.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Not running" as s0
    state "Menu loop" as s1
    state "d2_RunDiebesgildeInfoDialog" as s2
    state "d2_OpenMeisterbriefDialog" as s3
    state "d2_ShowPersonalbuch" as s4
    state "Loop ended" as s5
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: click-info
    s1 --> s3: click-meisterbrief
    s1 --> s4: click-personalbuch
    s2 --> s1: sub-closed
    s3 --> s1: sub-closed
    s4 --> s1: sub-closed
    s1 --> s5: leave
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Menu loop |  | normal | Each frame registers the contact texts, then tests sv_ClickedObjekt. |  |
| d2_RunDiebesgildeInfoDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_OpenMeisterbriefDialog |  | normal | Nested call. The menu loop resumes when it returns. |  |
| d2_ShowPersonalbuch |  | normal | Nested call. The menu loop resumes when it returns. |  |
| Loop ended |  | final | The player has left the office of the Diebesgilde (thieves guild). main_RunFrameLoop returned 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | open |  | Menu loop | The game calls the function, which starts this dialog. |  | `d2_ClearStatusTextSlots` | `d2_RunGildeInfoHud.c:23` |
| 1 | Menu loop | click-info |  | d2_RunDiebesgildeInfoDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_RunDiebesgildeInfoDialog` | `d2_RunGildeInfoHud.c:35` |
| 2 | Menu loop | click-meisterbrief |  | d2_OpenMeisterbriefDialog | The player clicks this contact in the room and its dialog opens. |  | `d2_OpenMeisterbriefDialog` | `d2_RunGildeInfoHud.c:29` |
| 3 | Menu loop | click-personalbuch |  | d2_ShowPersonalbuch | The player clicks this contact in the room and its dialog opens. |  | `d2_ShowPersonalbuch` | `d2_RunGildeInfoHud.c:32` |
| 4 | d2_RunDiebesgildeInfoDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunGildeInfoHud.c:23` |
| 5 | d2_OpenMeisterbriefDialog | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunGildeInfoHud.c:23` |
| 6 | d2_ShowPersonalbuch | sub-closed |  | Menu loop | The nested dialog has ended and the menu reacts to clicks again. |  |  | `d2_RunGildeInfoHud.c:23` |
| 7 | Menu loop | leave |  | Loop ended | The frame loop ends, for example because the player left the room. |  |  | `d2_RunGildeInfoHud.c:23` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunGildeInfoHud() | The menu function is called. |
| `click-info` | Click contact_INFORMATION | The player clicks the room object registered under this contact name. |
| `click-meisterbrief` | Click ob_MEISTERBRIEF | The player clicks the room object registered under this contact name. |
| `click-personalbuch` | Click ob_PERSONALBUCH | The player clicks the room object registered under this contact name. |
| `sub-closed` | Nested dialog returns | The dialog opened from the menu has returned. |
| `leave` | main_RunFrameLoop returns 0 | The frame loop ends, for example when the player leaves the building or a close is requested. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunGildeInfoHud` | C source | RELOC | GOLDTL `0x0059cd20` | [`d2_RunGildeInfoHud.c`](../../../../src/Develop/Units/d2.v1/d2_RunGildeInfoHud.c) |

## Notes

- Status text slots are cleared once before the loop (line 21). Loop flags 0x67fff.
