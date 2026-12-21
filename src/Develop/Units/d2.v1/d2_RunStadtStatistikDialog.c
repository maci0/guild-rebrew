#if defined(REBREW_GOLD)
typedef struct Gfx {
	float f[10];
} Gfx;

typedef struct Ctrl {
	char pad0[0x48];
	int value_048;
	int disabled;
	char pad50[0x29c];
} Ctrl;

typedef struct GOLD_GUI_WINDOW {
	char unk_000[4];
	short x;
	short y;
	short width;
	short height;
	char unk_00c[0x0c];
	int* list;
	short count;
	char unk_01e[0x0a];
	int surface;
	char unk_02c[0x218];
	int limit;
	int scroll;
	char scroll_state[0x18];
	int step;
	char unk_268[4];
	int id;
	char unk_270[0x0c];
	short font;
	char unk_27e[2];
	int active;
	char unk_284[0x114];
	int margin[4];
	int child[3];
	char unk_3b4[4];
	int control[3];
} GOLD_GUI_WINDOW;

typedef struct CityEntry {
	char pad[0x2f4];
} CityEntry;

typedef short D2_TEXT_COORD;

extern unsigned short g_6f2f88;
extern unsigned char g_6f1bc5;
extern struct CityEntry g_7e3f60[1];
extern int g_770ae0;
extern float g_6f1b9c;
extern int g_6ed938;
extern struct Ctrl* g_f8f080;
extern GOLD_GUI_WINDOW g_f8f120[1];
extern int g_f8a668;
extern int g_14673a0;
extern int g_6f22a0;

int d2_TutorialAllowsFlag(int a1);
void d2_DispatchTutorialInput(int a, int b, int c, int d);
int d2_LoadForm(short x, short y, char* name);
void d2_SetOverlayAnimation(int unused_arg, int resource_id);
void d2_CenterTopLevelWindows(int k);
int d2_SetForm(int k, int i);
int io_AppendText(char* format_selector, ...);
float gm_GetCityStatsSummary(char* p);
void d2_DrawCityHistoryCharts(unsigned short flags, Gfx g, int win);
int d2_AddElementToWindow(short x, short y, int image, int window);
void io_FormatTextBuffer(char* output, int format_selector, ...);
int d2_ShowTxt(D2_TEXT_COORD x, D2_TEXT_COORD y, char* text, int win);
void d2_SetElementValue(int id, ...);
void d2_DrawLine(int x0, int y0, int x1, int y1, unsigned char a4, unsigned char a5, unsigned char a6);
int d2_GetControlValue(int slot);
int main_RunFrameLoop(int a0, unsigned int flags);
void d2_FreeWindowSlot(int index);
/* ADDRESS: GOLD 0x005c8050 */
/* ADDRESS: GOLDDE 0x005c7f00 */
void d2_RunStadtStatistikDialog(void)
{
	unsigned char colors[15];
	int y;
	unsigned char* cp;
	int dlg;
	Gfx gfx;
	int items[5];
	char buf[256];
	int row;
	int n;
	int flag;
	int j;
	int count;
	int i;

	colors[0] = 0x33;
	colors[1] = 0x33;
	colors[2] = 0x33;
	colors[3] = 0x10;
	colors[4] = 0xee;
	colors[5] = 0x10;
	colors[6] = 0xee;
	colors[7] = 0x10;
	colors[8] = 0x10;
	colors[9] = 0xee;
	colors[10] = 0xee;
	colors[11] = 0x00;
	colors[12] = 0xee;
	colors[13] = 0x10;
	colors[14] = 0xee;
	if (g_6f2f88 == 0) {
		g_6f2f88 = 1;
	}
	if (!d2_TutorialAllowsFlag(0x10)) {
		return;
	}
	d2_DispatchTutorialInput(0x0c, 0, 0, 0);
	dlg = d2_LoadForm(0, 0, "panel\\statistik_stadt");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterTopLevelWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) 0x1f0e, (char*) &g_7e3f60[g_6f1bc5], &g_770ae0);
	gm_GetCityStatsSummary((char*) gfx.f);
	d2_SetForm(dlg, 2);
	io_AppendText((char*) 0x1f14, (int) g_6f1b9c);
	n = (int) ((gfx.f[9] + 1.0) * 2.5);
	if (n > 4) {
		n = 4;
	}
	io_AppendText((char*) 0x1f15, n + 0x1f16);
	n = (int) (gfx.f[2] * 5.0f);
	if (n > 4) {
		n = 4;
	}
	io_AppendText((char*) 0x1f1b, n + 0x1f1c);
	io_AppendText((char*) 0x1f21, (int) (gfx.f[1] * 100.0f > 0.0 ? gfx.f[1] * 100.0f : 0.0));
	n = (int) ((gfx.f[3] > 0.0 ? gfx.f[3] : 0.0) * 100.0);
	io_AppendText((char*) 0x1f22, n);
	d2_SetForm(dlg, 3);
	d2_DrawCityHistoryCharts(g_6f2f88, gfx, g_6ed938);
	d2_SetForm(dlg, 4);
	for (row = 0; row < 5; row++) {
		flag = (1 << row) & (unsigned short) (*(int*) &g_6f2f88);
		flag = flag != 0;
		n = d2_AddElementToWindow(5, row * 30 + 5, 0, g_6ed938);
		items[row] = n;
		io_FormatTextBuffer(buf, row + 0x1f25);
		d2_ShowTxt(0x19, row * 30 + 4, buf, g_6ed938);
		g_f8f080[n].disabled = 1;
		g_f8f080[n].value_048 = 1;
		d2_SetElementValue(n, flag);
		for (j = 0; j < 10; j++) {
			d2_DrawLine(
				g_f8f120[g_6ed938].width - 1,
				row * 30 + 9 + j,
				g_f8f120[g_6ed938].width - 0xb,
				row * 30 + 9 + j,
				colors[row * 3],
				colors[row * 3 + 1],
				colors[row * 3 + 2]
			);
		}
	}
	g_f8a668 = -1;
	do {
		if (g_f8a668 != -1) {
			g_6f2f88 = 0;
			for (i = 0; i < 5; i++) {
				g_6f2f88 |= d2_GetControlValue(items[i]) ? (1 << i) : 0;
			}
			d2_SetForm(dlg, 3);
			d2_DrawCityHistoryCharts(g_6f2f88, gfx, g_6ed938);
		}
		if (g_14673a0 != 0) {
			g_6f22a0 = 1;
		}
	} while (main_RunFrameLoop((int) d2_RunStadtStatistikDialog, 0x657c7) != 0);
	d2_FreeWindowSlot(dlg);
	d2_DispatchTutorialInput(0x0c, 0, 1, 0);
}
#else
/* Float block handed to d2_DrawCityHistoryCharts and filled by gm_GetCityStatsSummary. */
#include "Develop/DieGildeAddOn/game/game_data.h"
typedef struct Gfx {
	float f[10];
} Gfx;
/* SIZE 0x28 */

/* Draw entity: 0x2f4 bytes in the g_1015ea0 table. */
typedef struct Ent {
	char pad0[0x58];
	int x58; /* 0x058 */
	int x5c; /* 0x05c */
	char pad60[0x294];
} Ent;
/* SIZE 0x2f4 */

#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/Units/d2.v1/d2_window_view.h"
extern unsigned short d2_CityStatsSeriesMask;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern double dbl_2_5;

int d2_TutorialAllowsFlag(int a);
void d2_DispatchTutorialInput(int a, int b, int c, int d);
char* d2_LoadForm(int a, int b, char* name);
void d2_CenterDialogWindows(char* dlg);
void d2_SetForm(char* dlg, int page);
void d2_SetOverlayAnimation(int a, int b);
int io_AppendText(char*, ...);
float gm_GetCityStatsSummary(Gfx* g);
void d2_DrawCityHistoryCharts(unsigned short flags, Gfx g, int rec);
char* d2_AddElementToWindow(int x, int y, int id, int layer);
void d2_DrawLine(int x1, int y1, int x2, int y2, int r, int g, int b);
void io_FormatTextBuffer(char* buf, int id, ...);
int d2_GetControlValue(int id);
int main_RunFrameLoop(void* handler_fn, int flags);
void d2_DestroyForm(char* dlg);
#include "Develop/Units/d2.v1/d2_gui.h"
extern double dbl_1_0_alt;
extern char gm_CityDisplayNames[];
extern int gm_GameTime;
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
extern double dbl_2_5;
#define STATS_FORM "panel\\statistik_stadt"
#define STATS_VALUE_05C (*(int*) (d2_Controls + n * 0x2ec + 0x4c))
#define STATS_VALUE_058 (*(int*) (d2_Controls + n * 0x2ec + 0x48))
#define STATS_WINDOW_WIDTH (((GOLD_GUI_WINDOW*) d2_Windows)[d2_CurrentWindowId].width)
#define STATS_POSITIVE_VALUE gfx.f[3]
#define dbl_1_0 dbl_1_0_alt
#elif defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x5b5b40: addresses read from its body (D18) */
#else
#endif
#if !defined(REBREW_GOLD)
#define STATS_FORM "panel\\statistik_stadt"
#define STATS_VALUE_05C (((D2_CONTROL_TL*) d2_Controls)[n].value_05c)
#define STATS_VALUE_058 (((D2_CONTROL_TL*) d2_Controls)[n].value_058)
#define STATS_WINDOW_WIDTH (((D2_WIN*) d2_Windows)[d2_CurrentWindowId].width)
#define STATS_POSITIVE_VALUE gfx.f[3]
#endif
/* ADDRESS: GOLDTL 0x005d42e0 */
/* ADDRESS: GOLDDETL 0x005b5b40 */
void d2_RunStadtStatistikDialog(void)
{
	unsigned char colors[15];
	char* dlg;
	Gfx gfx;
	int items[5];
	char buf[256];
	int row;
	int i;
	int n;
	int j;
	int mask;

	colors[0] = 0x33;
	colors[1] = 0x33;
	colors[2] = 0x33;
	colors[3] = 0x10;
	colors[4] = 0xee;
	colors[5] = 0x10;
	colors[6] = 0xee;
	colors[7] = 0x10;
	colors[8] = 0x10;
	colors[9] = 0xee;
	colors[10] = 0xee;
	colors[11] = 0x00;
	colors[12] = 0xee;
	colors[13] = 0x10;
	colors[14] = 0xee;
	if (d2_CityStatsSeriesMask == 0) {
		d2_CityStatsSeriesMask = 1;
	}
	if (!d2_TutorialAllowsFlag(0x10)) {
		return;
	}
	d2_DispatchTutorialInput(0xc, 0, 0, 0);
	dlg = d2_LoadForm(0, 0, STATS_FORM);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1f0e), (int) gm_ActiveTownIndex * 0x2f4 + (int) gm_CityDisplayNames, (int) &gm_GameTime);
	gm_GetCityStatsSummary(&gfx);
	d2_SetForm(dlg, 2);
	io_AppendText((char*) (0x1f14), (int) gm_CityPopulation);
	n = ((gfx.f[9] + dbl_1_0) * dbl_2_5);
	if (n > 4) {
		n = 4;
	}
	io_AppendText((char*) (0x1f15), n + 0x1f16);
	n = (gfx.f[2] * 5.0f);
	if (n > 4) {
		n = 4;
	}
	io_AppendText((char*) (0x1f1b), n + 0x1f1c);
	io_AppendText((char*) (0x1f21), (int) (gfx.f[1] * 100.0f > 0.0 ? gfx.f[1] * 100.0f : 0.0));
	n = ((gfx.f[3] > 0.0 ? STATS_POSITIVE_VALUE : 0.0) * dbl_100_0);
	io_AppendText((char*) (0x1f22), n);
	d2_SetForm(dlg, 3);
	d2_DrawCityHistoryCharts(d2_CityStatsSeriesMask, gfx, d2_CurrentWindowId);
	d2_SetForm(dlg, 4);
	for (row = 0; row < 5; row++) {
		mask = (1 << row) & (unsigned short) *(int*) &d2_CityStatsSeriesMask;
		mask = mask != 0;
		n = d2_AddElementToWindow(5, row * 30 + 5, 2, d2_CurrentWindowId);
		items[row] = n;
		io_FormatTextBuffer(buf, row + 0x1f25);
		d2_ShowTxt(0x19, row * 30 + 4, buf, d2_CurrentWindowId);
		STATS_VALUE_05C = 1;
		STATS_VALUE_058 = 1;
		d2_SetElementValue(n, mask);
		for (j = 0; j < 10; j++) {
			((void (*)(int, int, int, int, unsigned char, unsigned char, unsigned char)) d2_DrawLine)(
				STATS_WINDOW_WIDTH - 1,
				row * 30 + 9 + j,
				STATS_WINDOW_WIDTH - 0xb,
				row * 30 + 9 + j,
				colors[row * 3],
				colors[row * 3 + 1],
				colors[row * 3 + 2]
			);
		}
	}
	d2_DialogButtonAction = -1;
	for (;;) {
		if (d2_DialogButtonAction != -1) {
			d2_CityStatsSeriesMask = 0;
			for (i = 0; i < 5; i++) {
				d2_CityStatsSeriesMask |= d2_GetControlValue(items[i]) ? (1 << i) : 0;
			}
			d2_SetForm(dlg, 3);
			d2_DrawCityHistoryCharts(d2_CityStatsSeriesMask, gfx, d2_CurrentWindowId);
		}
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (!main_RunFrameLoop(d2_RunStadtStatistikDialog, 0x657c7)) {
			break;
		}
	}
	d2_DestroyForm(dlg);
	d2_DispatchTutorialInput(0xc, 0, 1, 0);
}
#endif
