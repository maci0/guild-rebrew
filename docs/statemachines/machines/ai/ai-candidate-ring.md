# Candidate ring start and step

Generated from [`data/ai/ai-candidate-ring.json`](../../data/ai/ai-candidate-ring.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md) / [Candidate persons for AI actions](ai-action-candidates.md)

After the candidate table is built, ai_CandidateRingPtr gets a start entry and a step so that later pickers visit the candidates in a pseudo random order. With more than 3 candidates the start is random and the step is 1 or a small prime below the count; a step that divides the count is moved up or down by one, which does not guarantee that every entry is visited (count 6 with step 3 becomes 2 or 4).

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-candidate-ring)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 3 | 3 | `ai_CandidateRingPtr->step` |

Reviewed: a second reader compared every transition with the code.

![Candidate ring start and step](../../svg/ai/ai-candidate-ring.svg)

```mermaid
stateDiagram-v2
    state "Not seeded" as s0
    state "Linear walk" as s1
    state "Random start, prime step" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: seed [count ≤ 3]
    any_state --> s2: seed [prime ＞ 1 && count % prime == 0]
    any_state --> s2: seed
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not seeded |  | initial | The ring still holds the values of the previous character. |  |
| Linear walk |  | normal | Three or fewer candidates are simply visited in table order. |  |
| Random start, prime step |  | normal | The pickers start at a random entry and advance by the step. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | seed | `count <= 3` | Linear walk | Too few candidates for shuffling to matter. | `cur = 0`<br>`step = 1` |  | `0x004a40a5` |
| 1 | any state | seed | `prime > 1 && count % prime == 0` | Random start, prime step | The drawn step divides the count, which would visit only some entries. It is moved up or down by one at random; the new step is not checked again. | `cur = start`<br>`step = prime + (coin ? 1 : -1)` | `gm_RandomMod` | `0x004a4071` |
| 2 | any state | seed |  | Random start, prime step | The drawn step is usable as it is. | `cur = start`<br>`step = prime` | `gm_RandomMod` | `0x004a4036` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `seed` | seed ring | End of ai_BuildActionCandidates. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `count` | input | int | 5 | 0..32 | Number of candidates. |
| `prime` | input | int | 3 | 1..31 | Step drawn from ai_SmallPrimeSteps (1, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31), limited to entries below the count. |
| `coin` | input | bool | 1 |  | gm_RandomMod(2) != 0. |
| `start` | input | int | 0 | 0..31 | gm_RandomMod(count). |
| `cur` | output | int | 0 |  | Index of the entry stored in ring->cur. |
| `step` | output | int | 1 |  | ring->step: how many entries the pickers advance each time. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_BuildActionCandidates` | native disassembly | SIZE_MISMATCH | GOLDTL `0x004a3530` | [`ai_BuildActionCandidates.c`](../../../../src/Develop/DieGildeAddOn/game/ai_BuildActionCandidates.c) |

## Notes

- The three gm_RandomMod calls and the two exits were confirmed natively (0x004a4019, 0x004a4036, 0x004a4071, 0x004a40a5). The search for the largest usable table index (from g_664440, the last of 11 entries, down to the first entry below the count) and the divisibility test were checked in the disassembly (0x004a4002-0x004a4087) and match ai_BuildActionCandidates.c:358-372. Table values read from the GOLDTL image at 0x00664418.
