# Crime report attempt

Generated from [`data/game-rules/crime-report-attempt.json`](../../data/game-rules/crime-report-attempt.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Crimes, privileges and laws](map-game-rules-law.md)

gm_TryRecordCrime decides whether a deed becomes a Straftat (recorded crime). The law table entry for the deed kind compares its value with the deed parameter, then the culprit can escape notice by a chance roll, and an alibi object halves what is left. A recorded crime is sent to all machines.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/crime-report-attempt)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Crime report attempt](../../svg/game-rules/crime-report-attempt.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Is it against the law?" as s1
    state "Was it noticed?" as s2
    state "Straftat recorded" as s3
    state "Nothing recorded" as s4
    [*] --> s0
    s0 --> s1: deed
    s3 --> s1: deed
    s4 --> s1: deed
    s1 --> s4: [!law_found || cmp ＜ 1 || cmp ＞ 7]
    s1 --> s4: [(cmp == 1 && value != param) || (cmp == 2 && va…]
    s1 --> s2
    s2 --> s4: [unnoticed]
    s2 --> s4: [has_22a && coin]
    s2 --> s3
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No deed is being judged. |  |
| Is it against the law? |  | choice | The law entry of the deed kind is compared with the deed parameter. Laws can be changed by office holders, so the same deed is not always a crime. |  |
| Was it noticed? |  | choice | The culprit can get away unseen. |  |
| Straftat recorded |  | normal | The crime is on record with time, culprit, victim, place and the initial evidence count of the law entry. The id of the request is returned. |  |
| Nothing recorded |  | normal | The deed has no consequences. The function returned -1. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | deed |  | Is it against the law? | A deed is reported to the law. |  | `gm_GetLawEntry` `gm_LookupEntityRecordById` `gm_ResolveEntityById` | `gm_TryRecordCrime.c:28` |
| 1 | Straftat recorded | deed |  | Is it against the law? | Somebody has done another deed that may be a crime, and it is judged anew. |  | `gm_GetLawEntry` | `gm_TryRecordCrime.c:28` |
| 2 | Nothing recorded | deed |  | Is it against the law? | Somebody has done another deed that may be a crime. That the last one had no consequences does not matter for it. |  | `gm_GetLawEntry` | `gm_TryRecordCrime.c:28` |
| 3 | Is it against the law? | automatic | `!law_found \|\| cmp < 1 \|\| cmp > 7` | Nothing recorded | No law covers this kind of deed. |  |  | `gm_TryRecordCrime.c:35` |
| 4 | Is it against the law? | automatic | `(cmp == 1 && value != param) \|\| (cmp == 2 && value == param) \|\| (cmp == 6 && value > param) \|\| (cmp == 5 && value >= param) \|\| (cmp == 4 && value < param) \|\| (cmp == 3 && value <= param) \|\| (cmp == 7 && (value == param \|\| value == 2))` | Nothing recorded | The comparison of the law entry fails, so the deed is legal under the current laws. |  |  | `gm_TryRecordCrime.c:44` |
| 5 | Is it against the law? | automatic |  | Was it noticed? | The deed is illegal; now it depends on whether anyone noticed. |  | `gm_CalcCrimeReportChance` | `gm_TryRecordCrime.c:83` |
| 6 | Was it noticed? | automatic | `unnoticed` | Nothing recorded | The culprit was not noticed. |  | `gm_RandomFloat01` | `gm_TryRecordCrime.c:84` |
| 7 | Was it noticed? | automatic | `has_22a && coin` | Nothing recorded | The Skull Candle (object 0x22a) saves the culprit half of the time; its help text says half of the crimes committed while it works are forgotten. |  | `gm_HasActiveSpecialObject` `gm_RandomFloat01` | `gm_TryRecordCrime.c:88` |
| 8 | Was it noticed? | automatic |  | Straftat recorded | The crime is recorded and broadcast. | `recorded = 1` | `cm_SendAddStraftat` | `gm_TryRecordCrime.c:103` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `deed` | gm_TryRecordCrime(kind, param, culprit, victim, place) | An action that may be illegal was carried out (burglary, brawl, duel, sabotage, usury and others). |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `law_found` | input | bool | 1 |  | gm_GetLawEntry(idx) found an entry for the deed kind. |
| `cmp` | input | int | 1 | 1 = value == param, 2 = value != param, 3 = value > param, 4 = value >= param, 5 = value < param, 6 = value <= param, 7 = value != param and value != 2 | Comparison code of the law entry. |
| `value` | input | int | 1 | -1000..1000 | Value of the law entry. |
| `param` | input | int | 1 | -1000..1000 | Deed parameter passed by the caller, usually 1, for a loan the interest figure. |
| `unnoticed` | input | bool | 0 |  | gm_CalcCrimeReportChance(culprit) > rand01: the culprit is not noticed. |
| `has_22a` | input | bool | 0 |  | The culprit has an active special object 0x22a, the Skull Candle. |
| `coin` | input | bool | 0 |  | rand01 > 0.5. |
| `recorded` | output | bool | 0 |  | cm_SendAddStraftat was sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_TryRecordCrime` | C source | RELOC | GOLDTL `0x004f4f60` | [`gm_TryRecordCrime.c`](../../../../src/Develop/DieGildeAddOn/game/gm_TryRecordCrime.c) |
| `gm_SubmitCrimeReport` | C source | RELOC | GOLD `0x004f2e30` | [`gm_SubmitCrimeReport.c`](../../../../src/Develop/DieGildeAddOn/game/gm_SubmitCrimeReport.c) |

## Notes

- gm_SubmitCrimeReport is the Gold edition body of the same function (GOLD 0x004f2e30, name inferred). It differs only in how the time stamp is copied and in reading the 0.5 from a global double.
- The Straftat record itself and its later states are documented in gs-straftat-record-state (offices slice). The record is created with field h = 1, which that machine treats as active.
- Callers pass the deed kind as law index, for example 4 insult (action 0x47, HE_BELEIDIGUNG), 0x16 blackmail (action 0x45, HE_ERPRESSUNG), 0x14 duel (cut_NotifyDuell), 0xe loan (param is a loan figure), 0x13 threat (action 0x2e, HE_DROHEN) and 0x1c from action 0x9d.
- Special object 0x22a is the Skull Candle (Schaedelkerze), read from the object prototype data and the game's text data; its help text says it works for 2 years. It is a craftable item of the producer group with target 0x2db, the occult market stall (spiel_data.c:159, beside 0x228 to 0x22e) and one of the ten protective objects the AI buys in ai_StartUseObjectSicherheit (ai_StartUseObjectSicherheit.c:58).
- The function name gm_CalcCrimeReportChance suggests a report chance, but a higher value makes the drop more likely; it is modelled as the chance to stay unnoticed.
