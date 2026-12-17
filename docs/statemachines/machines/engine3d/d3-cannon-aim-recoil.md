# Cannon aiming view recoil

Generated from [`data/engine3d/d3-cannon-aim-recoil.json`](../../data/engine3d/d3-cannon-aim-recoil.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Camera and view](map-engine3d-camera.md) / [Player camera controller](d3-camera-controller.md)

In the cannon minigame (d2_RunKanoneUI) the camera looks along the barrel. d3_UpdateCannonAimCamera rebuilds that view every frame and, after a shot, plays a recoil: the view kicks back for the first four ticks and settles over the rest of 0x54 (84) ticks.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-cannon-aim-recoil)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 6 |  |

Not yet reviewed by a second reader.

![Cannon aiming view recoil](../../svg/engine3d/d3-cannon-aim-recoil.svg)

```mermaid
stateDiagram-v2
    state "Aiming" as s0
    state "Recoil kick" as s1
    state "Recoil settling" as s2
    [*] --> s0
    s0 --> s1: shot
    s1 --> s1: frame [elapsed ＜ 4]
    s1 --> s2: frame
    s2 --> s0: frame [elapsed ≥ 84]
    s2 --> s2: frame
    s0 --> s0: frame
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Aiming | `0` | initial | The view follows the barrel angles the player sets. No shake. |  |
| Recoil kick | `1` | normal | First four ticks after the shot: the view is thrown back with rising strength. |  |
| Recoil settling | `1` | normal | The rest of the 84 ticks: the offset decays until the view is back on the barrel line. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Aiming | shot |  | Recoil kick | The player fires. The setter is in the cannon UI not covered by this machine; this function only reads the flag. | `recoil = 1` |  | `0x00587a50` |
| 1 | Recoil kick | frame | `elapsed < 4` | Recoil kick | The kick ramps up over the first four ticks so the jolt is visible but not instant. |  | `d3_UpdateCannonAimMatrices` | `0x00587a50` |
| 2 | Recoil kick | frame |  | Recoil settling | The kick has peaked and the view starts to swing back. |  | `d3_UpdateCannonAimMatrices` | `0x00587a50` |
| 3 | Recoil settling | frame | `elapsed >= 84` | Aiming | 84 ticks after the shot the recoil is over and the flag is cleared, so the player can aim steadily again. | `recoil = 0` | `d3_UpdateCannonAimMatrices` | `0x00587db4` |
| 4 | Recoil settling | frame |  | Recoil settling | The view is still swinging back. |  | `d3_UpdateCannonAimMatrices` | `0x00587a50` |
| 5 | Aiming | frame |  | Aiming | No recoil: the aim view is rebuilt from the current barrel angles. |  | `d3_UpdateCannonAimMatrices` | `0x00587a50` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `shot` | Cannon fired | The cannon UI sets +0x7c and stores the start tick in +0x78 when the player fires. |
| `frame` | d3_UpdateCannonAimCamera(state) | Called every frame of the cannon UI. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `elapsed` | input | int | 0 | 0..200 | Current tick (+0x6c) minus the recoil start tick (+0x78). |
| `recoil` | internal | bool | 0 |  | Field +0x7c of the cannon UI state: a recoil is playing. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d3_UpdateCannonAimCamera` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00587a50` | [`d3_UpdateCannonAimCamera.c`](../../../../src/Develop/Units/d3/d3_UpdateCannonAimCamera.c) |
| `d3_UpdateCannonAimMatrices` | C source | RELOC | GOLDTL `0x00587f40` | [`d3_UpdateCannonAimMatrices.c`](../../../../src/Develop/Units/d3/d3_UpdateCannonAimMatrices.c) |

## Notes

- C status SIZE_MISMATCH in all editions (GOLD 0x0057f3a0, GOLDDETL 0x0056d710). Read from GOLDTL bytes: the recoil flag at +0x7c, start tick +0x78, current tick +0x6c and the end test (start + 0x54 <= now) with the flag clear at 0x00587db4.
- Unverified remainder: the exact addresses of the four tick ramp test and of the decay curve were not noted, so those transitions cite the function entry; the curve shape comes from the C text.
- d3_UpdateCannonAimMatrices (RELOC, 73 bytes) rebuilds the two aim matrices from the state and keeps no state of its own.
