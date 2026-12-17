# Player turn begin sequence

Generated from [`data/game-rules/player-turn-begin.json`](../../data/game-rules/player-turn-begin.json). Do not edit.

[Atlas](../../README.md) / [game-rules](README.md) / [All systems of the game](../app/game-systems.md) / [Game rules overview](game-rules-overview.md) / [Rounds, time and weather](map-game-rules-time.md)

gm_BeginPlayerTurn runs once when a new round starts for the local player. It fades out, syncs with the host, makes sure the standing round actions exist, shows the round scroll, settles event costs, queues random events and resets per round NPC data.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/player-turn-begin)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 2 (Feature) | 14 | 19 |  |

Reviewed: a second reader compared every transition with the code.

![Player turn begin sequence](../../svg/game-rules/player-turn-begin.svg)

```mermaid
stateDiagram-v2
    state "Idle" as s0
    state "Season and prototypes" as s1
    state "Fade to black" as s2
    state "First network sync" as s3
    state "Waiting for network sync" as s4
    state "Round summary and sys message 0" as s5
    state "Ensure standing actions" as s6
    state "Round scroll open" as s7
    state "Fade after scroll" as s8
    state "Settle costs and queue events" as s9
    state "Waiting for second sync" as s10
    state "Restore HUD and world" as s11
    state "NPC upkeep and budgets" as s12
    state "Turn running" as s13
    [*] --> s0
    s0 --> s1: call
    s13 --> s1: call
    s1 --> s2: [cut_ready && !summary_shown]
    s1 --> s3
    s2 --> s3: fade-done
    s3 --> s4: [net_game]
    s3 --> s5
    s4 --> s5: sync-done
    s5 --> s6: command-done
    s6 --> s7: [cut_ready]
    s6 --> s9
    s7 --> s8: accept
    s8 --> s9: fade-done
    s9 --> s10: [net_game]
    s9 --> s11
    s10 --> s11: sync-done
    s11 --> s12: [mission != 5 && mission ＞ -1]
    s11 --> s12
    s12 --> s13
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Idle |  | initial | No round start has run yet. |  |
| Season and prototypes |  | choice | The new season is read and the player's auction and deal offers for the round are dealt. In a network game after the first tick the clock copy used for the season and the scroll is moved one step ahead. |  |
| Fade to black |  | normal | The player sees the town view fade to black. |  |
| First network sync |  | choice | In a network game the round start waits here for the other players. |  |
| Waiting for network sync |  | normal | The game waits until all network players reach the round start. |  |
| Round summary and sys message 0 |  | normal | The deal summary is built, the daylight schedule is set for the season and the host is told the round starts. |  |
| Ensure standing actions |  | choice | The actions that run all round (seven fixed types) are created if they are missing. |  |
| Round scroll open |  | normal | The player reads the parchment scroll for the new round: opening hours, action points, pending events and deal results. |  |
| Fade after scroll |  | normal | The scroll screen fades out after the player accepted it. |  |
| Settle costs and queue events |  | choice | The costs of the player's pending events are charged and this round's random events are drawn. |  |
| Waiting for second sync |  | normal | The game waits again for the network players before the town is shown. |  |
| Restore HUD and world |  | choice | The 3D town and the interface come back. |  |
| NPC upkeep and budgets |  | choice | AI persons repair their buildings, get building budgets and are sent home for the new round. |  |
| Turn running |  | normal | The round is under way and the player can act. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Idle | call |  | Season and prototypes | The first round of the game begins for the player. |  |  | `0x00540020` |
| 1 | Turn running | call |  | Season and prototypes | A new round begins for the player. |  |  | `0x00540020` |
| 2 | Season and prototypes | automatic | `cut_ready && !summary_shown` | Fade to black | The screen is still lit, so it fades to black first. |  | `gm_GetSeason` `gm_QuerySeason` `ahm_DealPlayerPrototypes` `d2_StartScreenFade` | `0x00540106` |
| 3 | Season and prototypes | automatic |  | First network sync | No fade: cut_ready is zero or the round summary already darkened the screen. |  | `gm_GetSeason` `gm_QuerySeason` `ahm_DealPlayerPrototypes` | `0x005400c2` |
| 4 | Fade to black | fade-done |  | First network sync | The screen is black. The round backdrop picture (resource 0x79d) is put up and faded in. |  | `d2_SetBackdropResource` `d2_ReleaseOverlaySprite` `d2_StartScreenFade` | `0x00540130` |
| 5 | First network sync | automatic | `net_game` | Waiting for network sync | A network game waits for the other players. |  | `sv_WaitForNetworkSync` | `0x0054016a` |
| 6 | First network sync | automatic |  | Round summary and sys message 0 | A single player game goes straight on: deal summary, daylight for the season, richest person, and the round start message to the host. |  | `gm_BuildDealSummary` `gm_UpdateDaylightSchedule` `gm_QuerySeason` `gm_FindRichestEntity` `cm_RequestSysMessage` | `0x00540187` |
| 7 | Waiting for network sync | sync-done |  | Round summary and sys message 0 | All players are in step. The deal summary, daylight and richest person are computed and the round start message is sent. |  | `gm_BuildDealSummary` `gm_UpdateDaylightSchedule` `gm_QuerySeason` `gm_FindRichestEntity` `cm_RequestSysMessage` | `0x00540187` |
| 8 | Round summary and sys message 0 | command-done |  | Ensure standing actions | The host has stamped the round start time. The game clock is paused while the player reads the scroll. | `clock_paused = 1` | `cm_GetCommandStatus` `cm_StepCommandQueue` `tb_SetCallbackPaused` | `0x00540209` |
| 9 | Ensure standing actions | automatic | `cut_ready` | Round scroll open | The standing actions are in place and the round scroll is opened. It lists opening hours, the player's value at +0x190 and action points (+0x194), each pending event of the player and up to 9 deal summary lines. |  | `he_StartHandlungSearch` `cm_SendCopyEntityData` `d2_SetFormVisibility` `d2_ToggleActionPopupBar` `d2_CreateScrollPerga` `io_AppendText` | `0x00540600` |
| 10 | Ensure standing actions | automatic |  | Settle costs and queue events | cut_ready is zero, so the round scroll is skipped. |  | `he_StartHandlungSearch` `cm_SendCopyEntityData` `d2_SetFormVisibility` `d2_ToggleActionPopupBar` | `0x005405eb` |
| 11 | Round scroll open | accept |  | Fade after scroll | The player closes the scroll with its button or the Enter key. |  | `d2_StartScreenFade` | `0x0054087c` |
| 12 | Fade after scroll | fade-done |  | Settle costs and queue events | The scroll and the backdrop picture are removed. |  | `d2_DestroyScrollPerga` `d2_ClearBackdropResource` | `0x005408a7` |
| 13 | Settle costs and queue events | automatic | `net_game` | Waiting for second sync | The player pays the summed costs of pending events, up to 3 random events are drawn, the host gets the second round message, and a network game waits for the others. |  | `he_SumEventCostsForSubject` `cm_RequestTransferCurrencyNoKill` `gm_SendRandomTurnEvents` `cm_RequestSysMessage` `sv_WaitForNetworkSync` | `0x0054092a` |
| 14 | Settle costs and queue events | automatic |  | Restore HUD and world | The player pays the summed costs of pending events, up to 3 random events are drawn and the host gets the second round message. |  | `he_SumEventCostsForSubject` `cm_RequestTransferCurrencyNoKill` `gm_SendRandomTurnEvents` `cm_RequestSysMessage` | `0x00540914` |
| 15 | Waiting for second sync | sync-done |  | Restore HUD and world | All network players are ready for the town view. |  |  | `0x00540960` |
| 16 | Restore HUD and world | automatic | `mission != 5 && mission > -1` | NPC upkeep and budgets | The town view and interface return. A mission game also makes sure the mission watcher action (type 0x4c) exists for the player. |  | `d3_ResetWorldSceneState` `d2_UpdateHudVisibility` `d2_RestoreHudPanels` `d2_ReleaseOverlaySprite` `d2_StartScreenFade` `d2_SetFormVisibility` `he_StartHandlungSearch` `cm_SendCopyEntityData` | `0x005409eb` |
| 17 | Restore HUD and world | automatic |  | NPC upkeep and budgets | The town view and interface return. A free game needs no mission action. |  | `d3_ResetWorldSceneState` `d2_UpdateHudVisibility` `d2_RestoreHudPanels` `d2_ReleaseOverlaySprite` `d2_StartScreenFade` `d2_SetFormVisibility` | `0x00540960` |
| 18 | NPC upkeep and budgets | automatic |  | Turn running | Each AI person may start a paid repair (action 0x1c) on a building whose condition (+0x5c) is below a gm_RandomMod(0x5a) roll, and gets its building budgets refilled. Every person has bits 0x1800 of +0x1c8 cleared. Characters whose home changed walk home (character action kind 0x33 from ch_CreateAction). The player is told about low offices they may apply for, and the music fades. | `history_due = 1` | `gm_StartFilteredEntitySearch` `gm_QueryEntities` `gm_IsLocalSimEntity` `ch_SetVisible` `gm_NextEntityQueryMatch` `gm_AccumulateTyped2` `gm_GetBuildingTypeCategory` `ai_IsEntityTurnActive` `gm_RandomMod` `gm_GetEntityMood` `gm_CalculateGebaeudeValue` `cm_SendLogAction` `cm_RequestMoveCredits` `cm_SendCopyEntityData` `cm_SendTraceEnd` `gm_GetEntityTableEntry` `gm_FindNextFilteredEntity` `gm_CanEvaluateMaster` `he_GetEntityHomeTarget` `evt_FindScriptById` `evt_RequestScriptExit` `ch_CancelActionQueue` `ch_CreateAction` `cm_RequestKillSpieler` `amt_NotifyLowRankEligibility` `msx_FadeMasterVolumeIfTrackActive` | `0x00541107` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `call` | gm_BeginPlayerTurn() | A new round begins for the local player. |
| `fade-done` | fade sprite reports bit 4 | The screen fade has finished. |
| `sync-done` | sv_WaitForNetworkSync returns | All network players are in step. |
| `command-done` | sys message 0 processed | The host processed the round start message. |
| `accept` | scroll button or Enter | The player closes the round scroll. d2_DialogButtonAction is 2 (0 in Gold) or scancode 0x1c. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `cut_ready` | input | bool | 1 |  | cut_PendingCutscenesReady (0x006a3420) is nonzero. Gates the fades and the round scroll. No writer exists in the recovered code, so what a zero value means in the game is not established. |
| `summary_shown` | input | bool | 0 |  | gm_RoundSummaryShown (0x00774978): the screen is already dark from the round summary. |
| `net_game` | input | bool | 0 |  | Bit 4 of gm_ClientModeFlags (0x007747b0): a network game. |
| `flag80` | input | bool | 0 |  | Bit 0x80 of gm_ClientModeFlags. Suppresses three standing actions. Its meaning was not established. |
| `flag8` | input | bool | 0 |  | Bit 8 of gm_ClientModeFlags. Its meaning was not established. |
| `ev85` | input | bool | 0 |  | he_Event0x85Enabled (0x007747f0). |
| `hints` | input | bool | 1 |  | io_OptHints, the game option that enables hint messages. |
| `mission` | input | int | -1 | -1..5 | gm_SelectedMissionIndex (0x006a3440). -1 means no mission, 5 a mission without a mission action. |
| `clock_paused` | output | bool | 0 |  | tb_SetCallbackPaused(gm_AdvanceGameClock, 1) was called: the game clock stands still. |
| `history_due` | output | bool | 0 |  | hst_DueHistoryScrollActive (0x01007cd0): a history scroll may be shown this round. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `gm_BeginPlayerTurn` | native disassembly | NEAR_MATCHING | GOLDTL `0x00540020` | [`gm_BeginPlayerTurn.c`](../../../../src/Develop/DieGildeAddOn/game/gm_BeginPlayerTurn.c) |

## Notes

- Read from GoldTL 0x00540020 (4393 bytes, C status NEAR_MATCHING). The call order above follows the listing.
- Standing actions: one action each of type 0x66 (HE_SIM_UNFALL), 0x70 (HE_SIM_KRANKHEITEN) and 0x68 (HE_SIM_WIRTSHAUS) unless flag80 is set, 0x85 when ev85 is set, 0x7c, 0x93, and 0x84 when hints is set. Each is created with cm_SendCopyEntityData only if he_StartHandlungSearch(1, 0, type) finds none (0x0054021e to 0x005405c9). The other types lie beyond the end of he_ActionNames and have no name there.
- With flag8 set the turn also sets visibility of the characters in building category 0x44 (0x00540a6e) and kills kind 0x0d entities without field +0x17c (0x005410e6).
- The upkeep loops (0x00540b2c to 0x005410e6) were checked against the GoldTL listing: level weights 2, 4, 8 by prototype byte +0x247 classes 1, 2, 3 (0x00540bdf to 0x00540bf1), the mood roll gm_RandomMod(0x5a) (0x00540c30), the factor 0.005 at 0x00664138 with floor 32.0 at 0x00664154, the factor 0.75 at 0x00662a6c (0x00540c91), the budget split +0x39 = budget*2, *4, *8 divided by the weight sum and clamped to 0 (0x00540e37, 0x00540e87, 0x00540ecd), the caps 0xfa00, 0x1f400, 0x3e800 and for type 5 0x2ee00, 0x4e200, 0x9c400 (0x00540e59 to 0x00540f08), and the clear of bits 0x1800 of +0x1c8 in a separate pass over all 0x300 slots (0x00540f36 to 0x00540f65). All match gm_BeginPlayerTurn.c:491-620.
- Gold 0x00538740 (SIZE_MISMATCH) was compared with GoldTL 0x00540020 instruction by instruction. It differs in three places only: the screen size globals are read as 16-bit words, the d2 window stride is computed by another lea sequence (GoldTL 0x00540641), and the scroll dialog close test takes button value 0 (Gold test eax,eax at 0x00538f53) where GoldTL compares with 2 (0x0054082c). The turn logic is the same.
