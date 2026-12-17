# Network lobby setup screen

Generated from [`data/ui/ui-d2-net-lobby-setup.json`](../../data/ui/ui-d2-net-lobby-setup.json). Do not edit.

[Atlas](../../README.md) / [ui](README.md) / [All systems of the game](../app/game-systems.md) / [User interface overview](ui-overview.md) / [Windows and controls](map-ui-widgets.md) / [Modal dialog run loop](ui-dialog-loop.md)

Runs the multiplayer lobby. It checks the scene state, loads the player profile from the INI file, registers the local player with the host (sync stamp 0x5f) and waits for the reply, then runs the lobby form until all players are ready, the player leaves or the connection drops. On exit it writes the profile back to the INI file. Returns 0, or -1 on failure or leave.

[Open in the simulator](https://maci0.github.io/guild-rebrew/#/m/ui-d2-net-lobby-setup)

| Kind | Level | States | Transitions | State variable |
| --- | --- | ---: | ---: | --- |
| sequence | 3 (Component) | 9 | 25 |  |

Reviewed: a second reader compared every transition with the code.

![Network lobby setup screen](../../svg/ui/ui-d2-net-lobby-setup.svg)

```mermaid
stateDiagram-v2
    state "Not running" as s0
    state "Scene state check" as s1
    state "Load profile and register" as s2
    state "Clear scene entries" as s3
    state "Message box 0x87 network error" as s4
    state "Lobby loop" as s5
    state "Save profile" as s6
    state "Returned 0 from message box" as s7
    state "Returned -1 before the lobby" as s8
    [*] --> s0
    s0 --> s1: enter
    s1 --> s4: [!scene_state]
    s1 --> s2
    s2 --> s8: [!sync_handle_ok]
    s2 --> s8: [sync_status == 2]
    s2 --> s3
    s3 --> s8: [!clear_handle_ok]
    s3 --> s4: [!local_entry]
    s3 --> s5
    s4 --> s7: right-click-or-esc
    s4 --> s7: frame [close_requested]
    s4 --> s4: frame
    s5 --> s5: connection-lost
    s5 --> s5: ready-check [all_ready]
    s5 --> s5: press-leave
    s5 --> s5: press-ready
    s5 --> s5: press-edit [(!ready || unready_ok) && editor_ok && professi…]
    s5 --> s5: press-edit [(!ready || unready_ok) && editor_ok]
    s5 --> s5: press-edit [!ready || unready_ok]
    s5 --> s5: press-edit
    s5 --> s5: click-player
    s5 --> s5: scene-changed [all_ready]
    s5 --> s5: scene-changed
    s5 --> s6: frame [close_requested]
    s5 --> s5: frame
    s6 --> [*]
    s7 --> [*]
    s8 --> [*]
```

## States

| State | Value | Kind | Meaning | Sub-machine |
| --- | --- | --- | --- | --- |
| Not running |  | initial | The dialog is not on screen and the function has not been called. |  |
| Scene state check |  | choice | The game checks that a network session exists before showing the lobby. d2_ResetTextLog, zero 0x57 bytes at 0x779c60, lb_LobbyPlayerList = 0, d2_NetLobbySelectedPlayerId = -1. |  |
| Load profile and register |  | choice | The player's saved name, family name, coat of arms values and profession are loaded and sent to the host to join the lobby. Reads name, family name, three numeric keys and the profession key from the INI file (0x7e22c0) into the block at 0x779c60. When 0x9baadc is 0x7f the values at 0x9bada0 to 0x9badcc replace them. Then sends the sync stamp and steps the command queue until it has a status. |  |
| Clear scene entries |  | choice | The game asks the host for a fresh player list and looks up the local player's own lobby entry. cm_RequestClearSceneEntries and wait, d2_SetBackdropResource(0x7d6), d3_GetLocalSceneEntry. |  |
| Message box 0x87 network error |  | normal | The player sees a plain message box with text 0x87, 'A network error occured!' (key _NET_ERROR in the game's text data), because the lobby cannot be entered. Form misc\Messagebox_NONE_PERGA with text 0x87, frame mask 0x24087. Shown when the scene state or the local scene entry is missing. |  |
| Lobby loop |  | normal | The player is in the multiplayer lobby: the player list, the chat and the ready, edit and leave buttons are on screen. Form at 0x6a9ba0, frame mask 0x24087. d2_DialogButtonAction (0x100f1dc) is reset to -1 every frame. | [Lobby chat input toggle](ui-d2-net-lobby-setup-chat-input.md) |
| Save profile |  | final | The lobby is over. The local player's final name, family name, coat of arms, gender, faith and profession are written back to the [Network] section of the settings file for next time. d2_DestroyForm, copy the local entry fields to 0x7e23e2 to 0x7e240a (0x7e23e2 = 0x12), six WritePrivateProfileStringA calls, d2_ClearBackdropResource, return ret. |  |
| Returned 0 from message box |  | final | The message box was dismissed and the lobby was never shown. |  |
| Returned -1 before the lobby |  | final | Joining failed before the lobby appeared, and the caller is told so with -1. |  |

## Transitions

| # | From | Event | Guard | To | Meaning | Actions | Calls | Source |
| ---: | --- | --- | --- | --- | --- | --- | --- | --- |
| 0 | Not running | enter |  | Scene state check | The player enters the multiplayer lobby. Old chat text and the previous lobby data are cleared. | `ret = 0`<br>`ready = 0`<br>`close_requested = 0`<br>`updates_sent = 0` | `d2_ResetTextLog` `d3_GetSceneState` | `0x00592703` |
| 1 | Scene state check | automatic | `!scene_state` | Message box 0x87 network error | There is no network scene state, so the lobby cannot be shown and a message box appears instead. |  | `d2_LoadForm` `d2_CenterDialogWindows` `io_AppendText` | `0x00592750` |
| 2 | Scene state check | automatic |  | Load profile and register | A session exists, so the player's saved profile is read from the settings file. |  | `GetPrivateProfileStringA` `GetPrivateProfileIntA` `gm_MapEntityStatRange` `gm_GetRangeStatId` | `0x005927e0` |
| 3 | Load profile and register | automatic | `!sync_handle_ok` | Returned -1 before the lobby | The join request could not even be sent. | `ret = -1` | `cm_SendSyncStamp0x5f` | `0x00592923` |
| 4 | Load profile and register | automatic | `sync_status == 2` | Returned -1 before the lobby | The host refused the join request, and the player is told so. Shows text 0x88, 'Server does not accept connection' (key _NET_SERVER_NO_ACCEPT), in a modal message box with flags 0x100. | `ret = -1` | `cm_GetCommandStatus` `cm_StepCommandQueue` `io_FormatTextBuffer` `d2_ShowModalMessageBox` | `0x00592956` |
| 5 | Load profile and register | automatic |  | Clear scene entries | The host accepted the player, so the game goes on to fetch the lobby contents. |  | `cm_RequestClearSceneEntries` | `0x00592989` |
| 6 | Clear scene entries | automatic | `!clear_handle_ok` | Returned -1 before the lobby | The request for the lobby's player entries could not be sent. | `ret = -1` |  | `0x00592992` |
| 7 | Clear scene entries | automatic | `!local_entry` | Message box 0x87 network error | The local player has no entry in the lobby, so a message box appears instead of the lobby. |  | `d2_SetBackdropResource` `d3_GetLocalSceneEntry` `d2_LoadForm` `io_AppendText` | `0x005929d5` |
| 8 | Clear scene entries | automatic |  | Lobby loop | The lobby screen is built: buttons, the town's coat of arms, the player details and the player list. |  | `d2_LoadForm` `d2_CenterDialogWindows` `d2_InitNetLobbyScrollbar` `d2_InitNetLobbyButtons` `d2_DrawCityCoatOfArms` `d3_FlushLoadAndPreloadQueue` `d2_DrawNetLobbyPlayerInfo` `d2_PopulateNetLobbyPlayerList` `d2_SetBildArgument` `d2_SetElementValue` | `0x00592a66` |
| 9 | Message box 0x87 network error | right-click-or-esc |  | Returned 0 from message box | The player dismisses the message box with a right click or the Escape key (scancode 1). | `close_requested = 1`<br>`ret = 0` | `d2_DestroyForm` | `0x00592a43` |
| 10 | Message box 0x87 network error | frame | `close_requested` | Returned 0 from message box | The message box was closed by the frame loop. Second box loop: 0x00592a24. | `ret = 0` | `d2_DestroyForm` | `0x005927a1` |
| 11 | Message box 0x87 network error | frame |  | Message box 0x87 network error | The message box stays on screen. |  |  | `0x005927a1` |
| 12 | Lobby loop | connection-lost |  | Lobby loop | The network connection is gone, so the lobby closes and reports failure. | `ret = -1`<br>`close_requested = 1` |  | `0x00592be7` |
| 13 | Lobby loop | ready-check | `all_ready` | Lobby loop | Every player is ready, so the lobby closes and the game can start. | `close_requested = 1` | `gm_AreAllMultiplayerReady` | `0x00592bf7` |
| 14 | Lobby loop | press-leave |  | Lobby loop | The player leaves the lobby. The host is told and the lobby closes with a failure result. | `ret = -1`<br>`close_requested = 1` | `lb_RequestLeaveLobby` `cm_GetCommandStatus` `cm_StepCommandQueue` | `0x00592c26` |
| 15 | Lobby loop | press-ready |  | Lobby loop | The player toggles their own ready state. Requests the opposite of entry field +4, waits for the command, copies the field into the button control and closes when everyone is ready. | `ready = !ready`<br>`close_requested = close_requested \|\| all_ready` | `lb_RequestToggleReady` `cm_StepCommandQueue` `gm_AreAllMultiplayerReady` | `0x00592c7b` |
| 16 | Lobby loop | press-edit | `(!ready \|\| unready_ok) && editor_ok && profession_ok` | Lobby loop | The player edits their character and then picks a profession; both changes are sent to the host. The second update carries the profession byte from 0x7e23e3. | `ready = 0`<br>`updates_sent += 2` | `lb_RequestToggleReady` `d2_RunPlayerEditorDialog` `cm_SendUpdateSceneEntry` `d2_ChooseProfession` `cm_SendUpdateSceneEntry` | `0x00592de1` |
| 17 | Lobby loop | press-edit | `(!ready \|\| unready_ok) && editor_ok` | Lobby loop | The player edits their character but cancels the profession choice; only the character change is sent. Copies name, family name and three profile fields from 0x7e23e4 to 0x7e240a into the block at 0x779c60. | `ready = 0`<br>`updates_sent += 1` | `lb_RequestToggleReady` `d2_RunPlayerEditorDialog` `cm_SendUpdateSceneEntry` `d2_ChooseProfession` | `0x00592db6` |
| 18 | Lobby loop | press-edit | `!ready \|\| unready_ok` | Lobby loop | The player opens the character editor and cancels it; nothing is sent. A ready player is set to not ready first. | `ready = 0` | `lb_RequestToggleReady` `d2_RunPlayerEditorDialog` | `0x00592d53` |
| 19 | Lobby loop | press-edit |  | Lobby loop | The player wanted to edit but could not be set to not ready. The entry is still ready after the request, so the editor is not opened. |  | `lb_RequestToggleReady` | `0x00592cf5` |
| 20 | Lobby loop | click-player |  | Lobby loop | The player clicks another player in the list to choose who receives private chat lines. Toggles the chat target. See ui-d2-net-lobby-setup-chat-target. |  |  | `0x00592eb0` |
| 21 | Lobby loop | scene-changed | `all_ready` | Lobby loop | The host changed the lobby and now everyone is ready, so the lobby closes and the game can start. | `close_requested = 1` | `gm_AreAllMultiplayerReady` | `0x00592f15` |
| 22 | Lobby loop | scene-changed |  | Lobby loop | The host changed the lobby (someone joined, left or changed). The player list, details and chat are refreshed. Clears scene state field +4 afterwards. |  | `cm_RequestClearSceneEntries` `cm_StepCommandQueue` `lb_GetPlayerList` `d2_DrawNetLobbyPlayerInfo` `d2_PopulateNetLobbyPlayerList` `d2_RefreshNetLobbyChatLog` | `0x00592f26` |
| 23 | Lobby loop | frame | `close_requested` | Save profile | The lobby is closing; the window is removed and the player's profile is saved. |  | `d2_DestroyForm` `WritePrivateProfileStringA` `sprintf` `d2_ClearBackdropResource` | `0x00592f7b` |
| 24 | Lobby loop | frame |  | Lobby loop | Nothing ended the lobby this frame; it stays on screen. |  |  | `0x00592f7b` |

## Events

| Event | Label | Notes |
| --- | --- | --- |
| `enter` | d2_RunNetLobbySetup() | The game calls the function and the screen or dialog opens. |
| `right-click-or-esc` | Right click or key scancode 1 | The player dismisses the message box. 0x14ce8e0 nonzero or io_LastKeyScancode (0x14cf950) equals 1. Only tested in the message box loops. |
| `connection-lost` | Global 0x14cbca0 is -1 | The network layer reports that the connection is gone. |
| `ready-check` | gm_AreAllMultiplayerReady polled | The game asks whether every player in the lobby has pressed ready. Polled every frame before the buttons. |
| `press-leave` | Leave button (control id at 0x6a9b98) | The player presses the button that leaves the lobby. |
| `press-ready` | Ready button (control id at 0x6a9b90) | The player presses the ready button. |
| `press-edit` | Edit button (control id at 0x6a9b94) | The player presses the button that opens the character editor. |
| `click-player` | Click on a player row | The player clicks another player's entry in the list. A control id from the table at 0x779cc0, other than the row index at 0x779ce0. |
| `scene-changed` | Scene state field +4 is nonzero | The host reports that the lobby contents changed. The host changed the scene entries. |
| `frame` | main_RunFrameLoop returns | One pass of the game's frame loop has finished: input was read and the screen drawn. The loop reports whether the dialog should stay open. |

## Variables

| Variable | Role | Type | Initial | Range or values | Notes |
| --- | --- | --- | ---: | --- | --- |
| `scene_state` | input | bool | 1 |  | d3_GetSceneState() returned a pointer (stored at 0x779ce4). |
| `sync_handle_ok` | input | bool | 1 |  | cm_SendSyncStamp0x5f(0x779c60) did not return -1. |
| `sync_status` | input | int | 1 | 1 = accepted, 2 = refused | cm_GetCommandStatus of the sync stamp once it is nonzero. |
| `clear_handle_ok` | input | bool | 1 |  | cm_RequestClearSceneEntries() did not return -1. |
| `local_entry` | input | bool | 1 |  | d3_GetLocalSceneEntry() returned a pointer (stored at 0x779cb8). |
| `all_ready` | input | bool | 0 |  | gm_AreAllMultiplayerReady() is nonzero. |
| `unready_ok` | input | bool | 1 |  | After lb_RequestToggleReady(0) the local entry field +4 is 0. |
| `editor_ok` | input | bool | 1 |  | d2_RunPlayerEditorDialog(0x24087, 1) returned nonzero. |
| `profession_ok` | input | bool | 1 |  | d2_ChooseProfession(0x24087) returned nonzero. |
| `ready` | internal | bool | 0 |  | Local scene entry field +4, mirrored into the ready button control (+0x38). |
| `close_requested` | internal | bool | 0 |  | d2_DialogCloseRequested (0x774654). |
| `updates_sent` | output | int | 0 |  | Number of cm_SendUpdateSceneEntry requests sent from the edit button. |
| `ret` | output | int | 0 | 0 = 0, -1 = -1 | Return value. |

## Sources

| Function | Evidence | Byte verdict | Address | File |
| --- | --- | --- | --- | --- |
| `d2_RunNetLobbySetup` | native disassembly | SIZE_MISMATCH | GOLDTL `0x005926f0` | [`d2_RunNetLobbySetup.c`](../../../../src/Develop/Units/d2.v1/d2_RunNetLobbySetup.c) |

## Sub-machines

- [Lobby chat input toggle](ui-d2-net-lobby-setup-chat-input.md): Flag in the lobby loop that tracks whether the chat edit control is active. Selecting the control or pressing Enter starts typing. Deselecting it or pressing Enter again reads the text, clears the control and sends a non-empty line to the selected player or to everyone.
- [Lobby chat target selection](ui-d2-net-lobby-setup-chat-target.md): Selection of the player who receives private chat lines (d2_NetLobbySelectedPlayerId). Clicking a player row toggles its control. A set control selects that player, a cleared control selects nobody. All other row controls are cleared.
- [Network lobby chat log ring](ui-d2-lobby-chat-log.md): The network lobby keeps its last chat lines in lb_ChatLogRecords, a ring of 15 records of 0x6c bytes (chat text, sender name, target id and scene entry id). lb_AppendChatLog writes at lb_ChatLogWriteIndex, wraps it at 15 and counts up to 15 kept lines. d2_RefreshNetLobbyChatLog reads the ring through a cursor: d2_GetCurrentTextLogRecord puts it on the first line and d2_NextTextLogRecord walks forward until it reaches the write index. d2_ResetTextLog empties the ring when the lobby opens.

## Notes

- GOLDTL 0x005926f0 is SIZE_MISMATCH. Every transition was read from the GOLDTL listing.
- Within one frame the order is: chat input, connection-lost test, ready poll, button dispatch, reset of d2_DialogButtonAction, scene-changed check. A lost connection or an all ready poll skips the button dispatch.
- The host handler lb_ExPlayerReadyStatus (SERVER 0x100146c0, EXACT; lobby command 0x5f subcommand 1 through lb_ExLobbyServerCommand) stores the requested value and sets or clears connection bit 0x800, then forwards the message to every lobby connection. It refuses with status 2 and changes nothing when the connection state has bit 0x2000 or 0x4000, when the client id does not match, or when the value is above 1. The client copies entry field +4 after the command finished without checking the status, so ready = !ready holds for an accepted request; after a refusal the field and the button keep the old value.
- The edit button toggles ready off first when ready is set (0x00592cf5), then tests the field again before opening the editor.
- The exit condition of main_RunFrameLoop is modeled as d2_DialogCloseRequested being set.
- The error box after a missing local scene entry (0x005929d5) is reached after the host accepted the sync stamp and after d2_SetBackdropResource(0x7d6); that path returns 0 without a leave request and without d2_ClearBackdropResource. The -1 exits after the sync stamp (0x00592992, 0x00592980) do not send a leave request either.
- GOLDDETL 0x005783a0 was read: equal to GOLDTL after masking addresses (only trailing padding differs). GOLD 0x0058a1e0 was read: the same calls in the same order with GOLD names (d2_CenterTopLevelWindows, d2_FreeWindowSlot, d2_DrawSpritesWithSurfaceRestore), the same branches and constants; the remaining differences are the GOLD control record layout (32 byte stride shift, +0x78 instead of +0x88, button state +0x28 instead of +0x38) and register choice. The machine holds for all three editions.
