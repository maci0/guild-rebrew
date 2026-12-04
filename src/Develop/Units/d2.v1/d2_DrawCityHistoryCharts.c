extern char g_67d444[];
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern unsigned char d2_PlotRadius;
extern int d2_CurrentWindowId;
extern int d2_WindowMetricsView;
extern int g_1015f50;
extern unsigned char *d2_Controls;
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern float g_6628bc;
extern float g_662924;
extern float g_66293c;
extern float g_662a98;
extern float flt_0_25;
extern char str_fmt_i[3];

typedef struct {
	int f[10];
} Arg;

typedef struct {
	float f[10];
} Gfx;

typedef struct {
	char out[12];
	int src[4];
	char buf[0x10];
} Loc;

void __cdecl d2_ClearPaintbox(void);
void __cdecl d2_DrawLine(int, int, int, int, int, int, int);
int __cdecl d2_EqualizeWindowButtonWidths(int, int, char *, int);
int __cdecl d2_MeasureTextWidth(char *, int);
void __cdecl gm_PackGameTime(int *, char *);
int __cdecl d2_DrawHistoryGraph(Arg, int, int);
void __cdecl io_FormatTextBuffer(char *, char *, ...);

#if defined(REBREW_GOLD)
#define CHART_WIDTH (*(short*) ((char*) d2_Controls + id * 0x2ec + 0x14))
#define CHART_VALUE (*(int*) ((char*) d2_Controls + id * 0x2ec + 0x60))
#define CHART_WINDOW_WIDTH (*(short*) (0xf8f128 + win * 0x3c4))
#define CHART_WINDOW_HEIGHT (*(short*) (0xf8f12a + win * 0x3c4))
#define g_66293c (*(float*) 0x5eb81c)
#define g_6628bc flt_0_25
#define g_662924 (*(float*) 0x5eb804)
#define g_67d444 (str_fmt_i[0])
#define CHART_PERCENT ((char*) 0x62d43c)
#define d2_EqualizeWindowButtonWidths ((int (__cdecl *)(int, int, char*, int)) 0x473640)
#define d2_MeasureTextWidth ((int (__cdecl *)(char*, int)) 0x46ea00)
#else
#define CHART_WIDTH (*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[id].width)))
#define CHART_VALUE (*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[id].value_070)))
#define CHART_WINDOW_WIDTH (*(int*) ((char*) &d2_WindowMetricsView + win * 0x3cc))
#define CHART_WINDOW_HEIGHT (*(int*) ((char*) &g_1015f50 + win * 0x3cc))
#define CHART_PERCENT "%i%"
#endif

/* ADDRESS: GOLDTL 0x005d3d90 */
/* ADDRESS: GOLDDE 0x005b55f0 */
void __cdecl d2_DrawCityHistoryCharts(unsigned short flags, Gfx g, int win)
{
	unsigned char saved;
	int m;
	int h;
	Loc loc;
	int w;
	int step;
	int i;
	int n;
	int id;
	int x1;
	int x2;
	int d;
	float y;

	m = 0;
	saved = d2_PlotRadius;
	d2_ClearPaintbox();
	d2_ClearWindowChildren(win, 1);
	d2_PlotRadius = 1;
	w = CHART_WINDOW_WIDTH;
	h = CHART_WINDOW_HEIGHT;
	step = (w - 0x69) / 16;
	if (flags & 1)
		m = d2_DrawHistoryGraph(*(Arg *) &g, w - 1, h);
	d2_PlotRadius = 1;
	if (flags & 2)
		d2_DrawMoodHistoryGraph(*(Arg *) &g, w - 1, h);
	if (flags & 4)
		d2_DrawRedHistoryGraph(*(GRAPH_VALUE *) &g, w - 1, h);
	if (flags & 8)
		d2_DrawYellowHistoryGraph(*(GRAPH_VALUE *) &g, w - 1, h);
	if (flags & 0x10)
		d2_DrawMagentaHistoryGraph(*(GRAPH_VALUE *) &g, w - 1, h);
	d2_PlotRadius = 0;
	d2_DrawLine(0x2d, 8, 0x2d, h - 0x13, 0x10, 0x10, 0x10);
	d2_DrawLine(0x2d, h - 0x13, w - 0x3b, h - 0x13, 0x10, 0x10, 0x10);
	y = (float) h - g_66293c;
	for (i = 0; i < 4; i++) {
		n = ((float) i * g_6628bc * y + g_662924);
		d2_DrawLine(0x28, n, 0x2d, n, 0x10, 0x10, 0x10);
	}
	for (i = 0, n = 0x64; n > 0; i++, n -= 0x19) {
		io_FormatTextBuffer(loc.buf, CHART_PERCENT, n);
		id = d2_EqualizeWindowButtonWidths(3, ((float) i * g_6628bc * y + 5.0f), loc.buf, d2_CurrentWindowId);
		CHART_WIDTH = 0x23;
		CHART_VALUE = 1;
	}
	if (m != 0) {
		x1 = w - 0x3c;
		d2_DrawLine(x1, 8, x1, h - 0x13, 0x10, 0x10, 0x10);
		x2 = w - 0x37;
		d2_DrawLine(x2, 8, x1, 8, 0x10, 0x10, 0x10);
		d2_DrawLine(x2, (h - 0x1e) / 2 + 8, x1, (h - 0x1e) / 2 + 8, 0x10, 0x10, 0x10);
		io_FormatTextBuffer(loc.buf, (char *) &g_67d444, m);
		d = d2_MeasureTextWidth(loc.buf, 0x55) + 2;
		id = d2_EqualizeWindowButtonWidths(x1, 5, loc.buf, d2_CurrentWindowId);
		CHART_WIDTH = d;
		CHART_VALUE = 1;
		io_FormatTextBuffer(loc.buf, (char *) &g_67d444, m / 2);
		id = d2_EqualizeWindowButtonWidths(x1, (h - 0x1e) / 2 + 5, loc.buf, d2_CurrentWindowId);
		CHART_WIDTH = d;
		CHART_VALUE = 1;
	}
	loc.src[0] = gm_GameTime;
	loc.src[1] = gm_GameTimeHour;
	loc.src[2] = gm_GameTimeSliceDword;
	*(short *) ((char *) loc.src + 0xc) = gm_GameTimeTailWord;
	gm_PackGameTime(loc.src, loc.out);
	if (loc.out[1] == 1) {
		io_FormatTextBuffer(loc.buf, (char *) &g_67d444, *(short *) (loc.out + 2));
		d = d2_MeasureTextWidth(loc.buf, 0x55);
		id = d2_EqualizeWindowButtonWidths(step * 16 + 0x2d, h - 0xd, loc.buf, d2_CurrentWindowId);
		CHART_WIDTH = d;
	}
	loc.src[0]--;
	gm_PackGameTime(loc.src, loc.out);
	for (i = 0xf; i != 0; i--) {
		n = step * i + 0x2d;
		d2_DrawLine(n, h - 0x13, n, h - 0x10, 0x10, 0x10, 0x10);
		if (loc.out[1] == 1) {
			io_FormatTextBuffer(loc.buf, (char *) &g_67d444, *(short *) (loc.out + 2));
			d = d2_MeasureTextWidth(loc.buf, 0x55);
			id = d2_EqualizeWindowButtonWidths(n, h - 0xd, loc.buf, d2_CurrentWindowId);
			CHART_WIDTH = d;
			d2_DrawLine(n, h - 0x13, n, h - 0xd, 0x10, 0x10, 0x10);
		}
		loc.src[0]--;
		gm_PackGameTime(loc.src, loc.out);
	}
	if (loc.out[1] == 1) {
		io_FormatTextBuffer(loc.buf, (char *) &g_67d444, *(short *) (loc.out + 2));
		d = d2_MeasureTextWidth(loc.buf, 0x55);
		id = d2_EqualizeWindowButtonWidths(0x2d, h - 0xd, loc.buf, d2_CurrentWindowId);
		CHART_WIDTH = d;
	}
	d2_PlotRadius = saved;
}
