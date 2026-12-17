# Building upgrade request

Generated from [`data/ui/ui-d2-building-upgrade-dialog.json`](../../data/ui/ui-d2-building-upgrade-dialog.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Residence rooms](map-ui-residence.md)

Check chain for upgrading a Gebaeude (building) to its next level. Each failed check ends with a message box; a confirmed and affordable upgrade sends the building_upgrade request.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-building-upgrade-dialog)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 12 | 14 |  |

Reviewed: a second reader compared every transition with the code.

![Building upgrade request](../../svg/ui/ui-d2-building-upgrade-dialog.svg)

```mermaid
stateDiagram-v2
    state "Not called" as s0
    state "Level limit?" as s1
    state "May build next level?" as s2
    state "Site fits?" as s3
    state "Who pays?" as s4
    state "Player pays" as s5
    state "Guild or treasury pays" as s6
    state "Refused∶ level limit" as s7
    state "Refused∶ not allowed" as s8
    state "Refused∶ site not suitable" as s9
    state "No request" as s10
    state "Upgrade requested" as s11
    [*] --> s0
    s0 --> s1: open
    s1 --> s7: [at_max_level]
    s1 --> s3: [all_controllable]
    s1 --> s2
    s2 --> s8: [!can_build]
    s2 --> s3
    s3 --> s9: [!site_ok]
    s3 --> s4
    s4 --> s6: [kind == 3 || kind == 5]
    s4 --> s5
    s5 --> s11: [confirm && can_pay && slot_ok]
    s5 --> s10
    s6 --> s11: [confirm && can_pay && (kind == 3 || treasury)]
    s6 --> s10
    s7 --> [*]
    s8 --> [*]
    s9 --> [*]
    s10 --> [*]
    s11 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not called |  | initial | The function has not been called yet, so nothing of it is on screen. |  |
| Level limit? |  | choice | Checks whether the building can grow any further. |  |
| May build next level? |  | choice | Checks whether the player has the rank or title for the bigger building. |  |
| Site fits? |  | choice | Checks whether the Bauplatz (building site) suits the next building type: the site node or name must match the Bauplatz prefix of type + 1. |  |
| Who pays? |  | choice | Cost is gm_GetTypeProductValue(type + 1) * 0.3. |  |
| Player pays |  | choice | A private building: the player pays out of pocket. |  |
| Guild or treasury pays |  | choice | A guild house or public building: its own funds pay. |  |
| Refused: level limit |  | final | Message 0x17d7. |  |
| Refused: not allowed |  | final | Message 0x17d6 for kinds 1, 4 and 8, otherwise 0x17d9. |  |
| Refused: site not suitable |  | final | Message 0x17d8: this building site is not suitable for the next building type. |  |
| No request |  | final | Declined, not affordable, or the building failed the gm_SearchTable67 or state mask 0x400 test. |  |
| Upgrade requested |  | final | The upgrade order went to the server and the money was taken. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not called | open |  | Level limit? | The game calls the function, which starts this dialog. | `sent = 0` |  | `0x005c30e0` |
| 1 | Level limit? | automatic | `at_max_level` | Refused: level limit | The building is already at its highest level. |  | `d2_ShowModalMessageBox` | `0x005c3114` |
| 2 | Level limit? | automatic | `all_controllable` | Site fits? | Cheat or debug mode controls everything, so the permission check is skipped. |  | `gm_GetBuildingTypeCategory` | `0x005c315d` |
| 3 | Level limit? | automatic |  | May build next level? | The normal case: the permission for the next level is checked. |  | `gm_GetBuildingTypeCategory` | `0x005c314c` |
| 4 | May build next level? | automatic | `!can_build` | Refused: not allowed | The player may not build the next level yet. |  | `gm_CanBuildBuildingType` `d2_ShowModalMessageBox` | `0x005c3182` |
| 5 | May build next level? | automatic |  | Site fits? | The player is allowed to build the next level. |  |  | `0x005c318d` |
| 6 | Site fits? | automatic | `!site_ok` | Refused: site not suitable | The building site does not suit the next building type. |  | `lc_GetGebaeudeBauplatz` `lc_GetBauplatzPrefix` `d2_ShowModalMessageBox` | `0x005c3212` |
| 7 | Site fits? | automatic |  | Who pays? | The plot fits, so the price is worked out and shown. |  | `gm_GetTypeProductValue` `io_FormatTextBuffer` | `0x005c3302` |
| 8 | Who pays? | automatic | `kind == 3 \|\| kind == 5` | Guild or treasury pays | Guild houses and public buildings are paid from their own funds. |  |  | `0x005c3348` |
| 9 | Who pays? | automatic |  | Player pays | All other buildings are paid by the player. |  |  | `0x005c3364` |
| 10 | Player pays | automatic | `confirm && can_pay && slot_ok` | Upgrade requested | Credits move from the local player. A final message box (text 0x17da, style 4) confirms. | `sent = 1` | `d2_ShowModalMessageBox` `gm_CheckEntityStock` `gm_SearchTable67` `cm_SendLogAction` `cm_RequestMoveCredits` `cm_SendCopyEntityData` `cm_SendTraceEnd` | `0x005c33c0` |
| 11 | Player pays | automatic |  | No request | The player declined, cannot pay (gm_CheckEntityStock shows text 0x75), gm_SearchTable67 found nothing for the building, or its state flags have mask 0x400. The meaning of the last two tests was not traced. |  |  | `0x005c336e` |
| 12 | Guild or treasury pays | automatic | `confirm && can_pay && (kind == 3 \|\| treasury)` | Upgrade requested | Kind 3 pays from the guild hall entity, kind 5 from the building treasury. No closing message box on this path. | `sent = 1` | `gm_GetGuildHall` `gm_QueryEntities` `gm_FindBuildingTreasury` `d2_ShowModalMessageBox` `d2_CheckFundsAndNotify` `cm_SendLogAction` `cm_RequestMoveCredits` `cm_SendCopyEntityData` `cm_SendTraceEnd` | `0x005c352f` |
| 13 | Guild or treasury pays | automatic |  | No request | The player declined or the paying fund is missing or too small. |  |  | `0x005c3506` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `open` | d2_RunBuildingUpgradeDialog(building) | The game calls this function. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `at_max_level` | input | bool | 0 |  | Prototype level >= level limit. |
| `all_controllable` | input | bool | 0 |  | gm_AllEntitiesControllable. Skips the build permission check. |
| `kind` | input | int | 0 | 0..8 | gm_GetBuildingTypeCategory(type). |
| `can_build` | input | bool | 1 |  | gm_CanBuildBuildingType(type + 1, local player) == 1. |
| `site_ok` | input | bool | 1 |  | The Bauplatz (building site) prefix of type + 1 matches the site of this building. |
| `confirm` | input | bool | 1 |  | Answer to the cost message box (text 0x17d5, style 0x11). |
| `can_pay` | input | bool | 1 |  | gm_CheckEntityStock (kinds other than 3 and 5) or d2_CheckFundsAndNotify (kinds 3 and 5). |
| `slot_ok` | input | bool | 1 |  | gm_SearchTable67(building id) is nonzero and the building state flags (+0x5a) do not have mask 0x400. |
| `treasury` | input | bool | 1 |  | Kind 5 only: gm_FindBuildingTreasury found an entity. |
| `sent` | output | bool | 0 |  | The upgrade request (message type 0x1e) was sent. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunBuildingUpgradeDialog` | native disassembly | NEAR_MATCHING | GOLDTL `0x005c30e0` | [`d2_RunBuildingUpgradeDialog.c`](../../../../src/Develop/Units/d2.v1/d2_RunBuildingUpgradeDialog.c) |

## Notes

- Status NEAR_MATCHING in all three editions. The transitions were read from GoldTL 0x005c30e0 and agree with the C body.
- This function has no frame loop of its own. Every dialog in it is a d2_ShowModalMessageBox call.
- For kind 3 the native code does not test the queried guild hall entity for null before d2_CheckFundsAndNotify (0x005c34e0).
