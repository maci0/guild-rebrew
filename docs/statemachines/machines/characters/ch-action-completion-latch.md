# Action completion callback latch

Generated from [`data/characters/ch-action-completion-latch.json`](../../data/characters/ch-action-completion-latch.json). Do not edit.

[Atlas](../../README.md) / [characters](README.md) / [All systems of the game](../app/game-systems.md) / [Characters overview](characters-overview.md) / [Character action dispatch](ch-action-queue.md)

Byte +0x85 of the character remembers the started byte (+0x6c) of the animation for which the action's completion callback already ran. ch_ExecuteAction calls the callback once per attached animation, when the animation frame reaches the entry's threshold.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ch-action-completion-latch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Action completion callback latch](../../svg/characters/ch-action-completion-latch.svg)

```mermaid
stateDiagram-v2
    state "Armed (+0x85 differs from the started byte)" as s0
    state "Latched (+0x85 equals the started byte)" as s1
    [*] --> s0
    s0 --> s1: execute [has_callback && cur_anim && !pending_anim && fr…]
    s0 --> s0: execute
    s1 --> s1: execute
    s1 --> s0: attach
    s0 --> s0: attach
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Armed (+0x85 differs from the started byte) | `-1` | initial | The current animation has not triggered the action's completion callback yet. |  |
| Latched (+0x85 equals the started byte) |  | normal | The callback already ran for the current animation and will not run again until a new animation is attached. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Armed (+0x85 differs from the started byte) | execute | `has_callback && cur_anim && !pending_anim && frame_reached` | Latched (+0x85 equals the started byte) | The animation reached the frame the action asked for, so the game calls the action's completion callback once. | `fired = 1` |  | `character.c:275` |
| 1 | Armed (+0x85 differs from the started byte) | execute |  | Armed (+0x85 differs from the started byte) | The animation has not reached the callback frame yet, or there is nothing to call, so nothing fires. | `fired = 0` |  | `character.c:271` |
| 2 | Latched (+0x85 equals the started byte) | execute |  | Latched (+0x85 equals the started byte) | The callback already ran for this animation, so the frame check is skipped. | `fired = 0` |  | `character.c:273` |
| 3 | Latched (+0x85 equals the started byte) | attach |  | Armed (+0x85 differs from the started byte) | A new animation was attached, so the callback may fire again for it. | `fired = 0` |  | `ch_AttachAni.c:73` |
| 4 | Armed (+0x85 differs from the started byte) | attach |  | Armed (+0x85 differs from the started byte) | A new animation replaced one whose callback never fired. The latch stays open. | `fired = 0` |  | `ch_CheckAniMorph.c:151` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `attach` | animation attached | ch_AttachAni or ch_CheckAniMorph stored a new animation and set +0x85 to -1. |
| `execute` | ch_ExecuteAction() | The per frame run of the character's head action, which also checks whether the completion callback is due. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `has_callback` | input | bool | 1 |  | Entry field abschluss is not null. |
| `cur_anim` | input | bool | 1 |  | Current animation (+0x70) is not null. |
| `pending_anim` | input | bool | 0 |  | Pending animation stream (+0x80) is not null. |
| `frame_reached` | input | bool | 0 |  | Animation frame is at or past the entry's threshold (stufe). |
| `fired` | output | bool | 0 |  | The callback ran in this call. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ch_ExecuteAction` | C source | EXACT | GOLDTL `0x004054b0` | [`character.c`](../../../../src/Develop/DieGildeAddOn/game/character.c) |
| `ch_AttachAni` | C source | RELOC | GOLDTL `0x00404dc0` | [`ch_AttachAni.c`](../../../../src/Develop/DieGildeAddOn/game/ch_AttachAni.c) |
| `ch_CheckAniMorph` | C source | RELOC | GOLDDETL `0x00403af0` | [`ch_CheckAniMorph.c`](../../../../src/Develop/DieGildeAddOn/game/ch_CheckAniMorph.c) |

## Notes

- ch_CheckAniMorph is RELOC for GOLD and GOLDDETL and SIZE_MISMATCH for GOLDTL with the same 1085 byte size as GOLDDETL. The GOLDDETL body is used as evidence.
