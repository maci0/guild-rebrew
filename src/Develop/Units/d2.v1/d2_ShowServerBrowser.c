#include "Develop/Units/net/net.h"

#include <string.h>
/*
 * Network game browser: poll the advertised sessions, build one list row per
 * compatible host (name, map, players, ping) and drive the modal dialog.
 */

extern int d2_DialogButtonAction;                    /* 0x0100f1dc */
extern char* d2_Controls;                            /* 0x01015ea0 */
extern int g_14ac5e4;                                /* 0x014ac5e4 */
extern int g_14ac614;                                /* 0x014ac614 */
extern int g_14ac618;                                /* 0x014ac618 */
extern int g_14ac61c;                                /* 0x014ac61c */
extern int io_RightButtonReleased;                   /* 0x014ce8e0 */
extern char io_LastKeyScancode;                      /* 0x014cf950 */
extern int d2_CurrentElementId;                      /* 0x0067d370 */
extern volatile unsigned int gm_GameTicks;           /* 0x006b7fac */
extern int vfs_RootDir;                              /* 0x006b7fdc */
extern int d2_CurrentWindowId;                       /* 0x00772514 */
extern int d2_SuppressOverlay;                       /* 0x007725c8 */
#include "Develop/Units/d2.v1/client_dialog_state.h" /* 0x00774654 */
extern char str_rb[3];
extern unsigned char gm_ClientModeFlags; /* 0x007747b0 */
extern int lb_NetSessionFlags;           /* 0x009badc0 */
extern int lb_NetSessionDifficulty;      /* 0x009badc4 */
extern int lb_NetSessionMapOrSpeed;      /* 0x009badc8 */
extern int lb_NetSessionStartYear;       /* 0x009badcc */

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

int d2_ShowServerBrowser(int load_saved_game);
extern char lb_SavedPlayerFirstName[16];
extern char lb_SavedPlayerLastName[16];
#define BROWSER_CALLBACK ((int) d2_ShowServerBrowser)
#define ADDR_9BADA0 ((int) lb_SavedPlayerFirstName)
#define ADDR_9BADB0 ((int) lb_SavedPlayerLastName)
#if defined(REBREW_GOLD)
void d2_UpdateWindowSpriteBounds(int);
void d2_SetElementEnabledVisibility(int, int);
void d2_FreeWindowSlot(int);
int ls_LoadSavegameHeader(void*, char*);
void d2_AssignElementFont(int, int);
char* _strupr(char*);
#define d2_InitWindowBounds d2_UpdateWindowSpriteBounds
#define d2_SetElementEnabled d2_SetElementEnabledVisibility
#define d2_DestroyForm d2_FreeWindowSlot
#define d2_InitScreenControls(stream, header) ls_LoadSavegameHeader((void*) (stream), (header))
#define d2_SetElementFont d2_AssignElementFont
#define __strupr _strupr
#define BROWSER_CONTROL_STRIDE 0x2ec
#define BROWSER_CONTROL_FLAGS 0x4c
#define BROWSER_CONTROL_KIND 0x1c0
#define BROWSER_WINDOW_STRIDE 0x3c4
#define BROWSER_WINDOW_FONT 0xf8f38c
#define BROWSER_RADIO_SELECTION 0xfa5aa8
#define BROWSER_SESSION_BUFFER 0x936460
#define BROWSER_SAVE_BUFFER 0x75e70a
#else
extern char d2_WindowElementIdView[];
#define BROWSER_CONTROL_STRIDE 0x2f4
#define BROWSER_CONTROL_FLAGS 0x5c
#define BROWSER_CONTROL_KIND 0x1d0
#define BROWSER_WINDOW_STRIDE 0x3cc
#define BROWSER_WINDOW_FONT ((int) d2_WindowElementIdView)
#define BROWSER_RADIO_SELECTION 0x102cbc8
#define BROWSER_SESSION_BUFFER 0x9baa60
#define BROWSER_SAVE_BUFFER 0x7e254a
#endif
/* ADDRESS: GOLDTL 0x00539930 */
/* ADDRESS: GOLDDE 0x00521130 */
/* ADDRESS: GOLD 0x00532e10 */
int d2_ShowServerBrowser(int load_saved_game)
{
	int server_row_controls[24];
	char hosts[8][0x80];
	char header1[0xfc], header2[0xfc];
	char path[260];
	char mapName[128];
	char crestName[128];
	char savePath[260];
	int last_refresh_tick;
	int count;
	int host_confirmed;
	int refresh_or_save_match;
	int dialog;
	int group;
	int copy_delta_or_host_offset;
	int buttons[4];
	int host_record_offset;
	char copied_byte;
	unsigned char advertised_player_limit;
	int scan_offset_or_result;
	int row_y;
	int header_index;
	int session_flags;
	int session_difficulty;
	int* server_row_cursor;
	int* announced_player_ids;
	char* copy_cursor;
	char* announcement_text;
	host_confirmed = 0;
	refresh_or_save_match = 1;
	last_refresh_tick = gm_GameTicks;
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
	while (main_RunFrameLoop(BROWSER_CALLBACK, 0x24087) != 0) {
		if (gm_GameTicks > last_refresh_tick + 0x5dc || refresh_or_save_match != 0) {
			int scan_message_dialog;
			refresh_or_save_match = 1;
			d2_SuppressOverlay = 1;
			scan_message_dialog = d2_OpenMessageBox(g_14ac5e4, 0);
			count = nt_ListenForServerAnnouncements(0x3039, 3000, ((char*) hosts), 8);
			d2_DestroyForm(scan_message_dialog);
			scan_offset_or_result = 0;
			d2_SuppressOverlay = 0;
			d2_SetForm(dialog, 2);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			if (group != -1) {
				d2_ClearRadioGroup(group);
			}
			group = (int) d2_CreateRadioGroup(0);
			if (count > 0) {
				copy_delta_or_host_offset = -0x116;
				host_record_offset = 0;
				row_y = 0xc;
				server_row_cursor = server_row_controls;
				do {
					int announcement_size;
					announcement_size = *(int*) ((int) ((int*) ((char*) hosts + 0x7c)) + scan_offset_or_result);
					*server_row_cursor = -1;
					if (announcement_size == 0x3f) {
						if (load_saved_game != 0) {
							goto advance_server_row;
						}
					}
					if (announcement_size == 0x7f) {
						if (load_saved_game == 0) {
							goto advance_server_row;
						}
					}
					if (*(int*) ((int) ((int*) ((char*) hosts + 0x7c)) + scan_offset_or_result) == 0x3f) {
						announcement_text = &((char*) hosts + 0x16)[scan_offset_or_result];
						copy_cursor = announcement_text;
						copy_delta_or_host_offset = (int) mapName - (int) copy_cursor;
						do {
							copied_byte = *copy_cursor;
							copy_cursor[copy_delta_or_host_offset] = copied_byte;
							copy_cursor = &copy_cursor[1];
						} while (copied_byte != 0);
					}
					else {
						announced_player_ids = (int*) ((int) ((int*) ((char*) hosts + 0x5a)) + scan_offset_or_result);
						sprintf(path, s_6a3a54, (char*) announced_player_ids - 0x20);
						scan_offset_or_result = vfs_Tfopen(path, (int) str_rb, vfs_RootDir);
						if (scan_offset_or_result != 0) {
							refresh_or_save_match = 1;
							d2_InitScreenControls(scan_offset_or_result, header1);
							header_index = 0;
							if ((int) ((*(unsigned int*) (header1 + 0x31)) & 0xff) > 0) {
								do {
									if (((int*) (header1 + 0x78))[header_index] != *announced_player_ids) {
										refresh_or_save_match = 0;
										goto close_incompatible_save;
									}
									header_index += 1;
									announced_player_ids = &announced_player_ids[1];
								} while (header_index < (int) ((*(unsigned int*) (header1 + 0x31)) & 0xff));
								CloseVfsStream(scan_offset_or_result);
							}
							else {
							close_incompatible_save:
								CloseVfsStream(scan_offset_or_result);
							}
						}
						else {
							refresh_or_save_match = 0;
						}
						announcement_text = &((char*) hosts + 0x16)[host_record_offset];
						copy_cursor = announcement_text;
						do {
							copied_byte = *copy_cursor;
							copy_cursor[copy_delta_or_host_offset] = copied_byte;
							copy_cursor = &copy_cursor[1];
						} while (copied_byte != 0);
						scan_offset_or_result = host_record_offset;
					}
					if (refresh_or_save_match == 0) {
						*server_row_cursor = -1;
						goto advance_server_row;
					}
					{
						__strupr(mapName);
						sprintf(crestName, s_6a2e38, mapName);
						scan_offset_or_result = d2_FindResourceByName(crestName);
						if (scan_offset_or_result == -1) {
							scan_offset_or_result = d2_FindResourceByName(s_6a2e24);
						}
						d2_SetForm(dialog, 2);
						scan_offset_or_result =
							d2_AddElementToWindow(8, host_record_offset, scan_offset_or_result, d2_CurrentWindowId);
						*server_row_cursor = scan_offset_or_result;
						*(int*) (scan_offset_or_result * BROWSER_CONTROL_STRIDE + BROWSER_CONTROL_FLAGS +
								 (int) d2_Controls) = 1;
						if (*(int*) ((int) ((int*) ((char*) hosts + 0x7c)) + host_record_offset) == 0x3f &&
							((unsigned char*) hosts + 0x36)[host_record_offset] <=
								((unsigned char*) hosts + 0x36)[host_record_offset + 1]) {
							d2_SetElementEnabled(scan_offset_or_result, 0);
						}
						*(int*) (scan_offset_or_result * BROWSER_CONTROL_STRIDE + BROWSER_CONTROL_KIND +
								 (int) d2_Controls) = 3;
						d2_AddToRadioGroup(group, scan_offset_or_result);
						scan_offset_or_result = d2_CreateChildWindow(0x88, row_y, 400, 0x78, 0x10, d2_CurrentWindowId);
						server_row_cursor[1] = scan_offset_or_result;
						d2_SetElementFont(
							*(int*) (d2_CurrentWindowId * BROWSER_WINDOW_STRIDE + BROWSER_WINDOW_FONT),
							0x53
						);
						advertised_player_limit = ((unsigned char*) hosts + 0x36)[host_record_offset];
						io_AppendText(
							(char*) (0x1cbc),
							&((char*) hosts)[host_record_offset],
							announcement_text,
							advertised_player_limit
						);
						scan_offset_or_result = host_record_offset;
					}
				advance_server_row:
					server_row_cursor = &server_row_cursor[3];
					scan_offset_or_result += 0x80;
					copy_delta_or_host_offset -= 0x80;
					row_y += 0x80;
					count -= 1;
					host_record_offset = scan_offset_or_result;
				} while (count != 0);
			}
			refresh_or_save_match = 0;
			last_refresh_tick = gm_GameTicks;
		}
		if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == buttons[0]) {
				scan_offset_or_result = *(int*) (group * 0x8c + BROWSER_RADIO_SELECTION);
				if (scan_offset_or_result != -1) {
					copy_delta_or_host_offset = scan_offset_or_result * 0x80;
					announcement_text = &((char*) hosts)[copy_delta_or_host_offset];
					copy_cursor = announcement_text;
					do {
						copied_byte = *copy_cursor;
						copy_cursor[(int) nt_IniHostName - (int) announcement_text] = copied_byte;
						copy_cursor = &copy_cursor[1];
					} while (copied_byte != 0);
					WritePrivateProfileStringA(s_6a1e4c, s_6a3a4c, nt_IniHostName, io_GameIniPath);
					d2_DialogCloseRequested = 1;
					host_confirmed = 1;
					memcpy((void*) BROWSER_SESSION_BUFFER, announcement_text, 0x80);
					if (load_saved_game != 0 && ((int*) ((char*) hosts + 0x7c))[scan_offset_or_result * 0x20] == 0x7f) {
						announcement_text = &((char*) hosts + 0x16)[copy_delta_or_host_offset];
						copy_cursor = announcement_text;
						scan_offset_or_result = (int) d2_SelectedPlayerName - (int) copy_cursor;
						do {
							copied_byte = *copy_cursor;
							copy_cursor[scan_offset_or_result] = copied_byte;
							copy_cursor = &copy_cursor[1];
						} while (copied_byte != 0);
						announcement_text = &((char*) hosts + 0x36)[copy_delta_or_host_offset + 4];
						copy_cursor = announcement_text;
						scan_offset_or_result = (int) ls_NetworkSavePath - (int) copy_cursor;
						do {
							copied_byte = *copy_cursor;
							copy_cursor[scan_offset_or_result] = copied_byte;
							copy_cursor = &copy_cursor[1];
						} while (copied_byte != 0);
						copy_cursor = announcement_text;
						scan_offset_or_result = (int) BROWSER_SAVE_BUFFER - (int) copy_cursor;
						do {
							copied_byte = *copy_cursor;
							copy_cursor[scan_offset_or_result] = copied_byte;
							copy_cursor = &copy_cursor[1];
						} while (copied_byte != 0);
						*(int*) &gm_ClientModeFlags |= 0x40;
						sprintf(savePath, s_6a3a54, ls_NetworkSavePath);
						memset(header2, 0, sizeof(header2));
						scan_offset_or_result = vfs_Tfopen(savePath, (int) str_rb, vfs_RootDir);
						if (scan_offset_or_result != 0) {
							d2_InitScreenControls(scan_offset_or_result, (char*) ((int*) header2));
							CloseVfsStream(scan_offset_or_result);
						}
						memset((void*) ADDR_9BADA0, 0, 0x30);
						session_flags = (*(unsigned int*) (header2 + 0x60)) & 0xff;
						session_difficulty = (*(unsigned int*) (header2 + 0x6c)) & 0xff;
						lb_NetSessionFlags = session_flags;
						lb_NetSessionDifficulty = session_difficulty;
						header_index = 0;
						do {
							copied_byte = header2[0x40 + header_index];
							((char*) ADDR_9BADA0)[header_index] = copied_byte;
							header_index += 1;
						} while (copied_byte != 0);
						if (((int*) header2)[0] >= 0x10054) {
							header_index = 0;
							do {
								copied_byte = header2[0x50 + header_index];
								((char*) ADDR_9BADB0)[header_index] = copied_byte;
								header_index += 1;
							} while (copied_byte != 0);
							lb_NetSessionMapOrSpeed = ((*(unsigned int*) (header2 + 0x63)) & 0xff);
							lb_NetSessionStartYear = (*(unsigned int*) (header2 + 0x64));
						}
					}
				}
			}
			else if (d2_CurrentElementId == buttons[1]) {
				refresh_or_save_match = 1;
			}
			else if (d2_CurrentElementId == buttons[2]) {
				d2_SetFormVisibility(dialog, 0);
				if (d2_PromptNetworkHost() != 0) {
					d2_DialogCloseRequested = 1;
					host_confirmed = 1;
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
	}
	if (group != -1) {
		d2_ClearRadioGroup(group);
	}
	d2_DestroyForm(dialog);
	return host_confirmed;
}
