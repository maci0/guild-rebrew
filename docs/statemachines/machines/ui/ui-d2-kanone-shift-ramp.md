# Kanone view pull-back key ramp

Generated from [`data/ui/ui-d2-kanone-shift-ramp.json`](../../data/ui/ui-d2-kanone-shift-ramp.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Fight and cannon screens](map-ui-combat.md) / [Kanone (cannon) aiming screen](ui-d2-kanone-ui.md)

Ramp value at +0x20 of the Kanone (cannon) state. It rises while the O key (scan code 0x18, global d2_KanoneShiftSpeedKey) is down and falls twice as fast when it is up. The ramp pulls the aim camera back, and the fire button of the cannon dialog is only enabled while the value is at most 0.01.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-kanone-shift-ramp)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 6 | `state->f_20` |

Reviewed: a second reader compared every transition with the code.

![Kanone view pull-back key ramp](../../svg/ui/ui-d2-kanone-shift-ramp.svg)

```mermaid
stateDiagram-v2
    state "0.0" as s0
    state "Between 0 and 1" as s1
    state "1.0" as s2
    [*] --> s0
    s0 --> s1: frame [!locked && shift]
    s1 --> s2: frame [!locked && shift && level + 8 ≥ 100]
    s1 --> s1: frame [!locked && shift]
    s1 --> s0: frame [!locked && level - 16 ≤ 0]
    s1 --> s1: frame [!locked]
    s2 --> s1: frame [!locked && !shift]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0.0 | `0.0` | initial | Reset to 0.0 by d2_RunKanoneUI when the dialog opens. |  |
| Between 0 and 1 |  | normal | The ramp is strictly between 0.0 and 1.0. The fire button is disabled. |  |
| 1.0 | `1.0` | normal | The ramp is clamped at 1.0 while the key stays down. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0.0 | frame | `!locked && shift` | Between 0 and 1 | Key down: the ramp starts to rise by dt * 0.8. | `level = 8`<br>`fire_allowed = 0` |  | `0x005875e6` |
| 1 | Between 0 and 1 | frame | `!locked && shift && level + 8 >= 100` | 1.0 | Clamp to the float 1.0 at 0x6628a0. | `level = 100` |  | `0x00587633` |
| 2 | Between 0 and 1 | frame | `!locked && shift` | Between 0 and 1 | Key still down: rise by dt * 0.8. | `level += 8` |  | `0x005875e6` |
| 3 | Between 0 and 1 | frame | `!locked && level - 16 <= 0` | 0.0 | Clamp to the float 0.0 at 0x6628a8. | `level = 0`<br>`fire_allowed = 1` |  | `0x00587640` |
| 4 | Between 0 and 1 | frame | `!locked` | Between 0 and 1 | The player has let go of the key, so the value falls back towards 0, where the cannon may fire again. It falls by dt * 1.6. | `level -= 16` |  | `0x005875f1` |
| 5 | 1.0 | frame | `!locked && !shift` | Between 0 and 1 | Key released at full ramp: start to fall by dt * 1.6. | `level -= 16` |  | `0x005875f1` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `frame` | d2_UpdateKanoneCamera(state, dt) | One call from the d2_RunKanoneUI frame loop, modelled with dt = 0.1 s. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `locked` | input | bool | 0 |  | Field +0x7c of the cannon state is nonzero. The ramp is not updated. |
| `shift` | input | bool | 0 |  | d2_KanoneShiftSpeedKey (byte at 0x14cf718): the key with DirectInput scan code 0x18 (O) is down. |
| `level` | internal | int | 0 | 0..100 | Ramp in percent. One frame event stands for dt = 0.1 s: +8 while the key is down, -16 otherwise. |
| `fire_allowed` | output | bool | 1 |  | The ramp is at most 0.01, one of the conditions for the fire button in d2_UpdateKanoneDialog. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateKanoneCamera` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005875c0` | [`d2_UpdateKanoneCamera.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateKanoneCamera.c) |
| `d2_UpdateKanoneDialog` | C source | RELOC | GOLDTL `0x00588200` | [`d2_UpdateKanoneDialog.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateKanoneDialog.c) |

## Notes

- Native: value += dt * 0.8 (float at 0x662948) with the key down, value -= dt * 1.6 (float at 0x665f50) otherwise, then clamped to 0.0 .. 1.0. The float values were read from the GOLDTL binary.
- d2_UpdateKanoneDialog.c:216 enables the fire button only when f_20 <= 0.01f. fire_allowed here is that single condition; the other conditions are in ui-d2-kanone-dialog-controls.
- Readers of +0x20: d2_CheckKanoneFireInput and d2_UpdateKanoneDialog (lines 80 and 216) for the fire button, and d3_UpdateCannonAimCamera (GOLDTL 0x00587ca5, 0x00587cbe, 0x00587cd7, 0x00587d26), which raises the camera and moves it back along the vector +0x24/+0x28/+0x2c by ((k * d1 + 50) * ramp) and shifts the pitch blend, so a held key pulls the view back from the barrel. The key byte d2_KanoneShiftSpeedKey (0x14cf718) is entry 0x18 of the key down array 0x14cf700 that io_PollKeyboardInput fills by DirectInput scan code; 0x18 is DIK_O, the O key position (GOLDDETL 0x1474618 = 0x1474600 + 0x18).
