# Chronicle gain or loss of a person

Generated from [`data/events/history-signed-person-command.json`](../../data/events/history-signed-person-command.json). Do not edit.

[Atlas](../../README.md) / [events](README.md) / [All systems of the game](../app/game-systems.md) / [Event scripts overview](events-overview.md) / [Town chronicle reader](history-text-reader.md) / [Chronicle command line](history-command-dispatch.md)

The commands VERMOEGEN (here: the cash a person holds) and ANSEHEN_BEI_AMTSTRAEGERN (reputation with office holders) give something to the person in the named slot or take it away. Both read -PLUS_<n> or -MINUS_<n>.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/history-signed-person-command)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 4 (Micro) | 4 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Chronicle gain or loss of a person](../../svg/events/history-signed-person-command.svg)

```mermaid
stateDiagram-v2
    state "Check person and argument" as s0
    state "No effect" as s1
    state "Cash changed" as s2
    state "Reputation changed" as s3
    [*] --> s0
    s0 --> s1: [!person_ok || !syntax_ok]
    s0 --> s3: [reputation]
    s0 --> s2: [!plus]
    s0 --> s2
    s1 --> [*]
    s2 --> [*]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Check person and argument |  | initial, choice | The person comes from the group that the chronicle text filled. |  |
| No effect |  | final | Nobody gains or loses anything. |  |
| Cash changed |  | final | Money was paid to the person or taken from him. |  |
| Reputation changed |  | final | All people in office now think better or worse of the person. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Check person and argument | automatic | `!person_ok \|\| !syntax_ok` | No effect | The person is gone or the command word is written wrongly. | returns `0` | `gm_LookupEntityRecordById` | `hst_HandleVermoegen.c:23` |
| 1 | Check person and argument | automatic | `reputation` | Reputation changed | Every active person with a town or guild office changes his opinion of the person by twice the number. | `reputation_change = (plus ? n : -n) * 2`<br>returns `1` | `gm_IsSlotActivePerson` `cm_RequestCopyEntityData` | `hst_HandleAnsehenBeiAmtstraegern.c:11` |
| 2 | Check person and argument | automatic | `!plus` | Cash changed | The person loses a share of his cash; the money goes to nobody (counterpart id -1). | `money_percent = -n`<br>returns `1` | `gm_AccumulateTyped2` `cm_RequestTransferCurrencyNoKill` | `hst_HandleVermoegen.c:50` |
| 3 | Check person and argument | automatic |  | Cash changed | The person receives new money in proportion to the cash he already has. | `money_percent = n`<br>returns `1` | `gm_AccumulateTyped2` `cm_RequestTransferCurrencyNoKill` | `hst_HandleVermoegen.c:53` |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `person_ok` | input | bool | 1 |  | A group and a slot below 8 are given and the person still exists. |
| `syntax_ok` | input | bool | 1 |  | The argument has the form -PLUS_<n> or -MINUS_<n>. |
| `plus` | input | bool | 1 |  | The word is PLUS (gain) and not MINUS (loss). |
| `reputation` | input | bool | 0 |  | The command is ANSEHEN_BEI_AMTSTRAEGERN and not VERMOEGEN. |
| `n` | input | int | 10 | 0..100 | Number in the command: percent of the cash, or half the reputation points. |
| `money_percent` | output | int | 0 | -100..100 | Percentage of his cash the person gains (positive) or loses. |
| `reputation_change` | output | int | 0 | -200..200 | Change of reputation with each office holder. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `hst_HandleVermoegen` | C source | RELOC | GOLDTL `0x004b04a0` | [`hst_HandleVermoegen.c`](../../../../src/Develop/DieGildeAddOn/game/hst_HandleVermoegen.c) |
| `hst_HandleAnsehenBeiAmtstraegern` | C source | RELOC | GOLDTL `0x004b05e0` | [`hst_HandleAnsehenBeiAmtstraegern.c`](../../../../src/Develop/DieGildeAddOn/game/hst_HandleAnsehenBeiAmtstraegern.c) |

## Notes

- The direction of cm_RequestTransferCurrencyNoKill (first argument receives) is inferred from the PLUS and MINUS words; the wealth tax command passes the treasury first in the same way.
- The cash is gm_AccumulateTyped2: the sum of the money objects the person holds.
- Office holders are people with a nonzero byte at +0x166 (office) or +0x169 (guild office).
