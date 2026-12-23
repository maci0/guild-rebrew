#include "Develop/Units/net/net.h"

#include <string.h>
/*
 * Network game browser: poll the advertised sessions, build one list row per
 * compatible host (name, map, players, ping) and drive the modal dialog.
 */

extern int d2_DialogButtonAction;          /* 0x0100f1dc */
extern char* d2_Controls;                  /* 0x01015ea0 */
extern int g_14ac5e4;                      /* 0x014ac5e4 */
extern int g_14ac614;                      /* 0x014ac614 */
extern int g_14ac618;                      /* 0x014ac618 */
extern int g_14ac61c;                      /* 0x014ac61c */
extern int io_RightButtonReleased;         /* 0x014ce8e0 */
extern char io_LastKeyScancode;            /* 0x014cf950 */
extern int d2_CurrentElementId;            /* 0x0067d370 */
extern volatile unsigned int gm_GameTicks; /* 0x006b7fac */
extern int vfs_RootDir;                    /* 0x006b7fdc */
extern int d2_CurrentWindowId;             /* 0x00772514 */
extern int d2_SuppressOverlay;             /* 0x007725c8 */
#include "Develop/DieGildeAddOn/command/client_queued_packet.h"
#include "Develop/Units/d2.v1/client_dialog_state.h" /* 0x00774654 */
#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
extern int d2_RadioGroupItems[1];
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
#if !defined(REBREW_GOLD)
int d2_InitWindowBounds(int);
#endif
int io_AppendText(char*, ...);
int d2_CreateButtonRow(int, int, int*, int, int, int, int);
#if !defined(REBREW_GOLD)
int d2_SetElementEnabled(int, int);
#endif
int main_RunFrameLoop(int, int);
int d2_OpenMessageBox(int, int);
int nt_ListenForServerAnnouncements(int, int, char*, int);
#if !defined(REBREW_GOLD)
int d2_DestroyForm(int);
#endif
int d2_ClearWindowChildren(int, int);
int d2_ClearRadioGroup(int);
int d2_CreateRadioGroup(int n, ...);
int vfs_Tfopen(char*, int, int);
int ls_LoadSavegameHeader(void*, char*);
int CloseVfsStream(int);
char* _strupr(char*);
int sprintf(char*, const char*, ...);
int d2_FindResourceByName(char*);
#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short, short, int, int);
int d2_CreateChildWindow(short, short, short, short, int, int);
#else
int d2_AddElementToWindow(int, int, int, int);
int d2_CreateChildWindow(int, int, int, int, int, int);
#endif
int d2_AddToRadioGroup(int, int);
int d2_SetElementFont(int, int);
int d2_SetFormVisibility(int, int);
int d2_PromptNetworkHost(void);
int d2_SelectRadioGroup(int, int);
__declspec(dllimport) int __stdcall WritePrivateProfileStringA(char*, char*, char*, char*);

int d2_ShowServerBrowser(int load_saved_game);
extern char lb_SavedPlayerFirstName[16];
extern char lb_SavedPlayerLastName[16];
#define BROWSER_CALLBACK ((int) d2_ShowServerBrowser)
struct NT_SESSION_INFO;
extern struct NT_SESSION_INFO nt_LocalSessionInfo;
/* The copied host record starts 16 bytes before nt_PublishedSessionSlot. VC6 does not fold a
 * negative symbol offset, so the start stays a literal until a symbol owns it. */
#if defined(REBREW_GOLD)
#define BROWSER_SESSION_BUFFER 0x936460
#elif defined(REBREW_GOLDDETL)
#define BROWSER_SESSION_BUFFER 0x962620
#else
#define BROWSER_SESSION_BUFFER 0x9baa60
#endif
#define BROWSER_SAVE_BUFFER ((int) &nt_LocalSessionInfo + 0x2a)
#define ADDR_9BADA0 ((int) lb_SavedPlayerFirstName)
#define ADDR_9BADB0 ((int) lb_SavedPlayerLastName)
#if defined(REBREW_GOLD)
void d2_InitWindowBounds(int);
void d2_SetElementEnabled(int, int);
void d2_DestroyForm(int);
#define BROWSER_CONTROL_STRIDE 0x2ec
#define BROWSER_CONTROL_FLAGS 0x4c
#define BROWSER_CONTROL_KIND 0x1c0
#define BROWSER_WINDOW_STRIDE 0x3c4
#define BROWSER_WINDOW_FONT ((int) d2_Windows + 0x26c)
#define BROWSER_RADIO_SELECTION 0xfa5aa8
#else
extern char d2_WindowElementIdView[];
#define BROWSER_CONTROL_STRIDE 0x2f4
#define BROWSER_CONTROL_FLAGS 0x5c
#define BROWSER_CONTROL_KIND 0x1d0
#define BROWSER_WINDOW_STRIDE 0x3cc
#define BROWSER_WINDOW_FONT ((int) d2_WindowElementIdView)
#define BROWSER_RADIO_SELECTION ((int) d2_RadioGroupItems)
#endif

/* One announced session, as nt_ListenForServerAnnouncements fills it. */
typedef struct BrowserHost {
	char address[0x16];         /* 0x00 */
	char name[0x20];            /* 0x16 */
	unsigned char player_limit; /* 0x36 */
	unsigned char player_count; /* 0x37 */
	char pad_38[2];             /* 0x38 */
	char save_name[0x20];       /* 0x3a */
	char player_ids[0x22];      /* 0x5a: unaligned ints */
	int size;                   /* 0x7c */
} BrowserHost;

/* The savegame header fields the browser reads. */
typedef struct BrowserSaveHeader {
	int version;                /* 0x00 */
	char pad_04[0x2d];          /* 0x04 */
	unsigned char player_count; /* 0x31 */
	char pad_32[0xe];           /* 0x32 */
	char first_name[0x10];      /* 0x40 */
	char last_name[0x10];       /* 0x50 */
	unsigned char flags;        /* 0x60 */
	char pad_61[2];             /* 0x61 */
	unsigned char map_or_speed; /* 0x63 */
	int start_year;             /* 0x64 */
	char pad_68[4];             /* 0x68 */
	unsigned char difficulty;   /* 0x6c */
	char pad_6d[0xb];           /* 0x6d */
	int player_ids[0x21];       /* 0x78 */
} BrowserSaveHeader;

/* ADDRESS: GOLDTL 0x00539930 */
/* ADDRESS: GOLDDETL 0x00521130 */
/* ADDRESS: GOLD 0x00532e10 */
/* ADDRESS: GOLDDE 0x00532da0 */
int d2_ShowServerBrowser(int load_saved_game)
{
	int server_row_controls[8][3];
	BrowserHost hosts[8];
	BrowserSaveHeader header1, header2;
	char path[260];
	char mapName[128];
	char crestName[128];
	char savePath[260];
	unsigned int last_refresh_tick;
	int host_confirmed;
	int refresh;
	int save_match;
	int dialog;
	int group;
	int buttons[4];
	int count;
	int row;
	int i;
	int element;
	int stream;
	int selection;

	host_confirmed = 0;
	refresh = 1;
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
		if (gm_GameTicks > last_refresh_tick + 0x5dc || refresh != 0) {
			int scan_message_dialog;
			save_match = 1;
			d2_SuppressOverlay = 1;
			scan_message_dialog = d2_OpenMessageBox(g_14ac5e4, 0);
			count = nt_ListenForServerAnnouncements(0x3039, 3000, (char*) hosts, 8);
			d2_DestroyForm(scan_message_dialog);
			d2_SuppressOverlay = 0;
			d2_SetForm(dialog, 2);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			if (group != -1) {
				d2_ClearRadioGroup(group);
			}
			group = d2_CreateRadioGroup(0);
			for (row = 0; row < count; row++) {
				server_row_controls[row][0] = -1;
				if (hosts[row].size == 0x3f && load_saved_game != 0) {
					continue;
				}
				if (hosts[row].size == 0x7f && load_saved_game == 0) {
					continue;
				}
				if (hosts[row].size == 0x3f) {
					strcpy(mapName, hosts[row].name);
				}
				else {
					sprintf(path, s_6a3a54, hosts[row].save_name);
					stream = vfs_Tfopen(path, (int) str_rb, vfs_RootDir);
					if (stream != 0) {
						save_match = 1;
						ls_LoadSavegameHeader((void*) stream, (char*) &header1);
						for (i = 0; i < header1.player_count; i++) {
							if (((int*) hosts[row].player_ids)[i] != header1.player_ids[i]) {
								save_match = 0;
								break;
							}
						}
						CloseVfsStream(stream);
					}
					else {
						save_match = 0;
					}
					strcpy(mapName, hosts[row].name);
				}
				if (save_match == 0) {
					server_row_controls[row][0] = -1;
					continue;
				}
				_strupr(mapName);
				sprintf(crestName, s_6a2e38, mapName);
				element = d2_FindResourceByName(crestName);
				if (element == -1) {
					element = d2_FindResourceByName(s_6a2e24);
				}
				d2_SetForm(dialog, 2);
				element = d2_AddElementToWindow(8, row * 0x80, element, d2_CurrentWindowId);
				server_row_controls[row][0] = element;
				*(int*) (element * BROWSER_CONTROL_STRIDE + BROWSER_CONTROL_FLAGS + (int) d2_Controls) = 1;
				if (hosts[row].size == 0x3f && hosts[row].player_count >= hosts[row].player_limit) {
					d2_SetElementEnabled(element, 0);
				}
				*(int*) (element * BROWSER_CONTROL_STRIDE + BROWSER_CONTROL_KIND + (int) d2_Controls) = 3;
				d2_AddToRadioGroup(group, element);
				server_row_controls[row][1] =
					d2_CreateChildWindow(0x88, row * 0x80 + 0xc, 400, 0x78, 0x10, d2_CurrentWindowId);
				d2_SetElementFont(*(int*) (d2_CurrentWindowId * BROWSER_WINDOW_STRIDE + BROWSER_WINDOW_FONT), 0x53);
				io_AppendText((char*) (0x1cbc), hosts[row].address, hosts[row].name, hosts[row].player_limit);
			}
			refresh = 0;
			last_refresh_tick = gm_GameTicks;
		}
		if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == buttons[0]) {
				selection = *(int*) (group * 0x8c + BROWSER_RADIO_SELECTION);
				if (selection != -1) {
					strcpy(nt_IniHostName, hosts[selection].address);
					WritePrivateProfileStringA(s_6a1e4c, s_6a3a4c, nt_IniHostName, io_GameIniPath);
					d2_DialogCloseRequested = 1;
					host_confirmed = 1;
					memcpy((void*) BROWSER_SESSION_BUFFER, &hosts[selection], 0x80);
					if (load_saved_game != 0 && hosts[selection].size == 0x7f) {
						strcpy(d2_SelectedPlayerName, hosts[selection].name);
						strcpy(ls_NetworkSavePath, hosts[selection].save_name);
						strcpy((char*) BROWSER_SAVE_BUFFER, hosts[selection].save_name);
						*(int*) &gm_ClientModeFlags |= 0x40;
						sprintf(savePath, s_6a3a54, ls_NetworkSavePath);
						memset(&header2, 0, sizeof(header2));
						stream = vfs_Tfopen(savePath, (int) str_rb, vfs_RootDir);
						if (stream != 0) {
							ls_LoadSavegameHeader((void*) stream, (char*) &header2);
							CloseVfsStream(stream);
						}
						memset((void*) ADDR_9BADA0, 0, 0x30);
						lb_NetSessionFlags = header2.flags;
						lb_NetSessionDifficulty = header2.difficulty;
						strcpy((char*) ADDR_9BADA0, header2.first_name);
						if (header2.version >= 0x10054) {
							strcpy((char*) ADDR_9BADB0, header2.last_name);
							lb_NetSessionMapOrSpeed = header2.map_or_speed;
							lb_NetSessionStartYear = header2.start_year;
						}
					}
				}
			}
			else if (d2_CurrentElementId == buttons[1]) {
				refresh = 1;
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
