# Floating stat text over a character

Generated from [`data/ui/ui-floating-stat-text.json`](../../data/ui/ui-floating-stat-text.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Town view and HUD](map-ui-hud.md)

Sixteen slots hold numbers that float up over a character during fights and cutscenes. A slot is filled by d3_ScheduleActionTimer, gets a text element on the first update while the character is on screen, rises by half a pixel per update, and is released after 128 updates.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-floating-stat-text)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 3 | 11 | `d3_ActionTimers[i].ticks, d3_ActionTimers[i].handle, d3_ActionTimers[i].speed` |

Reviewed: a second reader compared every transition with the code.

![Floating stat text over a character](../../svg/ui/ui-floating-stat-text.svg)

```mermaid
stateDiagram-v2
    state "0 Slot free" as s0
    state "Scheduled, no element" as s1
    state "Text element exists" as s2
    [*] --> s0
    s0 --> s1: schedule
    s1 --> s1: update [!onScreen]
    s1 --> s2: update [style == 1]
    s1 --> s2: update [style == 2]
    s1 --> s2: update
    s2 --> s2: update [!onScreen]
    s2 --> s0: update [riseHalf ≤ 1]
    s2 --> s2: update
    s1 --> s0: clear-all
    s2 --> s0: clear-all
    s0 --> s0: clear-all
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Slot free | `0` | initial | Slot field ticks is 0. The slot can be scheduled. |  |
| Scheduled, no element |  | normal | ticks is nonzero and handle is -1. |  |
| Text element exists |  | normal | handle is an element id. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Slot free | schedule |  | Scheduled, no element | The first free slot gets ticks = duration / (owner float +0x1c * 0.01), the owner, speed 64.0 and arg. The ticks value is the number shown. | `riseHalf = 128`<br>`format = 0`<br>`visible = 0` |  | `d3_ScheduleActionTimer.c:22` |
| 1 | Scheduled, no element | update | `!onScreen` | Scheduled, no element | Owner not on screen: the function returns at once and later slots are not updated in this call. |  |  | `d2_UpdateFloatingStatTexts.c:40` |
| 2 | Scheduled, no element | update | `style == 1` | Text element exists | The element is created at (rect left + 0x10, rect top - 0x30 + speed). | `format = 2`<br>`visible = 1`<br>`riseHalf--` | `d3_GetObjectScreenRect` `sprintf` `d2_CreateShowTxtElement` `d2_SetSlotVisibility` | `d2_UpdateFloatingStatTexts.c:50` |
| 3 | Scheduled, no element | update | `style == 2` | Text element exists | Style 2: the text is a minus sign and the number between chars 0x5e and 0x5f. | `format = 3`<br>`visible = 1`<br>`riseHalf--` | `d3_GetObjectScreenRect` `sprintf` `d2_CreateShowTxtElement` `d2_SetSlotVisibility` | `d2_UpdateFloatingStatTexts.c:53` |
| 4 | Scheduled, no element | update |  | Text element exists | Any other style: the plain number. | `format = 1`<br>`visible = 1`<br>`riseHalf--` | `d3_GetObjectScreenRect` `sprintf` `d2_CreateShowTxtElement` `d2_SetSlotVisibility` | `d2_UpdateFloatingStatTexts.c:56` |
| 5 | Text element exists | update | `!onScreen` | Text element exists | Owner left the screen: the element is hidden and the function returns without advancing this or any later slot. | `visible = 0` | `d2_SetSlotVisibility` | `d2_UpdateFloatingStatTexts.c:42` |
| 6 | Text element exists | update | `riseHalf <= 1` | 0 Slot free | The number has finished rising and disappears. Its speed reached 0: the element is destroyed, ticks = 0, handle = -1, owner = 0. | `riseHalf = 0`<br>`visible = 0` | `d2_PositionControl` `d2_DestroyElement` | `d2_UpdateFloatingStatTexts.c:67` |
| 7 | Text element exists | update |  | Text element exists | The element follows the owner and the offset shrinks by 0.5. | `visible = 1`<br>`riseHalf--` | `d3_GetObjectScreenRect` `d2_PositionControl` `d2_SetSlotVisibility` | `d2_UpdateFloatingStatTexts.c:61` |
| 8 | Scheduled, no element | clear-all |  | 0 Slot free | Slot without element: ticks and owner are reset. | `riseHalf = 0`<br>`visible = 0` |  | `d3_ClearActionTimers.c:24` |
| 9 | Text element exists | clear-all |  | 0 Slot free | All floating numbers are removed from the screen at once. For each of the 16 slots the element is destroyed if there is one, handle = -1, ticks = 0, owner = 0. | `riseHalf = 0`<br>`visible = 0` | `d2_DestroyElement` | `d3_ClearActionTimers.c:21` |
| 10 | 0 Slot free | clear-all |  | 0 Slot free | A free slot is rewritten with the same free values. |  |  | `d3_ClearActionTimers.c:24` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `schedule` | d3_ScheduleActionTimer(owner, duration, arg) | A character loses or gains something and a number shall float up above it. |
| `update` | d2_UpdateFloatingStatTexts() | Called from the cutscene wait loops and the duel prompt loop. |
| `clear-all` | d3_ClearActionTimers() | The scene ends and all floating numbers are removed at once. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `onScreen` | input | bool | 1 |  | d3_GetObjectScreenRect succeeded for the owner's 3D object. |
| `style` | input | int | 0 | 0 = plain number, 1 = 1: minus number in chars 0x5c and 0x5d, 2 = 2: minus number in chars 0x5e and 0x5f | Slot field arg (+0x10), the third argument of d3_ScheduleActionTimer. |
| `riseHalf` | internal | int | 0 | 0..128 | Slot field speed (+0x00, float) times 2. Starts at 64.0 and drops by 0.5 per update. It is added to the text Y position. |
| `format` | output | int | 0 | 0 = none, 1 = %i, 2 = %c-%i%c with 0x5c, 0x5d, 3 = %c-%i%c with 0x5e, 0x5f | Format used for the text element. |
| `visible` | output | bool | 0 |  | Visibility of the text element. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateFloatingStatTexts` | C source | RELOC | GOLDTL `0x004cfca0` | [`d2_UpdateFloatingStatTexts.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateFloatingStatTexts.c) |
| `d3_ScheduleActionTimer` | C source | RELOC | GOLDTL `0x004cfc40` | [`d3_ScheduleActionTimer.c`](../../../../src/Develop/Units/d3/d3_ScheduleActionTimer.c) |
| `d3_ClearActionTimers` | C source | RELOC | GOLDTL `0x004cfe20` | [`d3_ClearActionTimers.c`](../../../../src/Develop/Units/d3/d3_ClearActionTimers.c) |
| `d2_UpdateFloatingStatTexts` | C source | RELOC | GOLD `0x004cee20` | [`d2_UpdateFloatingStatTexts.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateFloatingStatTexts.c) |

## Notes

- The machine shows one slot. The speed field is a float. The model keeps it as an integer count of half units.
- If d2_CreateShowTxtElement returns -1 the slot stays without an element, still loses 0.5 per update and a new create is tried on the next update; when its speed reaches 0 the code calls d2_DestroyElement(-1) (line 66). The model does not show that failure.
- d3_ScheduleActionTimer does nothing when all 16 slots are in use.
- d2_UpdateFloatingStatTexts: GOLD 0x004cee20, GOLDDE 0x004cee20, GOLDTL 0x004cfca0 and GOLDDETL 0x004bd180. d3_ScheduleActionTimer: GOLD 0x004cedc0, GOLDDE 0x004cedc0, GOLDTL 0x004cfc40 and GOLDDETL 0x004bd120. d3_ClearActionTimers: GOLD 0x004cefa0, GOLDDE 0x004cefa0, GOLDTL 0x004cfe20 and GOLDDETL 0x004bd300.
- d2_UpdateFloatingStatTexts (GOLD 0x004cee20) is the GOLD version on the same slots. Its unstyled text is "-%i" where the other editions show the plain number.
- d3_ScheduleActionTimer does not write the handle; it relies on the -1 left by expiry or d3_ClearActionTimers. When duration / (owner +0x1c * 0.01) truncates to 0 the slot keeps ticks 0 and stays free although owner, speed and arg were written.
