# Particle emitter mode bits (script commands)

Generated from [`data/runtime/runtime-emitter-mode-flags.json`](../../data/runtime/runtime-emitter-mode-flags.json). Do not edit.

[Atlas](../../README.md) / [runtime](README.md) / [All systems of the game](../app/game-systems.md) / [Runtime services overview](runtime-overview.md)

Four script commands write the mode bits of an emitter object: a 5 bit texture mode, two unnamed flags, the is-trigger bit and the trigger-once bit, plus a scale. Each command first checks that its handle is a live allocator block and logs a script error otherwise. The files sit under Units/m_alloc by address, they are script command handlers.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/runtime-emitter-mode-flags)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| flags | 2 (Feature) | 2 | 20 | `emitter[0xd4] bit 7` |

Reviewed: a second reader compared every transition with the code.

![Particle emitter mode bits (script commands)](../../svg/runtime/runtime-emitter-mode-flags.svg)

```mermaid
stateDiagram-v2
    state "Plain emitter" as s0
    state "Trigger" as s1
    [*] --> s0
    s0 --> s0: set-flags [!handle_valid]
    s0 --> s0: set-texture-mode [!handle_valid]
    s0 --> s0: set-is-trigger [!handle_valid]
    s0 --> s0: set-trigger-once [!handle_valid]
    s0 --> s1: set-flags [arg_is_trigger]
    s0 --> s0: set-flags
    s0 --> s0: set-texture-mode
    s0 --> s1: set-is-trigger [arg_is_trigger]
    s0 --> s0: set-is-trigger
    s0 --> s0: set-trigger-once
    s1 --> s1: set-flags [!handle_valid]
    s1 --> s1: set-texture-mode [!handle_valid]
    s1 --> s1: set-is-trigger [!handle_valid]
    s1 --> s1: set-trigger-once [!handle_valid]
    s1 --> s1: set-flags [arg_is_trigger]
    s1 --> s0: set-flags
    s1 --> s1: set-texture-mode
    s1 --> s1: set-is-trigger [arg_is_trigger]
    s1 --> s0: set-is-trigger
    s1 --> s1: set-trigger-once
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Plain emitter | `bit 7 of +0xd4 == 0` | initial | The is-trigger bit is clear. By its name the object acts as an ordinary emitter; the code that reads the bit is outside this slice. |  |
| Trigger | `bit 7 of +0xd4 == 1` | normal | The is-trigger bit is set. By its name the object fires on a trigger condition, once only when trigger-once is also set; the code that reads the bits is outside this slice. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Plain emitter | set-flags | `!handle_valid` | Plain emitter | The script passed something that is not a live object. The script error "invalid object" (or the invalid handle text of SetEmitterIsTrigger) is logged and nothing changes. | `script_error = 1` | `m_is_tracked` `evt_LogScriptError` | `SetEmitterFlags.c:29` |
| 1 | Plain emitter | set-texture-mode | `!handle_valid` | Plain emitter | The script passed something that is not a live object. The script error "invalid object" (or the invalid handle text of SetEmitterIsTrigger) is logged and nothing changes. | `script_error = 1` | `m_is_tracked` `evt_LogScriptError` | `SetEmitterTextureMode.c:30` |
| 2 | Plain emitter | set-is-trigger | `!handle_valid` | Plain emitter | The script passed something that is not a live object. The script error "invalid object" (or the invalid handle text of SetEmitterIsTrigger) is logged and nothing changes. | `script_error = 1` | `m_is_tracked` `evt_LogScriptError` | `SetEmitterIsTrigger.c:22` |
| 3 | Plain emitter | set-trigger-once | `!handle_valid` | Plain emitter | The script passed something that is not a live object. The script error "invalid object" (or the invalid handle text of SetEmitterIsTrigger) is logged and nothing changes. | `script_error = 1` | `m_is_tracked` `evt_LogScriptError` | `SetEmitterTriggerOnce.c:21` |
| 4 | Plain emitter | set-flags | `arg_is_trigger` | Trigger | The script sets the emitter scale (percent times 0.01) and all mode bits in one call. The emitter is a trigger afterwards. | `scale_percent = arg_scale`<br>`texture_mode = arg_texture_mode & 31`<br>`flag5 = arg_flag5`<br>`flag6 = arg_flag6`<br>`trigger_once = arg_trigger_once`<br>`script_error = 0` |  | `SetEmitterFlags.c:36` |
| 5 | Plain emitter | set-flags |  | Plain emitter | The script sets the emitter scale and all mode bits in one call. The emitter is not a trigger afterwards. | `scale_percent = arg_scale`<br>`texture_mode = arg_texture_mode & 31`<br>`flag5 = arg_flag5`<br>`flag6 = arg_flag6`<br>`trigger_once = arg_trigger_once`<br>`script_error = 0` |  | `SetEmitterFlags.c:36` |
| 6 | Plain emitter | set-texture-mode |  | Plain emitter | Only the 5 bit texture mode changes. | `texture_mode = arg_texture_mode & 31`<br>`script_error = 0` |  | `SetEmitterTextureMode.c:33` |
| 7 | Plain emitter | set-is-trigger | `arg_is_trigger` | Trigger | The script turns the trigger bit on. | `script_error = 0` |  | `SetEmitterIsTrigger.c:25` |
| 8 | Plain emitter | set-is-trigger |  | Plain emitter | The script turns the trigger bit off. | `script_error = 0` |  | `SetEmitterIsTrigger.c:25` |
| 9 | Plain emitter | set-trigger-once |  | Plain emitter | Only the trigger-once bit changes. | `trigger_once = arg_trigger_once`<br>`script_error = 0` |  | `SetEmitterTriggerOnce.c:24` |
| 10 | Trigger | set-flags | `!handle_valid` | Trigger | The script passed something that is not a live object. The script error "invalid object" (or the invalid handle text of SetEmitterIsTrigger) is logged and nothing changes. | `script_error = 1` | `m_is_tracked` `evt_LogScriptError` | `SetEmitterFlags.c:29` |
| 11 | Trigger | set-texture-mode | `!handle_valid` | Trigger | The script passed something that is not a live object. The script error "invalid object" (or the invalid handle text of SetEmitterIsTrigger) is logged and nothing changes. | `script_error = 1` | `m_is_tracked` `evt_LogScriptError` | `SetEmitterTextureMode.c:30` |
| 12 | Trigger | set-is-trigger | `!handle_valid` | Trigger | The script passed something that is not a live object. The script error "invalid object" (or the invalid handle text of SetEmitterIsTrigger) is logged and nothing changes. | `script_error = 1` | `m_is_tracked` `evt_LogScriptError` | `SetEmitterIsTrigger.c:22` |
| 13 | Trigger | set-trigger-once | `!handle_valid` | Trigger | The script passed something that is not a live object. The script error "invalid object" (or the invalid handle text of SetEmitterIsTrigger) is logged and nothing changes. | `script_error = 1` | `m_is_tracked` `evt_LogScriptError` | `SetEmitterTriggerOnce.c:21` |
| 14 | Trigger | set-flags | `arg_is_trigger` | Trigger | The script sets the emitter scale (percent times 0.01) and all mode bits in one call. The emitter is a trigger afterwards. | `scale_percent = arg_scale`<br>`texture_mode = arg_texture_mode & 31`<br>`flag5 = arg_flag5`<br>`flag6 = arg_flag6`<br>`trigger_once = arg_trigger_once`<br>`script_error = 0` |  | `SetEmitterFlags.c:36` |
| 15 | Trigger | set-flags |  | Plain emitter | The script sets the emitter scale and all mode bits in one call. The emitter is not a trigger afterwards. | `scale_percent = arg_scale`<br>`texture_mode = arg_texture_mode & 31`<br>`flag5 = arg_flag5`<br>`flag6 = arg_flag6`<br>`trigger_once = arg_trigger_once`<br>`script_error = 0` |  | `SetEmitterFlags.c:36` |
| 16 | Trigger | set-texture-mode |  | Trigger | Only the 5 bit texture mode changes. | `texture_mode = arg_texture_mode & 31`<br>`script_error = 0` |  | `SetEmitterTextureMode.c:33` |
| 17 | Trigger | set-is-trigger | `arg_is_trigger` | Trigger | The script turns the trigger bit on. | `script_error = 0` |  | `SetEmitterIsTrigger.c:25` |
| 18 | Trigger | set-is-trigger |  | Plain emitter | The script turns the trigger bit off. | `script_error = 0` |  | `SetEmitterIsTrigger.c:25` |
| 19 | Trigger | set-trigger-once |  | Trigger | Only the trigger-once bit changes. | `trigger_once = arg_trigger_once`<br>`script_error = 0` |  | `SetEmitterTriggerOnce.c:24` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `set-flags` | SetEmitterFlags(obj, scale, mode, f5, f6, isTrigger, once) | A script configures an emitter completely. |
| `set-texture-mode` | SetEmitterTextureMode(obj, mode) | A script changes how the emitter's texture is used. |
| `set-is-trigger` | SetEmitterIsTrigger(obj, flag) | A script switches the trigger role. |
| `set-trigger-once` | SetEmitterTriggerOnce(obj, flag) | A script switches the fire-once option. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `handle_valid` | input | bool | 1 |  | m_is_tracked accepts the object pointer. |
| `arg_scale` | input | int | 100 |  | Scale argument in percent. |
| `arg_texture_mode` | input | int | 0 | 0..255 | Texture mode argument, stored in 5 bits. |
| `arg_flag5` | input | bool | 0 |  | Argument for bit 5. Its meaning was not established. |
| `arg_flag6` | input | bool | 0 |  | Argument for bit 6. Its meaning was not established. |
| `arg_is_trigger` | input | bool | 0 |  | Argument for the is-trigger bit. |
| `arg_trigger_once` | input | bool | 0 |  | Argument for the trigger-once bit. |
| `scale_percent` | output | int | 100 |  | Scale stored at +0xb4 as percent times 0.01. |
| `texture_mode` | output | int | 0 |  | Bits 0 to 4 of the byte at +0xd4. |
| `flag5` | output | bool | 1 |  | Bit 5 of the byte at +0xd4. |
| `flag6` | output | bool | 0 |  | Bit 6 of the byte at +0xd4. |
| `trigger_once` | output | bool | 0 |  | Bit 0 of the byte at +0xd5. |
| `script_error` | output | bool | 0 |  | The command logged a script error. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `SetEmitterFlags` | C source | RELOC | GOLDTL `0x004104e0` | [`SetEmitterFlags.c`](../../../../src/Develop/DieGildeAddOn/game/SetEmitterFlags.c) |
| `SetEmitterTextureMode` | C source | RELOC | GOLDTL `0x00410660` | [`SetEmitterTextureMode.c`](../../../../src/Develop/DieGildeAddOn/game/SetEmitterTextureMode.c) |
| `SetEmitterIsTrigger` | C source | RELOC | GOLDTL `0x004106b0` | [`SetEmitterIsTrigger.c`](../../../../src/Develop/DieGildeAddOn/game/SetEmitterIsTrigger.c) |
| `SetEmitterTriggerOnce` | C source | RELOC | GOLDTL `0x00410710` | [`SetEmitterTriggerOnce.c`](../../../../src/Develop/DieGildeAddOn/game/SetEmitterTriggerOnce.c) |

## Notes

- m_is_tracked(0) returns 1, so a null handle passes the check and the write goes to a small address.
- All four commands return 0 in every case.
- SetEmitterMaxTrigger (GOLDTL 0x00410760, RELOC) writes the same float at +0xb4 from its integer argument without the 0.01 factor (SetEmitterMaxTrigger.c:20), so scale_percent is also overwritten by that command. Which meaning the field has for the particle code was not established here. TriggerEmitter sets mask 2 of +0xd5, the byte that holds trigger-once.
- GOLD keeps the same bits 8 bytes lower. evt_SetEmitterFlags (0x0040f5d0, RELOC) writes the scale at +0xac and the five fields at +0xcc, SetEmitterTextureMode (0x0040f750) the texture mode at +0xcc, evt_SetEmitterTriggerOnce (0x0040f800, RELOC) bit 0 of +0xcd and d3_TriggerEmitter (0x0040f8a0, RELOC) bit 1 of +0xcd. SetEmitterIsTrigger has no C body in GOLD; read natively at 0x0040f7a0 it checks the handle and writes bit 7 of +0xcc (0x0040f7ea).
- A new emitter gets its bits from the settings block that CreateEmitter (GOLDTL 0x0040fea0, RELOC) builds and d3_CreateParticleEmitter copies to the system at +0x34: the block is zeroed and only its flag byte (block +0xa0, system +0xd4) gets 0x20. So a script emitter starts with flag5 set (the bit that d3-particle-emitter-lifecycle calls prewarm), texture mode 0, flag6, is-trigger, trigger-once and the trigger bit clear.
