# Upgrade dummy action (kind 2): finish a building item upgrade

Generated from [`data/actions/he-run-upgrade-dummy.json`](../../data/actions/he-run-upgrade-dummy.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md) / [Action record lifecycle (he_ActionSlots)](action-record-lifecycle.md)

Waits for the due time, then delivers one item of the upgrade type (+0xac) to the object +0xb0 of a Gebaeude through cm_SendSellObjekt with no seller (-1) and price 0, waits for that command and applies the result: a section of the building is activated or an entity data copy is sent, and the owner gets a message. Kind 0x02 is HE_UPGRADE_DUMMY (upgrade placeholder) in he_ActionNames.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/he-run-upgrade-dummy)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 5 | `((HE_ACTION_RECORD*) rec)->action_state` |

Reviewed: a second reader compared every transition with the code.

![Upgrade dummy action (kind 2): finish a building item upgrade](../../svg/actions/he-run-upgrade-dummy.svg)

```mermaid
stateDiagram-v2
    state "0 Start" as s0
    state "1 Wait for due time" as s1
    state "2 Wait for sell command" as s2
    state "Freed" as s3
    [*] --> s0
    s0 --> s1: step
    s1 --> s3: step [due && !building_found]
    s1 --> s2: step [due]
    s2 --> s3: step [cmd_done && (!building_found || !cmd_result)]
    s2 --> s3: step [cmd_done]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| 0 Start | `0` | initial | A building extension has been ordered. The first call only moves on to the wait state. |  |
| 1 Wait for due time | `1` | normal | The extension is under construction until its completion time. |  |
| 2 Wait for sell command | `2` | normal | Construction time is over and the delivery of the upgrade item is waiting for its command result. |  |
| Freed |  | final | The action record is released and the action no longer exists. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | 0 Start | step |  | 1 Wait for due time | The order is taken up; from now on the action only watches the completion time. |  |  | `he_RunUpgradeDummy.c:73` |
| 1 | 1 Wait for due time | step | `due && !building_found` | Freed | The building disappeared during construction, so the order is dropped. |  | `he_FreeAction` | `he_RunUpgradeDummy.c:78` |
| 2 | 1 Wait for due time | step | `due` | 2 Wait for sell command | Construction time is over: one item of the upgrade type is delivered to object +0xb0 of the building. cm_SendSellObjekt(+0xb0, -1, word +0xac, 1, active town, 0); the command id goes to +0xb4. |  | `gm_QueryEntities` `cm_SendSellObjekt` | `he_RunUpgradeDummy.c:83` |
| 3 | 2 Wait for sell command | step | `cmd_done && (!building_found \|\| !cmd_result)` | Freed | The building or the placeholder is gone, so nothing is completed. |  | `he_FreeAction` | `he_RunUpgradeDummy.c:100` |
| 4 | 2 Wait for sell command | step | `cmd_done` | Freed | The extension is complete: a new section of the building becomes usable where the item calls for one, and the owner is told. When the owner slot type is 6 a message box is posted (text 0x1c2b or 0x1c2d, code 0x606, or 0x60b when a type 1 owner with bit 0x01 of +0x1b4 exists and +0xb8 is nonzero) and bits 0xa0 are set in result +0x13. System message 4 for the Gebaeude follows in every case. | `section = item == 0x1f9 ? 1 : item == 0x1fd ? 2 : item == 0x201 ? 3 : 0`<br>`done = 1` | `gv_RequestActivateSection` `cm_SendCopyEntityData` `he_MessageBoxQuickjump` `cm_RequestSysMessage` `he_FreeAction` | `he_RunUpgradeDummy.c:104` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `step` | Run handler call | One call of the Run function for this action record, made when the due time at +0x52 is reached. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `due` | input | bool | 0 |  | gm_CompareGameTime(+0x52, gm_GameTime) < 0. |
| `building_found` | input | bool | 1 |  | The Gebaeude at +0x10 resolves. |
| `cmd_done` | input | bool | 0 |  | cm_GetCommandStatus(+0xb4) is nonzero. |
| `cmd_result` | input | bool | 1 |  | cm_GetCommandResult(+0xb4) is not null. |
| `item` | input | int | 505 | 301 = 0x12d, entity data copy packet 0x2a, 505 = 0x1f9, section 1, 509 = 0x1fd, section 2, 513 = 0x201, section 3 | Item type word of the command result. |
| `section` | output | int | 0 |  | Section passed to gv_RequestActivateSection, 0 if none. |
| `done` | output | bool | 0 |  | The upgrade result was applied. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_RunUpgradeDummy` | C source | RELOC | GOLDTL `0x0055c270` | [`he_RunUpgradeDummy.c`](../../../../src/Develop/DieGildeAddOn/game/he_RunUpgradeDummy.c) |

## Notes

- The function has no case for -1 or -2; a cancelled record is not freed here.
- Registered with he_StartUpgradeDummy (he_StartUpgradeDummy.c) for kind 2 in he_RegisterActionHandlers.c:130. The starter is not covered by this machine.
- RELOC in GOLD 0x005540e0, GOLDTL 0x0055c270 and GOLDDETL 0x005424c0.
