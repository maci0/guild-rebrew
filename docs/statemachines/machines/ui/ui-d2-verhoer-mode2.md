# Interrogation privilege, mode 2

Generated from [`data/ui/ui-d2-verhoer-mode2.json`](../../data/ui/ui-d2-verhoer-mode2.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

The second version of the Verhoer (interrogation) privilege. It sends action 0x45, HE_ERPRESSUNG (blackmail), with a nonzero mode at +0xb4: for 24 hours instead of 96 the target counts as blackmailed and the holder can use the target's privileges. The mode is 2 here. A human player picks a target from an office list and confirms in the dialog privillegien\verhoer. A computer character decides at once and returns a status code.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-verhoer-mode2)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Interrogation privilege, mode 2](../../svg/ui/ui-d2-verhoer-mode2.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Player or computer" as s1
    state "Office list open" as s2
    state "Confirm dialog" as s3
    [*] --> s0
    s0 --> s1: invoke
    s1 --> s0: [!is_player && (already_busy || !ai_has_points)]
    s1 --> s0: [!is_player && !ai_target_ok]
    s1 --> s0: [!is_player]
    s1 --> s0: [already_busy]
    s1 --> s2
    s2 --> s0: target-cancelled
    s2 --> s3: target-picked
    s3 --> s0: ok [allowed]
    s3 --> s3: ok
    s3 --> s0: cancel
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The privilege is not being used. |  |
| Player or computer |  | choice | The actor kind decides between the dialog path and the instant decision. |  |
| Office list open |  | normal | The player chooses whom to interrogate. Only persons matching gm_TargetPersonTypeMask are listed. |  |
| Confirm dialog |  | normal | Text 0x1e1e names the chosen person and offers confirm and cancel. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | invoke |  | Player or computer | A character uses the Verhoer (interrogation) privilege. |  |  | `gm_HandleVerhoerMode2.c:52` |
| 1 | Player or computer | automatic | `!is_player && (already_busy \|\| !ai_has_points)` | Not running | Computer actor that is already busy or has fewer than 4 action points: it cannot interrogate. | `ret = 0x20` |  | `gm_HandleVerhoerMode2.c:53` |
| 2 | Player or computer | automatic | `!is_player && !ai_target_ok` | Not running | Computer actor without a usable target: the holder of the office (office +0x214) has no record or its byte +0x166 is 0. | `ret = 0x60` | `gm_LookupEntityRecordById` | `gm_HandleVerhoerMode2.c:60` |
| 3 | Player or computer | automatic | `!is_player` | Not running | Computer actor: action 0x45 (HE_ERPRESSUNG, mode 2) is sent at once against the holder of the office. | `ret = 0x10` | `amt_SendAction0x45` `gm_LookupEntityRecordById` | `gm_HandleVerhoerMode2.c:66` |
| 4 | Player or computer | automatic | `already_busy` | Not running | The player already has such an action pending. A message box says so. | `ret = 0x81` | `d2_ShowModalMessageBox` | `gm_HandleVerhoerMode2.c:72` |
| 5 | Player or computer | automatic |  | Office list open | The office list opens for the player. |  | `d2_RunOfficeListDialog` | `gm_HandleVerhoerMode2.c:78` |
| 6 | Office list open | target-cancelled |  | Not running | The player chose nobody to interrogate, so the privilege is not used. | `ret = 2` |  | `gm_HandleVerhoerMode2.c:80` |
| 7 | Office list open | target-picked |  | Confirm dialog | The confirm dialog is loaded for the chosen person. |  | `d2_LoadForm` `io_AppendText` `d2_SetOverlayAnimation` `d2_CenterDialogWindows` `d2_SetForm` `d2_GetWindowListItem` | `gm_HandleVerhoerMode2.c:82` |
| 8 | Confirm dialog | ok | `allowed` | Not running | The interrogation is sent to the server and the client waits until the command is processed. | `ret = 0x91` | `d2_CheckActionBlocker` `amt_SendAction0x45` `cm_GetCommandStatus` `cm_StepCommandQueue` `d2_DestroyForm` | `gm_HandleVerhoerMode2.c:93` |
| 9 | Confirm dialog | ok |  | Confirm dialog | The action blocker refused (it shows its own message). The dialog stays open. |  | `d2_CheckActionBlocker` | `gm_HandleVerhoerMode2.c:92` |
| 10 | Confirm dialog | cancel |  | Not running | The player backs out of the interrogation. | `ret = 2` | `d2_DestroyForm` | `gm_HandleVerhoerMode2.c:100` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `invoke` | gm_HandleVerhoerMode2(actor, office) | The privilege is used. |
| `target-picked` | office list returns a person | The player chose a person in the office list (group 5). |
| `target-cancelled` | office list returns nothing | The player closed the office list. |
| `ok` | first list entry | The player confirms the interrogation. |
| `cancel` | second list entry or right click | The player backs out. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `is_player` | input | bool | 1 |  | The acting entity's kind byte +2 is 6. |
| `already_busy` | input | bool | 0 |  | The actor's flag 0x100 at +0x1c8 is set (an action of this kind is already pending). |
| `ai_has_points` | input | bool | 1 |  | Computer actor: it has at least 4 action points (+0x194). |
| `ai_target_ok` | input | bool | 1 |  | Computer actor: the target record exists and its byte +0x166 is nonzero. |
| `allowed` | input | bool | 1 |  | d2_CheckActionBlocker(actor, 4) is nonzero. |
| `ret` | output | int | 0 |  | Status code: 0x10 sent by AI, 0x20 AI cannot, 0x60 AI has no target, 0x81 player already busy, 2 cancelled, 0x91 sent by player. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_HandleVerhoerMode2` | C source | RELOC | GOLDTL `0x005db6a0` | [`gm_HandleVerhoerMode2.c`](../../../../src/Develop/DieGildeAddOn/game/gm_HandleVerhoerMode2.c) |

## Notes

- Status bits as their readers use them: gm_HandleVerhoerMode2Privilege ORs the code into its answer (2 or 10). d2_ShowPrivilegien (GOLDTL 0x005d4a20, RELOC) tests bit 0x80 after a player privilege call and then rebuilds the list (d2_ShowPrivilegien.c:258), so 0x81 and 0x91 refresh it while a cancel (2) does not. The AI callers treat any of bits 0x60 as failure (ai_DispatchPrivilege.c:69, ai_ExecuteAmtAction.c:86): 0x20 for an actor that cannot act, 0x60 for a missing target. No reader of bits 0x10 or 1 was found in the sources that call gm_CheckPrivilege.
- ui-d2-verhoer-dialog documents the sibling d2_OpenVerhoerDialog with office group 4.
- Field +0x194 holds the action points; he_StartDuellChallenge takes 4 of them when the mode is not 0.
