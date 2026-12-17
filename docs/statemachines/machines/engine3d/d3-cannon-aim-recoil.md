# Cannon aiming view recoil

Generated from [`data/engine3d/d3-cannon-aim-recoil.json`](../../data/engine3d/d3-cannon-aim-recoil.json). Do not edit.

[Atlas](../../README.md) / [engine3d](README.md) / [All systems of the game](../app/game-systems.md) / [3D engine overview](engine3d-overview.md) / [Camera and view](map-engine3d-camera.md) / [Player camera controller](d3-camera-controller.md)

In the cannon minigame (d2_RunKanoneUI) the camera looks along the barrel. d3_UpdateCannonAimCamera rebuilds that view every frame and, after a shot, plays a recoil: the cannon model (node +0x98) is pushed back along the horizontal aim direction, rising over the first four ticks and returning over the rest of 0x54 (84) ticks. The camera itself is not shaken, and the aim vectors are frozen while the recoil plays.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/d3-cannon-aim-recoil)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 3 (Component) | 3 | 6 |  |

Reviewed: a second reader compared every transition with the code.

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
| Recoil kick | `1` | normal | First four ticks after the shot: the cannon model is pushed back with rising strength (0.25 per tick of 50 units scaled by 1 - elevation / maximum). |  |
| Recoil settling | `1` | normal | The rest of the 84 ticks: the push back decays with the square of 1 - (elapsed - 4) * 0.0125 until the cannon is back in place. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Aiming | shot |  | Recoil kick | The player fires. d2_CheckKanoneFireInput sets the flag and the start tick when no recoil is playing and the charge +0x20 is at most 0.01; this function only reads the flag. | `recoil = 1` |  | `0x00587a50` |
| 1 | Recoil kick | frame | `elapsed < 4` | Recoil kick | The kick ramps up over the first four ticks so the jolt is visible but not instant. The aim vectors are not rebuilt while the flag is set. |  | `d3_NormalizeVector` `d3_SetNodePosition` | `0x00587dd9` |
| 2 | Recoil kick | frame |  | Recoil settling | Tick 4 is the peak of the push back; from here the cannon starts to return. |  | `d3_NormalizeVector` `d3_SetNodePosition` | `0x00587dfa` |
| 3 | Recoil settling | frame | `elapsed >= 84` | Aiming | 84 ticks after the shot the recoil is over: the flag and the start tick are cleared, node +0x9c returns to its rest offset and the cannon to its base position, so the player can fire again. | `recoil = 0` | `d3_SetNodePosition` | `0x00587db4` |
| 4 | Recoil settling | frame |  | Recoil settling | The cannon is still returning to its place. |  | `d3_NormalizeVector` `d3_SetNodePosition` | `0x00587dfa` |
| 5 | Aiming | frame |  | Aiming | No recoil: the aim view and the aim vectors (d3_UpdateCannonAimMatrices, called twice, 0x00587b37 and 0x00587d8c) are rebuilt from the current barrel angles and the cannon sits at its base position. |  | `d3_UpdateCannonAimMatrices` | `0x00587a50` |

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
- The four tick ramp test is at 0x00587dd9 (start + 4 > now, unsigned) and the decay at 0x00587dfa to 0x00587e1f. d3_UpdateCannonAimMatrices runs only while +0x7c is 0 (0x00587b34, 0x00587d89), so the aim vectors stay frozen during the recoil.
- d3_UpdateCannonAimMatrices (RELOC, 73 bytes) rebuilds the two aim matrices from the state and keeps no state of its own.
