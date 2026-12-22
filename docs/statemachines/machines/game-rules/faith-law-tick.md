# Faith law tick

Generated from [`data/game-rules/faith-law-tick.json`](../../data/game-rules/faith-law-tick.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Rounds, time and weather](map-game-rules-time.md) / [Round change update](round-update.md) / [Round counters advance](round-counters-advance.md)

gm_ApplyFaithLaw enforces law 2, the law on religion, every fourth game year. With a state religion every adult townsman of the wrong faith is reported for a crime. With free choice of faith, townspeople of low piety switch faith at random.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/faith-law-tick)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 5 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Faith law tick](../../svg/game-rules/faith-law-tick.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Every fourth year" as s1
    state "Free choice∶ random conversions" as s2
    state "State religion∶ report dissenters" as s3
    state "Done" as s4
    [*] --> s0
    s0 --> s1: call
    s4 --> s1: call
    s1 --> s4: [year % 4 != 0]
    s1 --> s2: [law == 2]
    s1 --> s3
    s2 --> s4
    s3 --> s4
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The law is not being applied. |  |
| Every fourth year |  | choice | The law only acts in years divisible by 4. |  |
| Free choice: random conversions |  | choice | Religion is free. Townspeople of weak faith may change sides. |  |
| State religion: report dissenters |  | choice | One faith is prescribed. Followers of the other faith are treated as offenders. |  |
| Done |  | normal | The pass over all persons is finished. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | call |  | Every fourth year | The authorities turn to the religion of the townspeople. Law 2 is evaluated. |  |  | `gm_ApplyFaithLaw.c:58` |
| 1 | Done | call |  | Every fourth year | The faith law is evaluated again in a later round. |  |  | `gm_ApplyFaithLaw.c:58` |
| 2 | Every fourth year | automatic | `year % 4 != 0` | Done | Not a fourth year. Nothing happens. |  |  | `gm_ApplyFaithLaw.c:59` |
| 3 | Every fourth year | automatic | `law == 2` | Free choice: random conversions | The law grants free choice of faith. | `batch = 0` | `gm_GetLawEntry` | `gm_ApplyFaithLaw.c:63` |
| 4 | Every fourth year | automatic |  | State religion: report dissenters | The law prescribes a faith: value 0 outlaws faith 1 (crime type 1), value 1 outlaws faith 0 (crime type 0). | `batch = 0` | `gm_GetLawEntry` | `gm_ApplyFaithLaw.c:88` |
| 5 | Free choice: random conversions | automatic |  | Done | Each adult AI townsman (age 12 or more, kinds 1 to 9 without 6, 7, 8) whose piety is below a random value up to 0.2 switches to the other faith and gains a random 0.25 to 0.75 piety. cm_RequestChangeFloat adds its value to the field (cm_ExChangeFloat), so the new piety is the old one plus that amount. | `batch = 0` | `gm_RandomFloat01` `cm_RequestChangeFloat` `cm_RequestChangeAttribute` `cm_StepCommandQueue` | `gm_ApplyFaithLaw.c:85` |
| 6 | State religion: report dissenters | automatic |  | Done | Each adult AI townsman of the outlawed faith is recorded as an offender (crime class 2) at their home building and loses 0.1 piety while above 0.1. | `batch = 0` | `gm_TryRecordCrime` `cm_RequestChangeFloat` `cm_StepCommandQueue` | `gm_ApplyFaithLaw.c:120` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | gm_ApplyFaithLaw() | The round counter step runs the faith law. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `year` | input | int | 0 | 0..400 | gm_GameTime first field, the round counter. |
| `law` | input | int | 0 | 0 = faith 0 (katholisch, Catholic) is the state religion, 1 = faith 1 (evangelisch, Protestant) is the state religion, 2 = free choice | Value of law entry 2. |
| `batch` | internal | int | 0 | 0..80 | gm_QueuedCommandCount, commands queued since the last flush. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_ApplyFaithLaw` | C source | RELOC | GOLDTL `0x004fd780` | [`gm_ApplyFaithLaw.c`](../../../../src/Develop/DieGildeAddOn/game/gm_ApplyFaithLaw.c) |

## Notes

- Human players (kinds 6 and 7) and kind 8 are never touched by either branch.
- Gold calls gm_SubmitCrimeReport where GoldTL and GoldDETL call gm_TryRecordCrime.
- The command queue is flushed whenever more than 64 commands are queued (lines 78 and 114).
- The comment above the function in the C file describes an object animation tick and does not match the code.
- Faith byte +0xc value 0 is Catholic and 1 Protestant: gm_CreateReligiousJudges (GoldTL 0x005117e0, RELOC) writes 0 into +0xc of gm_RichterKatholisch and 1 into gm_RichterEvangelisch (gm_CreateReligiousJudges.c:32-38). The church debug command agrees: -KATHOLISCH counts the people of faith 1 as the ones to convert (cm_ParseChurchDebugArgument.c:31-50).
