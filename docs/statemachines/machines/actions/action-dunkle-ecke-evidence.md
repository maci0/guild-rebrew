# Dunkle Ecke evidence and visit counters

Generated from [`data/actions/action-dunkle-ecke-evidence.json`](../../data/actions/action-dunkle-ecke-evidence.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md) / [Dunkle Ecke (dark corner informant) action 0x74](action-dunkle-ecke.md)

Two counters of the Dunkle Ecke record: remaining building visits (+0xbc) and gathered evidence (+0xc0). Each completed visit lowers the first and may raise the second; three pieces of evidence end the tour early.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-dunkle-ecke-evidence)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 3 | `((HE_ACTION_RECORD*) dlg)->f_bc, ((HE_ACTION_RECORD*) dlg)->f_c0` |

Reviewed: a second reader compared every transition with the code.

![Dunkle Ecke evidence and visit counters](../../svg/actions/action-dunkle-ecke-evidence.svg)

```mermaid
stateDiagram-v2
    state "Visits remain" as s0
    state "Tour over" as s1
    [*] --> s0
    s0 --> s0: init
    s0 --> s1: visit [evidence + (evidence ＜ 1 ? 1 ∶ skill_roll) ＞ 2 …]
    s0 --> s0: visit
    s1 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Visits remain |  | initial | The informant still has buildings to visit and fewer than three pieces of evidence. |  |
| Tour over |  | final | The informant has seen enough buildings or found three pieces of evidence. visits_left <= 0: he_RunDunkleEcke sends the informant home (state 3). |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Visits remain | init |  | Visits remain | A new evidence hunt starts with 5 to 8 planned building visits and no evidence. | `visits_left = visits_init`<br>`evidence = 0` |  | `he_InitDunkleEcke.c:38` |
| 1 | Visits remain | visit | `evidence + (evidence < 1 ? 1 : skill_roll) > 2 \|\| visits_left - 1 <= 0` | Tour over | The first visit always yields one piece (0x0055779a). Later visits add one on a successful roll (0x005577c1). More than 2 pieces zero the visit counter (0x005577d0). | `visits_left--`<br>`evidence += evidence < 1 ? 1 : skill_roll`<br>`visits_left = evidence > 2 ? 0 : visits_left` |  | `0x005577c7` |
| 2 | Visits remain | visit |  | Visits remain | The informant finished one visit and has more to do. The first visit always yields a piece of evidence, later ones depend on a skill roll. | `visits_left--`<br>`evidence += evidence < 1 ? 1 : skill_roll` |  | `0x005577c1` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `init` | he_InitDunkleEcke() | Create handler seeds the counters. |
| `visit` | informant arrived (state 2) | One state 2 dispatch with the informant at the target building. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `visits_init` | input | int | 5 | 5..8 | gm_RandomMod(4) + 5. |
| `skill_roll` | input | bool | 1 |  | gm_RandomFloat01() * 0.5 < skill 2 of the visited building's owner. |
| `visits_left` | internal | int | 5 |  | How many more buildings the informant will visit on this hunt (record field +0xbc). The hunt ends at 0. |
| `evidence` | internal | int | 0 | 0..3 | Pieces of evidence gathered so far (record field +0xc0). Three pieces end the hunt early. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunDunkleEcke` | native disassembly | SIZE_MISMATCH | GOLDTL `0x00557460` | [`he_RunDunkleEcke.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunDunkleEcke.c) |
| `he_InitDunkleEcke` | C source | RELOC | GOLDTL `0x00557270` | [`he_InitDunkleEcke.c`](../../../../src/Develop/DieGildeAddOn/game/he_InitDunkleEcke.c) |

## Notes

- Native addresses refer to the GOLDTL function at 0x00557460; the same logic is at he_RunDunkleEcke.c:157-170.
