#include "Develop/DieGildeAddOn/command/command.h"
extern char io_LastKeyScancode;
extern int tp_d2_SelectedControl;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/net/nt_connection.h"

#include <string.h>
#include <windows.h>

/* Globals referenced by the lobby setup.  The 0x779c60 status block and the
 * 0x7e23e2 INI image have no managed data rows yet, so they are addressed
 * directly; the pointer globals are declared with their evidenced types. */
extern unsigned* lb_LobbyPlayerList;
extern int d2_NetLobbySelectedPlayerId;
extern char* d2_LobbyLocalPlayerEntry;
extern void* d2_NetLobbyForm;

extern void* d2_LoadForm(int, int, char*);
extern void d2_CenterDialogWindows(void*);
int io_AppendText(char*, ...);
extern int d2_GetControlValue(void*);
extern int d2_GetWindowListItem(void*, int, int);
extern int d2_SetForm(void*, int);
extern void d2_SetBackdropResource(int);
extern int d2_ClearBackdropResource(void);
extern int d2_ResetTextLog(void);
extern void* lb_GetPlayerList(void);
extern int d3_GetLocalSceneEntry(void);
extern int cm_RequestClearSceneEntries(void);
extern int lb_RequestLeaveLobby(void);
extern int cm_SendSyncStamp0x5f(void*);
extern int cm_SendUpdateSceneEntry(void*);
extern int gm_GetRangeStatId(int, int);
extern void io_FormatTextBuffer(char*, int, ...);
extern int d2_ShowModalMessageBox(char*, int);
extern int cm_StepCommandQueue(void);
extern int main_RunFrameLoop(void*, int);
extern int d2_InitNetLobbyScrollbar(void);
extern int d3_FlushLoadAndPreloadQueue(void);
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
extern unsigned char d2_NetLobbyPlayerProfile[87];
extern char str_empty[];

#if defined(REBREW_GOLD)
#define d2_Controls ((char*) d2_Controls)
#endif
extern int d2_LobbyPlayerSlotButtons[];
extern int d2_NetLobbyLeaveBtnId;
extern int d2_NetLobbyReadyButtonId;
extern int d2_NetLobbyEditCharBtnId;
extern int d2_NetLobbySelectedPlayerIdx;
extern unsigned char d2_NetLobbyPlayerProfile[87];
extern char d2_MenuPlayerSetup[];
/* The unnamed list fields carry their GOLDTL address; the other editions map them to their own. */
#if defined(REBREW_GOLDDETL)
#define g_102d150 g_fd25b0
#define g_102d168 g_fd25c8
#define g_102d29c g_fd26fc
#elif defined(REBREW_GOLD)
#define g_102d150 g_fa6030
#define g_102d168 g_fa6048
#define g_102d29c g_fa617c
#endif
extern char g_102d150[];
extern char g_102d168[];
extern char g_102d29c[];
extern struct netslot nt_PublishedSessionSlot; /* slot_state at +0x6c */
extern int lb_NetSessionFlags;
extern int lb_NetSessionDifficulty;
extern int lb_NetSessionMapOrSpeed;
extern int lb_NetSessionStartYear;
extern char lb_SavedPlayerFirstName[16];
extern char lb_SavedPlayerLastName[16];

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
void d2_ShowPlayerSelectionForm(void);
void d2_ShowScenePlayerList(void);
void d2_ShowSceneSelectionInfo(void);
int d2_ShowChooseProfessionDialog(int a1);
int d2_NoOp(void);
#define d2_InitNetLobbyButtons d2_ShowPlayerSelectionForm
#define d2_DrawNetLobbyPlayerInfo d2_ShowSceneSelectionInfo
#define d2_PopulateNetLobbyPlayerList d2_ShowScenePlayerList
#define d2_ChooseProfession d2_ShowChooseProfessionDialog
#define d2_ClearBackdropResource d2_NoOp
#endif

/* ADDRESS: GOLDTL 0x005926f0 */
/* ADDRESS: GOLDDETL 0x005783a0 */
/* ADDRESS: GOLDDE 0x00589f10 */
int d2_RunNetLobbySetup(void)
{
	char v11[0x100];
	char profileText[0x100];
	char inputText[0x48];
	int ret = 0;
	int n;
	int flag;
	void* h;
	int d;

	d2_ResetTextLog();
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
	/* Block fill: zero (or, for the value variant, fill with the low byte of
	 * eax) the ebx bytes at edi: bytewise up to a 4-byte boundary, then
	 * dwords, then the tail. Inputs: edi destination, ebx byte count. Clobbers
	 * eax, ebx, ecx and edi; the compiler saves the ebx and edi it sees used.
	 * Asm because the original likely used an inline asm fill macro, and no
	 * MSVC 6 memset spelling emits this sequence (docs/handwritten-asm.md). */
	/* clang-format off */
	__asm {
		mov edi, offset d2_NetLobbyPlayerProfile ; edi = destination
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
	lb_LobbyPlayerList = (unsigned*) 0;
	d2_NetLobbySelectedPlayerId = -1;
	tp_d3_SceneState = d3_GetSceneState();
	if (tp_d3_SceneState == 0) {
		h = d2_LoadForm(0, 0, "misc\\Messagebox_NONE_PERGA");
		d2_CenterDialogWindows(h);
		io_AppendText((char*) (0x87));
		d2_DialogButtonAction = -1;
		do {
			if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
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
		(char*) d2_NetLobbyPlayerProfile + 0x12,
		0x20,
		io_GameIniPath
	);
	GetPrivateProfileStringA(
		"Network",
		"Familienname",
		"Nachname",
		(char*) d2_NetLobbyPlayerProfile + 0x22,
		0x20,
		io_GameIniPath
	);
	*(int*) (d2_NetLobbyPlayerProfile + 0xc) = GetPrivateProfileIntA("Network", "Wappen", 0, io_GameIniPath);
	d2_NetLobbyPlayerProfile[0x10] = GetPrivateProfileIntA("Network", "Geschlecht", 0, io_GameIniPath);
	d2_NetLobbyPlayerProfile[0x11] = GetPrivateProfileIntA("Network", "Glauben", 0, io_GameIniPath);
	d2_NetLobbyPlayerProfile[0xb] = GetPrivateProfileIntA("Network", "Beruf", 0, io_GameIniPath);
	d = gm_MapEntityStatRange(d2_NetLobbyPlayerProfile[0xb]);
	d2_NetLobbyPlayerProfile[0xb] = gm_GetRangeStatId(d, 1);

	d2_MenuPlayerSetup[2] = 0x10;
	d2_NetLobbyPlayerProfile[0xa] = 0x10;
	*(int*) (d2_NetLobbyPlayerProfile + 0x32) = -1;
	d2_NetLobbyPlayerProfile[0x36] = 0x5a;
	d2_NetLobbyPlayerProfile[0x37] = 0x46;
	d2_NetLobbyPlayerProfile[0x38] = 0x78;
	d2_NetLobbyPlayerProfile[0x39] = 0x46;
	d2_NetLobbyPlayerProfile[0x3a] = 0x5a;
	if (*(int*) ((char*) &nt_PublishedSessionSlot + 0x6c) == 0x7f) {
		d2_NetLobbyPlayerProfile[0xb] = lb_NetSessionFlags;
		d2_NetLobbyPlayerProfile[0x10] = lb_NetSessionDifficulty;
		d2_NetLobbyPlayerProfile[0x11] = lb_NetSessionMapOrSpeed;
		*(int*) (d2_NetLobbyPlayerProfile + 0xc) = lb_NetSessionStartYear - 0x59a;
		strcpy((char*) d2_NetLobbyPlayerProfile + 0x12, lb_SavedPlayerFirstName);
		strcpy((char*) d2_NetLobbyPlayerProfile + 0x22, lb_SavedPlayerLastName);
	}

	d = cm_SendSyncStamp0x5f(d2_NetLobbyPlayerProfile);
	if (d == -1) {
		return -1;
	}
	while (cm_GetCommandStatus(d) == 0) {
		cm_StepCommandQueue();
	}
	if (cm_GetCommandStatus(d) == 2) {
		io_FormatTextBuffer(v11, 0x88);
		d2_ShowModalMessageBox(v11, 0x100);
		return -1;
	}
	d = cm_RequestClearSceneEntries();
	if (d == -1) {
		return -1;
	}
	while (cm_GetCommandStatus(d) == 0) {
		cm_StepCommandQueue();
	}
	d2_SetBackdropResource(0x7d6);
	d2_LobbyLocalPlayerEntry = (char*) d3_GetLocalSceneEntry();
	if (d2_LobbyLocalPlayerEntry == 0) {
		h = d2_LoadForm(0, 0, "misc\\Messagebox_NONE_PERGA");
		d2_CenterDialogWindows(h);
		io_AppendText((char*) (0x87));
		d2_DialogButtonAction = -1;
		do {
			if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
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
	h = (void*) d2_GetWindowListItem(d2_NetLobbyForm, 0, 0);
	d2_SetBildArgument(h, 0x40);
	flag = 0;
	d2_SetElementValue((int) h, str_empty);
	((D2_GUI_CONTROL*) d2_Controls)[(int) h].width = 0x26c;
	*(int*) (g_102d168 + ((D2_GUI_CONTROL*) d2_Controls)[(int) h].value_088 * 0x160) |= 0x200;
	*(int*) (g_102d150 + ((D2_GUI_CONTROL*) d2_Controls)[(int) h].value_088 * 0x160) = 0x26c;
	*(int*) (g_102d29c + ((D2_GUI_CONTROL*) d2_Controls)[(int) h].value_088 * 0x160) = 0x26c;
	d2_DialogButtonAction = -1;

	do {
		if (flag == 0) {
			if (tp_d2_SelectedControl != 0) {
				flag = 1;
			}
			else if (io_LastKeyScancode == 0x1c) {
				d2_SelectControl(h);
				flag = 1;
			}
		}
		else {
			if (tp_d2_SelectedControl == 0 || io_LastKeyScancode == 0x1c) {
				flag = 0;
				strcpy(inputText, (char*) d2_GetControlValue(h));
				d2_SetElementValue((int) h, str_empty);
				if (strlen(inputText) != 0) {
					if (d2_NetLobbySelectedPlayerId != -1) {
						cm_SendChatMessage(d2_NetLobbySelectedPlayerId, inputText);
					}
					else {
						cm_SendChatMessage(0, inputText);
					}
				}
			}
		}

		if (nt_ClientSocket == -1) {
			ret = -1;
			d2_DialogCloseRequested = 1;
			goto next;
		}
		if (gm_AreAllMultiplayerReady()) {
			d2_DialogCloseRequested = 1;
			goto next;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == d2_NetLobbyLeaveBtnId) {
				d = lb_RequestLeaveLobby();
				while (cm_GetCommandStatus(d) == 0) {
					cm_StepCommandQueue();
				}
				d2_DialogCloseRequested = 1;
				ret = -1;
				goto next;
			}
			if (d2_CurrentElementId == d2_NetLobbyReadyButtonId) {
				d = lb_RequestToggleReady(*(int*) (d2_LobbyLocalPlayerEntry + 4) == 0);
				while (cm_GetCommandStatus(d) == 0) {
					cm_StepCommandQueue();
				}
				((D2_GUI_CONTROL*) d2_Controls)[d2_NetLobbyReadyButtonId].value_038 =
					*(int*) (d2_LobbyLocalPlayerEntry + 4);
				if (gm_AreAllMultiplayerReady()) {
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == d2_NetLobbyEditCharBtnId) {
				if (*(int*) (d2_LobbyLocalPlayerEntry + 4) != 0) {
					d = lb_RequestToggleReady(0);
					while (cm_GetCommandStatus(d) == 0) {
						cm_StepCommandQueue();
					}
					((D2_GUI_CONTROL*) d2_Controls)[d2_NetLobbyReadyButtonId].value_038 =
						*(int*) (d2_LobbyLocalPlayerEntry + 4);
				}
				if (*(int*) (d2_LobbyLocalPlayerEntry + 4) == 0 && d2_RunPlayerEditorDialog(0x24087, 1)) {
					strcpy((char*) d2_NetLobbyPlayerProfile + 0x12, d2_MenuPlayerSetup + 0xa);
					strcpy((char*) d2_NetLobbyPlayerProfile + 0x22, d2_MenuPlayerSetup + 0x2a);
					*(int*) (d2_NetLobbyPlayerProfile + 0xc) = *(int*) (d2_MenuPlayerSetup + 4) - 0x59a;
					d2_NetLobbyPlayerProfile[0x10] = d2_MenuPlayerSetup[8];
					d2_NetLobbyPlayerProfile[0x11] = d2_MenuPlayerSetup[9];
					d = cm_SendUpdateSceneEntry(d2_NetLobbyPlayerProfile);
					while (cm_GetCommandStatus(d) == 0) {
						cm_StepCommandQueue();
					}
					if (d2_ChooseProfession(0x24087)) {
						d2_NetLobbyPlayerProfile[0xb] = d2_MenuPlayerSetup[3];
						d = cm_SendUpdateSceneEntry(d2_NetLobbyPlayerProfile);
						while (cm_GetCommandStatus(d) == 0) {
							cm_StepCommandQueue();
						}
					}
				}
			}
			else {
				int i;
				int sel;
				for (i = 0; i < *lb_LobbyPlayerList; i++) {
					if (i != d2_NetLobbySelectedPlayerIdx && d2_CurrentElementId == d2_LobbyPlayerSlotButtons[i]) {
						((D2_GUI_CONTROL*) d2_Controls)[d2_LobbyPlayerSlotButtons[i]].value_038 =
							(((D2_GUI_CONTROL*) d2_Controls)[d2_LobbyPlayerSlotButtons[i]].value_038 == 0);
						sel = i;
						if (((D2_GUI_CONTROL*) d2_Controls)[d2_LobbyPlayerSlotButtons[i]].value_038 != 0) {
							d2_NetLobbySelectedPlayerId = lb_LobbyPlayerList[i + 1];
						}
						else {
							d2_NetLobbySelectedPlayerId = -1;
						}
						if (sel >= 0) {
							for (i = 0; i < *lb_LobbyPlayerList; i++) {
								if (sel != i) {
									((D2_GUI_CONTROL*) d2_Controls)[d2_LobbyPlayerSlotButtons[i]].value_038 = 0;
								}
							}
						}
						break;
					}
				}
			}
		}
	next:
		d2_DialogButtonAction = -1;
		if (tp_d3_SceneState[1] != 0) {
			if (gm_AreAllMultiplayerReady()) {
				d2_DialogCloseRequested = 1;
			}
			else {
				d = cm_RequestClearSceneEntries();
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
	d2_MenuPlayerSetup[2] = 0x12;
	d2_MenuPlayerSetup[3] = d2_LobbyLocalPlayerEntry[0xb];
	d2_MenuPlayerSetup[8] = d2_LobbyLocalPlayerEntry[0x10];
	d2_MenuPlayerSetup[9] = d2_LobbyLocalPlayerEntry[0x11];
	*(int*) (d2_MenuPlayerSetup + 4) = *(int*) (d2_LobbyLocalPlayerEntry + 0xc);
	strcpy(d2_MenuPlayerSetup + 0x2a, d2_LobbyLocalPlayerEntry + 0x22);
	strcpy(d2_MenuPlayerSetup + 0xa, d2_LobbyLocalPlayerEntry + 0x12);
	WritePrivateProfileStringA("Network", "Name", d2_MenuPlayerSetup + 0xa, io_GameIniPath);
	WritePrivateProfileStringA("Network", "Familienname", d2_MenuPlayerSetup + 0x2a, io_GameIniPath);
	sprintf(profileText, "%d", *(int*) (d2_MenuPlayerSetup + 4));
	WritePrivateProfileStringA("Network", "Wappen", profileText, io_GameIniPath);
	sprintf(profileText, "%d", *(int*) (d2_MenuPlayerSetup + 8) & 0xff);
	WritePrivateProfileStringA("Network", "Geschlecht", profileText, io_GameIniPath);
	sprintf(profileText, "%d", *(unsigned char*) (d2_MenuPlayerSetup + 9));
	WritePrivateProfileStringA("Network", "Glauben", profileText, io_GameIniPath);
	sprintf(profileText, "%d", *(unsigned char*) (d2_MenuPlayerSetup + 3));
	WritePrivateProfileStringA("Network", "Beruf", profileText, io_GameIniPath);
	d2_ClearBackdropResource();
	return ret;
}
