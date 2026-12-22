# Keyboard poll and key repeat

Generated from [`data/app/app-io-keyboard-repeat.json`](../../data/app/app-io-keyboard-repeat.json). Do not edit.

[Atlas](../../README.md) / [app](README.md) / [All systems of the game](game-systems.md) / [Client program overview](app-overview.md) / [Per-frame input polling order](app-io-input-frame-poll.md)

io_PollKeyboardInput drains the buffered DirectInput keyboard events, keeps a key-down table, and reports at most one key per frame in io_LastKeyScancode. A key that stays down is reported again by the game's own repeat timer: first after 15 timer ticks, then every 6 ticks, measured with tb_TimerTicks.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/app-io-keyboard-repeat)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Keyboard poll and key repeat](../../svg/app/app-io-keyboard-repeat.svg)

```mermaid
stateDiagram-v2
    state "No repeat key" as s0
    state "Initial repeat delay" as s1
    state "Repeating" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: key-down [!suspended]
    s0 --> s0: key-down
    s1 --> s0: poll [!held]
    s2 --> s0: poll [!held]
    s1 --> s2: poll [now ＞ stamp + 5]
    s2 --> s2: poll [now ＞ stamp + 5]
    s1 --> s1: poll
    s2 --> s2: poll
    s0 --> s0: poll
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No repeat key | `0` | initial | No key is being held for repeat. io_RepeatKeyTick holds the sentinel 0x4e729fff. |  |
| Initial repeat delay |  | normal | A key was just pressed and reported once. It must stay down for 15 ticks before it repeats. |  |
| Repeating |  | normal | The held key is reported again every 6 ticks, for example to scroll a list or move a text cursor. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | key-down | `!suspended` | Initial repeat delay | A key press is reported to the frame and becomes the repeat candidate. The stamp is set 9 ticks ahead, which lengthens the first wait. | `repeat_key = key`<br>`stamp = now + 9`<br>`last_key = key` |  | `io_PollKeyboardInput.c:89` |
| 1 | No repeat key | key-down |  | No repeat key | Input is suspended, so the press is discarded. | `last_key = 0` |  | `io_PollKeyboardInput.c:77` |
| 2 | Initial repeat delay | poll | `!held` | No repeat key | The key was released before it repeated. | `repeat_key = 0`<br>`stamp = 0x4e729fff`<br>`last_key = 0` |  | `io_PollKeyboardInput.c:106` |
| 3 | Repeating | poll | `!held` | No repeat key | The key was released; repeating stops. | `repeat_key = 0`<br>`stamp = 0x4e729fff`<br>`last_key = 0` |  | `io_PollKeyboardInput.c:106` |
| 4 | Initial repeat delay | poll | `now > stamp + 5` | Repeating | The key was held long enough: it is reported again and the fast repeat begins. | `last_key = repeat_key`<br>`stamp = now` |  | `io_PollKeyboardInput.c:101` |
| 5 | Repeating | poll | `now > stamp + 5` | Repeating | Another repeat of the held key. | `last_key = repeat_key`<br>`stamp = now` |  | `io_PollKeyboardInput.c:101` |
| 6 | Initial repeat delay | poll |  | Initial repeat delay | Still waiting; this frame sees no key. | `last_key = 0` |  | `io_PollKeyboardInput.c:64` |
| 7 | Repeating | poll |  | Repeating | Between two repeats; this frame sees no key. | `last_key = 0` |  | `io_PollKeyboardInput.c:64` |
| 8 | No repeat key | poll |  | No repeat key | No key is pressed or held, so the game gets no key in this frame. | `last_key = 0` |  | `io_PollKeyboardInput.c:64` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `key-down` | Poll with a new key press in the buffer | The keyboard poll found a key that was newly pressed by the player. |
| `poll` | Poll without a new key press | The keyboard poll ran and found no newly pressed key; a held key may repeat. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `key` | input | int | 30 |  | Scan code of the last key-down event in the buffer. |
| `held` | input | bool | 1 |  | The repeat key is still marked down in the key-down table. |
| `now` | input | int | 0 |  | tb_TimerTicks. |
| `suspended` | input | bool | 0 |  | io_InputSuspended. Key events are read but ignored. |
| `repeat_key` | internal | int | 0 |  | io_RepeatKeyScancode. |
| `stamp` | internal | int | 1316134911 |  | io_RepeatKeyTick. |
| `last_key` | output | int | 0 |  | io_LastKeyScancode for this frame. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `io_PollKeyboardInput` | C source | RELOC | GOLDTL `0x004124b0` | [`io_PollKeyboardInput.c`](../../../../src/Develop/DieGildeAddOn/game/io_PollKeyboardInput.c) |

## Notes

- RELOC in GoldTL (0x4124b0); NEAR_MATCHING in Gold (0x4112e0) and GoldDETL (0x411000). Gold reads DirectInput 7 event records of 0x10 bytes, the others 0x14 bytes.
- Key-up events clear the key-down table entry and set the matching entry of a key-up table (0x14cf960 in GoldTL). Nothing in this function clears the key-up table.
- While io_InputSuspended is set a key that is already repeating keeps repeating, because the repeat part of the function does not test the flag. The machine shows the suspended case only for the idle state.
- The length of one tb_TimerTicks tick is not defined in this file.
