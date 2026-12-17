# Debug sit toggle (A key)

Generated from [`data/runtime/runtime-debug-sit-toggle.json`](../../data/runtime/runtime-debug-sit-toggle.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md) / [Debug hotkey dispatch](runtime-d2-debug-hotkey-dispatch.md)

The A debug key keeps a marker byte in the local player's entity slot and flips it between 0 and 0x0f on every press. With a person selected, the press also cancels that person's queued actions and makes the person stand up when seated or sit down when standing.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-debug-sit-toggle)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 6 | `gm_EntitySlotTable[local].+0x166` |

Reviewed: a second reader compared every transition with the code.

![Debug sit toggle (A key)](../../svg/runtime/runtime-debug-sit-toggle.svg)

```mermaid
stateDiagram-v2
    state "Marker clear" as s0
    state "Marker set" as s1
    [*] --> s0
    s0 --> s1: press-a [person_selected && seated]
    s0 --> s1: press-a [person_selected]
    s0 --> s1: press-a
    s1 --> s0: press-a [person_selected && seated]
    s1 --> s0: press-a [person_selected]
    s1 --> s0: press-a
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Marker clear | `0` | initial | Byte +0x166 of the local player's slot is 0, so the player holds no public office. The D debug key always skips the local player's own slot (0x00535f54), so this byte does not change what D picks. |  |
| Marker set | `15` | normal | Byte +0x166 of the local player's slot is 0x0f. The game reads this byte as the public office held (gs_StartCourtTrial.c:83 and :104 test it for offices 13 and 0x11), so the key gives the player office 0x0f; which office that is was not checked against the office names. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Marker clear | press-a | `person_selected && seated` | Marker set | The marker is set and the seated person stands up. | `marker = 15`<br>`anim = 1` | `ch_CancelActionQueue` `ch_QueueStandUpAnimation` | `0x005364d7` |
| 1 | Marker clear | press-a | `person_selected` | Marker set | The marker is set and the standing person sits down and starts the seated writing loop. | `marker = 15`<br>`anim = 2` | `ch_CancelActionQueue` `CreateAnimationEvent` `ch_QueuePlayAnimation` | `0x005364d7` |
| 2 | Marker clear | press-a |  | Marker set | No person is selected, so only the marker changes. | `marker = 15`<br>`anim = 0` |  | `0x005364b7` |
| 3 | Marker set | press-a | `person_selected && seated` | Marker clear | The marker is cleared and the seated person stands up. | `marker = 0`<br>`anim = 1` | `ch_CancelActionQueue` `ch_QueueStandUpAnimation` | `0x005364d7` |
| 4 | Marker set | press-a | `person_selected` | Marker clear | The marker is cleared and the standing person sits down. | `marker = 0`<br>`anim = 2` | `ch_CancelActionQueue` `CreateAnimationEvent` `ch_QueuePlayAnimation` | `0x005364d7` |
| 5 | Marker set | press-a |  | Marker clear | No person is selected, so only the marker changes. | `marker = 0`<br>`anim = 0` |  | `0x005364b7` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `press-a` | Scancode 0x1e in debug mode 2 | The developer presses A. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `person_selected` | input | bool | 1 |  | d2_SelectedPerson != 0. |
| `seated` | input | bool | 0 |  | Bit 0x10 of byte +0x8c in the selected person's character object: the character is sitting. |
| `marker` | internal | int | 0 | 0 = clear, 15 = 0x0f set | Byte +0x166 of the local player's slot, the public office held (0 none). |
| `anim` | output | int | 0 | 0 = none, 1 = stand up (sitzend/aufstehen), 2 = sit down, then seated writing (sitzend/hinsetzen, sitzend/sitz_schreiben) | Animation queued by the press. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_DispatchDebugHotkey` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00535ec0` | [`d2_DispatchDebugHotkey.c`](../../../../src/Develop/Units/m_alloc/d2_DispatchDebugHotkey.c) |

## Notes

- Native: the toggle is at 0x00536498 to 0x005364a9 (0 becomes 0x0f, anything else becomes 0), the selected person test at 0x005364b7 and the seated bit test at 0x005364d7.
- The marker and the sit or stand choice are independent: the animation depends only on the character's seated bit.
