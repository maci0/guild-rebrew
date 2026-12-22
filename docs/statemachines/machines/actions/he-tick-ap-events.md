# Event slot countdown for action points and money (he_ApEvents)

Generated from [`data/actions/he-tick-ap-events.json`](../../data/actions/he-tick-ap-events.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md)

Life of one of the 256 slots in he_ApEvents (0x50 bytes each). A slot holds a change of action points (+8), a change of money (+0xc) and a text (+0x10) for one character; he_RegisterApEvent fills it with a lifetime of 2 rounds. gm_RunRoundUpdate calls he_TickApEvents once per round; each call decrements the signed byte at +0 of every slot and clears the slot payload when the byte is zero or negative.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-tick-ap-events)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 2 | 3 | `he_ApEvents[i].countdown (+0)` |

Reviewed: a second reader compared every transition with the code.

![Event slot countdown for action points and money (he_ApEvents)](../../svg/actions/he-tick-ap-events.svg)

```mermaid
stateDiagram-v2
    state "Active" as s0
    state "Cleared" as s1
    [*] --> s0
    s0 --> s1: round [countdown - 1 ≤ 0]
    s0 --> s0: round
    s1 --> s1: round [countdown ＞ -128]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Active |  | initial | countdown > 0, payload at +8, +0xc and +0x10 is kept. |  |
| Cleared |  | normal | Payload fields +8 and +0xc (int) and +0x10 (byte) are zero. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Active | round | `countdown - 1 <= 0` | Cleared | The event stored in this slot has run for its last round. Its data is wiped so the slot is free again. | `countdown--` |  | `he_TickApEvents.c:15` |
| 1 | Active | round |  | Active | A round passes and the event in this slot has one round less to live. | `countdown--` |  | `he_TickApEvents.c:14` |
| 2 | Cleared | round | `countdown > -128` | Cleared | Empty slots keep counting down and are cleared again each round. | `countdown--` |  | `he_TickApEvents.c:15` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `round` | he_TickApEvents() | One call from gm_RunRoundUpdate. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `countdown` | internal | int | 3 | -128..127 | Signed byte at +0 of the slot: rounds left. he_RegisterApEvent sets 2; 3 is a placeholder. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_TickApEvents` | C source | RELOC | GOLDTL `0x00546f80` | [`he_TickApEvents.c`](../../../../src/Develop/DieGildeAddOn/game/he_TickApEvents.c) |

## Notes

- The function does not test whether a slot is in use. The byte is a signed char, so an empty slot wraps from -128 to 127 after 128 more rounds and is then left alone until it reaches zero again; its payload is already zero. The simulator stops the count at -128 instead of wrapping.
- A cleared slot becomes active again when another function writes a new countdown and payload; that writer is he_RegisterApEvent.
