# Outside candidates for unwanted offices

Generated from [`data/offices/amt-office-npc-candidate.json`](../../data/offices/amt-office-npc-candidate.json). Do not edit.

[Atlas](../../README.md) / [offices](README.md) / [All systems of the game](../app/game-systems.md) / [Offices and court overview](offices-overview.md)

Office side of the daily council event: when a low or middle city office is vacant and has at most one applicant, one or two outside candidates are spawned. Each is given a starting sum and applies for the office, so that elections do not run dry.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/amt-office-npc-candidate)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 6 | 8 |  |

Reviewed: a second reader compared every transition with the code.

![Outside candidates for unwanted offices](../../svg/offices/amt-office-npc-candidate.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Office lacks applicants" as s1
    state "Candidate profile by office level" as s2
    state "Candidate requested" as s3
    state "Candidate equipped" as s4
    state "Finished" as s5
    [*] --> s0
    s0 --> s5: search [wanting_role == 0]
    s0 --> s1: search
    s1 --> s2: spawn
    s2 --> s5: [level ＜ 1 || level ＞ 9]
    s2 --> s3
    s3 --> s4: created
    s4 --> s5: [!is_candidate_type]
    s4 --> s5
    s5 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No candidate is being created. |  |
| Office lacks applicants |  | normal | A vacant, open office with no or one applicant was found. |  |
| Candidate profile by office level |  | choice | The level of the office decides age, rank and wealth of the candidate. |  |
| Candidate requested |  | normal | A character of type 0x13 is being created. A second one follows with a 2 in 3 chance. | [Alternating spawn argument of office candidates](amt-office-candidate-spawn-toggle.md) |
| Candidate equipped |  | choice | The candidate gets his money and attributes and applies. |  |
| Finished |  | final | The candidate is an applicant, or nothing was created. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | search | `wanting_role == 0` | Finished | Every vacant office has enough applicants, so nobody is spawned today. | `role = 0`<br>`applied = 0` |  | `amt_FindOfficeWantingApplicants:5` |
| 1 | Idle | search |  | Office lacks applicants | The offices are searched from the start role downward and one that needs applicants was found. | `role = wanting_role`<br>`applied = 0` |  | `amt_FindOfficeWantingApplicants:11` |
| 2 | Office lacks applicants | spawn |  | Candidate profile by office level | A candidate fitting the office level is requested. |  | `amt_GetRankLimits` | `amt_SpawnOfficeCandidate:8` |
| 3 | Candidate profile by office level | automatic | `level < 1 \|\| level > 9` | Finished | The office level has no candidate profile, so the spawn returns -1. |  |  | `amt_SpawnOfficeCandidate:9` |
| 4 | Candidate profile by office level | automatic |  | Candidate requested | The candidate gets a random age inside the level's range (16 to 20, 20 to 24, 24 to 28 or 28 to 32), a random profession of one of 12 classes at a rank inside the level's range, and the alternating last argument. | `age_lo = level <= 2 ? 0x10 : (level <= 4 ? 0x14 : (level <= 6 ? 0x18 : 0x1c))`<br>`fee_lo = level <= 2 ? 0x9c400 : (level <= 4 ? 0x138800 : (level == 5 ? 0x1d4c00 : (level == 6 ? 0x222e00 : 0x30d400)))` | `gm_RandomMod` `gm_GetRangeStatId` `cm_RequestAllocSpieler` | `amt_SpawnOfficeCandidate:17` |
| 5 | Candidate requested | created |  | Candidate equipped | The candidate exists and is prepared for the application. |  |  | `amt_PurchaseOfficeApplication:9` |
| 6 | Candidate equipped | automatic | `!is_candidate_type` | Finished | Only characters of type 0x13 may buy an application. |  |  | `amt_PurchaseOfficeApplication:10` |
| 7 | Candidate equipped | automatic |  | Finished | The candidate is credited a random sum, paid by nobody (source -1), a random value in attribute byte 0xd, his type is set to 3, his highest office byte takes the role, and he applies for the office. The sum is the level's lower money bound plus at most 32767 (27136 for levels 7 to 9), so the upper bound is never reached. | `applied = 1` | `cm_RequestTransferCurrencyNoKill` `cm_RequestChangeAttribute` `amt_ApplyForOffice` | `amt_PurchaseOfficeApplication:28` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `search` | amt_FindOfficeWantingApplicants(start) | State 0 of he_RunDailyCouncilEvent looks for an office that lacks applicants. |
| `spawn` | amt_SpawnOfficeCandidate(role) | The event requests a candidate character. |
| `created` | amt_PurchaseOfficeApplication(candidate, role) | State 1 of the event sees the spawn command finished and equips the candidate. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `start_role` | input | int | 27 | 0..39 | Role to start the downward search from. he_RunDailyCouncilEvent starts at 0x1b. |
| `wanting_role` | input | int | 3 | 0..27 | Highest role at or below the start whose slot has status 3 and at most 1 applicant. 0 when none. |
| `level` | input | int | 3 | 0..12 | Level of the wanting role from its template. |
| `is_candidate_type` | input | bool | 1 |  | The spawned character has type 0x13. |
| `role` | output | int | 0 |  | Office the candidates are created for. |
| `age_lo` | output | int | 0 |  | Lower age bound of the candidate from the rank limits. |
| `fee_lo` | output | int | 0 |  | Lower bound of the money moved for the application. |
| `applied` | output | bool | 0 |  | 1 when the candidate's application was sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `amt_FindOfficeWantingApplicants` | C source | RELOC | GOLDTL `0x004e9530` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_SpawnOfficeCandidate` | C source | RELOC | GOLDTL `0x004e9730` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_PurchaseOfficeApplication` | C source | RELOC | GOLDTL `0x004e97f0` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |
| `amt_GetRankLimits` | C source | RELOC | GOLDTL `0x004e9580` | [`aemter.c`](../../../../src/Develop/DieGildeAddOn/game/aemter.c) |

## Sub-machines

- [Alternating spawn argument of office candidates](amt-office-candidate-spawn-toggle.md): A static value that alternates between 0 and 1 on every outside candidate spawned, so that consecutive candidates alternate in gender. It starts at 2, which means not yet seeded, and is seeded with a random 0 or 1 on first use.

## Notes

- amt_GetRankLimits is a pure table keyed by office level: levels 1 and 2 give age 16 to 20, money 0x9c400 to 0x138800, attribute 3 to 4, rank 2 to 3. Levels 3 and 4: 20 to 24, 0x138800 to 0x1d4c00, 4 to 5, 3 to 4. Level 5: 24 to 28, 0x1d4c00 to 0x271000, 5 to 6, 3 to 4. Level 6: 24 to 28, 0x222e00 to 0x30d400, 6 to 7, 3 to 5. Levels 7 to 9: 28 to 32, 0x30d400 to 0x493e00, 7 to 8, 5 to 6. Other levels return 0.
- The money transfer is cm_RequestTransferCurrencyNoKill(candidate, -1, town, amount) in amt_PurchaseOfficeApplication (GoldTL 0x004e97f0, RELOC). The first argument is the receiver: cm_ExTransferCurrencyNoKill (cm_ExTransferCurrencyNoKill:1) subtracts from the field at +0x14 (second argument) and calls gm_AddObjekt for +0x10 (first argument). The candidate therefore receives the sum from nobody; it is a grant, not a fee, despite the function name. The variable fee_lo keeps its name; it is the lower bound of that sum (cost_lo in the source).
- he_RunDailyCouncilEvent (actions slice) owns the timing: it runs daily at hour 17, spawns the first candidate always and a second with gm_RandomMod(3) nonzero, then waits for both spawn commands.
- In Gold the application call goes to amt_ApplyForOffice.
- The source has a server-only twin of the search, amt_FindVacantRoleBelow (amt_FindVacantRoleBelow:1), without an address. Neither server.dll nor the German server.dll contains it: the clamp sequence of the client copy (cmp esi, 0x1b; jl; mov esi, 0x1b at GoldTL 0x004e9543) and the state test cmp byte [esp+0x14], 3 occur in neither binary. No transition here cites it.
- The money roll is gm_RandomMod(cost_hi - cost_lo + 1) (amt_PurchaseOfficeApplication:20). gm_RandomMod takes an unsigned short and returns rand() % n (gm_RandomMod:1), so the range 0x9c401 (levels 1 to 5), 0xea601 (level 6) or 0x186a01 (levels 7 to 9) is cut to 16 bits (0xc401, 0xa601, 0x6a01) and the result is at most 32767, or 27136 for levels 7 to 9. The candidate gets cost_lo plus that, far below cost_hi.
