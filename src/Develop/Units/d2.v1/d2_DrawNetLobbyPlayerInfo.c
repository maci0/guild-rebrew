#include "Develop/Units/d3/d3_object_view_tl.h"
extern char* lb_LobbyPlayerList;
extern int d2_NetLobbySelectedPlayerIdx;
extern int g_779c6c;
extern int d2_NetLobbyForm;
extern int d2_CurrentWindowId;
#include "Develop/Units/d2.v1/d2_gui.h"
extern int txt_MaleTitleFirst;
extern int txt_FemaleTitleFirst;
extern int g_14a595c[];
extern int g_14a57e0[];
extern int g_14a6538[];
extern int g_14b5d40;
extern int g_14b5d44;
extern unsigned char g_779c70;
extern unsigned char g_779c6b;
extern unsigned char g_779c71;
extern char g_779c72[];
extern char g_779c82[];
#include "Develop/DieGildeAddOn/game/game_data.h"

D3_OBJECT_VIEW_TL* __cdecl d3_GetSceneEntry(int);
int __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_AddElementToWindow(int, int, int, int);
#if defined(REBREW_GOLD)
#define D2_CTRL_WIDTH(idx) (((D2_CONTROL_GOLD*) d2_Controls)[(idx)].width)
#define D2_CTRL_HEIGHT(idx) (((D2_CONTROL_GOLD*) d2_Controls)[(idx)].height)
#define D2_SHOW_TXT_CALL d2_ShowTxt
#else
int __cdecl d2_EqualizeWindowButtonWidths(int, int, char*, int);
#define D2_CTRL_WIDTH(idx) (*(int*)&((D2_CONTROL_TL*)d2_Controls)[(idx)].width)
#define D2_CTRL_HEIGHT(idx) (*(int*)&((D2_CONTROL_TL*)d2_Controls)[(idx)].height)
#define D2_SHOW_TXT_CALL d2_EqualizeWindowButtonWidths
#endif
int __cdecl sprintf(char*, char*, ...);

/* ADDRESS: GOLDTL 0x00593360 */
/* ADDRESS: GOLDDE 0x00579010 */
void __cdecl d2_DrawNetLobbyPlayerInfo(void)
{
	char buf[0x100];
	D3_OBJECT_VIEW_TL* rec;
	int v;
	int i;
	int x;
	int y;
	int z;

	rec = d3_GetSceneEntry(*(int*) (lb_LobbyPlayerList + d2_NetLobbySelectedPlayerIdx * 4 + 4));
	if (rec != 0)
		g_779c6c = rec->f_c;
	d2_SetForm(d2_NetLobbyForm, 3);
	io_AppendText((char*) ((int) str_dollar_C));
	i = D2_CTRL_WIDTH(d2_AddElementToWindow(5, 10, g_779c6c + 0x59a, d2_CurrentWindowId)) + 0xf;
	if (!g_779c70) {
		v = txt_MaleTitleFirst;
	} else {
		v = txt_FemaleTitleFirst;
	}
	sprintf(buf, "%s %s %s", v, g_779c72, g_779c82);
	x = 10;
	y = D2_CTRL_HEIGHT(D2_SHOW_TXT_CALL(i, x, buf, d2_CurrentWindowId)) + 2;
	x = x + y;
	if (g_779c70 == 1)
		v = g_14a595c[g_779c6b];
	else
		v = g_14a57e0[g_779c6b];
	sprintf(buf, "%s: %s", g_14b5d40, v);
	D2_SHOW_TXT_CALL(i, x, buf, d2_CurrentWindowId);
	v = g_14a6538[g_779c71];
	sprintf(buf, "%s: %s", g_14b5d44, v);
	y = x + y;
	D2_SHOW_TXT_CALL(i, y, buf, d2_CurrentWindowId);
}
