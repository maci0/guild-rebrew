# Intimidation action

Generated from [`data/game-rules/intimidation-action.json`](../../data/game-rules/intimidation-action.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [People and dynasties](map-game-rules-people.md)

gm_RunIntimidationAction starts an intimidation of another person. AI persons send action 0x4b, HE_FURCHT_EINFLOESSEN (instill fear), at once, human players pick a victim and continue in d2_ShowIntimidationDialog.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/intimidation-action)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 4 | 7 |  |

Reviewed: a second reader compared every transition with the code.

![Intimidation action](../../svg/game-rules/intimidation-action.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "AI or human?" as s1
    state "Victim picker open" as s2
    state "Returned" as s3
    [*] --> s0
    s0 --> s1: run
    s3 --> s1: run
    s1 --> s3: [kind != 6 && kind != 7 && !target_found]
    s1 --> s3: [kind != 6 && kind != 7]
    s1 --> s2
    s2 --> s3: picker-closed [picked]
    s2 --> s3: picker-closed
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No intimidation is being started. |  |
| AI or human? |  | choice | AI persons act directly; human players choose a victim on screen. |  |
| Victim picker open |  | normal | The player picks a victim (title text 0x1d61); the picker then runs d2_ShowIntimidationDialog for the choice. |  |
| Returned |  | normal | The action ended; the code tells the caller whether an intimidation was started. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | run |  | AI or human? | A person decides to intimidate someone. |  |  | `gm_RunIntimidationAction.c:49` |
| 1 | Returned | run |  | AI or human? | The intimidation privilege is invoked again. |  |  | `gm_RunIntimidationAction.c:49` |
| 2 | AI or human? | automatic | `kind != 6 && kind != 7 && !target_found` | Returned | The AI victim no longer exists; 0x60 reports a bad target. | `ret = 0x60`<br>returns `0x60` | `gm_LookupEntityRecordById` | `gm_RunIntimidationAction.c:60` |
| 3 | AI or human? | automatic | `kind != 6 && kind != 7` | Returned | The AI person pays 2 action points and the intimidation action 0x4b against the victim is sent. The AI path does not check that the person has 2 points. | `ret = 0x10`<br>returns `0x10` | `gm_LookupEntityRecordById` `cm_RequestModifyHealth` `cm_SendCopyEntityData` | `gm_RunIntimidationAction.c:75` |
| 4 | AI or human? | automatic |  | Victim picker open | A human player (kind 6, and also kind 7 on this machine) is shown the victim picker. Its callback d2_ShowIntimidationDialog shows the form furcht_einfloessen; on confirm (button 2) with at least 2 action points it takes the points, sends action 0x4b and reports text 0x1d63 with the time 24 hours ahead; with fewer points message 0x74 appears and the form stays open. |  | `io_FormatTextBuffer` `d2_OpenTargetPicker` `d2_ShowIntimidationDialog` `d2_LoadForm` `io_AppendText` `d2_CheckActionBlocker` `cm_RequestModifyHealth` `cm_SendCopyEntityData` `gm_AddTime` `d2_ShowModalMessageBox` `d2_DestroyForm` | `gm_RunIntimidationAction.c:83` |
| 5 | Victim picker open | picker-closed | `picked` | Returned | A victim was chosen. The return value 1 does not tell whether the player confirmed the intimidation dialog or cancelled it. | `ret = 1`<br>returns `1` |  | `gm_RunIntimidationAction.c:84` |
| 6 | Victim picker open | picker-closed |  | Returned | The player left without choosing anyone. | `ret = 0`<br>returns `0` |  | `gm_RunIntimidationAction.c:86` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `run` | gm_RunIntimidationAction(entity, request) | The intimidation privilege is activated. |
| `picker-closed` | d2_OpenTargetPicker returns | The player finished or left the victim picker and its dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `kind` | input | int | 6 | 6 = local player, 7 = other human player | Entity state byte +2: who controls the acting person. |
| `target_found` | input | bool | 1 |  | AI: the victim named at request + 0x214 exists. |
| `picked` | input | bool | 0 |  | Player: the picker returned a person. |
| `ret` | output | int | 0 | 0 = nothing, 1 = player picked, 16 = 0x10 AI sent, 96 = 0x60 target missing | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_RunIntimidationAction` | C source | RELOC | GOLDTL `0x005d63e0` | [`gm_RunIntimidationAction.c`](../../../../src/Develop/DieGildeAddOn/game/gm_RunIntimidationAction.c) |
