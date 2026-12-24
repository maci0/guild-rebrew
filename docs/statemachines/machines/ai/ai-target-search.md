# Search for eligible target persons

Generated from [`data/ai/ai-target-search.json`](../../data/ai/ai-target-search.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

ai_CollectEligibleEntities gathers up to 'count' persons that an action of the given kind may target. The current feud target is taken first if it passes the filter; the favor window and the office level test are not applied to it. The rest are found by probing the 768 entity slots from a random start with a random step, at most 768 probes per person. A person must pass gm_MatchesTargetFilter, lie inside the favor window if one is given, and have an office level (amt_GetRoleLevel of byte +0x166) within 'range' of the searcher's.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-target-search)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Search for eligible target persons](../../svg/ai/ai-target-search.svg)

```mermaid
stateDiagram-v2
    state "No search" as s0
    state "Probing entity slots" as s1
    state "All found" as s2
    state "Ran out of candidates" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: collect [feud_ok && count ＞ 1]
    any_state --> s2: collect [feud_ok && count ≤ 1]
    any_state --> s2: collect [!feud_ok && count == 0]
    any_state --> s1: collect
    s1 --> s3: probe [!hit]
    s1 --> s2: probe [have + 1 ≥ count]
    s1 --> s1: probe
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No search |  | initial | The output array holds whatever the last search left. |  |
| Probing entity slots |  | normal | Already found persons are excluded from later probes by adding them to the filter's exclusion list. |  |
| All found |  | normal | The wanted number of persons was collected. |  |
| Ran out of candidates |  | normal | A full sweep found nobody else; the caller gets fewer persons than asked for. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | collect | `feud_ok && count > 1` | Probing entity slots | The rival of the current feud is always the first choice. | `have = 1` | `gm_MatchesTargetFilter` `amt_GetRoleLevel` | `ai_CollectEligibleEntities.c:47` |
| 1 | any state | collect | `feud_ok && count <= 1` | All found | At most one person was wanted and the feud target fits. It is returned even when count is 0, because have is set before the count test. | `have = 1`<br>returns `have` |  | `ai_CollectEligibleEntities.c:59` |
| 2 | any state | collect | `!feud_ok && count == 0` | All found | The caller wants no persons, so nobody is looked for. The function returns 0. | `have = 0`<br>returns `have` |  | `ai_CollectEligibleEntities.c:59` |
| 3 | any state | collect |  | Probing entity slots | No feud target applies; the random probing starts. | `have = 0` | `gm_RandomMod` | `ai_CollectEligibleEntities.c:59` |
| 4 | Probing entity slots | probe | `!hit` | Ran out of candidates | 768 probes found no further person. | returns `have` |  | `ai_CollectEligibleEntities.c:89` |
| 5 | Probing entity slots | probe | `have + 1 >= count` | All found | The last wanted person was found. | `have++`<br>returns `have` | `gm_MatchesTargetFilter` `gm_CalcEntityFavor` `amt_GetRoleLevel` | `ai_CollectEligibleEntities.c:92` |
| 6 | Probing entity slots | probe |  | Probing entity slots | A person was found and more are wanted. | `have++` | `gm_MatchesTargetFilter` `gm_CalcEntityFavor` `amt_GetRoleLevel` | `ai_CollectEligibleEntities.c:92` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `collect` | ai_CollectEligibleEntities(...) | A start routine needs targets (seen in ai_StartBlutrache). |
| `probe` | search one more person | One pass of the outer loop, up to 768 probes. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `count` | input | int | 2 | 0..8 | Number of persons wanted. |
| `feud_ok` | input | bool | 0 |  | A feud target is published and passes the target filter. |
| `hit` | input | bool | 1 |  | The probe loop found a person that passes filter, favor window and office level distance. |
| `have` | output | int | 0 | 0..8 | Persons collected so far; the return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_CollectEligibleEntities` | C source | RELOC | GOLDTL `0x004a5c40` | [`ai_CollectEligibleEntities.c`](../../../../src/Develop/DieGildeAddOn/game/ai_CollectEligibleEntities.c) |

## Notes

- The favor window is only applied when it is narrower than 0..100 and min < max (ai_CollectEligibleEntities.c:55).
- Only the most recently found person and the searcher are written into the exclusion slots as coded (ai_CollectEligibleEntities.c:62 to 67); earlier entries stay from previous iterations. When the feud target was taken, have starts at 1 and the searcher is never written into slot 0.
- ai_CollectEligibleEntities: GOLD 0x004a61d0, GOLDDE 0x004a61d0, GOLDTL 0x004a5c40 and GOLDDETL 0x00494640.
