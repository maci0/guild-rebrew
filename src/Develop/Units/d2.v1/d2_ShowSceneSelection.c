typedef struct SceneEntry {
	int fields[3];
	int image;
} SceneEntry;
typedef struct WindowElement {
	char prefix[0x14];
	short width;
	short height;
	char suffix[0x2d4];
} WindowElement;
typedef struct Player {
	int id;
	int suffix;
	int unused;
	int icon;
	char flag;
	char pad;
	char first[16];
	char second[1];
} Player;
typedef struct Element {
	char pad0[0x14];
	short x, height;
	char pad1[0x10];
	int marked;
	char pad2[0x20];
	int enabled;
	char pad3[0x170];
	int kind;
	char pad4[0x128];
} Element;

extern int d2_NetLobbyReadyButtonId;
extern int g_62aa80;
extern int d2_NetLobbyLeaveBtnId;
extern int d2_NetLobbyForm, d2_CurrentWindowId, g_6f5e00, g_6f5ea0;
#include "Develop/DieGildeAddOn/command/lobbycommands.h"
#include "Develop/Units/vfs/txt_text_ids.h"
extern char* d2_Controls;
extern int* g_6f267c;
extern int g_6f5e2c;
extern char str_dollar_C[];
extern unsigned char g_6f5e30;
extern unsigned char g_6f5e2b;
extern unsigned char g_6f5e31;
extern char g_6f5e32[];
extern char g_6f5e42[];
extern int g_6f5e80[8];
extern SceneEntry* g_6f5e78;

extern SceneEntry* lb_GetPlayerRecord(int);
extern int d2_SetForm(int, int);
extern void io_AppendText(const char*);
extern int d2_AddElementToWindow(short, short, int, int);
extern int sprintf(char*, const char*, ...);
extern int d2_ShowTxt(short, short, const char*, int);

void d2_CreateButtonRow(int, int, int*, int, ...);
char* strcat(char* dest, const char* src);

/* ADDRESS: GOLD 0x0058ac10 */
/* ADDRESS: GOLDDE 0x0058a940 */
void d2_ShowPlayerSelectionForm(void)
{
	d2_SetForm(d2_NetLobbyForm, 4);
	d2_CreateButtonRow(
		d2_CurrentWindowId,
		0,
		&d2_NetLobbyReadyButtonId,
		2,
		(int) txt_TextEntries[17034],
		(int) txt_TextEntries[17035]
	);
	d2_SetForm(d2_NetLobbyForm, 8);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, &d2_NetLobbyLeaveBtnId, 1, (int) txt_TextEntries[17036]);
	if (d2_BrowserSelectedHost.slot_state == 0x7f) {
		*(int*) ((char*) ((int*) d2_Controls) + g_62aa80 * 748 + 0x3c) = 1;
	}
}

/* ADDRESS: GOLD 0x0058ae70 */
/* ADDRESS: GOLDDE 0x0058aba0 */
void d2_ShowSceneSelectionInfo(void)
{
	char text[256];
	SceneEntry* scene;
	int element;
	int x;
	register int y;
	register int lineHeight;
	const char* value;

	scene = lb_GetPlayerRecord(g_6f267c[g_6f5ea0 + 1]);
	if (scene != 0) {
		g_6f5e2c = scene->image;
	}

	d2_SetForm(d2_NetLobbyForm, 3);
	io_AppendText(str_dollar_C);
	element = d2_AddElementToWindow(5, 10, g_6f5e2c + 0x59a, d2_CurrentWindowId);
	x = ((WindowElement*) d2_Controls)[element].width + 15;

	value = g_6f5e30 == 0 ? txt_TextEntries[277] : txt_TextEntries[287];
	sprintf(text, "%s %s %s", value, g_6f5e32, g_6f5e42);
	element = d2_ShowTxt(x, 10, text, d2_CurrentWindowId);
	y = 10;
	lineHeight = ((WindowElement*) d2_Controls)[element].height + 2;
	y += lineHeight;

	if (g_6f5e30 == 1) {
		value = txt_TextEntries[399 + g_6f5e2b];
	}
	else {
		value = txt_TextEntries[304 + g_6f5e2b];
	}

	sprintf(text, "%s: %s", txt_TextEntries[17032], value);
	d2_ShowTxt(x, y, text, d2_CurrentWindowId);
	sprintf(text, "%s: %s", txt_TextEntries[17033], txt_TextEntries[1158 + g_6f5e31]);
	y += lineHeight;
	d2_ShowTxt(x, y, text, d2_CurrentWindowId);
}

/* ADDRESS: GOLD 0x0058b070 */
/* ADDRESS: GOLDDE 0x0058ada0 */
void d2_ShowScenePlayerList(void)
{
	char text[256];
	int y = 10;
	int i;
	Player* player;
	int index;
	char* label;

	d2_SetForm(d2_NetLobbyForm, 1);
	io_AppendText(str_dollar_C);
	i = 0;
	do {
		player = (Player*) lb_GetPlayerRecord(g_6f267c[i + 1]);
		if (player != 0) {
			index = d2_AddElementToWindow(5, y, player->icon + 0x59a, d2_CurrentWindowId);
			label = player->flag == 0 ? txt_TextEntries[277] : txt_TextEntries[287];
			sprintf(text, "%s %s %s ", label, player->first, player->second);
			if (player->suffix != 0) {
				strcat(text, txt_TextEntries[17037]);
			}
			d2_ShowTxt(((Element*) d2_Controls)[index].x + 10, y, text, d2_CurrentWindowId);
			y += ((Element*) d2_Controls)[index].height + 5;
			g_6f5e80[i] = index;
			if (player == g_6f5e78) {
				g_6f5ea0 = i;
			}
			else {
				((Element*) d2_Controls)[index].enabled = 1;
				((Element*) d2_Controls)[index].kind = 3;
			}
			if (g_6f5e00 == player->id) {
				((Element*) d2_Controls)[index].marked = 1;
			}
		}
	} while (++i < 8);
}
