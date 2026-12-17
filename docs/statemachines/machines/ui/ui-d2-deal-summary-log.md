# Hit result log box

Generated from [`data/ui/ui-d2-deal-summary-log.json`](../../data/ui/ui-d2-deal-summary-log.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Fight and cannon screens](map-ui-combat.md)

A text box owned by the Kanone (cannon) screen that reports the outcome of a shot. Three result rows wait in d2_KanoneHitTable; a row is pending while its state equals its own index. The box is refreshed every 0x15e ticks, prints the first pending row and marks it done.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-deal-summary-log)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 5 | `d2_KanoneHitTable[i].state` |

Reviewed: a second reader compared every transition with the code.

![Hit result log box](../../svg/ui/ui-d2-deal-summary-log.svg)

```mermaid
stateDiagram-v2
    state "Box hidden" as s0
    state "Result shown" as s1
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: update [due && pending && has_targets]
    any_state --> s1: update [due && pending]
    s1 --> s0: update [due]
    s0 --> s0: update
    s1 --> s1: update
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Box hidden |  | initial | No result is shown. |  |
| Result shown |  | normal | The box lists up to three hit buildings with their owner and a damage wording, or says that nothing was hit. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | update | `due && pending && has_targets` | Result shown | A pending row with targets: each building is listed with text 0x406d (with owner) or 0x406c (city owned), and wording 0x4071, 0x4072 or 0x4073 by hit kind and strength. The row is marked done with -1. |  | `gm_ResolveEntityById` `io_AppendText` `d2_SetFormVisibility` | `d2_UpdateDealSummaryLog.c:58` |
| 1 | any state | update | `due && pending` | Result shown | A pending row without any target: text 0x406e is shown and the row is marked done. |  | `io_AppendText` `d2_SetFormVisibility` | `d2_UpdateDealSummaryLog.c:91` |
| 2 | Result shown | update | `due` | Box hidden | Nothing is pending at the next refresh, so the box is hidden. |  | `d2_SetFormVisibility` | `d2_UpdateDealSummaryLog.c:100` |
| 3 | Box hidden | update |  | Box hidden | No shot result is waiting, so the box stays hidden. |  |  | `d2_UpdateDealSummaryLog.c:48` |
| 4 | Result shown | update |  | Result shown | The refresh interval has not passed, the text stays. |  |  | `d2_UpdateDealSummaryLog.c:48` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `update` | d2_UpdateDealSummaryLog(screen) | Per frame call from the owning screen. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `due` | input | bool | 1 |  | 0x15e game ticks passed since the last refresh. |
| `pending` | input | bool | 0 |  | Some row i has state == i. |
| `has_targets` | input | bool | 1 |  | The pending row's first entry resolves to an existing building. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_UpdateDealSummaryLog` | C source | RELOC | GOLDTL `0x00588000` | [`d2_UpdateDealSummaryLog.c`](../../../../src/Develop/Units/d2.v1/d2_UpdateDealSummaryLog.c) |

## Notes

- The table name d2_KanoneHitTable and the function name disagree on what is listed (hits or deals). Wording follows the table name and the text selection by a float threshold of 25.0, which fits damage. Treat the game meaning as likely, not proven.
- Wording: entry kind 1 with value above 25.0 uses 0x4073, kind 1 otherwise 0x4072, other kinds 0x4071.
- d2_DealSummaryDirty is set while a pending row is processed and cleared before every return.
- Other writers of the row state: d2_OnKanoneSlotUpdate copies a received record into row record->index (d2_OnKanoneSlotUpdate.c:20), which makes the row pending when its state field equals that index; d2_RunKanoneUI sets all three rows to -1 when the screen opens and again after every shot (d2_RunKanoneUI.c:318-320 and 349-351), so results not yet shown are dropped when the player fires again.
