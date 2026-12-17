# Meisterliste form builder

Generated from [`data/ui/ui-d2-meister-liste-dialog.json`](../../data/ui/ui-d2-meister-liste-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Books and lists](map-ui-books.md)

Builds the Meisterliste (list of masters) panel: one row with a budget slider (building field +0x39, ai_budget_allowance, the purchase budget) per building of the local player that has a manager other than the player. It returns the form handle, or destroys the form and returns -1 when no row was built. The frame handling lives in the callers.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-meister-liste-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| lifecycle | 2 (Feature) | 4 | 3 |  |

Reviewed: a second reader compared every transition with the code.

![Meisterliste form builder](../../svg/ui/ui-d2-meister-liste-dialog.svg)

```mermaid
stateDiagram-v2
    state "No form" as s0
    state "Form built" as s1
    state "Handle returned" as s2
    state "Destroyed, returns -1" as s3
    [*] --> s0
    s0 --> s1: build
    s1 --> s3: [rows == 0]
    s1 --> s2
    s2 --> [*]
    s3 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| No form |  | initial | The Meisterliste panel does not exist. |  |
| Form built |  | choice | The panel was created and filled with one row per employed master. Form loaded, 128 row records reset to -1, scrollbar created, rows appended. |  |
| Handle returned |  | final | The panel is on screen and its handle goes back to the caller, which runs the input handling. Each row has a button, name text, value text (the manager's entity field +0x1b8) and a slider from 0x3e8 to 0x2328 set to the building's ai_budget_allowance (+0x39) in town currency units. |  |
| Destroyed, returns -1 |  | final | The player employs no masters, so the panel was removed again and the caller gets -1. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | No form | build |  | Form built | The caller asks for the list of masters. Every business of the player whose owner lookup (gm_FindBuildingOwner) finds a person other than the player gets a row with its purchase budget slider. | `rows = masters`<br>`ret_valid = 0` | `d2_LoadForm` `d2_CenterDialogWindows` `d2_CreateWindowScrollbar` `gm_StartFilteredEntitySearch` `gm_FindBuildingOwner` `gm_FindNextFilteredEntity` | `d2_RunMeisterListeDialog.c:60` |
| 1 | Form built | automatic | `rows == 0` | Destroyed, returns -1 | No business has a hired master. There is nothing to show. |  | `d2_DestroyForm` | `d2_RunMeisterListeDialog.c:117` |
| 2 | Form built | automatic |  | Handle returned | At least one master is listed and the panel stays open. | `ret_valid = 1` |  | `d2_RunMeisterListeDialog.c:121` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `build` | d2_RunMeisterListeDialog() | A caller such as the player statistics screen asks for the panel. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `masters` | input | int | 1 | 0..128 | Buildings from gm_StartFilteredEntitySearch(1, 4, local slot) whose gm_FindBuildingOwner result is not the local player. |
| `rows` | output | int | 0 |  | Rows stored in d2_MeisterListeRows. |
| `ret_valid` | output | bool | 0 |  | A form handle was returned instead of -1. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunMeisterListeDialog` | C source | RELOC | GOLDTL `0x005c89a0` | [`d2_RunMeisterListeDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunMeisterListeDialog.c) |

## Notes

- Despite the Run name this function has no frame loop. d2_MeisterListeRows is also referenced by d2_InitMeisterListeDialog.c and d2_OpenPlayerStats.c, which are not covered by this machine.
- Only GOLDTL and GOLDDETL addresses exist for this function.
