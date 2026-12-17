# Summons to court

Generated from [`data/cutscenes/cut-prozess-notify.json`](../../data/cutscenes/cut-prozess-notify.json). Do not edit.

[Atlas](../../README.md) / [cutscenes](README.md) / [All systems of the game](../app/game-systems.md) / [Cutscenes overview](cutscenes-overview.md) / [Court trial (Prozess)](cut-prozess-trial.md)

One hour before a trial the host checks whether all parties can come. If so, the human players among them get a summons. If not, they learn why the trial is cancelled and the crime returns to its former state.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cut-prozess-notify)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Summons to court](../../svg/cutscenes/cut-prozess-notify.svg)

```mermaid
stateDiagram-v2
    state "Trial planned" as s0
    state "Going through the list" as s1
    state "Checking one party" as s2
    state "Parties summoned" as s3
    state "Trial cancelled" as s4
    [*] --> s0
    s0 --> s1: check
    s1 --> s2: next [party ＜ 5 || (party == 5 && count ≥ 6)]
    s1 --> s3: next
    s2 --> s4: [missing]
    s2 --> s4: [blocked && action_3d]
    s2 --> s4: [blocked]
    s2 --> s1
    s3 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Trial planned |  | initial | Nobody has been called yet. |  |
| Going through the list |  | normal | The parties are checked in turn. |  |
| Checking one party |  | choice | The state of this person decides. |  |
| Parties summoned |  | final | All human parties have received a summons that fits their part. |  |
| Trial cancelled |  | final | The human parties read why there will be no trial. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Trial planned | check |  | Going through the list | The list is opened. |  |  | `cut_NotifyProzess.c:35` |
| 1 | Going through the list | next | `party < 5 \|\| (party == 5 && count >= 6)` | Checking one party | The next party is looked up. |  | `gm_LookupEntityRecordById` | `cut_NotifyProzess.c:55` |
| 2 | Going through the list | next |  | Parties summoned | All can come and the summonses go out. |  | `he_SendCmdMessage` | `cut_NotifyProzess.c:156` |
| 3 | Checking one party | automatic | `missing` | Trial cancelled | This party is gone, dead (health 0) or in entity state 15, so the trial cannot go ahead. | `error = party < 4 ? party + 1 : party` | `he_PostEntityMessage` `cm_RequestUpdateStraftatState` | `cut_NotifyProzess.c:189` |
| 4 | Checking one party | automatic | `blocked && action_3d` | Trial cancelled | This party cannot come because kidnappers hold it (action 0x3d). | `error = 6` | `he_StartHandlungSearch` `he_PostEntityMessage` `cm_RequestUpdateStraftatState` | `cut_NotifyProzess.c:65` |
| 5 | Checking one party | automatic | `blocked` | Trial cancelled | This party is blocked. | `error = 7` | `he_PostEntityMessage` `cm_RequestUpdateStraftatState` | `cut_NotifyProzess.c:61` |
| 6 | Checking one party | automatic |  | Going through the list | This party can come. | `party++` |  | `cut_NotifyProzess.c:76` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `check` | One hour before | The scheduler asks whether the trial can take place. |
| `next` | Next party | The next name on the list is checked. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `party` | internal | int | 0 | 0 = accuser, 1 = defendant, 2 = judge, 3 = first assessor, 4 = second assessor, 5 = torturer, 6 = all checked | Party being checked. |
| `count` | input | int | 6 | 0..16 | Number of participants. The torturer is only checked when there are at least six. |
| `missing` | input | bool | 0 |  | The party being checked has no record, has health 0 (dead) or is in entity state 15. |
| `blocked` | input | bool | 0 |  | The party being checked is blocked, for example in prison (record byte +0x1b1). |
| `action_3d` | input | bool | 0 |  | A running action 0x3d, HE_SPIELER_ENTFUEHRT (player kidnapped), holds the blocked person. It gives a different message. |
| `error` | output | int | 0 | 0 = none, 1 = accuser missing, 2 = defendant missing, 3 = judge missing, 4 = assessor missing, 5 = torturer missing, 6 = a party is held by kidnappers (action 0x3d), 7 = a party is blocked | Reason for cancelling. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cut_NotifyProzess` | C source | RELOC | GOLDTL `0x004dc7d0` | [`cut_NotifyProzess.c`](../../../../src/Develop/DieGildeAddOn/game/cut_NotifyProzess.c) |

## Notes

- The check of the defendant looks at the blocked byte of the accuser by mistake (cut_NotifyProzess.c:59). A blocked defendant is therefore not noticed. The shipped code does the same.
- The text 0x11d7 is appended to every summons.
