# Action request handlers: query and execute modes

Generated from [`data/actions/action-request-mode-dispatch.json`](../../data/actions/action-request-mode-dispatch.json). Do not edit.

[Atlas](../../README.md) / [actions](README.md) / [All systems of the game](../app/game-systems.md) / [Actions (Handlungen) overview](actions-overview.md)

Shared routing of the he_Handle*Request functions. Each gets an entity and a request whose first int is the mode. Mode 1 asks whether the action is offered and fills the tooltip text; mode 3 executes it by opening the action's dialog. The handler returns 1 when the action is not available and 2 (or the dialog's result) when it is.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/action-request-mode-dispatch)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| dispatcher | 2 (Feature) | 4 | 5 |  |

Reviewed: a second reader compared every transition with the code.

![Action request handlers: query and execute modes](../../svg/actions/action-request-mode-dispatch.svg)

```mermaid
stateDiagram-v2
    direction LR
    state "Idle" as s0
    state "Not available (returns 1)" as s1
    state "Offered (returns 2)" as s2
    state "Dialog opened" as s3
    state "any state" as any_state
    [*] --> s0
    any_state --> s1: other
    any_state --> s1: query [!precondition]
    any_state --> s1: execute [!precondition]
    any_state --> s2: query
    any_state --> s3: execute
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No request is being handled. The game has not asked about this action for the character. |  |
| Not available (returns 1) | `1` | normal | The action is not offered to this character right now, so its button is not usable. |  |
| Offered (returns 2) | `2` | normal | Tooltip text written for the human player. |  |
| Dialog opened | `3` | normal | d2_ShowMedicusDialog, d2_RunBeweiseSichtenDialog, d2_RunErpressungDialog, d2_RunDivorceAction or d2_ShowExpelWorkersDialog. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | any state | other |  | Not available (returns 1) | The request is neither a query nor an execute order, so the handler reports the action as not offered. | `ret = 1`<br>`tooltip_set = 0`<br>`dialog_opened = 0` |  | `he_HandleMedicusRequest.c:15` |
| 1 | any state | query | `!precondition` | Not available (returns 1) | The character does not meet the action's condition, so the action is reported as not offered and nothing opens. | `ret = 1`<br>`tooltip_set = 0`<br>`dialog_opened = 0` |  | `he_HandleMedicusRequest.c:29` |
| 2 | any state | execute | `!precondition` | Not available (returns 1) | The character does not meet the action's condition, so the action is reported as not offered and nothing opens. | `ret = 1`<br>`tooltip_set = 0`<br>`dialog_opened = 0` |  | `he_HandleMedicusRequest.c:29` |
| 3 | any state | query |  | Offered (returns 2) | Text ids: Medicus 0x1d3a, Beweise sichten 0x1d44, Erpressung 0x1d54, divorce 0x1d8e, expel workers 0x1e23. | `ret = 2`<br>`tooltip_set = is_player`<br>`dialog_opened = 0` | `io_FormatTextBuffer` | `he_HandleMedicusRequest.c:23` |
| 4 | any state | execute |  | Dialog opened | Medicus, divorce and expel workers return the dialog function's result; Beweise sichten and Erpressung return 2. | `ret = 2`<br>`tooltip_set = 0`<br>`dialog_opened = 1` | `d2_ShowMedicusDialog` `d2_RunBeweiseSichtenDialog` `d2_RunErpressungDialog` `d2_RunDivorceAction` `d2_ShowExpelWorkersDialog` | `he_HandleMedicusRequest.c:20` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `query` | request mode 1 | Availability and tooltip query. |
| `execute` | request mode 3 | Carry out the action. |
| `other` | any other mode | Modes other than 1 and 3. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `precondition` | input | bool | 1 |  | The handler's own availability test passes (see notes for each handler). |
| `is_player` | input | bool | 1 |  | entity[2] == 6: the acting character is the local human player's. |
| `ret` | output | int | 0 | 1 = not available, 2 = offered, 4 = replaced by a higher title's row, 9 = shown but disabled, 10 = offered on the extorted page | Return value to the privilege panel: 1 not available, 2 offered. In dialog state the real value may come from the dialog. Other rows of the same panel also return 9 (shown but disabled), 10 (offered on the extorted page) and 4 (replaced by the row of a higher title). |
| `tooltip_set` | output | bool | 0 |  | The text id was formatted into request + 0x14. |
| `dialog_opened` | output | bool | 0 |  | The action's dialog function was called. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `he_HandleMedicusRequest` | C source | RELOC | GOLDTL `0x004f7460` | [`he_HandleMedicusRequest.c`](../../../../src/Develop/DieGildeAddOn/game/he_HandleMedicusRequest.c) |
| `he_HandleBeweiseSichtenRequest` | C source | RELOC | GOLDTL `0x004f74e0` | [`he_HandleBeweiseSichtenRequest.c`](../../../../src/Develop/DieGildeAddOn/game/he_HandleBeweiseSichtenRequest.c) |
| `he_HandleErpressungRequest` | C source | RELOC | GOLDTL `0x004f7580` | [`he_HandleErpressungRequest.c`](../../../../src/Develop/DieGildeAddOn/game/he_HandleErpressungRequest.c) |
| `he_HandleDivorceRequest` | C source | RELOC | GOLDTL `0x004f7bf0` | [`he_HandleDivorceRequest.c`](../../../../src/Develop/DieGildeAddOn/game/he_HandleDivorceRequest.c) |
| `he_HandleExpelWorkersRequest` | C source | RELOC | GOLDTL `0x004fa530` | [`he_HandleExpelWorkersRequest.c`](../../../../src/Develop/DieGildeAddOn/game/he_HandleExpelWorkersRequest.c) |

## Notes

- No state persists between calls. The machine shows the routing of one call; every event may fire from any state.
- Preconditions. Medicus (doctor), he_HandleMedicusRequest.c:16-18: entity flag 0x40 at +0x1c8 clear, and the int at +0x24 below -20 or any bit above the low four set at +0x2c. Beweise sichten (review evidence), he_HandleBeweiseSichtenRequest.c:19-28: the public office byte +0x166 is not 0xd and no kind 0x2c action record has +0xac equal to this entity id. Erpressung (blackmail), he_HandleErpressungRequest.c:15: entity flag 0x100 at +0x1c8 clear. Divorce, he_HandleDivorceRequest.c:21-43: title level entity[0xd] >= 5, spouse id at +0x5c is not -1, the spouse record exists and its byte +8 is not 0, and a scan of the entity table ends before slot 0x300. Expel workers, he_HandleExpelWorkersRequest.c:15: the person holds public office 1 to 0x1b (+0x166).
- he_HandleExpelWorkersRequest opens its dialog only when entity[2] == 6; for other entities mode 3 returns 2 without a dialog.
- The loop condition in he_HandleDivorceRequest.c:24-29 is true for every used slot (class != 0x12 || class <= 0x15), so the scan stops at the first used slot. It is quoted as written.
- Callers: the handlers are rows of the privilege panel's evaluator table; he_HandleMedicusRequest (0x004f7460) and he_HandleBeweiseSichtenRequest (0x004f74e0) are rows 2 and 3, pointers at 0x00690480 and 0x00690484 (the only references to them in GoldTL). Panel return values: 2 offered, 9 shown but disabled, 10 offered on the extorted page, 4 replaced by a higher title's row.
