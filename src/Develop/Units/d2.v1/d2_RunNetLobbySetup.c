#include "Develop/DieGildeAddOn/command/command.h"
extern char io_LastKeyScancode;
extern int tp_d2_SelectedControl;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d3/d3_object.h"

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
extern unsigned char d2_NetLobbyPlayerProfile[87];
extern char d2_MenuPlayerSetup[];
extern char lb_SavedPlayerFirstName[];
extern char lb_SavedPlayerLastName[];
extern char txt_TextRecords[][0x50];
extern int lb_NetSessionDifficulty;
extern int lb_NetSessionFlags;
extern int lb_NetSessionMapOrSpeed;
extern char str_empty[];

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x5783a0: addresses read from its body (D18) */
#define ADDR_779C60 ((int) d2_NetLobbyPlayerProfile)
#define ADDR_6A3FF4 ((int) "Network")
#define ADDR_6A1E4C ((int) d2_NetLobbyPlayerProfile + 0x10)
#define ADDR_779C6B ((int) d2_MenuPlayerSetup + 0x2)
#define ADDR_68D714 "misc\\Messagebox_NONE_PERGA"
#define ADDR_102D168 0xfd25c8
#define ADDR_14CBCA0 ((int) &d2_DialogCloseRequested)
#define ADDR_7E240A ((int) d2_MenuPlayerSetup + 0x8)
#define ADDR_100F1DC 0x722064
#define ADDR_7E22C0 ((int) d2_MenuPlayerSetup + 0x2a)
#define ADDR_7E23EA ((int) "Familienname")
#define ADDR_6A1E54 ((int) "Network")
#define ADDR_6A81D8 ((int) "Wappen")
#elif defined(REBREW_GOLD)
#define d2_Controls ((char*) d2_Controls)
#define ADDR_779C60 0x6f5e20
#define ADDR_6A3FF4 "Glauben"
#define ADDR_6A1E4C "Network"
#define ADDR_779C6B 0x6f5e2b
#define ADDR_68D714 "misc\\Messagebox_NONE_PERGA"
#define ADDR_102D168 0x102d168
#define ADDR_14CBCA0 ((int) ch_GridBackupLayerB + 0x21280)
#define ADDR_7E240A ((int) d2_MenuPlayerSetup + 0x2a)
#define ADDR_100F1DC ((int) &d2_DialogButtonAction)
#define ADDR_7E22C0 ((int) io_GameIniPath)
#define ADDR_7E23EA ((int) d2_MenuPlayerSetup + 0xa)
#define ADDR_6A1E54 "Name"
#define ADDR_6A81D8 0x6a81d8
#else
#define ADDR_779C60 ((int) d2_NetLobbyPlayerProfile)
#define ADDR_6A3FF4 "Glauben"
#define ADDR_6A1E4C "Network"
#define ADDR_779C6B ((int) d2_NetLobbyPlayerProfile + 0xb)
#define ADDR_68D714 "misc\\Messagebox_NONE_PERGA"
#define ADDR_102D168 0x102d168
#define ADDR_14CBCA0 ((int) &nt_ClientSocket)
#define ADDR_7E240A ((int) d2_MenuPlayerSetup + 0x2a)
#define ADDR_100F1DC ((int) &d2_DialogButtonAction)
#define ADDR_7E22C0 ((int) io_GameIniPath)
#define ADDR_7E23EA ((int) d2_MenuPlayerSetup + 0xa)
#define ADDR_6A1E54 "Name"
#define ADDR_6A81D8 "%d"
#endif
extern int d2_LobbyPlayerSlotButtons[];
extern int d2_NetLobbyLeaveBtnId;
extern int d2_NetLobbyReadyButtonId;
extern int d2_NetLobbyEditCharBtnId;
extern int d2_NetLobbySelectedPlayerIdx;

extern int lb_NetSessionStartYear;
/* ADDRESS: GOLDTL 0x005926f0 */
/* ADDRESS: GOLDDETL 0x005783a0 */
/* ADDRESS: GOLDDE 0x00589f10 */
int d2_RunNetLobbySetup(void)
{
	int flag;
	char v11[0x100];
	char profileText[0x100];
	char inputText[0x48];
	int ret = 0;
	int n;
	void* h;
	int d;

	d2_ResetTextLog();
	n = 0x57;
	/* Reviewed original fixed-EBX fill core, native 00592719..00592731;
	 * the destination immediate and homed count also match native. */
#ifdef NOASM
	{
		char* fill_dst_ = (char*) (ADDR_779C60);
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
		h = d2_LoadForm(0, 0, (char*) ADDR_68D714);
		d2_CenterDialogWindows(h);
		io_AppendText((char*) (0x87));
		(*(int*) ADDR_100F1DC) = -1;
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
		(char*) ADDR_6A1E4C,
		(char*) ADDR_6A1E54,
		"Vorname",
		(char*) ((char*) d2_NetLobbyPlayerProfile + 0x12),
		0x20,
		(char*) ADDR_7E22C0
	);
	GetPrivateProfileStringA(
		(char*) ADDR_6A1E4C,
		"Familienname",
		"Nachname",
		(char*) ((char*) d2_NetLobbyPlayerProfile + 0x22),
		0x20,
		(char*) ADDR_7E22C0
	);
	*(int*) ((char*) d2_NetLobbyPlayerProfile + 0xc) =
		GetPrivateProfileIntA((char*) ADDR_6A1E4C, "Wappen", 0, (char*) ADDR_7E22C0);
	*(unsigned char*) ((char*) d2_NetLobbyPlayerProfile + 0x10) =
		GetPrivateProfileIntA((char*) ADDR_6A1E4C, "Geschlecht", 0, (char*) ADDR_7E22C0);
	*(unsigned char*) ((char*) d2_NetLobbyPlayerProfile + 0x11) =
		GetPrivateProfileIntA((char*) ADDR_6A1E4C, (char*) ADDR_6A3FF4, 0, (char*) ADDR_7E22C0);
	*(unsigned char*) ADDR_779C6B = GetPrivateProfileIntA((char*) ADDR_6A1E4C, "Beruf", 0, (char*) ADDR_7E22C0);
	d = gm_MapEntityStatRange(*(unsigned char*) ADDR_779C6B);
	*(unsigned char*) ADDR_779C6B = gm_GetRangeStatId(d, 1);

	*(unsigned char*) ((char*) d2_MenuPlayerSetup + 0x2) = 0x10;
	*(unsigned char*) ((char*) d2_NetLobbyPlayerProfile + 0xa) = 0x10;
	*(unsigned char*) ((char*) d2_NetLobbyPlayerProfile + 0x37) = 0x46;
	*(unsigned char*) ((char*) d2_NetLobbyPlayerProfile + 0x39) = 0x46;
	*(unsigned char*) ((char*) d2_NetLobbyPlayerProfile + 0x36) = 0x5a;
	*(int*) ((char*) d2_NetLobbyPlayerProfile + 0x32) = -1;
	*(unsigned char*) ((char*) d2_NetLobbyPlayerProfile + 0x38) = 0x78;
	*(unsigned char*) ((char*) d2_NetLobbyPlayerProfile + 0x3a) = 0x5a;
	if (*(int*) 0x9baadc == 0x7f) {
		*(unsigned char*) ADDR_779C6B = *(unsigned char*) &lb_NetSessionFlags;
		*(unsigned char*) ((char*) d2_NetLobbyPlayerProfile + 0x10) = *(unsigned char*) &lb_NetSessionDifficulty;
		*(int*) ((char*) d2_NetLobbyPlayerProfile + 0xc) = lb_NetSessionStartYear - 0x59a;
		*(unsigned char*) ((char*) d2_NetLobbyPlayerProfile + 0x11) = *(unsigned char*) &lb_NetSessionMapOrSpeed;
		strcpy((char*) ((char*) d2_NetLobbyPlayerProfile + 0x12), (char*) lb_SavedPlayerFirstName);
		strcpy((char*) ((char*) d2_NetLobbyPlayerProfile + 0x22), (char*) lb_SavedPlayerLastName);
	}

	d = cm_SendSyncStamp0x5f((void*) ADDR_779C60);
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
		h = d2_LoadForm(0, 0, (char*) ADDR_68D714);
		d2_CenterDialogWindows(h);
		io_AppendText((char*) (0x87));
		(*(int*) ADDR_100F1DC) = -1;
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
	*(int*) ((char*) d2_Controls + (int) h * 0x2f4 + 0x18) = 0x26c;
	*(int*) ((char*) ADDR_102D168 + *(int*) ((char*) d2_Controls + (int) h * 0x2f4 + 0x88) * 0x220) |= 0x200;
	*(int*) ((char*) ((char*) txt_TextRecords + 0x35250) +
			 *(int*) ((char*) d2_Controls + (int) h * 0x2f4 + 0x88) * 0x220) = 0x26c;
	*(int*) ((char*) ((char*) txt_TextRecords + 0x3539c) +
			 *(int*) ((char*) d2_Controls + (int) h * 0x2f4 + 0x88) * 0x220) = 0x26c;
	(*(int*) ADDR_100F1DC) = -1;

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

		if (*(int*) ADDR_14CBCA0 == -1) {
			ret = -1;
			d2_DialogCloseRequested = 1;
			goto next;
		}
		if (gm_AreAllMultiplayerReady()) {
			d2_DialogCloseRequested = 1;
			goto next;
		}
		if ((*(int*) ADDR_100F1DC) != -1) {
			int key = d2_CurrentElementId;
			if (key == d2_NetLobbyLeaveBtnId) {
				d = lb_RequestLeaveLobby();
				while (cm_GetCommandStatus(d) == 0) {
					cm_StepCommandQueue();
				}
				d2_DialogCloseRequested = 1;
				ret = -1;
				goto next;
			}
			if (key == d2_NetLobbyReadyButtonId) {
				d = lb_RequestToggleReady(*(int*) (d2_LobbyLocalPlayerEntry + 4) == 0);
				while (cm_GetCommandStatus(d) == 0) {
					cm_StepCommandQueue();
				}
				*(int*) ((char*) d2_Controls + d2_NetLobbyReadyButtonId * 0x2f4 + 0x38) =
					*(int*) (d2_LobbyLocalPlayerEntry + 4);
				if (gm_AreAllMultiplayerReady()) {
					d2_DialogCloseRequested = 1;
				}
			}
			else if (key == d2_NetLobbyEditCharBtnId) {
				if (*(int*) (d2_LobbyLocalPlayerEntry + 4) != 0) {
					d = lb_RequestToggleReady(0);
					while (cm_GetCommandStatus(d) == 0) {
						cm_StepCommandQueue();
					}
					*(int*) ((char*) d2_Controls + d2_NetLobbyReadyButtonId * 0x2f4 + 0x38) =
						*(int*) (d2_LobbyLocalPlayerEntry + 4);
				}
				if (*(int*) (d2_LobbyLocalPlayerEntry + 4) == 0 && d2_RunPlayerEditorDialog(0x24087, 1)) {
					strcpy((char*) ((char*) d2_NetLobbyPlayerProfile + 0x12), (char*) ADDR_7E23EA);
					strcpy((char*) ((char*) d2_NetLobbyPlayerProfile + 0x22), (char*) ADDR_7E240A);
					*(unsigned char*) ((char*) d2_NetLobbyPlayerProfile + 0x10) =
						*(unsigned char*) ((char*) d2_MenuPlayerSetup + 0x8);
					*(int*) ((char*) d2_NetLobbyPlayerProfile + 0xc) =
						*(int*) ((char*) d2_MenuPlayerSetup + 0x4) - 0x59a;
					*(unsigned char*) ((char*) d2_NetLobbyPlayerProfile + 0x11) =
						*(unsigned char*) ((char*) d2_MenuPlayerSetup + 0x9);
					d = cm_SendUpdateSceneEntry((void*) ADDR_779C60);
					while (cm_GetCommandStatus(d) == 0) {
						cm_StepCommandQueue();
					}
					if (d2_ChooseProfession(0x24087)) {
						*(unsigned char*) ADDR_779C6B = *(unsigned char*) ((char*) d2_MenuPlayerSetup + 0x3);
						d = cm_SendUpdateSceneEntry((void*) ADDR_779C60);
						while (cm_GetCommandStatus(d) == 0) {
							cm_StepCommandQueue();
						}
					}
				}
			}
			else {
				int i;
				int sel = d2_NetLobbySelectedPlayerIdx;
				for (i = 0; i < *lb_LobbyPlayerList; i++) {
					if (i != sel && key == d2_LobbyPlayerSlotButtons[i]) {
						break;
					}
				}
				if (*lb_LobbyPlayerList > i) {
					int id = d2_LobbyPlayerSlotButtons[i];
					*(int*) ((char*) d2_Controls + id * 0x2f4 + 0x38) =
						(*(int*) ((char*) d2_Controls + id * 0x2f4 + 0x38) == 0);
					if (*(int*) ((char*) d2_Controls + id * 0x2f4 + 0x38) != 0) {
						d2_NetLobbySelectedPlayerId = lb_LobbyPlayerList[i + 1];
					}
					else {
						d2_NetLobbySelectedPlayerId = -1;
					}
					if (i >= 0) {
						int k;
						for (k = 0; k < *lb_LobbyPlayerList; k++) {
							if (k != i) {
								*(int*) ((char*) d2_Controls + d2_LobbyPlayerSlotButtons[k] * 0x2f4 + 0x38) = 0;
							}
						}
					}
				}
			}
		}
	next:
		(*(int*) ADDR_100F1DC) = -1;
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
	*(unsigned char*) ((char*) d2_MenuPlayerSetup + 0x2) = 0x12;
	*(unsigned char*) ((char*) d2_MenuPlayerSetup + 0x3) = *(unsigned char*) (d2_LobbyLocalPlayerEntry + 0xb);
	*(unsigned char*) ((char*) d2_MenuPlayerSetup + 0x8) = *(unsigned char*) (d2_LobbyLocalPlayerEntry + 0x10);
	*(unsigned char*) ((char*) d2_MenuPlayerSetup + 0x9) = *(unsigned char*) (d2_LobbyLocalPlayerEntry + 0x11);
	*(int*) ((char*) d2_MenuPlayerSetup + 0x4) = *(int*) (d2_LobbyLocalPlayerEntry + 0xc);
	strcpy((char*) ADDR_7E240A, (d2_LobbyLocalPlayerEntry + 0x22));
	strcpy((char*) ADDR_7E23EA, (d2_LobbyLocalPlayerEntry + 0x12));
	WritePrivateProfileStringA((char*) ADDR_6A1E4C, (char*) ADDR_6A1E54, (char*) ADDR_7E23EA, (char*) ADDR_7E22C0);
	WritePrivateProfileStringA((char*) ADDR_6A1E4C, "Familienname", (char*) ADDR_7E240A, (char*) ADDR_7E22C0);
	sprintf(profileText, (char*) ADDR_6A81D8, *(int*) ((char*) d2_MenuPlayerSetup + 0x4));
	WritePrivateProfileStringA((char*) ADDR_6A1E4C, "Wappen", profileText, (char*) ADDR_7E22C0);
	sprintf(profileText, (char*) ADDR_6A81D8, *(int*) ((char*) d2_MenuPlayerSetup + 0x8) & 0xff);
	WritePrivateProfileStringA((char*) ADDR_6A1E4C, "Geschlecht", profileText, (char*) ADDR_7E22C0);
	sprintf(profileText, (char*) ADDR_6A81D8, *(int*) ((char*) d2_MenuPlayerSetup + 0x8) >> 8 & 0xff);
	WritePrivateProfileStringA((char*) ADDR_6A1E4C, (char*) ADDR_6A3FF4, profileText, (char*) ADDR_7E22C0);
	sprintf(profileText, (char*) ADDR_6A81D8, *(unsigned char*) ((char*) d2_MenuPlayerSetup + 0x3));
	WritePrivateProfileStringA((char*) ADDR_6A1E4C, "Beruf", profileText, (char*) ADDR_7E22C0);
	d2_ClearBackdropResource();
	return ret;
}
