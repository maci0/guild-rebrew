/* clang-format off */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Units/units_storage.h"
#include "Units/d2.v1/d2_storage.h"
#include "DieGildeAddOn/windows/windows_storage.h"
#include "DieGildeAddOn/ai/ai_storage.h"
#include "Develop/DieGildeAddOn/command/lobbycommands.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_window_scrollbar.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/net/nt_connection.h"
#include <string.h>
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_ui_fields.h"
#include "Develop/Units/d2.v1/d2_window_view.h"
#include "Develop/Units/d2.v1/text_log_record.h"
#include "Develop/Units/vfs/txt_text_ids.h"
#include "Develop/Units/vfs/vfs.h"
#include "Develop/DieGildeAddOn/command/lb_lobby_player_id_table.h"
/* clang-format on */

/* A player in the network lobby, as the clients send it to each other. */
#pragma pack(push, 1)
typedef struct {
	int client_id;
	int ready;
	short unknown_08;
	unsigned char unknown_0a;
	unsigned char profession;
	int coat_of_arms;
	unsigned char gender;
	unsigned char faith;
	char first_name[16];
	char last_name[16];
	int unknown_32;
	unsigned char unknown_36[33];
} LB_PLAYER_RECORD;
#pragma pack(pop)
typedef char LB_PLAYER_RECORD_size_check[(sizeof(LB_PLAYER_RECORD) == 0x57) ? 1 : -1];

#define CONTROL(id) (((D2_GUI_CONTROL*) d2_GuiElementTable)[(id)])
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_window.h"
#define WINDOW(id) (((GOLD_GUI_WINDOW*) d2_FramePool.d2_Windows)[(id)])
#define WINDOW_LIMIT(id) (WINDOW(id).limit)
#define WINDOW_SCROLL(id) (WINDOW(id).scroll)
#define d2_ClearBackdropResource d2_NoOp /* empty in this edition, folded with d2_NoOp by the linker */
#else
#define WINDOW(id) (((D2_WIN*) d2_FramePool.d2_Windows)[(id)])
#define WINDOW_LIMIT(id) (*(int*) &WINDOW(id).pad3c[0x218])
#define WINDOW_SCROLL(id) (*(int*) &WINDOW(id).pad3c[0x21c])
#endif

#ifdef REBREW_GOLD
extern int tp_d2_SelectedControl;
extern signed char gm_SelectedMissionIndex;
#endif

int cm_StepCommandQueue(void);
int d2_AddElementToWindow(D2_GUI_COORD x, D2_GUI_COORD y, int image, int window);
void d2_ClearBackdropResource(void);
void d2_CreateButtonRow(int window, int y, int* ids, int count, ...);
int d2_CreateRadioGroup(int count, ...);
int d2_FindResourceByName(char* name);
int d2_GetControlValue(int slot);
int d2_GetWindowListItem(int form, int window, int item);
int d2_LoadForm(int x, int y, char* name);
int d2_SetForm(int form, int window);
int d2_ShowChooseProfessionDialog(int flags);
#if defined(REBREW_GOLDDE)
int d2_ChooseProfession(int flags);
#endif
int d2_ShowModalMessageBox(char* text, int flags);
void d2_UpdateRadioGroup(int group);
int gm_GetRangeStatId(int range, int level);
int io_AppendText(char* text, ...);
void io_FormatTextBuffer(char* out, int id, ...);
LB_LOBBY_PLAYER_ID_TABLE* lb_GetPlayerList(void);
LB_PLAYER_RECORD* lb_GetLocalPlayerRecord(void);
LB_PLAYER_RECORD* lb_GetPlayerRecord(int client_id);
int* lb_GetSessionState(void);
int lb_RequestLeaveLobby(void);
int lb_RequestPlayerList(void);
int lb_RequestPlayerRecord(int client_id);
void lb_ResetChatLog(void);
int lb_SendPlayerJoined(LB_PLAYER_RECORD* player);
int lb_SendPlayerRecord(LB_PLAYER_RECORD* player);
int main_RunFrameLoop(void* handler, int flags);

void d2_InitNetLobbyScrollbar(void);
void d3_FlushLoadAndPreloadQueue(void);
void d2_PopulateNetLobbyPlayerList(void);

int d2_NetLobbyReadyEditButtonIds[2] = {-1};
int d2_NetLobbyLeaveBtnId = -1;
int d2_NetLobbyForm = -1;
/* No code names these 4 bytes of .bss. Not static, since CL drops an unused static. */
int lb_UnusedFlag = 0;
static LB_LOBBY_PLAYER_ID_TABLE* lb_LobbyPlayerList = 0;
static int d2_LobbyChatPrevLineCount = 0;
static int d2_LobbyChatLineCount = 0;
LOBBY_STORAGE lobby_Storage;
int d2_LobbyPlayerSlotButtons[8];
int d2_NetLobbySelectedPlayerIdx;
int* tp_d3_SceneState;

/* ADDRESS: GOLD 0x0058a1e0 */
/* ADDRESS: GOLDDE 0x00589f10 */
/* ADDRESS: GOLDTL 0x005926f0 */
/* ADDRESS: GOLDDETL 0x005783a0 */
int d2_RunNetLobbySetup(void)
{
	char err_buf[0x100];
	char profileText[0x100];
	char inputText[0x48];
	int ret = 0;
	int n;
	int flag;
	int h;
	int d;

	lb_ResetChatLog();
	n = 0x57;
	/* Reviewed original fixed-EBX fill core, native 00592719..00592731;
	 * the destination immediate and homed count also match native. */
#ifdef NOASM
	{
		char* fill_dst_ = (char*) d2_NetLobbyPlayerProfile;
		int fill_len_ = (int) (n);

		while (fill_len_-- > 0) {
			*fill_dst_++ = 0;
		}
	}
#else
	/* Block fill: sets the ebx bytes at edi to zero (value variant: to the low byte of eax),
	 * bytewise up to a 4-byte boundary, then dwords, then the tail. Clobbers eax, ebx, ecx and edi;
	 * the compiler saves the ebx and edi it sees used. Asm because the original likely used an
	 * inline asm fill macro, and no MSVC 6 memset spelling emits this sequence
	 * (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, offset lobby_Storage + 0x20 ; edi = destination
		mov ebx, n           ; ebx = byte count
		xor eax, eax         ; fill value 0
		lea ecx, [edi+edi*2] ; ecx = 3 * destination
		and ecx, 3           ; low 2 bits: bytes up to the next 4-byte boundary
		sub ebx, ecx         ; bytes left after the head
		jle short L_fill     ; too short for the aligned path: do it all bytewise
		rep stosb            ; fill one byte at a time
		mov ecx, ebx         ; ecx = bytes after the head
		and ebx, 3           ; ebx = tail bytes
		shr ecx, 2           ; ecx = whole dwords
		rep stosd            ; fill four bytes at a time
	L_fill:
		add ecx, ebx         ; ecx = remaining bytes
		rep stosb            ; fill one byte at a time
	}
	/* clang-format on */
#endif
	lb_LobbyPlayerList = 0;
	lobby_Storage.d2_NetLobbySelectedPlayerId = -1;
	tp_d3_SceneState = lb_GetSessionState();
	if (tp_d3_SceneState == 0) {
		h = d2_LoadForm(0, 0, "misc\\Messagebox_NONE_PERGA");
		d2_CenterDialogWindows(h);
		io_AppendText((char*) 0x87);
		d2_MouseInputTables.d2_DialogButtonAction = -1;
		do {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 || io_LastKeyCode == 1) {
				d2_DialogCloseRequested = 1;
				d2_DestroyForm(h);
				return 0;
			}
		} while (main_RunFrameLoop((void*) d2_RunNetLobbySetup, 0x24087) != 0);
		d2_DestroyForm(h);
		return 0;
	}

	GetPrivateProfileStringA(
		"Network",
		"Name",
		"Vorname",
		(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).first_name,
		0x20,
		io_SaveRegistry.io_GameIniPath
	);
	GetPrivateProfileStringA(
		"Network",
		"Familienname",
		"Nachname",
		(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).last_name,
		0x20,
		io_SaveRegistry.io_GameIniPath
	);
	(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).coat_of_arms =
		GetPrivateProfileIntA("Network", "Wappen", 0, io_SaveRegistry.io_GameIniPath);
	(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).gender =
		GetPrivateProfileIntA("Network", "Geschlecht", 0, io_SaveRegistry.io_GameIniPath);
	(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).faith =
		GetPrivateProfileIntA("Network", "Glauben", 0, io_SaveRegistry.io_GameIniPath);
	(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).profession =
		GetPrivateProfileIntA("Network", "Beruf", 0, io_SaveRegistry.io_GameIniPath);
	d = gm_MapEntityStatRange((*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).profession);
	(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).profession = gm_GetRangeStatId(d, 1);

	d2_NewGameSlots.d2_MenuPlayerSetup[2] = 0x10;
	(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).unknown_0a = 0x10;
	(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).unknown_32 = -1;
	(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).unknown_36[0] = 0x5a;
	(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).unknown_36[1] = 0x46;
	(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).unknown_36[2] = 0x78;
	(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).unknown_36[3] = 0x46;
	(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).unknown_36[4] = 0x5a;
	if (lobbycommands_MainState.d2_BrowserSelectedHost.slot_state == 0x7f) {
		(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).profession =
			lobbycommands_MainState.lb_SavedPlayerConfig.flags;
		(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).gender =
			lobbycommands_MainState.lb_SavedPlayerConfig.difficulty;
		(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).faith =
			lobbycommands_MainState.lb_SavedPlayerConfig.map_or_speed;
		(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).coat_of_arms =
			lobbycommands_MainState.lb_SavedPlayerConfig.start_year - 0x59a;
		strcpy(
			(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).first_name,
			lobbycommands_MainState.lb_SavedPlayerConfig.first_name
		);
		strcpy(
			(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).last_name,
			lobbycommands_MainState.lb_SavedPlayerConfig.last_name
		);
	}

	d = lb_SendPlayerJoined(((LB_PLAYER_RECORD*) &lobby_Storage.d2_NetLobbyPlayerProfile));
	if (d == -1) {
		return -1;
	}
	while (cm_GetCommandStatus(d) == 0) {
		cm_StepCommandQueue();
	}
	if (cm_GetCommandStatus(d) == 2) {
		io_FormatTextBuffer(err_buf, 0x88);
		d2_ShowModalMessageBox(err_buf, 0x100);
		return -1;
	}
	d = lb_RequestPlayerList();
	if (d == -1) {
		return -1;
	}
	while (cm_GetCommandStatus(d) == 0) {
		cm_StepCommandQueue();
	}
	d2_SetBackdropResource(0x7d6);
	(*(LB_PLAYER_RECORD**) (&lobby_Storage.d2_LobbyLocalPlayerEntry)) = lb_GetLocalPlayerRecord();
	if ((*(LB_PLAYER_RECORD**) (&lobby_Storage.d2_LobbyLocalPlayerEntry)) == 0) {
		h = d2_LoadForm(0, 0, "misc\\Messagebox_NONE_PERGA");
		d2_CenterDialogWindows(h);
		io_AppendText((char*) 0x87);
		d2_MouseInputTables.d2_DialogButtonAction = -1;
		do {
			if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 || io_LastKeyCode == 1) {
				d2_DialogCloseRequested = 1;
				d2_DestroyForm(h);
				return 0;
			}
		} while (main_RunFrameLoop((void*) d2_RunNetLobbySetup, 0x24087) != 0);
		d2_DestroyForm(h);
		return 0;
	}

	d2_NetLobbyForm = d2_LoadForm(0x3c, 0, "menu\\netlobby");
	d2_CenterDialogWindows(d2_NetLobbyForm);
	d2_InitNetLobbyScrollbar();
	d2_InitNetLobbyButtons();
	d2_DrawCityCoatOfArms();
	d3_FlushLoadAndPreloadQueue();
	d2_DrawNetLobbyPlayerInfo();
	d2_PopulateNetLobbyPlayerList();
	d2_SetForm(d2_NetLobbyForm, 1);
	h = d2_GetWindowListItem(d2_NetLobbyForm, 0, 0);
	d2_SetBildArgument(h, 0x40);
	flag = 0;
	d2_SetElementValue(h, "");
	CONTROL(h).width = 0x26c;
	d2_FieldData.d2_UiFields[CONTROL(h).value_088].flags |= 0x200;
	d2_FieldData.d2_UiFields[CONTROL(h).value_088].w = 0x26c;
	*(int*) ((char*) &d2_FieldData.d2_UiFields[CONTROL(h).value_088] + 0x15c) = 0x26c;
	d2_MouseInputTables.d2_DialogButtonAction = -1;

	do {
		if (flag == 0) {
			if (tp_d2_SelectedControl != 0) {
				flag = 1;
			}
			else if (io_LastKeyCode == 0x1c) {
				d2_SelectControl(h);
				flag = 1;
			}
		}
		else {
			if (tp_d2_SelectedControl == 0 || io_LastKeyCode == 0x1c) {
				flag = 0;
				strcpy(inputText, (char*) d2_GetControlValue(h));
				d2_SetElementValue(h, "");
				if (strlen(inputText) != 0) {
					if (lobby_Storage.d2_NetLobbySelectedPlayerId != -1) {
						lb_SendChatMessage(lobby_Storage.d2_NetLobbySelectedPlayerId, inputText);
					}
					else {
						lb_SendChatMessage(0, inputText);
					}
				}
			}
		}

		if (nt_ClientSocket == -1) {
			ret = -1;
			d2_DialogCloseRequested = 1;
			goto next;
		}
		if (lb_AreAllPlayersReady()) {
			d2_DialogCloseRequested = 1;
			goto next;
		}
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == d2_NetLobbyLeaveBtnId) {
				d = lb_RequestLeaveLobby();
				while (cm_GetCommandStatus(d) == 0) {
					cm_StepCommandQueue();
				}
				d2_DialogCloseRequested = 1;
				ret = -1;
				goto next;
			}
			if (d2_CurrentElementId == d2_NetLobbyReadyEditButtonIds[0]) {
				d = lb_RequestToggleReady(
					(*(LB_PLAYER_RECORD**) (&lobby_Storage.d2_LobbyLocalPlayerEntry))->ready == 0
				);
				while (cm_GetCommandStatus(d) == 0) {
					cm_StepCommandQueue();
				}
				CONTROL(d2_NetLobbyReadyEditButtonIds[0]).value_038 =
					(*(LB_PLAYER_RECORD**) (&lobby_Storage.d2_LobbyLocalPlayerEntry))->ready;
				if (lb_AreAllPlayersReady()) {
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == d2_NetLobbyReadyEditButtonIds[1]) {
				if ((*(LB_PLAYER_RECORD**) (&lobby_Storage.d2_LobbyLocalPlayerEntry))->ready != 0) {
					d = lb_RequestToggleReady(0);
					while (cm_GetCommandStatus(d) == 0) {
						cm_StepCommandQueue();
					}
					CONTROL(d2_NetLobbyReadyEditButtonIds[0]).value_038 =
						(*(LB_PLAYER_RECORD**) (&lobby_Storage.d2_LobbyLocalPlayerEntry))->ready;
				}
				if ((*(LB_PLAYER_RECORD**) (&lobby_Storage.d2_LobbyLocalPlayerEntry))->ready == 0 &&
					d2_RunPlayerEditorDialog(0x24087, 1)) {
					strcpy(
						(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).first_name,
						d2_NewGameSlots.d2_MenuPlayerSetup + 0xa
					);
					strcpy(
						(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).last_name,
						d2_NewGameSlots.d2_MenuPlayerSetup + 0x2a
					);
					(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).coat_of_arms =
						*(int*) (d2_NewGameSlots.d2_MenuPlayerSetup + 4) - 0x59a;
					(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).gender =
						d2_NewGameSlots.d2_MenuPlayerSetup[8];
					(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).faith =
						d2_NewGameSlots.d2_MenuPlayerSetup[9];
					d = lb_SendPlayerRecord(((LB_PLAYER_RECORD*) &lobby_Storage.d2_NetLobbyPlayerProfile));
					while (cm_GetCommandStatus(d) == 0) {
						cm_StepCommandQueue();
					}
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
					if (d2_ChooseProfession(0x24087)) {
#else
#if defined(REBREW_GOLDDE)
					if (d2_ChooseProfession(0x24087)) {
#else
					if (d2_ShowChooseProfessionDialog(0x24087)) {
#endif
#endif
						(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).profession =
							d2_NewGameSlots.d2_MenuPlayerSetup[3];
						d = lb_SendPlayerRecord(((LB_PLAYER_RECORD*) &lobby_Storage.d2_NetLobbyPlayerProfile));
						while (cm_GetCommandStatus(d) == 0) {
							cm_StepCommandQueue();
						}
					}
				}
			}
			else {
				int i;
				int sel;
				for (i = 0; i < lb_LobbyPlayerList->count; i++) {
					if (i != d2_NetLobbySelectedPlayerIdx && d2_CurrentElementId == d2_LobbyPlayerSlotButtons[i]) {
						CONTROL(d2_LobbyPlayerSlotButtons[i]).value_038 =
							(CONTROL(d2_LobbyPlayerSlotButtons[i]).value_038 == 0);
						sel = i;
						if (CONTROL(d2_LobbyPlayerSlotButtons[i]).value_038 != 0) {
							lobby_Storage.d2_NetLobbySelectedPlayerId = lb_LobbyPlayerList->ids[i];
						}
						else {
							lobby_Storage.d2_NetLobbySelectedPlayerId = -1;
						}
						if (sel >= 0) {
							for (i = 0; i < lb_LobbyPlayerList->count; i++) {
								if (sel != i) {
									CONTROL(d2_LobbyPlayerSlotButtons[i]).value_038 = 0;
								}
							}
						}
						break;
					}
				}
			}
		}
	next:
		d2_MouseInputTables.d2_DialogButtonAction = -1;
		if (tp_d3_SceneState[1] != 0) {
			if (lb_AreAllPlayersReady()) {
				d2_DialogCloseRequested = 1;
			}
			else {
				d = lb_RequestPlayerList();
				while (cm_GetCommandStatus(d) == 0) {
					cm_StepCommandQueue();
				}
				lb_LobbyPlayerList = lb_GetPlayerList();
				d2_DrawNetLobbyPlayerInfo();
				d2_PopulateNetLobbyPlayerList();
				d2_RefreshNetLobbyChatLog();
				tp_d3_SceneState[1] = 0;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunNetLobbySetup, 0x24087) != 0);

	d2_DestroyForm(d2_NetLobbyForm);
	d2_NewGameSlots.d2_MenuPlayerSetup[2] = 0x12;
	d2_NewGameSlots.d2_MenuPlayerSetup[3] =
		(*(LB_PLAYER_RECORD**) (&lobby_Storage.d2_LobbyLocalPlayerEntry))->profession;
	d2_NewGameSlots.d2_MenuPlayerSetup[8] = (*(LB_PLAYER_RECORD**) (&lobby_Storage.d2_LobbyLocalPlayerEntry))->gender;
	d2_NewGameSlots.d2_MenuPlayerSetup[9] = (*(LB_PLAYER_RECORD**) (&lobby_Storage.d2_LobbyLocalPlayerEntry))->faith;
	*(int*) (d2_NewGameSlots.d2_MenuPlayerSetup + 4) =
		(*(LB_PLAYER_RECORD**) (&lobby_Storage.d2_LobbyLocalPlayerEntry))->coat_of_arms;
	strcpy(
		d2_NewGameSlots.d2_MenuPlayerSetup + 0x2a,
		(*(LB_PLAYER_RECORD**) (&lobby_Storage.d2_LobbyLocalPlayerEntry))->last_name
	);
	strcpy(
		d2_NewGameSlots.d2_MenuPlayerSetup + 0xa,
		(*(LB_PLAYER_RECORD**) (&lobby_Storage.d2_LobbyLocalPlayerEntry))->first_name
	);
	WritePrivateProfileStringA(
		"Network",
		"Name",
		d2_NewGameSlots.d2_MenuPlayerSetup + 0xa,
		io_SaveRegistry.io_GameIniPath
	);
	WritePrivateProfileStringA(
		"Network",
		"Familienname",
		d2_NewGameSlots.d2_MenuPlayerSetup + 0x2a,
		io_SaveRegistry.io_GameIniPath
	);
	sprintf(profileText, "%d", *(int*) (d2_NewGameSlots.d2_MenuPlayerSetup + 4));
	WritePrivateProfileStringA("Network", "Wappen", profileText, io_SaveRegistry.io_GameIniPath);
	sprintf(profileText, "%d", *(int*) (d2_NewGameSlots.d2_MenuPlayerSetup + 8) & 0xff);
	WritePrivateProfileStringA("Network", "Geschlecht", profileText, io_SaveRegistry.io_GameIniPath);
	sprintf(profileText, "%d", *(unsigned char*) (d2_NewGameSlots.d2_MenuPlayerSetup + 9));
	WritePrivateProfileStringA("Network", "Glauben", profileText, io_SaveRegistry.io_GameIniPath);
	sprintf(profileText, "%d", *(unsigned char*) (d2_NewGameSlots.d2_MenuPlayerSetup + 3));
	WritePrivateProfileStringA("Network", "Beruf", profileText, io_SaveRegistry.io_GameIniPath);
	d2_ClearBackdropResource();
	return ret;
}

/* ADDRESS: GOLD 0x0058ac10 */
/* ADDRESS: GOLDDE 0x0058a940 */
/* ADDRESS: GOLDTL 0x00593110 */
/* ADDRESS: GOLDDETL 0x00578dc0 */
void d2_InitNetLobbyButtons(void)
{
	d2_SetForm(d2_NetLobbyForm, 4);
	d2_CreateButtonRow(
		d2_CurrentWindowId,
		0,
		d2_NetLobbyReadyEditButtonIds,
		2,
		txt_TextTable.txt_TextEntries[17034],
		txt_TextTable.txt_TextEntries[17035]
	);
	d2_SetForm(d2_NetLobbyForm, 8);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, &d2_NetLobbyLeaveBtnId, 1, txt_TextTable.txt_TextEntries[17036]);
	if (lobbycommands_MainState.d2_BrowserSelectedHost.slot_state == 0x7f) {
		CONTROL(d2_NetLobbyReadyEditButtonIds[1]).disabled = 1;
	}
}

/* ADDRESS: GOLD 0x0058aca0 */
/* ADDRESS: GOLDDE 0x0058a9d0 */
/* ADDRESS: GOLDTL 0x005931a0 */
/* ADDRESS: GOLDDETL 0x00578e50 */
void d2_InitNetLobbyScrollbar(void)
{
	int count_label_id;
	int up_button_id;
	int down_button_id;
	int scroll_window;

	if (d2_NetLobbyForm != -1) {
		d2_SetForm(d2_NetLobbyForm, 5);
		scroll_window = d2_CurrentWindowId;
		d2_SetForm(d2_NetLobbyForm, 6);
		D2_WINDOW_SCROLLBAR(
			0,
			0,
			d2_CurrentWindowId,
			scroll_window,
			0x35,
			&down_button_id,
			&up_button_id,
			&count_label_id
		);
	}
}

/* ADDRESS: GOLD 0x0058ad00 */
/* ADDRESS: GOLDDE 0x0058aa30 */
/* ADDRESS: GOLDTL 0x00593200 */
/* ADDRESS: GOLDDETL 0x00578eb0 */
void d2_DrawCityCoatOfArms(void)
{
	char s1[0x100];
	char s2[0x100];
	char s3[0x100];
	int flag;
	int slot;
	int row;
	int x;

	d2_SetForm(d2_NetLobbyForm, 2);
	io_AppendText("$C");
	/* NOLINTNEXTLINE(bugprone-branch-clone): keep native branch layout. */
	if (lobbycommands_MainState.d2_BrowserSelectedHost.slot_state == 0x3f) {
		strcpy(s1, lobbycommands_MainState.d2_BrowserSelectedHost.info.player_name);
		strcpy(s2, lobbycommands_MainState.d2_BrowserSelectedHost.info.player_name);
		strupr(s1);
		flag = lobbycommands_MainState.d2_BrowserSelectedHost.info.player_count;
	}
	else {
		strcpy(s1, lobbycommands_MainState.d2_BrowserSelectedHost.info.player_name);
		strcpy(s2, lobbycommands_MainState.d2_BrowserSelectedHost.info.player_name);
		strupr(s1);
		flag = lobbycommands_MainState.d2_BrowserSelectedHost.info.player_count;
	}
	sprintf(s3, "_STADTWAPPEN_%s", s1);
	slot = d2_FindResourceByName(s3);
	if (slot == -1) {
		slot = d2_FindResourceByName("_STADTWAPPEN_BERLIN");
	}
	slot = d2_AddElementToWindow(5, 5, slot, d2_CurrentWindowId);
	x = CONTROL(slot).width + 0xf;
	row = d2_ShowTxt(x, 0x19, s2, d2_CurrentWindowId);
	sprintf(s1, "%s: %d", txt_TextTable.txt_TextEntries[17029], flag);
	d2_ShowTxt(x, CONTROL(row).height + 0x1b, s1, d2_CurrentWindowId);
}

/* ADDRESS: GOLD 0x0058ae70 */
/* ADDRESS: GOLDDE 0x0058aba0 */
/* ADDRESS: GOLDTL 0x00593360 */
/* ADDRESS: GOLDDETL 0x00579010 */
void d2_DrawNetLobbyPlayerInfo(void)
{
	char buf[0x100];
	LB_PLAYER_RECORD* rec;
	char* v;
	int i;
	int x;
	int y;

	rec = lb_GetPlayerRecord(lb_LobbyPlayerList->ids[d2_NetLobbySelectedPlayerIdx]);
	if (rec != 0) {
		(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).coat_of_arms = rec->coat_of_arms;
	}
	d2_SetForm(d2_NetLobbyForm, 3);
	io_AppendText("$C");
	i = CONTROL(d2_AddElementToWindow(
					5,
					10,
					(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).coat_of_arms + 0x59a,
					d2_CurrentWindowId
				))
			.width +
		0xf;
	if (!(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).gender) {
		v = txt_TextTable.txt_TextEntries[TXT_MALE_TITLE_FIRST];
	}
	else {
		v = txt_TextTable.txt_TextEntries[TXT_FEMALE_TITLE_FIRST];
	}
	sprintf(
		buf,
		"%s %s %s",
		v,
		(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).first_name,
		(*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).last_name
	);
	x = 10;
	y = CONTROL(d2_ShowTxt(i, x, buf, d2_CurrentWindowId)).height + 2;
	x = x + y;
	if ((*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).gender == 1) {
		v = txt_TextTable
				.txt_TextEntries[399 + (*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).profession];
	}
	else {
		v = txt_TextTable
				.txt_TextEntries[304 + (*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).profession];
	}
	sprintf(buf, "%s: %s", txt_TextTable.txt_TextEntries[17032], v);
	d2_ShowTxt(i, x, buf, d2_CurrentWindowId);
	v = txt_TextTable.txt_TextEntries[1158 + (*(LB_PLAYER_RECORD*) (&lobby_Storage.d2_NetLobbyPlayerProfile)).faith];
	sprintf(buf, "%s: %s", txt_TextTable.txt_TextEntries[17033], v);
	y = x + y;
	d2_ShowTxt(i, y, buf, d2_CurrentWindowId);
}

/* ADDRESS: GOLD 0x0058aff0 */
/* ADDRESS: GOLDDE 0x0058ad20 */
/* ADDRESS: GOLDTL 0x005934d0 */
/* ADDRESS: GOLDDETL 0x00579180 */
void d3_FlushLoadAndPreloadQueue(void)
{
	int h;
	int r;
	int i;

	h = lb_RequestPlayerList();
	while (cm_GetCommandStatus(h) == 0) {
		cm_StepCommandQueue();
	}
	lb_LobbyPlayerList = lb_GetPlayerList();
	r = -1;
	for (i = 1; i < 9; i++) {
		if (lb_LobbyPlayerList->ids[i - 1] != 0) {
			r = lb_RequestPlayerRecord(lb_LobbyPlayerList->ids[i - 1]);
		}
	}
	if (r != -1) {
		while (cm_GetCommandStatus(r) == 0) {
			cm_StepCommandQueue();
		}
	}
}

/* ADDRESS: GOLD 0x0058b070 */
/* ADDRESS: GOLDDE 0x0058ada0 */
/* ADDRESS: GOLDTL 0x00593550 */
/* ADDRESS: GOLDDETL 0x00579200 */
void d2_PopulateNetLobbyPlayerList(void)
{
	int y;
	int i;
	char buf[0x100];
	LB_PLAYER_RECORD* p;
	int h;

	y = 10;
	d2_SetForm(d2_NetLobbyForm, 1);
	io_AppendText("$C");
	for (i = 0; i < 8; i++) {
		p = lb_GetPlayerRecord(lb_LobbyPlayerList->ids[i]);
		if (p != 0) {
			h = d2_AddElementToWindow(5, y, p->coat_of_arms + 0x59a, d2_CurrentWindowId);
			sprintf(
				buf,
				"%s %s %s ",
				p->gender == 0 ? txt_TextTable.txt_TextEntries[TXT_MALE_TITLE_FIRST]
							   : txt_TextTable.txt_TextEntries[TXT_FEMALE_TITLE_FIRST],
				p->first_name,
				p->last_name
			);
			if (p->ready != 0) {
				strcat(buf, txt_TextTable.txt_TextEntries[17037]);
			}
			d2_ShowTxt(CONTROL(h).width + 10, y, buf, d2_CurrentWindowId);
			y = y + CONTROL(h).height + 5;
			d2_LobbyPlayerSlotButtons[i] = h;
			if (p == (*(LB_PLAYER_RECORD**) (&lobby_Storage.d2_LobbyLocalPlayerEntry))) {
				d2_NetLobbySelectedPlayerIdx = i;
			}
			else {
				CONTROL(h).value_05c = 1;
				CONTROL(h).flags_1d0 = 3;
			}
			if (lobby_Storage.d2_NetLobbySelectedPlayerId == p->client_id) {
				CONTROL(h).value_038 = 1;
			}
		}
	}
}

/* Player name editor: loads the stored name, religion, sex and crest, lays out the eight crest
 * buttons, runs the modal edit loop until the dialog closes, then writes the selected name to the
 * ini file. */
/* ADDRESS: GOLD 0x0058b220 */
/* ADDRESS: GOLDDE 0x0058af50 */
/* ADDRESS: GOLDTL 0x005936f0 */
/* ADDRESS: GOLDDETL 0x005793a0 */
int d2_RunPlayerEditorDialog(int msg, int param)
{
	char text[0x100];
	char digit[0x30];
	int out[4];
	int ids[8];
	int first;
	int second;
	int elem6;
	int group;
	int h;
	int w8;
	int w24;
	int cols;
	int sel;
	int result;
	int i;
	LB_PLAYER_RECORD* n;
	int p;
	char redraw;
	char* s;
	int sex1;
	int sex0;
	int faith0;
	int faith1;
	int ent;

	redraw = 1;
	result = 0;
	sel = 0;
	GetPrivateProfileStringA(
		"Network",
		"Name",
		"Vorname",
		(d2_NewGameSlots.d2_MenuPlayerSetup + 0x0a),
		0x20,
		io_SaveRegistry.io_GameIniPath
	);
	GetPrivateProfileStringA(
		"Network",
		"Familienname",
		"Nachname",
		(d2_NewGameSlots.d2_MenuPlayerSetup + 0x2a),
		0x20,
		io_SaveRegistry.io_GameIniPath
	);
	(*(int*) (d2_NewGameSlots.d2_MenuPlayerSetup + 0x04)) =
		GetPrivateProfileIntA("Network", "Wappen", 0, io_SaveRegistry.io_GameIniPath) + 0x59a;
	(d2_NewGameSlots.d2_MenuPlayerSetup[0x08]) =
		GetPrivateProfileIntA("Network", "Geschlecht", 0, io_SaveRegistry.io_GameIniPath);
	(d2_NewGameSlots.d2_MenuPlayerSetup[0x09]) =
		GetPrivateProfileIntA("Network", "Glauben", 0, io_SaveRegistry.io_GameIniPath);
	h = d2_LoadForm(0, 0, "Menu\\CHOOSEPLAYER");
	d2_CenterDialogWindows(h);
	txt_GetCitySelectInfo(lobbycommands_MainState.d2_BrowserSelectedHost.info.player_name, text);
	d2_SetForm(h, 1);
	io_AppendText((char*) 0x1acf, text);
	first = d2_GetWindowListItem(h, 1, io_AppendText((char*) 0x1ad0, 0x1ad2));
	d2_SetForm(h, 2);
	second = d2_GetWindowListItem(h, 2, io_AppendText((char*) 0x1ad1, 0x1ad3));
	d2_SetForm(h, 3);
	io_AppendText((char*) 0x1ad4);
	d2_CreateButtonRow(
		d2_CurrentWindowId,
		0x1c,
		out,
		2,
		txt_TextTable.txt_TextEntries[6869],
		txt_TextTable.txt_TextEntries[6870]
	);
	sex0 = out[0];
	sex1 = out[1];
	d2_SetForm(h, 4);
	io_AppendText((char*) 0x1ad7);
	d2_CreateButtonRow(
		d2_CurrentWindowId,
		0x1c,
		out,
		2,
		txt_TextTable.txt_TextEntries[6872],
		txt_TextTable.txt_TextEntries[6873]
	);
	faith0 = out[0];
	faith1 = out[1];
	d2_SetForm(h, 5);
	io_AppendText((char*) 0x1adb);
	cols = (WINDOW(d2_CurrentWindowId).width - 0x20) / 0x30;
	group = d2_CreateRadioGroup(0);
	for (i = 0; i < 8; i++) {
		ids[i] =
			d2_AddElementToWindow((i % cols) * 0x30 + 0x50, (i / cols) * 0x30 + 0x20, i + 0x59a, d2_CurrentWindowId);
		CONTROL(ids[i]).value_058 = 1;
		CONTROL(ids[i]).value_038 = 0;
		CONTROL(ids[i]).value_03c = 0;
		CONTROL(ids[i]).value_060 = 1;
		CONTROL(ids[i]).flags_1d0 = 3;
		d2_AddToRadioGroup(group, ids[i]);
	}
	d2_SetForm(h, 6);
	elem6 = d2_GetWindowListItem(h, 6, io_AppendText((char*) 0x7e));
	d2_SetElementValue(first, (d2_NewGameSlots.d2_MenuPlayerSetup + 0x0a));
	d2_SetElementValue(second, (d2_NewGameSlots.d2_MenuPlayerSetup + 0x2a));
	for (i = 0; i < 8; i++) {
		if (CONTROL(ids[i]).value_008 == (*(int*) (d2_NewGameSlots.d2_MenuPlayerSetup + 0x04))) {
			d2_SelectRadioGroup(group, i);
			break;
		}
	}
	d2_SetBildArgument(first, 0xc);
	d2_SetBildArgument(second, 0xc);
	w8 = d2_CreateRadioGroup(2, sex0, sex1);
	d2_SelectRadioGroup(w8, (*(int*) &(d2_NewGameSlots.d2_MenuPlayerSetup[0x08])) & 0xff);
	w24 = d2_CreateRadioGroup(2, faith0, faith1);
	d2_SelectRadioGroup(w24, (d2_NewGameSlots.d2_MenuPlayerSetup[0x09]) & 0xff);
	d2_ResetSelectionAndInput();
	io_LastKeyCode = 0;
	for (i = 0; i < 8; i++) {
		CONTROL(ids[i]).disabled = 0;
	}
	for (p = 1; p < 9; p++) {
		ent = lb_LobbyPlayerList->ids[p - 1];
		if (ent != 0) {
			n = lb_GetPlayerRecord(ent);
			if (n != 0) {
				if (n->client_id != 0 && n != (*(LB_PLAYER_RECORD**) (&lobby_Storage.d2_LobbyLocalPlayerEntry))) {
					CONTROL(ids[n->coat_of_arms]).disabled = 1;
					if (CONTROL(ids[n->coat_of_arms]).value_038 != 0) {
						CONTROL(ids[n->coat_of_arms]).value_038 = 0;
						CONTROL(ids[(*(LB_PLAYER_RECORD**) (&lobby_Storage.d2_LobbyLocalPlayerEntry))->coat_of_arms])
							.value_038 = 1;
					}
				}
			}
		}
	}
	for (;;) {
		if (tp_d3_SceneState[1] != 0) {
			tp_d3_SceneState[1] = 0;
			p = lb_RequestPlayerList();
			while (!cm_GetCommandStatus(p)) {
				cm_StepCommandQueue();
			}
			lb_LobbyPlayerList = lb_GetPlayerList();
			for (i = 0; i < 8; i++) {
				CONTROL(ids[i]).disabled = 0;
			}
			for (p = 1; p < 9; p++) {
				ent = lb_LobbyPlayerList->ids[p - 1];
				if (ent != 0) {
					n = lb_GetPlayerRecord(ent);
					if (n != 0) {
						if (n->client_id != 0 &&
							n != (*(LB_PLAYER_RECORD**) (&lobby_Storage.d2_LobbyLocalPlayerEntry))) {
							CONTROL(ids[n->coat_of_arms]).disabled = 1;
							CONTROL(ids[n->coat_of_arms]).value_038 = 0;
						}
					}
				}
			}
		}
		if ((*(int*) ((char*) &io_MouseTable.io_ActiveCursorX + 0x20)) != 0 ||
			(d2_MouseInputTables.d2_DialogButtonAction != -1 && d2_CurrentElementId == elem6) || io_LastKeyCode == 1) {
			if (sel == 0) {
				d2_DialogCloseRequested = 1;
			}
			else {
				sel = sel - 1;
				redraw = 1;
			}
		}
		if (redraw) {
			for (i = 0; i < 5; i++) {
				int slot = d2_GetWindowListItem(h, 0, i);
				if (i <= sel) {
					d2_SetSlotVisibility(slot, 1);
				}
				else {
					d2_SetSlotVisibility(slot, 0);
				}
			}
			if (sel == 0) {
				d2_SelectControl(first);
			}
			else if (sel == 1) {
				d2_SelectControl(second);
			}
			redraw = 0;
		}
		if (sel == 0) {
			if (io_LastKeyCode == 0x1c) {
				s = (char*) d2_GetControlValue(first);
				strcpy((d2_NewGameSlots.d2_MenuPlayerSetup + 0x0a), s);
				sel = 1;
				redraw = 1;
				io_LastKeyCode = 0;
			}
		}
		else if (sel == 1) {
			if (io_LastKeyCode == 0x1c) {
				s = (char*) d2_GetControlValue(second);
				strcpy((d2_NewGameSlots.d2_MenuPlayerSetup + 0x2a), s);
				sel = 2;
				redraw = 1;
				io_LastKeyCode = 0;
			}
		}
		else if (sel == 2) {
			d2_UpdateRadioGroup(w8);
			if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == sex0) {
					(d2_NewGameSlots.d2_MenuPlayerSetup[0x08]) = 0;
					sel = 3;
					redraw = 1;
				}
				else if (d2_CurrentElementId == sex1) {
					(d2_NewGameSlots.d2_MenuPlayerSetup[0x08]) = 1;
					sel = 3;
					redraw = 1;
				}
			}
		}
		else if (sel == 3) {
			d2_UpdateRadioGroup(w24);
			if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == faith1) {
					(d2_NewGameSlots.d2_MenuPlayerSetup[0x09]) = 1;
					sel = 4;
					redraw = 1;
				}
				else if (d2_CurrentElementId == faith0) {
					(d2_NewGameSlots.d2_MenuPlayerSetup[0x09]) = 0;
					sel = 4;
					redraw = 1;
				}
			}
		}
		else if (sel == 4) {
			d2_UpdateRadioGroup(group);
			if (io_LastKeyCode == 0x1c) {
				sel = 5;
				redraw = 1;
			}
			if (d2_MouseInputTables.d2_DialogButtonAction >= 0x59a &&
				d2_MouseInputTables.d2_DialogButtonAction < 0x5a2) {
				for (i = 0; i < 8; i++) {
					if ((char*) &CONTROL(ids[i]) != (*(char**) (&d2_MouseInputTables.tp_d2_HoveredControl))) {
						CONTROL(ids[i]).value_038 = 0;
						CONTROL(ids[i]).value_03c = 0;
						CONTROL(ids[i]).value_060 = 1;
					}
				}
				sel = sel + 1;
			}
		}
		else if (sel == 5) {
			d2_NewGameSlots.d2_MenuPlayerSetup[0] = 0;
			d2_NewGameSlots.d2_MenuPlayerSetup[1] = 0;
			d2_NewGameSlots.d2_MenuPlayerSetup[2] = 0x12;
			(*(int*) (d2_NewGameSlots.d2_MenuPlayerSetup + 0x04)) =
				CONTROL((((D2_RADIO_GROUP*) (d2_FramePool.d2_RadioGroups + 4))[(group)]
							 .ids[((D2_RADIO_GROUP*) (d2_FramePool.d2_RadioGroups + 4))[(group)].sel]))
					.value_008;
			/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
			if (gm_SelectedMissionIndex != -1 && param != 0) {
				result = 1;
			}
			else {
				result = 1;
			}
			d2_DialogCloseRequested = 1;
		}
		if (main_RunFrameLoop((void*) d2_RunChoosePlayerDialog, msg) == 0) {
			d2_ClearRadioGroup(w8);
			d2_ClearRadioGroup(w24);
			d2_ClearRadioGroup(group);
			d2_DestroyForm(h);
			WritePrivateProfileStringA(
				"Network",
				"Name",
				(d2_NewGameSlots.d2_MenuPlayerSetup + 0x0a),
				io_SaveRegistry.io_GameIniPath
			);
			WritePrivateProfileStringA(
				"Network",
				"Familienname",
				(d2_NewGameSlots.d2_MenuPlayerSetup + 0x2a),
				io_SaveRegistry.io_GameIniPath
			);
			itoa((*(int*) (d2_NewGameSlots.d2_MenuPlayerSetup + 0x04)) - 0x59a, digit, 10);
			WritePrivateProfileStringA("Network", "Wappen", digit, io_SaveRegistry.io_GameIniPath);
			itoa((*(int*) &(d2_NewGameSlots.d2_MenuPlayerSetup[0x08])) & 0xff, digit, 10);
			WritePrivateProfileStringA("Network", "Geschlecht", digit, io_SaveRegistry.io_GameIniPath);
			itoa((d2_NewGameSlots.d2_MenuPlayerSetup[0x09]) & 0xff, digit, 10);
			WritePrivateProfileStringA("Network", "Glauben", digit, io_SaveRegistry.io_GameIniPath);
			return result;
		}
	}
}

/* ADDRESS: GOLDTL 0x00593ff0 */
/* ADDRESS: GOLDDE 0x0058b880 */
int d2_ChooseProfession(int flags)
{
#if defined(REBREW_GOLD)
	int list;
	int result;
	int window;
	int entries[22];
	int i;
	int profession;
	int id;
	char* src;
	char* dst;
	char ch;
	int columns = 3;

	result = 0;
	entries[0] = 1;
	entries[1] = 2;
	entries[2] = columns;
	entries[3] = 4;
	entries[4] = 5;
	entries[5] = 6;
	entries[6] = 7;
	entries[7] = 11;
	entries[8] = 13;
	entries[9] = 14;
	entries[10] = 15;
	window = d2_LoadForm(0, 0, "Menu\\CHOOSEPROFESSION");
	d2_CenterDialogWindows(window);
	d2_SetForm(window, 0);
	io_AppendText((char*) 0x1afa);
	list = d2_CreateRadioGroup(0);

	i = 0;
	do {
		profession = entries[i];
		id = d2_AddElementToWindow(
			(i % columns) * 96 + 100,
			(i / columns * 5 + 5) * 16,
			profession + 0x5a1,
			d2_CurrentWindowId
		);
		entries[i + 11] = id;
		CONTROL(id).value_05c = 1;
		CONTROL(id).flags_1d0 = columns;
		src = txt_TextTable.txt_TextEntries[494 + profession];
		dst = (char*) &CONTROL(id).payload.bytes[0x40];
		do {
			ch = *src++;
			*dst++ = ch;
		} while (ch != 0);
		CONTROL(id).value_1cc = 0x56;
		d2_AddToRadioGroup(list, id);
	} while (++i < 11);

	d2_MouseInputTables.d2_DialogButtonAction = -1;
	while (main_RunFrameLoop((void*) d2_ShowChooseProfessionDialog, flags) != 0) {
		d2_UpdateRadioGroup(list);
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			i = 0;
			do {
				if (d2_CurrentElementId == entries[i + 11]) {
					((unsigned char*) d2_NewGameSlots.d2_MenuPlayerSetup)[3] = gm_GetRangeStatId(entries[i], 1);
					d2_DialogCloseRequested = 1;
					result = 1;
					break;
				}
			} while (++i < 11);
		}
	}
	d2_ClearRadioGroup(list);
	d2_DestroyForm(window);
	return result;
#else
	int grp;
	int r;
	int dlg;
	int types[11];
	int btns[11];
	int i;
	int t;
	int h;
	char* s;
	char* d;
	char c;

	r = 0;
	types[0] = 1;
	types[1] = 2;
	types[2] = 3;
	types[3] = 4;
	types[4] = 5;
	types[5] = 6;
	types[6] = 7;
	types[7] = 11;
	types[8] = 13;
	types[9] = 14;
	types[10] = 15;
	dlg = d2_LoadForm(0, 0, "Menu\\CHOOSEPROFESSION");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	io_AppendText((char*) 0x1afa);
	grp = d2_CreateRadioGroup(0);
	for (i = 0; i < 11; i++) {
		t = types[i];
		h = d2_AddElementToWindow(i % 3 * 96 + 100, (i / 3 + 1) * 80, t + 0x5a1, d2_CurrentWindowId);
		btns[i] = h;
		CONTROL(h).value_05c = 1;
		CONTROL(h).flags_1d0 = 3;
		s = txt_TextTable.txt_TextEntries[494 + t];
		d = (char*) &CONTROL(h).payload.bytes[0x40];
		do {
			c = *s++;
			*d++ = c;
		} while (c != 0);
		CONTROL(h).value_1cc = 0x56;
		d2_AddToRadioGroup(grp, h);
	}
	d2_MouseInputTables.d2_DialogButtonAction = -1;
	while (main_RunFrameLoop((void*) d2_ShowChooseProfessionDialog, flags) != 0) {
		d2_UpdateRadioGroup(grp);
		if (d2_MouseInputTables.d2_DialogButtonAction != -1) {
			for (i = 0; i < 11; i++) {
				if (d2_CurrentElementId == btns[i]) {
					(d2_NewGameSlots.d2_MenuPlayerSetup[3]) = gm_GetRangeStatId(types[i], 1);
					d2_DialogCloseRequested = 1;
					r = 1;
					break;
				}
			}
		}
	}
	d2_ClearRadioGroup(grp);
	d2_DestroyForm(dlg);
	return r;
#endif
}

/* ADDRESS: GOLD 0x0058bb50 */
/* ADDRESS: GOLDDE 0x0058ba70 */
/* ADDRESS: GOLDTL 0x005941e0 */
/* ADDRESS: GOLDDETL 0x00579ca0 */
void d2_RefreshNetLobbyChatLog(void)
{
	char buf[0x160];
	int last;
	int h;
	int n;
	TEXT_LOG_RECORD* e;
	LB_PLAYER_RECORD* p;

	last = -1;
	e = (TEXT_LOG_RECORD*) lb_GetFirstChatRecord();
	d2_SetForm(d2_NetLobbyForm, 5);
	h = WINDOW_LIMIT(d2_CurrentWindowId);
	io_AppendText("$C");
	d2_LobbyChatLineCount = 0;
	while (e != 0) {
		d2_LobbyChatLineCount++;
		p = lb_GetPlayerRecord(e->scene_entry_id);
		if (p != 0 && p->client_id == e->scene_entry_id) {
			n = p->coat_of_arms;
		}
		else {
			n = 9;
		}
		if (e->b != 0) {
			if (((*(LB_PLAYER_RECORD**) (&lobby_Storage.d2_LobbyLocalPlayerEntry)) != 0 &&
				 e->b == (*(LB_PLAYER_RECORD**) (&lobby_Storage.d2_LobbyLocalPlayerEntry))->client_id) ||
				e->scene_entry_id == (*(LB_PLAYER_RECORD**) (&lobby_Storage.d2_LobbyLocalPlayerEntry))->client_id) {
				sprintf(buf, "$%dFF%s (%s): %s$A", n, e->text, txt_TextTable.txt_TextEntries[17038], e->name);
			}
		}
		else {
			sprintf(buf, "$%dFF%s: %s$A", n, e->text, e->name);
		}
		last = io_AppendText(buf);
		e = (TEXT_LOG_RECORD*) lb_GetNextChatRecord();
	}
	if (d2_LobbyChatLineCount > d2_LobbyChatPrevLineCount && last >= 0 && h > WINDOW(d2_CurrentWindowId).height) {
		d2_LobbyChatPrevLineCount = d2_LobbyChatLineCount;
		n = h + 0x18;
		WINDOW_LIMIT(d2_CurrentWindowId) = n;
		WINDOW_SCROLL(d2_CurrentWindowId) = n - WINDOW(d2_CurrentWindowId).height;
		d2_UpdateWindowScroll(d2_CurrentWindowId);
	}
}
