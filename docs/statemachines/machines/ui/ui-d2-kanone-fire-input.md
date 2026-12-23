# Kanone (cannon) fire trigger

Generated from [`data/ui/ui-d2-kanone-fire-input.json`](../../data/ui/ui-d2-kanone-fire-input.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Fight and cannon screens](map-ui-combat.md)

Decides once per frame whether the cannon of the Kanone screen fires. A shot needs the view ramp at rest and either a click on the fire control or a pending fire key. After a shot the trigger is locked until the recoil time has passed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-kanone-fire-input)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 7 | `cannon->f_7c` |

Reviewed: a second reader compared every transition with the code.

![Kanone (cannon) fire trigger](../../svg/ui/ui-d2-kanone-fire-input.svg)

```mermaid
stateDiagram-v2
    state "0 Ready to fire" as s0
    state "1 Shot under way" as s1
    [*] --> s0
    s0 --> s0: check [moving]
    s0 --> s1: check [fire_clicked || key_pending]
    s0 --> s0: check
    s1 --> s1: check
    s1 --> s0: aim-update [recoil_over]
    s1 --> s1: aim-update
    s0 --> s0: aim-update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Ready to fire | `0` | initial | The cannon is loaded. A fire command is accepted while the view ramp is at rest (at most 0.01). |  |
| 1 Shot under way | `1` | normal | The cannon has fired. Further fire commands are ignored during the recoil. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Ready to fire | check | `moving` | 0 Ready to fire | The view ramp is raised, so the cannon may not fire. A pending key stays pending. |  |  | `d2_CheckKanoneFireInput.c:12` |
| 1 | 0 Ready to fire | check | `fire_clicked \|\| key_pending` | 1 Shot under way | The player fires with the button or the key. The shot time is stamped, the pending key is cleared and the caller launches the ball (d2_FireKanone). | `shots++` |  | `d2_CheckKanoneFireInput.c:13` |
| 2 | 0 Ready to fire | check |  | 0 Ready to fire | The player gives no fire command, so the loaded cannon waits. |  |  | `d2_CheckKanoneFireInput.c:26` |
| 3 | 1 Shot under way | check |  | 1 Shot under way | A shot is under way, so the trigger does nothing. |  |  | `d2_CheckKanoneFireInput.c:12` |
| 4 | 1 Shot under way | aim-update | `recoil_over` | 0 Ready to fire | 0x54 game ticks after the shot the cannon is ready again; the scene object +0x9c is put back to the position stored at 0x665f28. |  |  | `0x00587db4` |
| 5 | 1 Shot under way | aim-update |  | 1 Shot under way | The recoil is still running. |  |  | `0x00587da6` |
| 6 | 0 Ready to fire | aim-update |  | 0 Ready to fire | While ready the camera update only refreshes the aim matrices. |  |  | `0x00587d8c` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `check` | d2_CheckKanoneFireInput(cannon) | The cannon screen asks once per frame whether the player fired. |
| `aim-update` | d3_UpdateCannonAimCamera(cannon) | The cannon camera update runs once per frame and also tracks the recoil time. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `moving` | input | bool | 0 |  | Cannon field +0x20, the view ramp of ui-d2-kanone-shift-ramp, is above 0.01. |
| `fire_clicked` | input | bool | 0 |  | d2_DialogButtonAction is not -1 and d2_CurrentElementId is the fire control (+0xb8). |
| `key_pending` | input | bool | 0 |  | d2_KanoneFireKeyPending: the key with DirectInput scan code 0x32 (M) was pressed. |
| `recoil_over` | input | bool | 0 |  | Shot time (+0x78) plus 0x54 game ticks is not above the frame tick (+0x6c). |
| `shots` | output | int | 0 |  | Shots released. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_CheckKanoneFireInput` | C source | RELOC | GOLDTL `0x00587f90` | [`d2_CheckKanoneFireInput.c`](../../../../src/Develop/Units/d2.v1/d2_CheckKanoneFireInput.c) |
| `d3_UpdateCannonAimCamera` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00587a50` | [`d3_UpdateCannonAimCamera.c`](../../../../src/Develop/Units/d3/d3_UpdateCannonAimCamera.c) |

## Notes

- d2_CheckKanoneFireInput is RELOC in GOLD (0x0057f8e0), GOLDDETL (0x0056dc50) and GOLDTL.
- The reset of field +0x7c is in d3_UpdateCannonAimCamera (SIZE_MISMATCH in all editions, GOLDTL 0x00587a50): flag test at 0x00587d87, compare of +0x78 plus 0x54 with +0x6c at 0x00587da4, flag and shot time cleared at 0x00587db4 and 0x00587db7. The whole GOLDTL listing was searched for +0x78 and +0x7c: the only other accesses are reads of +0x7c at 0x00587b2c, 0x00587d81 and 0x00587d91; the remaining code places the aim camera and does not touch the shot state.
- d2_KanoneFireKeyPending (GOLDTL 0x14cf732) is entry 0x32 of the key down array at 0x14cf700, which io_PollKeyboardInput (GOLDTL 0x004124b0, RELOC) indexes with the DirectInput scan code: set to 1 on key down (0x00412508), 0 on key up (0x00412518). Scan code 0x32 is DIK_M, the M key position. GOLDDETL uses 0x1474632 = 0x1474600 + 0x32. The only other references are in d2_CheckKanoneFireInput (0x00587fc9, 0x00587fde, 0x00587fe6), which clears it when it fires, so a held key fires once per press.
- The cannon clock +0x6c is gm_GameTicks, copied at the start of each frame (d2_RunKanoneUI.c:306, RELOC); gm_GameTicks advances once per 14 ms timer callback, so the 0x54 tick lock lasts about 1.2 s.
