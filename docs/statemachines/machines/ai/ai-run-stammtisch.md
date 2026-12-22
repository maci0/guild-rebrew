# Run: Stammtisch (regulars' table)

Generated from [`data/ai/ai-run-stammtisch.json`](../../data/ai/ai-run-stammtisch.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Executes method 0x35: the character joins or leaves a Stammtisch (a tavern circle that votes together), or decides to stay as it is. The operation is a four character code in the order. In every case bit 0x2000000 of f_1c8 is set, which marks the decision as made.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-stammtisch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 5 | 4 |  |

Reviewed: a second reader compared every transition with the code.

![Run: Stammtisch (regulars' table)](../../svg/ai/ai-run-stammtisch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Joined" as s1
    state "Left" as s2
    state "No change" as s3
    state "Rejected" as s4
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run [op == 0x6a6f696e]
    any_state --> s2: run [op == 0x6c656176]
    any_state --> s3: run [op == 0x6e6f6f70]
    any_state --> s4: run
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Joined |  | normal | A join request for the meeting was sent (log tag stammtisch join AI Plr). |  |
| Left |  | normal | A leave request was sent. |  |
| No change |  | normal | Only the decision flag was set. |  |
| Rejected |  | normal | The order does not fit this routine or its target no longer exists. Nothing was sent and the turn is wasted. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run | `op == 0x6a6f696e` | Joined | The character takes a seat at the table. | `ret = 0x35`<br>`decided = 1`<br>`request = 1`<br>returns `0x35` | `cm_RequestJoinLeaveElection` `cm_RequestChangeBits` | `ai_RunStammtisch.c:22` |
| 1 | any state | run | `op == 0x6c656176` | Left | The character leaves the table. | `ret = 0x35`<br>`decided = 1`<br>`request = 2`<br>returns `0x35` | `cm_RequestJoinLeaveElection` `cm_RequestChangeBits` | `ai_RunStammtisch.c:32` |
| 2 | any state | run | `op == 0x6e6f6f70` | No change | The character considered the Stammtisch and keeps its current seat. | `ret = 0x35`<br>`decided = 1`<br>`request = 0`<br>returns `0x35` | `cm_RequestChangeBits` | `ai_RunStammtisch.c:42` |
| 3 | any state | run |  | Rejected | The character does nothing about the regulars' table, because the order holds an operation code other than join, leave or stay. | `ret = 0`<br>`request = 0`<br>returns `0` |  | `ai_RunStammtisch.c:46` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | ai_RunStammtisch() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `op` | input | int | 1785686382 | 1785686382 = join, 1818583414 = leav, 1852796784 = noop | Field +8 of the order: 'join' 0x6a6f696e, 'leav' 0x6c656176, 'noop' 0x6e6f6f70. |
| `decided` | output | bool | 0 |  | f_1c8 bit 0x2000000 was set. |
| `request` | output | int | 0 |  | 1 join request sent, 2 leave request sent, 0 none. |
| `ret` | output | int | 0 |  | Value returned to ai_RunSelectedMethod: the id of the method that was executed, or 0 when nothing was done. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunStammtisch` | C source | RELOC | GOLDTL `0x0049f5c0` | [`ai_RunStammtisch.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunStammtisch.c) |

## Notes

- Source header lists only GOLDDETL; GOLD 0x0049fb80 and GOLDTL 0x0049f5c0 from functions.tsv.
- f_1c8 bit 0x2000000 lasts for one round: gm_RunRoundUpdate clears it at every round change (see round-entity-flag-reset).
