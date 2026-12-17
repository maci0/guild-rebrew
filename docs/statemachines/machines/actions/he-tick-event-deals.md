# Event deal countdown

Generated from [`data/actions/he-tick-event-deals.json`](../../data/actions/he-tick-event-deals.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md)

Life of one event deal record (stride 0xa4, 256 records). Each call of he_TickEventDeals decrements the record's countdown byte and clears the dword 4 bytes before it when the countdown reaches exactly zero.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-tick-event-deals)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 3 (Component) | 2 | 3 | `deal.countdown` |

Reviewed: a second reader compared every transition with the code.

![Event deal countdown](../../svg/actions/he-tick-event-deals.svg)

```mermaid
stateDiagram-v2
    state "Deal active" as s0
    state "Deal expired" as s1
    [*] --> s0
    s0 --> s1: round [countdown - 1 == 0]
    s0 --> s0: round
    s1 --> s1: round [countdown ＞ -128]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Deal active |  | initial | The dword before the countdown byte is nonzero. |  |
| Deal expired |  | normal | The dword before the countdown byte was set to 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Deal active | round | `countdown - 1 == 0` | Deal expired | The deal's last round is over. Its id field is zeroed, which marks the offer as gone. | `countdown--` |  | `he_TickEventDeals.c:23` |
| 1 | Deal active | round |  | Deal active | A round passes and the deal offer stays valid for one round less. | `countdown--` |  | `he_TickEventDeals.c:22` |
| 2 | Deal expired | round | `countdown > -128` | Deal expired | The byte keeps counting down below zero; nothing is cleared. | `countdown--` |  | `he_TickEventDeals.c:22` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `round` | he_TickEventDeals() | One call from gm_RunRoundUpdate (also called once from gm_InitGameSession). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `countdown` | internal | int | 3 | -128..127 | Signed countdown byte of the record. 3 is a placeholder; he_AddEventDeal sets the real value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_TickEventDeals` | C source | EXACT | GOLDTL `0x00546ed0` | [`he_TickEventDeals.c`](../../../../src/Develop/DieGildeAddOn/game/he_TickEventDeals.c) |

## Notes

- The comparison is an exact == 0 test on a signed char. An expired or unused record wraps after 256 calls and has its dword cleared again, which has no visible effect. The simulator stops at -128.
- Record addresses differ by edition: first countdown byte at 0x7d2024 (GOLDTL), 0x74e1e4 (GOLD), 0x77a3a4 (GOLDDETL).
