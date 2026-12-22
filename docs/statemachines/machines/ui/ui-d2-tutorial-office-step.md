# Tutorial office step

Generated from [`data/ui/ui-d2-tutorial-office-step.json`](../../data/ui/ui-d2-tutorial-office-step.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [New game, mission and network screens](map-ui-session.md)

Tutorial helper with two actions. Action 0 triggers office action type 1. Action 1 finds the first entity slot of type 5 and applies it for the first office candidate.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-tutorial-office-step)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 4 (Micro) | 4 | 3 |  |

Reviewed: a second reader compared every transition with the code.

![Tutorial office step](../../svg/ui/ui-d2-tutorial-office-step.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Office action type 1 triggered" as s1
    state "Applied for office" as s2
    state "Nothing applied" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: action0
    any_state --> s2: action1 [haveType5 && candidates ＞ 0]
    any_state --> s3: action1
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | The tutorial has not asked for an office step yet. |  |
| Office action type 1 triggered |  | normal | The tutorial forced the election or office event of type 1 to happen. |  |
| Applied for office |  | normal | The first computer-controlled dynasty member (state 5) applied for the first office open to it. |  |
| Nothing applied |  | normal | No character in state 5 or no open office was found, so no application was made. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | action0 |  | Office action type 1 triggered | The tutorial script wants the office event to start now. |  | `amt_TriggerOfficeActionByType` | `d2_RunTutorialOfficeStep.c:21` |
| 1 | any state | action1 | `haveType5 && candidates > 0` | Applied for office | The tutorial script asks for an application: the first character slot in state 5 (a computer-controlled dynasty member) applies for the first office amt_SelectOfficeCandidates offers it. | `applied = 1` | `amt_SelectOfficeCandidates` `amt_ApplyForOffice` | `d2_RunTutorialOfficeStep.c:33` |
| 2 | any state | action1 |  | Nothing applied | The tutorial asked for an application but no character is in state 5 or nothing is open to it. |  |  | `d2_RunTutorialOfficeStep.c:28` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `action0` | d2_RunTutorialOfficeStep(0) | The tutorial script requests step 0. |
| `action1` | d2_RunTutorialOfficeStep(1) | The tutorial script requests step 1. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `haveType5` | input | bool | 1 |  | Some character slot has state byte +2 equal to 5, the state of a computer-controlled dynasty member (6 and 7 are human players). |
| `candidates` | input | int | 1 | 0..3 | amt_SelectOfficeCandidates(slot, 1, out). |
| `applied` | output | bool | 0 |  | amt_ApplyForOffice was called. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunTutorialOfficeStep` | C source | RELOC | GOLDTL `0x0057fea0` | [`d2_RunTutorialOfficeStep.c`](../../../../src/Develop/Units/d2.v1/d2_RunTutorialOfficeStep.c) |

## Notes

- Any other action value returns at once.
