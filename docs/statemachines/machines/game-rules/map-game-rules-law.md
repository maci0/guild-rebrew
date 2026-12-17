# Crimes, privileges and laws

Generated from [`data/game-rules/map-game-rules-law.json`](../../data/game-rules/map-game-rules-law.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md)

Crimes, privileges and laws: the 3 machines of this part of the game and what activates them. A deed, a privilege or a law is checked, and the matching machine takes over.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/map-game-rules-law)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 4 | 6 |  |

![Crimes, privileges and laws](../../svg/game-rules/map-game-rules-law.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Rules waiting" as s0
    state "Crime report attempt" as s1
    state "Loesegeld ransom action" as s2
    state "Privileg handler dispatch" as s3
    [*] --> s0
    s0 --> s1: to-crime-report-attempt
    s1 --> s0: done
    s0 --> s2: to-loesegeld-action
    s2 --> s0: done
    s0 --> s3: to-privilege-dispatch
    s3 --> s0: done
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Rules waiting |  | initial | No rule is being applied. The world waits for a tick, a round end or an order. |  |
| Crime report attempt |  | normal | gm_TryRecordCrime decides whether a deed becomes a Straftat (recorded crime). The law table entry for the deed kind compares its value with the deed parameter, then the culprit can escape notice by a chance roll, and an alibi object halves what is left. | [Crime report attempt](crime-report-attempt.md) |
| Loesegeld ransom action |  | normal | Loesegeld (ransom) action of the Diebesgilde (thieves guild). The entity in +0xac is asked to pay the amount in +0xb4 to the entity in +0xb0. A player answers a popup, an NPC decides by a roll once the due time passes. | [Loesegeld ransom action](loesegeld-action.md) |
| Privileg handler dispatch |  | normal | Routes a Privileg (privilege of rank, office or title) request to one of 58 handlers by index. gm_CheckPrivilege validates the index and the entity, then calls gm_PrivilegeHandlers[index] and returns its result code. | [Privileg handler dispatch](privilege-dispatch.md) |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Rules waiting | to-crime-report-attempt |  | Crime report attempt | A deed, a privilege or a law is checked. |  |  |  |
| 1 | Crime report attempt | done |  | Rules waiting | Crime report attempt has finished its step and control returns to the caller. |  |  |  |
| 2 | Rules waiting | to-loesegeld-action |  | Loesegeld ransom action | A deed, a privilege or a law is checked. |  |  |  |
| 3 | Loesegeld ransom action | done |  | Rules waiting | Loesegeld ransom action has finished its step and control returns to the caller. |  |  |  |
| 4 | Rules waiting | to-privilege-dispatch |  | Privileg handler dispatch | A deed, a privilege or a law is checked. |  |  |  |
| 5 | Privileg handler dispatch | done |  | Rules waiting | Privileg handler dispatch has finished its step and control returns to the caller. |  |  |  |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `to-crime-report-attempt` | Crime report attempt | A deed, a privilege or a law is checked: Crime report attempt. |
| `to-loesegeld-action` | Loesegeld ransom action | A deed, a privilege or a law is checked: Loesegeld ransom action. |
| `to-privilege-dispatch` | Privileg handler dispatch | A deed, a privilege or a law is checked: Privileg handler dispatch. |
| `done` | part finished | The active part has done its work and returns to the code that called it. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_TryRecordCrime` | C source | RELOC | GOLDTL `0x004f4f60` | [`gm_TryRecordCrime.c`](../../../../src/Develop/DieGildeAddOn/game/gm_TryRecordCrime.c) |
| `gm_HandleLoesegeld` | C source | RELOC | GOLDTL `0x00569a90` | [`gm_HandleLoesegeld.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleLoesegeld.c) |
| `gm_CheckPrivilege` | C source | RELOC | GOLDTL `0x004fa5b0` | [`gm_CheckPrivilege.c`](../../../../src/Develop/DieGildeAddOn/game/gm_CheckPrivilege.c) |

## Sub-machines

- [Crime report attempt](crime-report-attempt.md): gm_TryRecordCrime decides whether a deed becomes a Straftat (recorded crime). The law table entry for the deed kind compares its value with the deed parameter, then the culprit can escape notice by a chance roll, and an alibi object halves what is left. A recorded crime is sent to all machines.
- [Loesegeld ransom action](loesegeld-action.md): Loesegeld (ransom) action of the Diebesgilde (thieves guild). The entity in +0xac is asked to pay the amount in +0xb4 to the entity in +0xb0. A player answers a popup, an NPC decides by a roll once the due time passes.
- [Privileg handler dispatch](privilege-dispatch.md): Routes a Privileg (privilege of rank, office or title) request to one of 58 handlers by index. gm_CheckPrivilege validates the index and the entity, then calls gm_PrivilegeHandlers[index] and returns its result code.

## Notes

- This is a map of the parts below it. It shows what activates each part. Parts that run independently of each other can be active at the same time in the game; the map follows one of them at a time.
