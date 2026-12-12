#include "Develop/Units/net/net.h"
#include <string.h>
/*
 * Network game browser: poll the advertised sessions, build one list row per
 * compatible host (name, map, players, ping) and drive the modal dialog.
 */

extern int d2_DialogButtonAction;           /* 0x0100f1dc */
extern char* d2_Controls;         /* 0x01015ea0 */
extern int g_14ac5e4;           /* 0x014ac5e4 */
extern int g_14ac614;           /* 0x014ac614 */
extern int g_14ac618;           /* 0x014ac618 */
extern int g_14ac61c;           /* 0x014ac61c */
extern int io_RightButtonReleased;           /* 0x014ce8e0 */
extern char io_LastKeyScancode;          /* 0x014cf950 */
extern int d2_CurrentElementId;            /* 0x0067d370 */
extern volatile unsigned int gm_GameTicks;            /* 0x006b7fac */
extern int vfs_RootDir;            /* 0x006b7fdc */
extern int d2_CurrentWindowId;            /* 0x00772514 */
extern int d2_SuppressOverlay;            /* 0x007725c8 */
#include "Develop/Units/d2.v1/client_dialog_state.h"            /* 0x00774654 */
extern char str_rb[3];
extern unsigned char gm_ClientModeFlags;  /* 0x007747b0 */
extern int lb_NetSessionFlags;            /* 0x009badc0 */
extern int lb_NetSessionDifficulty;            /* 0x009badc4 */
extern int lb_NetSessionMapOrSpeed;            /* 0x009badc8 */
extern int lb_NetSessionStartYear;            /* 0x009badcc */

extern char io_GameIniPath[], ls_NetworkSavePath[], d2_SelectedPlayerName[];
extern char s_6a1e4c[]; /* "Network" */
extern char s_6a2e24[]; /* "_STADTWAPPEN_BERLIN" */
extern char s_6a2e38[]; /* "_STADTWAPPEN_%s" */
extern char s_6a3a4c[]; /* "Host" */
extern char s_6a3a54[]; /* "Gamedata\\network\\%s.SAV" */
extern char s_6a3a6c[]; /* "Menu\\SEARCH_NETWORK" */

int d2_LoadForm(int, int, char*);
void d2_PositionFormWindows(int, int);
void d2_CenterForm(int, int);
void d2_SetForm(int, int);
int d2_InitWindowBounds(int);
int io_AppendText(char*, ...);
int d2_CreateButtonRow(int, int, int*, int, int, int, int);
int d2_SetElementEnabled(int, int);
int main_RunFrameLoop(int, int);
int d2_OpenMessageBox(int, int);
int nt_ListenForServerAnnouncements(int, int, char*, int);
int d2_DestroyForm(int);
int d2_ClearWindowChildren(int, int);
int d2_ClearRadioGroup(int);
int* d2_CreateRadioGroup(int);
int vfs_Tfopen(char*, int, int);
int d2_InitScreenControls(int, char*);
int CloseVfsStream(int);
int __strupr(char*);
int sprintf(char*, const char*, ...);
int d2_FindResourceByName(char*);
int d2_AddElementToWindow(int, int, int, int);
int d2_AddToRadioGroup(int, int);
int d2_CreateChildWindow(int, int, int, int, int, int);
int d2_SetElementFont(int, int);
int d2_SetFormVisibility(int, int);
int d2_PromptNetworkHost(void);
int d2_SelectRadioGroup(int, int);
__declspec(dllimport) int __stdcall WritePrivateProfileStringA(char*, char*, char*, char*);

#if defined(REBREW_GOLD)
void d2_UpdateWindowSpriteBounds(int);
void d2_SetElementEnabledVisibility(int, int);
void d2_FreeWindowSlot(int);
int ls_LoadSavegameHeader(void*, char*);
void d2_AssignElementFont(int, int);
char* _strupr(char*);
#define d2_CenterForm ((void (*)(int, int))0x475840)
#define d2_InitWindowBounds d2_UpdateWindowSpriteBounds
#define d2_SetElementEnabled d2_SetElementEnabledVisibility
#define d2_DestroyForm d2_FreeWindowSlot
#define d2_CreateRadioGroup ((int (*)(int))0x46c480)
#define d2_InitScreenControls(stream, header) ls_LoadSavegameHeader((void*)(stream), (header))
#define d2_SetElementFont d2_AssignElementFont
#define __strupr _strupr
#define d2_Controls (*(char**)0xf8f080)
#define io_LastKeyScancode (*(char*)0x1468410)
#define vfs_RootDir (*(int*)0x6333fc)
#define gm_ClientModeFlags (*(unsigned char*)0x6f23f8)
#define g_14ac5e4 (*(int*)0x1441484)
#define g_14ac614 (*(int*)0x14414b4)
#define g_14ac618 (*(int*)0x14414b8)
#define g_14ac61c (*(int*)0x14414bc)
#define lb_NetSessionFlags (*(int*)0x9367c0)
#define lb_NetSessionDifficulty (*(int*)0x9367c4)
#define lb_NetSessionMapOrSpeed (*(int*)0x9367c8)
#define lb_NetSessionStartYear (*(int*)0x9367cc)
#define io_GameIniPath ((char*)0x75e480)
#define ls_NetworkSavePath ((char*)0x75e360)
#define d2_SelectedPlayerName ((char*)0x75dec0)
#define s_6a1e4c ((char*)0x623110)
#define s_6a2e24 ((char*)0x6240d4)
#define s_6a2e38 ((char*)0x6240e8)
#define s_6a3a4c ((char*)0x624b74)
#define s_6a3a54 ((char*)0x624b7c)
#define s_6a3a6c ((char*)0x624b94)
#define BROWSER_CALLBACK 0x532e10
#define BROWSER_CONTROL_STRIDE 0x2ec
#define BROWSER_CONTROL_FLAGS 0x4c
#define BROWSER_CONTROL_KIND 0x1c0
#define BROWSER_WINDOW_STRIDE 0x3c4
#define BROWSER_WINDOW_FONT 0xf8f38c
#define BROWSER_RADIO_SELECTION 0xfa5aa8
#define BROWSER_SESSION_BUFFER 0x936460
#define BROWSER_SAVE_BUFFER 0x75e70a
#define ADDR_9BADA0 0x9367a0
#define ADDR_9BADB0 0x9367b0
#elif defined(REBREW_GOLDDE) /* German twin GOLDDE 0x521130: addresses read from its body (D18) */
#define ADDR_9BADA0 0x962960
#define ADDR_9BADB0 0x962970
#else
#define ADDR_9BADA0 0x9bada0
#define ADDR_9BADB0 0x9badb0
#endif
#if !defined(REBREW_GOLD)
#define BROWSER_CALLBACK 0x539930
#define BROWSER_CONTROL_STRIDE 0x2f4
#define BROWSER_CONTROL_FLAGS 0x5c
#define BROWSER_CONTROL_KIND 0x1d0
#define BROWSER_WINDOW_STRIDE 0x3cc
#define BROWSER_WINDOW_FONT 0x10161bc
#define BROWSER_RADIO_SELECTION 0x102cbc8
#define BROWSER_SESSION_BUFFER 0x9baa60
#define BROWSER_SAVE_BUFFER 0x7e254a
#endif
/* ADDRESS: GOLDTL 0x00539930 */
/* ADDRESS: GOLDDE 0x00521130 */
/* ADDRESS: GOLD 0x00532e10 */
int d2_ShowServerBrowser(int a0)
{
	int v17[25];
	char hosts[8][0x80];
	char header1[0xfc], header2[0xfc];

	char path[260];

	char mapName[128];
	char crestName[128];

	char savePath[260];

	int v36;
	int count;
	int v38;
	int v4;
	int group;
	int v12;
	int dialog;
	int buttons[3];
	int v32;
	char v2;
	unsigned char v3;
	int v34;
	int v35;
	int v37;
	int v39;
	int v40;

	int* v31;
	int* v13;
	int* v33;
	char* v7;
	char* v8;
	unsigned char* v9;

	v38 = 0;
	v4 = 1;
	v36 = gm_GameTicks;
	group = -1;
	dialog = d2_LoadForm(0, 0, s_6a3a6c);
	d2_PositionFormWindows(dialog, 1);
	d2_CenterForm(dialog, 2);
	d2_SetForm(dialog, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dialog, 1);
	io_AppendText((char*) (0x1ca5));
	d2_SetForm(dialog, 3);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, buttons, 3, g_14ac614, g_14ac618, g_14ac61c);
	d2_SetElementEnabled(buttons[0], 0);
	if (main_RunFrameLoop(BROWSER_CALLBACK, 0x24087) != 0) {
		do {
			if (gm_GameTicks > v36 + 0x5dc || v4 != 0) {
				int v6;
				v4 = 1;
				d2_SuppressOverlay = 1;
				v6 = d2_OpenMessageBox(g_14ac5e4, 0);
				count = nt_ListenForServerAnnouncements(0x3039, 3000, ((char*) hosts), 8);
				d2_DestroyForm(v6);
				v32 = 0;
				d2_SuppressOverlay = 0;
				d2_SetForm(dialog, 2);
				d2_ClearWindowChildren(d2_CurrentWindowId, 1);
				if (group != -1) {
					d2_ClearRadioGroup(group);
				}
				group = (int) d2_CreateRadioGroup(0);
				if (count > 0) {
					v12 = -0x116;
					v34 = 0;
					v35 = 0xc;
					v31 = v17;
					v37 = -0x116;
					do {
						int v11;
						v11 = *(int*) ((int) ((int*) ((char*) hosts + 0x7c)) + v32);
						*v31 = -1;
						if (v11 == 0x3f) {
							if (a0 != 0) {
								goto label_539d27;
							}
						}
						else if (v11 == 0x7f && a0 == 0) {
							goto label_539d27;
						}
						if (v11 == 0x3f) {
							v8 = &((char*) hosts + 0x16)[v32];
							v7 = v8;
							do {
								v2 = *v7;
								v7[(int) mapName - (int) v8] = v2;
								v7 = &v7[1];
							} while (v2 != 0);
						}
						else {
							v13 = (int*) ((int) ((int*) ((char*) hosts + 0x5a)) + v32);
							sprintf(path, s_6a3a54, &((unsigned char*) hosts + 0x36)[v32 + 4]);
							v32 = vfs_Tfopen(path, (int) str_rb, vfs_RootDir);
							if (v32 != 0) {
								v4 = 1;
								d2_InitScreenControls(v32, header1);
								v12 = 0;
								if ((int) ((*(unsigned int*) (header1 + 0x31)) & 0xff) > 0) {
									do {
										if (*v13 != ((int*) (header1 + 0x78))[v12]) {
											v4 = 0;
											goto label_539ba4;
										}
										v12 += 1;
										v13 = &v13[1];
									} while (v12 < (int) ((*(unsigned int*) (header1 + 0x31)) & 0xff));
									CloseVfsStream(v32);
								}
								else {
								label_539ba4:
									CloseVfsStream(v32);
								}
							}
							else {
								v4 = 0;
							}
							v8 = &((char*) hosts + 0x16)[v34];
							v7 = v8;
							do {
								v2 = *v7;
								v7[(int) mapName - (int) v8] = v2;
								v7 = &v7[1];
							} while (v2 != 0);
							v12 = v37;
							v32 = v34;
						}
						if (v4 != 0) {
							__strupr(mapName);
							sprintf(crestName, s_6a2e38, mapName);
							v32 = d2_FindResourceByName(crestName);
							if (v32 == -1) {
								v32 = d2_FindResourceByName(s_6a2e24);
							}
							d2_SetForm(dialog, 2);
							v32 = d2_AddElementToWindow(8, v34, v32, d2_CurrentWindowId);
							*v31 = v32;
							*(int*) (v32 * BROWSER_CONTROL_STRIDE + BROWSER_CONTROL_FLAGS + (int) d2_Controls) = 1;
							if (*(int*) ((int) ((int*) ((char*) hosts + 0x7c)) + v34) == 0x3f &&
								((unsigned char*) hosts + 0x36)[v34 + 1] >= ((unsigned char*) hosts + 0x36)[v34]) {
								d2_SetElementEnabled(v32, 0);
							}
							*(int*) (v32 * BROWSER_CONTROL_STRIDE + BROWSER_CONTROL_KIND + (int) d2_Controls) = 3;
							d2_AddToRadioGroup(group, v32);
							v32 = d2_CreateChildWindow(0x88, v35, 400, 0x78, 0x10, d2_CurrentWindowId);
							v31[1] = v32;
							d2_SetElementFont(
								*(int*) (d2_CurrentWindowId * BROWSER_WINDOW_STRIDE + BROWSER_WINDOW_FONT),
								0x53
							);
							io_AppendText(
								(char*) (0x1cbc),
								&((char*) hosts)[v34],
								v8,
								((unsigned char*) hosts + 0x36)[v34]
							);
							v12 = v37;
							v32 = v34;
						}
						else {
							*v31 = -1;
						}
					label_539d27:
						v31 = &v31[3];
						v32 += 0x80;
						v12 -= 0x80;
						v35 += 0x80;
						count -= 1;
						v34 = v32;
						v37 = v12;
					} while (count != 0);
				}
				v4 = 0;
				v36 = gm_GameTicks;
			}
			if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
				d2_DialogCloseRequested = 1;
			}
			if (d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == buttons[0]) {
					v32 = *(int*) (group * 0x8c + BROWSER_RADIO_SELECTION);
					if (v32 != -1) {
						v12 = v32 * 0x80;
						v8 = &((char*) hosts)[v12];
						v7 = v8;
						do {
							v2 = *v7;
							v7[(int) nt_IniHostName - (int) v8] = v2;
							v7 = &v7[1];
						} while (v2 != 0);
						WritePrivateProfileStringA(s_6a1e4c, s_6a3a4c, nt_IniHostName, io_GameIniPath);
						d2_DialogCloseRequested = 1;
						v38 = 1;
						memcpy((void*) BROWSER_SESSION_BUFFER, v8, 0x80);

						if (a0 != 0 && ((int*) ((char*) hosts + 0x7c))[v32 * 0x20] == 0x7f) {
							unsigned char* v10;
							v8 = &((char*) hosts + 0x16)[v12];
							v32 = (int) d2_SelectedPlayerName - (int) v8;
							do {
								v2 = *v8;
								v8[v32] = v2;
								v8 = &v8[1];
							} while (v2 != 0);
							v10 = &((unsigned char*) hosts + 0x36)[v12 + 4];
							v32 = -(int) v10;
							v9 = v10;
							do {
								v3 = *v9;
								v9[v32 + (int) ls_NetworkSavePath] = v3;
								v9 = &v9[1];
							} while (v3 != 0);
							do {
								v3 = *v10;
								v10[v32 + BROWSER_SAVE_BUFFER] = v3;
								v10 = &v10[1];
							} while (v3 != 0);
							*(int*) &gm_ClientModeFlags |= 0x40;
							sprintf(savePath, s_6a3a54, ls_NetworkSavePath);
							memset(header2, 0, sizeof(header2));

							v32 = vfs_Tfopen(savePath, (int) str_rb, vfs_RootDir);
							if (v32 != 0) {
								d2_InitScreenControls(v32, (char*) ((int*) header2));
								CloseVfsStream(v32);
							}
							memset((void*) ADDR_9BADA0, 0, 0x30);

							lb_NetSessionFlags = (*(unsigned int*) (header2 + 0x60)) & 0xff;
							lb_NetSessionDifficulty = (*(unsigned int*) (header2 + 0x6c)) & 0xff;
							v32 = 0;
							do {
								v2 = header2[0x40 + v32];
								((char*) ADDR_9BADA0)[v32] = v2;
								v32 += 1;
							} while (v2 != 0);
							if (((int*) header2)[0] >= 0x10054) {
								v32 = 0;
								do {
									v2 = header2[0x50 + v32];
									((char*) ADDR_9BADB0)[v32] = v2;
									v32 += 1;
								} while (v2 != 0);
								lb_NetSessionMapOrSpeed = ((*(unsigned int*) (header2 + 0x63)) & 0xff);
								lb_NetSessionStartYear = (*(unsigned int*) (header2 + 0x64));
							}
						}
					}
				}
				else if (d2_CurrentElementId == buttons[1]) {
					v4 = 1;
				}
				else if (d2_CurrentElementId == buttons[2]) {
					d2_SetFormVisibility(dialog, 0);
					if (d2_PromptNetworkHost() != 0) {
						d2_DialogCloseRequested = 1;
						v38 = 1;
					}
					d2_SetFormVisibility(dialog, 1);
				}
			}
			if (*(int*) (group * 0x8c + BROWSER_RADIO_SELECTION) != -1) {
				d2_SetElementEnabled(buttons[0], 1);
			}
			else {
				d2_SetElementEnabled(buttons[0], 0);
			}
		} while (main_RunFrameLoop(BROWSER_CALLBACK, 0x24087) != 0);
		if (group != -1) {
			d2_ClearRadioGroup(group);
		}
	}
	d2_DestroyForm(dialog);
	return v38;
}
