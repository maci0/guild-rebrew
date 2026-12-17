# Entity status popup slot

Generated from [`data/ui/ui-d2-entity-status-popup-open.json`](../../data/ui/ui-d2-entity-status-popup-open.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md)

Shows a small floating window over a character in the 3D view with a skill bar and a health gauge. Up to 32 popups exist at once. The first free slot of d2_EntityStatusPopupWinIds is used.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-entity-status-popup-open)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 4 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Entity status popup slot](../../svg/ui/ui-d2-entity-status-popup-open.svg)

```mermaid
stateDiagram-v2
    state "No popup for this character" as s0
    state "Find place and slot" as s1
    state "Popup shown" as s2
    state "Not shown" as s3
    [*] --> s0
    s0 --> s1: enter
    s1 --> s3: [!on_screen]
    s1 --> s3: [!free_slot]
    s1 --> s2
    s2 --> [*]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No popup for this character |  | initial | Nothing floats over the character. |  |
| Find place and slot |  | choice | The popup is sized to the character's screen rectangle plus a 16 pixel margin and is at least 0x6e (110) pixels wide. |  |
| Popup shown |  | final | The player sees a frame around the character with a segmented bar for skill 3 and a health gauge in percent. |  |
| Not shown |  | final | No popup was created. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No popup for this character | enter |  | Find place and slot | The game asks where the character is on screen. |  | `d3_GetObjectScreenRect` | `d2_OpenEntityStatusPopup.c:43` |
| 1 | Find place and slot | automatic | `!on_screen` | Not shown | The character is not visible on screen, so there is nowhere to put a popup. |  |  | `d2_OpenEntityStatusPopup.c:44` |
| 2 | Find place and slot | automatic | `!free_slot` | Not shown | All 32 popup slots are in use. The request is dropped without a message. |  |  | `d2_OpenEntityStatusPopup.c:70` |
| 3 | Find place and slot | automatic |  | Popup shown | A window is created over the character with two corner pieces, the skill bar and the health gauge, and its id is stored in the free slot. |  | `gm_FindOrCreateEntitySlot` `d2_CreateWindow` `d2_AddElementToWindow` `d2_DrawSegmentedBar` `d2_AddWindowValueGauge` | `d2_OpenEntityStatusPopup.c:59` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_OpenEntityStatusPopup(owner, target) | Only caller: d2_UpdateEntityOverlays closes all popups and then calls this once for each of the first 32 entity slots whose selected byte (+0x188) is set. The function itself does not check for an existing popup of the same character. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `on_screen` | input | bool | 1 |  | d3_GetObjectScreenRect found a screen rectangle for the character's 3D object. |
| `free_slot` | input | bool | 1 |  | One of the 32 popup slots holds -1. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_OpenEntityStatusPopup` | C source | RELOC | GOLDTL `0x004cfab0` | [`d2_OpenEntityStatusPopup.c`](../../../../src/Develop/Units/d2.v1/d2_OpenEntityStatusPopup.c) |
