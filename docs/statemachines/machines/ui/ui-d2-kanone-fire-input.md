# Kanone (cannon) fire trigger

Generated from [`data/ui/ui-d2-kanone-fire-input.json`](../../data/ui/ui-d2-kanone-fire-input.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Fight and cannon screens](map-ui-combat.md)

Decides once per frame whether the cannon of the Kanone screen fires. A shot needs the cannon to be at rest and either a click on the fire control or a pending fire key. After a shot the trigger is locked until the recoil time has passed.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-kanone-fire-input)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 2 | 7 | `cannon->f_7c` |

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
| 0 Ready to fire | `0` | initial | The cannon is loaded. A fire command is accepted once the barrel stands still. |  |
| 1 Shot under way | `1` | normal | The cannon has fired. Further fire commands are ignored during the recoil. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Ready to fire | check | `moving` | 0 Ready to fire | The barrel is still turning or tilting, so the cannon may not fire. A pending key stays pending. |  |  | `d2_CheckKanoneFireInput.c:11` |
| 1 | 0 Ready to fire | check | `fire_clicked \|\| key_pending` | 1 Shot under way | The player fires with the button or the key. The shot time is stamped, the pending key is cleared and the caller launches the ball (d2_FireKanone). | `shots++` |  | `d2_CheckKanoneFireInput.c:12` |
| 2 | 0 Ready to fire | check |  | 0 Ready to fire | The player gives no fire command, so the loaded cannon waits. |  |  | `d2_CheckKanoneFireInput.c:25` |
| 3 | 1 Shot under way | check |  | 1 Shot under way | A shot is under way, so the trigger does nothing. |  |  | `d2_CheckKanoneFireInput.c:11` |
| 4 | 1 Shot under way | aim-update | `recoil_over` | 0 Ready to fire | 0x54 clock units after the shot the cannon is ready again and the barrel returns to its rest position. |  |  | `0x00587db4` |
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
| `moving` | input | bool | 0 |  | Cannon field +0x20 is above 0.01. The barrel is still moving. |
| `fire_clicked` | input | bool | 0 |  | d2_DialogButtonAction is not -1 and d2_CurrentElementId is the fire control (+0xb8). |
| `key_pending` | input | bool | 0 |  | d2_KanoneFireKeyPending. |
| `recoil_over` | input | bool | 0 |  | Shot time (+0x78) plus 0x54 is not above the cannon clock (+0x6c). |
| `shots` | output | int | 0 |  | Shots released. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_CheckKanoneFireInput` | C source | RELOC | GOLDTL `0x00587f90` | [`d2_CheckKanoneFireInput.c`](../../../../src/Develop/Units/d2.v1/d2_CheckKanoneFireInput.c) |
| `d3_UpdateCannonAimCamera` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00587a50` | [`d3_UpdateCannonAimCamera.c`](../../../../src/Develop/Units/d3/d3_UpdateCannonAimCamera.c) |

## Notes

- d2_CheckKanoneFireInput is RELOC in GOLD (0x0057f8e0), GOLDDETL (0x0056dc50) and GOLDTL.
- The reset of field +0x7c is in d3_UpdateCannonAimCamera (SIZE_MISMATCH in all editions, GOLDTL 0x00587a50). The GOLDTL listing was read for that part only: flag test at 0x00587d87, compare of +0x78 plus 0x54 with +0x6c at 0x00587da4, flag and shot time cleared at 0x00587db4 and 0x00587db7. The rest of that function was not read.
- No writer that sets d2_KanoneFireKeyPending was found in the C sources. The key that sets it is unknown.
- The unit of the cannon clock (+0x6c) was not established.
