#include <windows.h>
#include <string.h>
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int io_RightButtonReleased;

/* Globals referenced by the lobby setup.  The 0x779c60 status block and the
 * 0x7e23e2 INI image have no managed data rows yet, so they are addressed
 * directly; the pointer globals are declared with their evidenced types. */
extern unsigned* lb_LobbyPlayerList;
extern int g_779c40;
extern char* d2_LobbyLocalPlayerEntry;
extern int* tp_d3_SceneState;
extern void* d2_NetLobbyForm;

extern void* __cdecl d2_LoadForm(int, int, char*);
extern void __cdecl d2_CenterDialogWindows(void*);
int __cdecl io_AppendText(char*, ...);
extern int __cdecl d2_DestroyForm(void*);
extern int __cdecl d2_GetControlValue(void*);
extern int __cdecl d2_GetWindowListItem(void*, int, int);
extern int __cdecl d2_CreateGuiWindow(void*, char*);
extern int __cdecl d2_SetForm(void*, int);
extern int __cdecl d2_SetBackdropResource(int);
extern int __cdecl d2_ClearBackdropResource(void);
extern int __cdecl d2_ResetTextLog(void);
extern int __cdecl gm_AreAllMultiplayerReady(void);
extern void* __cdecl lb_GetPlayerList(void);
extern int __cdecl d3_GetLocalSceneEntry(void);
extern void* __cdecl d3_GetSceneState(void);
extern int __cdecl cm_RequestClearSceneEntries(void);
extern int __cdecl lb_RequestToggleReady(int);
extern int __cdecl lb_RequestLeaveLobby(void);
extern int __cdecl cm_SendChatMessage(int, char*);
extern int __cdecl cm_SendSyncStamp0x5f(void*);
extern int __cdecl cm_SendUpdateSceneEntry(void*);
extern int __cdecl cm_GetCommandStatus(int);
extern int __cdecl gm_GetRangeStatId(int, int);
extern int __cdecl gm_MapEntityStatRange(int);
extern int __cdecl io_FormatTextBuffer(char*, int);
extern int __cdecl d2_ShowModalMessageBox(char*, int);
extern int __cdecl cm_StepCommandQueue(void);
extern int __cdecl main_RunFrameLoop(void*, int);
extern void __cdecl d2_InitNetLobbyButtons(void);
extern int __cdecl d2_InitNetLobbyScrollbar(void);
extern void __cdecl d2_DrawCityCoatOfArms(void);
extern void __cdecl d2_DrawNetLobbyPlayerInfo(void);
extern int __cdecl d3_FlushLoadAndPreloadQueue(void);
#include "Develop/Units/d2.v1/d2_gui.h"
extern int __cdecl d2_RunPlayerEditorDialog(int, int);
extern int __cdecl d2_ChooseProfession(int);
extern void __cdecl d2_RefreshNetLobbyChatLog(void);
extern int d2_CurrentElementId;
extern char io_LastKeyScancode;
extern char str_empty[];
extern int tp_d2_SelectedControl;

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x5783a0: addresses read from its body (D18) */
#define ADDR_779C60 0x721fe0
#define ADDR_6A3FF4 0x64c398
#define ADDR_6A1E4C 0x721ff0
#define ADDR_779C6B 0x78a762
#define ADDR_68D714 0x637d08
#define ADDR_102D168 0xfd25c8
#define ADDR_14CBCA0 0x71d770
#define ADDR_7E240A 0x78a768
#define ADDR_100F1DC 0x722064
#define ADDR_7E22C0 0x78a78a
#define ADDR_7E23EA 0x64c388
#define ADDR_6A1E54 0x64c398
#define ADDR_6A81D8 0x64e394
#elif defined(REBREW_GOLD)
#define d2_Controls ((char*) g_00f8f080)
#define ADDR_779C60 0x6f5e20
#define ADDR_6A3FF4 0x6250e0
#define ADDR_6A1E4C 0x623110
#define ADDR_779C6B 0x6f5e2b
#define ADDR_68D714 0x68d714
#define ADDR_102D168 0x102d168
#define ADDR_14CBCA0 0x14cbca0
#define ADDR_7E240A 0x75e5ca
#define ADDR_100F1DC 0x100f1dc
#define ADDR_7E22C0 0x75e480
#define ADDR_7E23EA 0x75e5aa
#define ADDR_6A1E54 0x623118
#define ADDR_6A81D8 0x6a81d8
#else
#define ADDR_779C60 0x779c60
#define ADDR_6A3FF4 0x6a3ff4
#define ADDR_6A1E4C 0x6a1e4c
#define ADDR_779C6B 0x779c6b
#define ADDR_68D714 0x68d714
#define ADDR_102D168 0x102d168
#define ADDR_14CBCA0 0x14cbca0
#define ADDR_7E240A 0x7e240a
#define ADDR_100F1DC 0x100f1dc
#define ADDR_7E22C0 0x7e22c0
#define ADDR_7E23EA 0x7e23ea
#define ADDR_6A1E54 0x6a1e54
#define ADDR_6A81D8 0x6a81d8
#endif
/* ADDRESS: GOLDTL 0x005926f0 */
/* ADDRESS: GOLDDE 0x005783a0 */
int __cdecl d2_RunNetLobbySetup(void)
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
	__asm {
		mov edi, ADDR_779C60
		mov ebx, n
		xor eax, eax
		lea ecx, [edi+edi*2]
		and ecx, 3
		sub ebx, ecx
		jle short L_fill
		rep stosb
		mov ecx, ebx
		and ebx, 3
		shr ecx, 2
		rep stosd
	L_fill:
		add ecx, ebx
		rep stosb
	}
	lb_LobbyPlayerList = (unsigned*)0;
	g_779c40 = -1;
	tp_d3_SceneState = d3_GetSceneState();
	if (tp_d3_SceneState == 0) {
		h = d2_LoadForm(0, 0, (char*)ADDR_68D714);
		d2_CenterDialogWindows(h);
		io_AppendText((char*) (0x87));
		(*(int*)ADDR_100F1DC) = -1;
		do {
			if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
				d2_DialogCloseRequested = 1;
				d2_DestroyForm(h);
				return 0;
			}
		} while (main_RunFrameLoop((void*)d2_RunNetLobbySetup, 0x24087) != 0);
		d2_DestroyForm(h);
		return 0;
	}

	GetPrivateProfileStringA((char*)ADDR_6A1E4C, (char*)ADDR_6A1E54, (char*)0x6a401c, (char*)0x779c72, 0x20, (char*)ADDR_7E22C0);
	GetPrivateProfileStringA((char*)ADDR_6A1E4C, (char*)0x6a1e3c, (char*)0x6a4010, (char*)0x779c82, 0x20, (char*)ADDR_7E22C0);
	*(int*)0x779c6c = GetPrivateProfileIntA((char*)ADDR_6A1E4C, (char*)0x6a4008, 0, (char*)ADDR_7E22C0);
	*(unsigned char*)0x779c70 = GetPrivateProfileIntA((char*)ADDR_6A1E4C, (char*)0x6a3ffc, 0, (char*)ADDR_7E22C0);
	*(unsigned char*)0x779c71 = GetPrivateProfileIntA((char*)ADDR_6A1E4C, (char*)ADDR_6A3FF4, 0, (char*)ADDR_7E22C0);
	*(unsigned char*)ADDR_779C6B = GetPrivateProfileIntA((char*)ADDR_6A1E4C, (char*)0x6a9bb0, 0, (char*)ADDR_7E22C0);
	d = gm_MapEntityStatRange(*(unsigned char*)ADDR_779C6B);
	*(unsigned char*)ADDR_779C6B = gm_GetRangeStatId(d, 1);

	*(unsigned char*)0x7e23e2 = 0x10;
	*(unsigned char*)0x779c6a = 0x10;
	*(unsigned char*)0x779c97 = 0x46;
	*(unsigned char*)0x779c99 = 0x46;
	*(int*)0x779c92 = -1;
	*(unsigned char*)0x779c96 = 0x5a;
	*(unsigned char*)0x779c98 = 0x78;
	*(unsigned char*)0x779c9a = 0x5a;
	if (*(int*)0x9baadc == 0x7f) {
		*(unsigned char*)ADDR_779C6B = *(unsigned char*)0x9badc0;
		*(unsigned char*)0x779c70 = *(unsigned char*)0x9badc4;
		*(unsigned char*)0x779c71 = *(unsigned char*)0x9badc8;
		*(int*)0x779c6c = *(int*)0x9badcc - 0x59a;
		strcpy((char*)0x779c72, (char*)0x9bada0);
		strcpy((char*)0x779c82, (char*)0x9badb0);
	}

	d = cm_SendSyncStamp0x5f((void*)ADDR_779C60);
	if (d == -1)
		return -1;
	while (cm_GetCommandStatus(d) == 0)
		cm_StepCommandQueue();
	if (cm_GetCommandStatus(d) == 2) {
		io_FormatTextBuffer(v11, 0x88);
		d2_ShowModalMessageBox(v11, 0x100);
		return -1;
	}
	d = cm_RequestClearSceneEntries();
	if (d == -1)
		return -1;
	while (cm_GetCommandStatus(d) == 0)
		cm_StepCommandQueue();
	d2_SetBackdropResource(0x7d6);
	d2_LobbyLocalPlayerEntry = (char*)d3_GetLocalSceneEntry();
	if (d2_LobbyLocalPlayerEntry == 0) {
		h = d2_LoadForm(0, 0, (char*)ADDR_68D714);
		d2_CenterDialogWindows(h);
		io_AppendText((char*) (0x87));
		(*(int*)ADDR_100F1DC) = -1;
		do {
			if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
				d2_DialogCloseRequested = 1;
				d2_DestroyForm(h);
				return 0;
			}
		} while (main_RunFrameLoop((void*)d2_RunNetLobbySetup, 0x24087) != 0);
		d2_DestroyForm(h);
		return 0;
	}

	d2_NetLobbyForm = d2_LoadForm(0x3c, 0, (char*)0x6a9ba0);
	d2_CenterDialogWindows(d2_NetLobbyForm);
	d2_InitNetLobbyScrollbar();
	d2_InitNetLobbyButtons();
	d2_DrawCityCoatOfArms();
	d3_FlushLoadAndPreloadQueue();
	d2_DrawNetLobbyPlayerInfo();
	d2_PopulateNetLobbyPlayerList();
	d2_SetForm(d2_NetLobbyForm, 1);
	h = (void*)d2_GetWindowListItem(d2_NetLobbyForm, 0, 0);
	d2_SetBildArgument(h, 0x40);
	flag = 0;
	d2_CreateGuiWindow(h, str_empty);
	*(int*)((char*)d2_Controls + (int)h * 0x2f4 + 0x18) = 0x26c;
	*(int*)((char*)ADDR_102D168 + *(int*)((char*)d2_Controls + (int)h * 0x2f4 + 0x88) * 0x220) |= 0x200;
	*(int*)((char*)0x102d150 + *(int*)((char*)d2_Controls + (int)h * 0x2f4 + 0x88) * 0x220) = 0x26c;
	*(int*)((char*)0x102d29c + *(int*)((char*)d2_Controls + (int)h * 0x2f4 + 0x88) * 0x220) = 0x26c;
	(*(int*)ADDR_100F1DC) = -1;

	do {
		if (flag == 0) {
			if (tp_d2_SelectedControl != 0) {
				flag = 1;
			} else if (io_LastKeyScancode == 0x1c) {
				d2_SelectControl(h);
				flag = 1;
			}
		} else {
			if (tp_d2_SelectedControl == 0 || io_LastKeyScancode == 0x1c) {
				flag = 0;
				strcpy(inputText, (char*)d2_GetControlValue(h));
				d2_CreateGuiWindow(h, str_empty);
				if (strlen(inputText) != 0) {
					if (g_779c40 != -1)
						cm_SendChatMessage(g_779c40, inputText);
					else
						cm_SendChatMessage(0, inputText);
				}
			}
		}

		if (*(int*)ADDR_14CBCA0 == -1) {
			ret = -1;
			d2_DialogCloseRequested = 1;
			goto next;
		}
		if (gm_AreAllMultiplayerReady()) {
			d2_DialogCloseRequested = 1;
			goto next;
		}
		if ((*(int*)ADDR_100F1DC) != -1) {
			int key = d2_CurrentElementId;
			if (key == *(int*)0x6a9b98) {
				d = lb_RequestLeaveLobby();
				while (cm_GetCommandStatus(d) == 0)
					cm_StepCommandQueue();
				d2_DialogCloseRequested = 1;
				ret = -1;
				goto last;
			}
			if (key == *(int*)0x6a9b90) {
				d = lb_RequestToggleReady(*(int*)(d2_LobbyLocalPlayerEntry + 4) == 0);
				while (cm_GetCommandStatus(d) == 0)
					cm_StepCommandQueue();
				*(int*)((char*)d2_Controls + *(int*)0x6a9b90 * 0x2f4 + 0x38) = *(int*)(d2_LobbyLocalPlayerEntry + 4);
				if (gm_AreAllMultiplayerReady())
					d2_DialogCloseRequested = 1;
			} else if (key == *(int*)0x6a9b94) {
				if (*(int*)(d2_LobbyLocalPlayerEntry + 4) != 0) {
					d = lb_RequestToggleReady(0);
					while (cm_GetCommandStatus(d) == 0)
						cm_StepCommandQueue();
					*(int*)((char*)d2_Controls + *(int*)0x6a9b90 * 0x2f4 + 0x38) = *(int*)(d2_LobbyLocalPlayerEntry + 4);
				}
				if (*(int*)(d2_LobbyLocalPlayerEntry + 4) == 0 && d2_RunPlayerEditorDialog(0x24087, 1)) {
					strcpy((char*)0x779c72, (char*)ADDR_7E23EA);
					strcpy((char*)0x779c82, (char*)ADDR_7E240A);
					*(int*)0x779c6c = *(int*)0x7e23e4 - 0x59a;
					*(unsigned char*)0x779c70 = *(unsigned char*)0x7e23e8;
					*(unsigned char*)0x779c71 = *(unsigned char*)0x7e23e9;
					d = cm_SendUpdateSceneEntry((void*)ADDR_779C60);
					while (cm_GetCommandStatus(d) == 0)
						cm_StepCommandQueue();
					if (d2_ChooseProfession(0x24087)) {
						*(unsigned char*)ADDR_779C6B = *(unsigned char*)0x7e23e3;
						d = cm_SendUpdateSceneEntry((void*)ADDR_779C60);
						while (cm_GetCommandStatus(d) == 0)
							cm_StepCommandQueue();
					}
				}
			} else {
				int i;
				int sel = *(int*)0x779ce0;
				for (i = 0; i < *lb_LobbyPlayerList; i++) {
					if (i != sel && key == ((int*)0x779cc0)[i])
						break;
				}
				if (i < *lb_LobbyPlayerList) {
					int id = ((int*)0x779cc0)[i];
					*(int*)((char*)d2_Controls + id * 0x2f4 + 0x38) = (*(int*)((char*)d2_Controls + id * 0x2f4 + 0x38) == 0);
					if (*(int*)((char*)d2_Controls + id * 0x2f4 + 0x38) != 0)
						g_779c40 = lb_LobbyPlayerList[i + 1];
					else
						g_779c40 = -1;
					if (i >= 0) {
						int k;
						for (k = 0; k < *lb_LobbyPlayerList; k++) {
							if (i != k)
								*(int*)((char*)d2_Controls + ((int*)0x779cc0)[k] * 0x2f4 + 0x38) = 0;
						}
					}
				}
			}
		}
	next:
		(*(int*)ADDR_100F1DC) = -1;
		if (tp_d3_SceneState[1] != 0) {
			if (gm_AreAllMultiplayerReady()) {
				d2_DialogCloseRequested = 1;
			} else {
				d = cm_RequestClearSceneEntries();
				while (cm_GetCommandStatus(d) == 0)
					cm_StepCommandQueue();
				lb_LobbyPlayerList = lb_GetPlayerList();
				d2_DrawNetLobbyPlayerInfo();
				d2_PopulateNetLobbyPlayerList();
				d2_RefreshNetLobbyChatLog();
				tp_d3_SceneState[1] = 0;
			}
		}
	last:
		;
	} while (main_RunFrameLoop((void*)d2_RunNetLobbySetup, 0x24087) != 0);

	d2_DestroyForm(d2_NetLobbyForm);
	*(unsigned char*)0x7e23e2 = 0x12;
	*(unsigned char*)0x7e23e3 = *(unsigned char*)(d2_LobbyLocalPlayerEntry + 0xb);
	*(unsigned char*)0x7e23e8 = *(unsigned char*)(d2_LobbyLocalPlayerEntry + 0x10);
	*(unsigned char*)0x7e23e9 = *(unsigned char*)(d2_LobbyLocalPlayerEntry + 0x11);
	*(int*)0x7e23e4 = *(int*)(d2_LobbyLocalPlayerEntry + 0xc);
	strcpy((char*)ADDR_7E240A, (d2_LobbyLocalPlayerEntry + 0x22));
	strcpy((char*)ADDR_7E23EA, (d2_LobbyLocalPlayerEntry + 0x12));
	WritePrivateProfileStringA((char*)ADDR_6A1E4C, (char*)ADDR_6A1E54, (char*)ADDR_7E23EA, (char*)ADDR_7E22C0);
	WritePrivateProfileStringA((char*)ADDR_6A1E4C, (char*)0x6a1e3c, (char*)ADDR_7E240A, (char*)ADDR_7E22C0);
	sprintf(profileText, (char*)ADDR_6A81D8, *(int*)0x7e23e4);
	WritePrivateProfileStringA((char*)ADDR_6A1E4C, (char*)0x6a4008, profileText, (char*)ADDR_7E22C0);
	sprintf(profileText, (char*)ADDR_6A81D8, *(int*)0x7e23e8 & 0xff);
	WritePrivateProfileStringA((char*)ADDR_6A1E4C, (char*)0x6a3ffc, profileText, (char*)ADDR_7E22C0);
	sprintf(profileText, (char*)ADDR_6A81D8, *(int*)0x7e23e8 >> 8 & 0xff);
	WritePrivateProfileStringA((char*)ADDR_6A1E4C, (char*)ADDR_6A3FF4, profileText, (char*)ADDR_7E22C0);
	sprintf(profileText, (char*)ADDR_6A81D8, *(unsigned char*)0x7e23e3);
	WritePrivateProfileStringA((char*)ADDR_6A1E4C, (char*)0x6a9bb0, profileText, (char*)ADDR_7E22C0);
	d2_ClearBackdropResource();
	return ret;
}
