# Run: Bestechung (bribe)

Generated from [`data/ai/ai-run-bestechung.json`](../../data/ai/ai-run-bestechung.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes method 9: the character pays a bribe to a person. The money moves at once, the target's opinion of the briber rises by (level + 1) * 4, or * 6 when the briber has flag 0x800, and the briber is marked as having bribed (bit 0x400 of the flags at +0x1e8). A human target gets a news message.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-bestechung)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 2 |  |

Reviewed: a second reader compared every transition with the code.

![Run: Bestechung (bribe)](../../svg/ai/ai-run-bestechung.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Rejected" as s1
    state "Bribe paid" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run [o1_kind != 7 || o2_kind != 0x12 || !target_ok]
    any_state --> s2: run
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Rejected |  | normal | The order does not fit this routine or its target no longer exists. Nothing was sent and the turn is wasted. |  |
| Bribe paid |  | normal | Money and favor were transferred. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run | `o1_kind != 7 \|\| o2_kind != 0x12 \|\| !target_ok` | Rejected | Not a bribe order, or the person is gone. | `ret = 0`<br>returns `0` |  | `ai_RunBestechung.c:28` |
| 1 | any state | run |  | Bribe paid | The briber hands over the money. A human player reads who bribed them and how much (text 0x1751). | `ret = 9`<br>`favor_factor = bonus ? 6 : 4`<br>`notified = target_human`<br>returns `9` | `cm_RequestMoveCredits` `cm_RequestCopyEntityData` `cm_RequestChangeBits` `he_PostEntityMessage` | `ai_RunBestechung.c:38` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | ai_RunBestechung() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `o1_kind` | input | int | 7 | 0..32 | Kind of the first order: must be 7, the person to bribe. |
| `o2_kind` | input | int | 18 | 0..32 | Kind of the second order: must be 0x12, the amount. |
| `target_ok` | input | bool | 1 |  | The person still exists. |
| `bonus` | input | bool | 0 |  | Briber's flags_1cc bit 0x800: the bribe counts 6 instead of 4 per level. |
| `target_human` | input | bool | 0 |  | The target is a human player (kind 6 or 7). |
| `favor_factor` | output | int | 0 |  | Multiplier used for the favor gain. |
| `notified` | output | bool | 0 |  | A message was posted to the target. |
| `ret` | output | int | 0 |  | Value returned to ai_RunSelectedMethod: the id of the method that was executed, or 0 when nothing was done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunBestechung` | C source | RELOC | GOLDTL `0x00496ca0` | [`ai_RunBestechung.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunBestechung.c) |

## Notes

- Order record kinds seen in this slice (first byte of the 0x18 byte record): 1 special object owned, 2 goods type and amount, 4 building id, 7 person id, 8 pending action, 0x0a office application, 0x0e study choice, 0x10 privilege or office action, 0x12 money amount, 0x13 goods offer, 0x14 credit terms, 0x17 training choice. The names are inferred from how the run routines use the fields.
- Bits of the word at +0x1e8 are collected in ai-social-cooldown-flags.
