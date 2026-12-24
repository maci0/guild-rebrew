# Building upgrade step (command 0x3a)

Generated from [`data/commands/cm-building-upgrade-level.json`](../../data/commands/cm-building-upgrade-level.json). Do not edit.

[Atlas](../../README.md) / [commands](README.md) / [All systems of the game](../app/game-systems.md) / [Command system overview](commands-overview.md) / [Command id dispatch (client and server tables)](cm-command-dispatch.md)

Command 0x3a raises a building by one level. The building's type id is incremented, which selects the next level's type entry, and half of the missing condition is restored. A building at its highest level is refused.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/cm-building-upgrade-level)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| fsm | 4 (Micro) | 2 | 4 | `*(unsigned char*) building (type id)` |

Reviewed: a second reader compared every transition with the code.

![Building upgrade step (command 0x3a)](../../svg/commands/cm-building-upgrade-level.svg)

```mermaid
stateDiagram-v2
    state "Below highest level" as s0
    state "Highest level" as s1
    [*] --> s0
    s0 --> s0: upgrade [!found]
    s0 --> s1: upgrade [level + 1 ≥ max_level]
    s0 --> s0: upgrade
    s1 --> s1: upgrade
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Below highest level |  | initial | The building can still be extended. |  |
| Highest level |  | normal | The building is fully extended. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Below highest level | upgrade | `!found` | Below highest level | The building to upgrade does not exist. | `ret = 1` |  | `cm_ExSetGebUpgrade:16` |
| 1 | Below highest level | upgrade | `level + 1 >= max_level` | Highest level | The owner extends the building to its final level. Half of the damage is repaired on the way. | `level++`<br>`cond += (100 - cond) / 2`<br>`ret = 0` | `gm_SetBuildingWorkerLimits` `gm_AllocBuildingDefaults` `gv_UpgradeField` `gm_ObjectsAvailble` | `cm_ExSetGebUpgrade:26` |
| 2 | Below highest level | upgrade |  | Below highest level | The owner extends the building by one level. Half of the damage is repaired on the way. | `level++`<br>`cond += (100 - cond) / 2`<br>`ret = 0` | `gm_SetBuildingWorkerLimits` `gm_AllocBuildingDefaults` `gv_UpgradeField` `gm_ObjectsAvailble` | `cm_ExSetGebUpgrade:26` |
| 3 | Highest level | upgrade |  | Highest level | No further upgrade exists for this building. Reports 'cm_ExSetGebUpgrade(): already highest level'. | `ret = 1` |  | `cm_ExSetGebUpgrade:23` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `upgrade` | command 0x3a executes | The owner orders an upgrade of the building. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `found` | input | bool | 1 |  | The building id resolves. |
| `level` | internal | int | 1 | 1..8 | Type entry byte +0x247. |
| `max_level` | input | int | 3 | 1..8 | Type entry byte +0x248. |
| `cond` | internal | int | 60 | 0..100 | Building byte +0x5c, the condition in percent. |
| `ret` | output | int | 0 |  | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `cm_ExSetGebUpgrade` | C source | EXACT | SERVER `0x1000f590` | [`command.c`](../../../../src/Develop/DieGildeAddOn/command/command.c) |

## Notes

- gv_UpgradeField runs only when the type's class byte is 0x1d (cm_ExSetGebUpgrade:32).
- On success the result record gets status 2, byte 1 cleared and result 0 (cm_ExSetGebUpgrade:39). cm_ExecCommand already presets these values before every dispatch, and handlers such as cm_ExJoinLeaveElection write 1 on success, so a caller polling the status sees an upgrade as not accepted. The server passes no result record, so this only matters for a caller with one.
- Before the lookup, on every path, the server writes gm_NextEntityId into command field +0x14 (cm_ExSetGebUpgrade:7). The client handler copies it into its own gm_NextEntityId when online.
- The condition byte is read through a 16 bit pointer at index 0x2e, byte offset 0x5c.
- Client handler of GOLDTL and GOLDDETL: cm_ExGebUpgrade in command.c (GOLDTL 0x004cb7f0), not a candidate of this slice.
