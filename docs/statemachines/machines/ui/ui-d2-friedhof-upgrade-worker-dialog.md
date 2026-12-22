# Friedhof improve helper dialog

Generated from [`data/ui/ui-d2-friedhof-upgrade-worker-dialog.json`](../../data/ui/ui-d2-friedhof-upgrade-worker-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Workshop and guard rooms](map-ui-workshops.md) / [Friedhof interior menu](ui-d2-friedhof-interior-hud.md)

Lets the graveyard owner raise one of three skills of a selected helper. Only possible in season 2 and while no such action runs for the building. Buttons for skills the helper has already maxed are disabled.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-friedhof-upgrade-worker-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 5 | 11 |  |

Reviewed: a second reader compared every transition with the code.

![Friedhof improve helper dialog](../../svg/ui/ui-d2-friedhof-upgrade-worker-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not open" as s0
    state "Possible now?" as s1
    state "Not opened" as s2
    state "Skill choice shown" as s3
    state "Closed" as s4
    [*] --> s0
    s0 --> s1: open
    s1 --> s2: [owner_blocked]
    s1 --> s2: [!season_ok || running]
    s1 --> s3
    s3 --> s3: click-skill1 [!helper_selected]
    s3 --> s3: click-skill2 [!helper_selected]
    s3 --> s3: click-skill4 [!helper_selected]
    s3 --> s4: click-skill1 [cmd_ok && !skill1_maxed]
    s3 --> s4: click-skill2 [cmd_ok && !skill2_maxed]
    s3 --> s4: click-skill4 [cmd_ok && !skill4_maxed]
    s3 --> s4: right-click
    s2 --> [*]
    s4 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not open |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Possible now? |  | choice | Owner, season and running action are checked before anything is shown. |  |
| Not opened |  | final | The owner is blocked, or a message explains the wrong season (0x413b) or the running action (0x413c). |  |
| Skill choice shown |  | normal | Form Locations\Friedhof\UpgradeWorker with text 0x4138, three skill items and the player bar for picking a helper. |  |
| Closed |  | final | Form destroyed, HUD restored, selection cleared, camera mode ended. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not open | open |  | Possible now? | The owner clicks the improve helpers contact. | `skill = 0` | `gm_GetSeason` `d2_CheckOwnerBlocked` `he_StartHandlungSearch` | `d2_RunFriedhofUpgradeWorkerDialog.c:59` |
| 1 | Possible now? | automatic | `owner_blocked` | Not opened | The building's master runs the business, so the function returns at once: no message box and no end of the camera mode. |  |  | `d2_RunFriedhofUpgradeWorkerDialog.c:60` |
| 2 | Possible now? | automatic | `!season_ok \|\| running` | Not opened | Wrong season (message 0x413b, skipped when gm_AllEntitiesControllable is set) or an upgrade action 0x8f already runs for this building (message 0x413c). The message is shown and the camera mode ends. |  | `d2_ShowModalMessageBox` `d3_EndCameraAndUiMode` | `d2_RunFriedhofUpgradeWorkerDialog.c:63` |
| 3 | Possible now? | automatic |  | Skill choice shown | Owner, season and running action allow it, so the player can pick a helper and a skill to improve. |  | `d2_LoadForm` `d2_InitPlayerBar` | `d2_RunFriedhofUpgradeWorkerDialog.c:75` |
| 4 | Skill choice shown | click-skill1 | `!helper_selected` | Skill choice shown | No helper is selected; a message asks for one. |  | `d2_ShowModalMessageBox` | `d2_RunFriedhofUpgradeWorkerDialog.c:132` |
| 5 | Skill choice shown | click-skill2 | `!helper_selected` | Skill choice shown | No helper is selected; a message asks for one. |  | `d2_ShowModalMessageBox` | `d2_RunFriedhofUpgradeWorkerDialog.c:132` |
| 6 | Skill choice shown | click-skill4 | `!helper_selected` | Skill choice shown | No helper is selected; a message asks for one. |  | `d2_ShowModalMessageBox` | `d2_RunFriedhofUpgradeWorkerDialog.c:132` |
| 7 | Skill choice shown | click-skill1 | `cmd_ok && !skill1_maxed` | Closed | The first skill of the helper is raised. | `skill = 1` | `d2_SendFriedhofUpgradeWorkerCmd` | `d2_RunFriedhofUpgradeWorkerDialog.c:134` |
| 8 | Skill choice shown | click-skill2 | `cmd_ok && !skill2_maxed` | Closed | The second skill of the helper is raised. | `skill = 2` | `d2_SendFriedhofUpgradeWorkerCmd` | `d2_RunFriedhofUpgradeWorkerDialog.c:134` |
| 9 | Skill choice shown | click-skill4 | `cmd_ok && !skill4_maxed` | Closed | The third skill of the helper is raised. | `skill = 4` | `d2_SendFriedhofUpgradeWorkerCmd` | `d2_RunFriedhofUpgradeWorkerDialog.c:134` |
| 10 | Skill choice shown | right-click |  | Closed | The player right clicks, which dismisses the dialog. |  |  | `d2_RunFriedhofUpgradeWorkerDialog.c:89` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunFriedhofUpgradeWorkerDialog(who) | The game calls this function. |
| `click-skill1` | First item (skill 1) | The player clicks this control of the dialog. |
| `click-skill2` | Second item (skill 2) | The player clicks this control of the dialog. |
| `click-skill4` | Third item (skill 4) | The player clicks this control of the dialog. |
| `right-click` | Right mouse button released | The player releases the right mouse button, the usual way to dismiss a dialog. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `owner_blocked` | input | bool | 0 |  | d2_CheckOwnerBlocked(who) is nonzero: the building's master runs the business and the player is told 'X is taking care of that!' (see character-script-flag). |
| `season_ok` | input | bool | 1 |  | gm_GetSeason is 2, or gm_AllEntitiesControllable is set. |
| `running` | input | bool | 0 |  | A Handlung of type 0x8f already exists for this building. |
| `helper_selected` | input | bool | 1 |  | An entity slot has its selected flag set (chosen on the player bar). |
| `cmd_ok` | input | bool | 1 |  | d2_SendFriedhofUpgradeWorkerCmd returned nonzero. |
| `skill1_maxed` | input | bool | 0 |  | The selected helper's skill 1 is already 1.0 or more (gm_GetEntitySkill), so its button is disabled each frame and cannot be clicked. |
| `skill2_maxed` | input | bool | 0 |  | The selected helper's skill 2 is already 1.0 or more (gm_GetEntitySkill), so its button is disabled each frame and cannot be clicked. |
| `skill4_maxed` | input | bool | 0 |  | The selected helper's skill 4 is already 1.0 or more (gm_GetEntitySkill), so its button is disabled each frame and cannot be clicked. |
| `skill` | output | int | 0 |  | Skill id sent: 1, 2 or 4. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunFriedhofUpgradeWorkerDialog` | C source | RELOC | GOLDTL `0x00590070` | [`d2_RunFriedhofUpgradeWorkerDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunFriedhofUpgradeWorkerDialog.c) |

## Notes

- A close is requested by setting d2_DialogCloseRequested. The next main_RunFrameLoop call then returns 0 and the loop ends.
- A skill click for which d2_SendFriedhofUpgradeWorkerCmd returns 0 leaves the dialog open; that case has no transition because nothing changes.
- The names of skills 1, 2 and 4 are not in this file. Which season number 2 is depends on gm_GetSeason. Loop flags 0x677c7.
