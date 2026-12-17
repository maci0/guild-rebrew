# Debug key mode

Generated from [`data/game-rules/debug-key-mode.json`](../../data/game-rules/debug-key-mode.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Missions, scripts and debug keys](map-game-rules-missions.md)

gm_DispatchDebugMode (GoldTL) routes a pressed key to one of three sets of developer hotkeys. Numpad 0, 1 and 2 select the set, and the choice is kept in gm_CachedDebugMode for later keys.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/debug-key-mode)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 2 (Feature) | 3 | 6 | `gm_CachedDebugMode` |

Reviewed: a second reader compared every transition with the code.

![Debug key mode](../../svg/game-rules/debug-key-mode.svg)

```mermaid
stateDiagram-v2
    state "0 Subsystem toggles" as s0
    state "1 Action tests" as s1
    state "2 d2 hotkeys" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: key [scancode == 0x4f]
    any_state --> s2: key [scancode == 0x50]
    any_state --> s0: key [scancode == 0x52]
    s0 --> s0: key
    s1 --> s1: key
    s2 --> s2: key
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Subsystem toggles | `0` | initial | Keys switch whole subsystems of the game on and off. | [Debug subsystem toggles](debug-subsystem-toggles.md) |
| 1 Action tests | `1` | normal | Keys open game dialogs and trigger actions for testing. | [Debug action test keys](debug-action-keys.md) |
| 2 d2 hotkeys | `2` | normal | Keys go to d2_DispatchDebugHotkey, the interface module's own debug keys. That function was not read. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | key | `scancode == 0x4f` | 1 Action tests | Numpad 1 selects the action test keys. The same key press is then passed to that set. |  | `gm_DispatchDebugActionKeys` | `gm_DispatchDebugMode.c:19` |
| 1 | any state | key | `scancode == 0x50` | 2 d2 hotkeys | Numpad 2 selects the interface debug keys. |  | `d2_DispatchDebugHotkey` | `gm_DispatchDebugMode.c:22` |
| 2 | any state | key | `scancode == 0x52` | 0 Subsystem toggles | Numpad 0 selects the subsystem toggles. |  | `gm_DispatchDebugSubsystemKeys` | `gm_DispatchDebugMode.c:25` |
| 3 | 0 Subsystem toggles | key |  | 0 Subsystem toggles | Any other key is handled as a subsystem toggle key. |  | `gm_DispatchDebugSubsystemKeys` | `gm_DispatchDebugMode.c:29` |
| 4 | 1 Action tests | key |  | 1 Action tests | Any other key is handled as an action test key. |  | `gm_DispatchDebugActionKeys` | `gm_DispatchDebugMode.c:32` |
| 5 | 2 d2 hotkeys | key |  | 2 d2 hotkeys | Any other key is handled by the interface debug keys. |  | `d2_DispatchDebugHotkey` | `gm_DispatchDebugMode.c:35` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `key` | gm_DispatchDebugMode() | A key was pressed while debug keys are active. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `scancode` | input | int | 82 | 0..255 | io_LastKeyScancode. 0x52 is numpad 0, 0x4f numpad 1, 0x50 numpad 2. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_DispatchDebugMode` | C source | RELOC | GOLDTL `0x005365d0` | [`gm_DispatchDebugMode.c`](../../../../src/Develop/DieGildeAddOn/game/gm_DispatchDebugMode.c) |

## Sub-machines

- [Debug action test keys](debug-action-keys.md): Developer hotkeys of debug mode 1 (GoldTL). Each key opens one game dialog or triggers one action directly, mostly for the building selected in the town view.
- [Debug subsystem toggles](debug-subsystem-toggles.md): Developer hotkeys of debug mode 0 (GoldTL). Eight keys each flip one global enable flag for a subsystem (actions, simulation, AI, 2D, characters, scripts, 3D scene, panels) and show a banner. Four more keys run one shot test actions.

## Notes

- The comment in the C file names the keys O, P and R. The values 0x4f, 0x50 and 0x52 are read here as keyboard scancodes (numpad 1, 2, 0) because the two key handlers it calls switch on scancodes of the same variable (0x23 H for the he toggle, 0x1e A for the ai toggle).
- The function exists only in GoldTL (0x005365d0) and nothing in that release calls it: rebrew binary xrefs finds no call, jump or push of 0x005365d0, and the four byte address does not occur anywhere in Europa1400Gold_TL.exe, so no pointer table holds it either. A player of the release build cannot reach these hotkeys through it.
