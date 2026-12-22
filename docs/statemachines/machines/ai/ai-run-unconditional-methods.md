# Run routines without branches

Generated from [`data/ai/ai-run-unconditional-methods.json`](../../data/ai/ai-run-unconditional-methods.json). Do not edit.

[Atlas](../../README.md) / [ai](README.md) / [All systems of the game](../app/game-systems.md) / [Computer players overview](ai-overview.md) / [AI decision: choose and run one method](ai-decision-cycle.md)

Run routines that do not inspect their orders: they send their request and return their method id, or are empty stubs that return 0. Collected in one machine, one event per routine.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ai-run-unconditional-methods)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 3 (Component) | 3 | 9 |  |

Reviewed: a second reader compared every transition with the code.

![Run routines without branches](../../svg/ai/ai-run-unconditional-methods.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Order stored, not executed" as s0
    state "Request sent" as s1
    state "Nothing done" as s2
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: run-bildung
    any_state --> s1: run-bildung-beruf
    any_state --> s1: run-repair
    any_state --> s1: run-theater
    any_state --> s1: run-vergnuegen
    any_state --> s1: run-ehrerbietung [person_ok]
    any_state --> s2: run-ehrerbietung
    any_state --> s2: run-upgrade
    any_state --> s2: run-upgrade-ap
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Order stored, not executed |  | initial | The selector has stored the order records for this method in the entity record. Nothing has been sent to the game yet. |  |
| Request sent |  | normal | The routine sent its request and reported its method id. |  |
| Nothing done |  | normal | The routine returned 0. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | run-bildung |  | Request sent | The character educates itself: it loses the action points named in the order and an education action (message 0x60) with the chosen subject is sent. | `ret = 4`<br>returns `4` | `cm_RequestModifyHealth` `cm_SendCopyEntityData` | `ai_RunBildung.c:28` |
| 1 | any state | run-bildung-beruf |  | Request sent | The character trains its trade skill: action point cost from the order, then message 0x60 addressed to itself. | `ret = 5`<br>returns `5` | `cm_RequestModifyHealth` `cm_SendCopyEntityData` | `ai_RunBildungBeruf.c:13` |
| 2 | any state | run-repair |  | Request sent | The owner has a building renovated (log tag renovieren): message 0x1c is sent and the cost in the order is taken from the paying entity. The cost is also added to field +0x44 of the owner's table entry. | `ret = 0x0f`<br>returns `0x0f` | `cm_SendLogAction` `cm_RequestMoveCredits` `cm_SendCopyEntityData` `cm_SendTraceEnd` `gm_GetEntityTableEntry` | `ai_RunRepairBuilding.c:23` |
| 3 | any state | run-theater |  | Request sent | The character stages or visits a play: it pays action points and action message 0xa0 is sent for the theatre building. | `ret = 0x46`<br>returns `0x46` | `gm_ModifyHealth` `cm_SendCopyEntityData` | `ai_RunTheater.c:22` |
| 4 | any state | run-vergnuegen |  | Request sent | Placeholder pleasure method: nothing happens in the world, but returning 3 lets the selector relieve the character's pleasure drive. | `ret = 3`<br>returns `3` |  | `ai_RunDummyVergnuegen.c:5` |
| 5 | any state | run-ehrerbietung | `person_ok` | Request sent | The character pays respect (Ehrerbietung) to a person: it gets bit 0x20 of flags_1cc, pays action points, and the person's favor rises by five times the points paid. | `ret = 0x47`<br>returns `0x47` | `gm_LookupEntityRecordById` `cm_RequestChangeBits` `gm_ModifyHealth` `cm_RequestCopyEntityData` | `ai_RunEhrerbietung.c:18` |
| 6 | any state | run-ehrerbietung |  | Nothing done | The person to honour no longer exists. | `ret = 0`<br>returns `0` | `gm_LookupEntityRecordById` | `ai_RunEhrerbietung.c:15` |
| 7 | any state | run-upgrade |  | Nothing done | Upgrading a business with credits has no run routine body: it always fails, so the method can be planned but never executed. | `ret = 0`<br>returns `0` |  | `ai_RunBetriebUpgraden.c:4` |
| 8 | any state | run-upgrade-ap |  | Nothing done | Upgrading a business with action points has no run routine body either. | `ret = 0`<br>returns `0` |  | `ai_RunBetriebUpgradenAP.c:4` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run-bildung` | ai_RunBildung() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |
| `run-bildung-beruf` | ai_RunBildungBeruf() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |
| `run-repair` | ai_RunRepairBuilding() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |
| `run-theater` | ai_RunTheater() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |
| `run-vergnuegen` | ai_RunDummyVergnuegen() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |
| `run-ehrerbietung` | ai_RunEhrerbietung() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |
| `run-upgrade` | ai_RunBetriebUpgraden() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |
| `run-upgrade-ap` | ai_RunBetriebUpgradenAP() | ai_RunSelectedMethod calls this routine through am_Methods[saved_method].run with the entity and the two order records stored at entity +0x134 and +0x14c by the method selector. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `person_ok` | input | bool | 1 |  | Ehrerbietung only: the honoured person exists. |
| `ret` | output | int | 0 |  | Executed method id or 0. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `ai_RunBildung` | C source | RELOC | GOLDTL `0x00495f80` | [`ai_RunBildung.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunBildung.c) |
| `ai_RunBildungBeruf` | C source | RELOC | GOLDTL `0x00496480` | [`ai_RunBildungBeruf.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunBildungBeruf.c) |
| `ai_RunRepairBuilding` | C source | RELOC | GOLDTL `0x004978d0` | [`ai_RunRepairBuilding.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunRepairBuilding.c) |
| `ai_RunTheater` | C source | RELOC | GOLDTL `0x004abd80` | [`ai_RunTheater.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunTheater.c) |
| `ai_RunDummyVergnuegen` | C source | EXACT | GOLDTL `0x00495a70` | [`ai_RunDummyVergnuegen.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunDummyVergnuegen.c) |
| `ai_RunEhrerbietung` | C source | RELOC | GOLDTL `0x004abf80` | [`ai_RunEhrerbietung.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunEhrerbietung.c) |
| `ai_RunBetriebUpgraden` | C source | EXACT | GOLDTL `0x00498f40` | [`ai_RunBetriebUpgraden.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunBetriebUpgraden.c) |
| `ai_RunBetriebUpgradenAP` | C source | EXACT | GOLDTL `0x00498e10` | [`ai_RunBetriebUpgradenAP.c`](../../../../src/Develop/DieGildeAddOn/game/ai_RunBetriebUpgradenAP.c) |

## Notes

- ai_RunBetriebUpgraden and ai_RunBetriebUpgradenAP are EXACT matches of a 3 byte 'return 0' in GOLDTL (0x00498f40, 0x00498e10). ai_RunDummyVergnuegen is an EXACT 6 byte 'return 3'.
- ai_RunBildung and ai_RunBildungBeruf do not clear the message buffer before sending.
- ai_RunVerfluchen and its GOLD variant are documented in ai-method-verfluchen (part 2).
