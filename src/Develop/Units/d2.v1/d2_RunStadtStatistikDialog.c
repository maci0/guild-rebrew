/* Float block handed to d2_DrawCityHistoryCharts and filled by gm_GetCityStatsSummary. */
typedef struct Gfx {
	float f[10];
} Gfx;
// SIZE 0x28

/* Draw entity: 0x2f4 bytes in the g_1015ea0 table. */
typedef struct Ent {
	char pad0[0x58];
	int x58;             /* 0x058 */
	int x5c;             /* 0x05c */
	char pad60[0x294];
} Ent;
// SIZE 0x2f4

extern char* d2_Controls;
#include "Develop/Units/d2.v1/d2_win.h"
extern char d2_Windows[];
extern int d2_CurrentWindowId;
extern unsigned char gm_ActiveTownIndex;
extern float gm_CityPopulation;
extern unsigned short g_775340;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern int io_RightButtonReleased;
extern int d2_DialogButtonAction;
extern double dbl_1_0;
extern double g_662cc0;
extern float g_662a98;
extern float flt_100_0;
extern double g_662c38;

int __cdecl d2_TutorialAllowsFlag(int a);
void __cdecl d2_DispatchTutorialInput(int a, int b, int c, int d);
char* __cdecl d2_LoadForm(int a, int b, char* name);
void __cdecl d2_CenterDialogWindows(char* dlg);
void __cdecl d2_SetForm(char* dlg, int page);
void __cdecl d2_SetOverlayAnimation(int a, int b);
int __cdecl io_AppendText(char*, ...);
float __cdecl gm_GetCityStatsSummary(Gfx* g);
void __cdecl d2_DrawCityHistoryCharts(unsigned short flags, Gfx g, int rec);
char* __cdecl d2_AddElementToWindow(int x, int y, int id, int layer);
void __cdecl d2_EqualizeWindowButtonWidths(int a, int y, char* text, int rec);
int __cdecl d2_CreateGuiWindow(int id, int mask);
void __cdecl d2_DrawLine(int x1, int y1, int x2, int y2, int r, int g, int b);
void __cdecl io_FormatTextBuffer(char* buf, int id, ...);
int __cdecl d2_GetControlValue(int id);
int __cdecl main_RunFrameLoop(void* fn, int id);
void __cdecl d2_DestroyForm(char* dlg);
#include "Develop/Units/d2.v1/d2_gui.h"
#if defined(REBREW_GOLD)
#define ADDR_7F4C00 0x770ae0
#define ADDR_868080 0x7e3f60
#define STATS_FORM ((char*) 0x62d440)
#define STATS_VALUE_05C (*(int*) (d2_Controls + n * 0x2ec + 0x4c))
#define STATS_VALUE_058 (*(int*) (d2_Controls + n * 0x2ec + 0x48))
#define STATS_WINDOW_WIDTH (*(short*) (0xf8f128 + d2_CurrentWindowId * 0x3c4))
#define STATS_POSITIVE_VALUE gfx.f[1]
#define dbl_1_0 (*(double*) 0x5eb8a8)
#define g_662cc0 (*(double*) 0x5ebaf8)
#define g_662c38 (*(double*) 0x5eba38)
#define d2_EqualizeWindowButtonWidths ((void (__cdecl *)(int, int, char*, int)) 0x473640)
#define d2_CreateGuiWindow ((int (__cdecl *)(int, int)) 0x475ca0)
#elif defined(REBREW_GOLDDE) /* German twin GOLDDE 0x5b5b40: addresses read from its body (D18) */
#define ADDR_7F4C00 0x79cca0
#define ADDR_868080 0x810120
#else
#define ADDR_7F4C00 0x7f4c00
#define ADDR_868080 0x868080
#endif
#if !defined(REBREW_GOLD)
#define STATS_FORM "panel\\statistik_stadt"
#define STATS_VALUE_05C (((D2_CONTROL_TL*) d2_Controls)[n].value_05c)
#define STATS_VALUE_058 (((D2_CONTROL_TL*) d2_Controls)[n].value_058)
#define STATS_WINDOW_WIDTH (((D2_WIN*)d2_Windows)[d2_CurrentWindowId].width)
#define STATS_POSITIVE_VALUE gfx.f[3]
#endif
/* ADDRESS: GOLDTL 0x005d42e0 */
/* ADDRESS: GOLDDE 0x005b5b40 */
void __cdecl d2_RunStadtStatistikDialog(void)
{
	unsigned char colors[15];
	char* cp;
	char* dlg;
	int r;
	int g;
	int b;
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
	if (g_775340 == 0) {
		g_775340 = 1;
	}
	if (!d2_TutorialAllowsFlag(0x10)) {
		return;
	}
	d2_DispatchTutorialInput(0xc, 0, 0, 0);
	dlg = d2_LoadForm(0, 0, STATS_FORM);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1f0e), (int) gm_ActiveTownIndex * 0x2f4 + ADDR_868080, ADDR_7F4C00);
	gm_GetCityStatsSummary(&gfx);
	d2_SetForm(dlg, 2);
	io_AppendText((char*) (0x1f14), (int) gm_CityPopulation);
	n = (int) ((gfx.f[9] + dbl_1_0) * g_662cc0);
	if (n > 4) {
		n = 4;
	}
	io_AppendText((char*) (0x1f15), n + 0x1f16);
	n = (int) (gfx.f[2] * 5.0f);
	if (n > 4) {
		n = 4;
	}
	io_AppendText((char*) (0x1f1b), n + 0x1f1c);
	io_AppendText((char*) (0x1f21), (int) (gfx.f[1] * 100.0f > 0.0 ? gfx.f[1] * 100.0f : 0.0));
	n = (int) ((gfx.f[3] > 0.0 ? STATS_POSITIVE_VALUE : 0.0) * g_662c38);
	io_AppendText((char*) (0x1f22), n);
	d2_SetForm(dlg, 3);
	d2_DrawCityHistoryCharts((unsigned short) g_775340, gfx, d2_CurrentWindowId);
	d2_SetForm(dlg, 4);
	cp = (char*) &colors[1];
	row = 0;
	for (i = 4; i < 0x9a; i += 0x1e) {
		mask = (1 << row) & g_775340;
		mask = mask != 0;
		n = d2_AddElementToWindow(5, i + 1, 2, d2_CurrentWindowId);
		items[row] = n;
		io_FormatTextBuffer(buf, row + 0x1f25);
		d2_EqualizeWindowButtonWidths(0x19, i, buf, d2_CurrentWindowId);
		STATS_VALUE_05C = 1;
		STATS_VALUE_058 = 1;
		d2_CreateGuiWindow(n, mask);
		*(char*) &r = cp[-1];
		*(char*) &g = cp[0];
		*(char*) &b = cp[1];
		for (j = i + 5; j < i + 15; j++) {
			d2_DrawLine(STATS_WINDOW_WIDTH - 1, j,
				STATS_WINDOW_WIDTH - 0xb, j, r, g, b);
		}
		row++;
		cp += 3;
	}
	d2_DialogButtonAction = -1; for (;;) {
		if (d2_DialogButtonAction != -1) {
			g_775340 = 0;
			for (i = 0; i < 5; i++) {
				g_775340 |= d2_GetControlValue(items[i]) ? (1 << i) : 0;
			}
			d2_SetForm(dlg, 3);
			d2_DrawCityHistoryCharts(g_775340, gfx, d2_CurrentWindowId);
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
