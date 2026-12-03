#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_WindowMetricsView[1];
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x14];
	short width;
	char pad16[0x4c - 0x16];
	int value_05c;
	char pad50[0x5c - 0x50];
	int value_06c;
	char pad60[0x1c0 - 0x60];
	int flags_1d0;
	char pad1c4[0x2ec - 0x1c4];
} D2_CONTROL_TL;
#define d2_Controls g_00f8f080
#endif

extern char str_dollar_C[];
extern char gm_EntitySlotTable[];
#include "Develop/DieGildeAddOn/game/game_player.h"
extern float flt_100_0; extern int g_6652f8[];

int __cdecl d2_SetForm(int win, int layer);
#if defined(REBREW_GOLD)
int __cdecl d2_AddElementToWindow(short x, short y, int id, int win);
#else
int __cdecl d2_AddElementToWindow(int x, int y, int id, int win);
#endif
int __cdecl d2_EqualizeWindowButtonWidths(int x, int y, char* text, int win);
void __cdecl d2_SetElementFont(int element, int value);
int __cdecl io_AppendText(char*, ...);
void __cdecl io_FormatTextBuffer(char* buf, char* fmt, ...);
void __cdecl d2_CreateWindowScrollbar(int x, int y, int owner, int other, int arg5,
                           int* id2, int* id1, int* id3);
void __cdecl d2_DrawSegmentedBar(int x0, int y, int len, int t);
void __cdecl d2_FormatWorkerFullName(void* a1, void* a2);
void __cdecl d2_FormatCandidateRolePair(char* o, char* buf);

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x571c90: addresses read from its body (D18) */
#define ADDR_1016198 0xfbb5f8
#define ADDR_1015F50 0xfbb3b0
#elif defined(REBREW_GOLD)
#define ADDR_1016198 0xf8f368
#define ADDR_1015F50 0xf8f12a
#else
#define ADDR_1016198 0x1016198
#define ADDR_1015F50 0x1015f50
#endif
#if defined(REBREW_GOLD)
#define CARD_WINDOW_STRIDE 0x3c4
#define CARD_ROW_HEIGHT(w) (*(short*)((w) * CARD_WINDOW_STRIDE + ADDR_1015F50))
#define CARD_WINDOW_WIDTH(w) (*(short*)((w) * CARD_WINDOW_STRIDE + (int)d2_WindowMetricsView))
#define CARD_CONTROL_WIDTH(id) (((D2_CONTROL_TL*)d2_Controls)[id].width)
#else
#define CARD_WINDOW_STRIDE 0x3cc
#define CARD_ROW_HEIGHT(w) (*(int*)((w) * CARD_WINDOW_STRIDE + ADDR_1015F50))
#define CARD_WINDOW_WIDTH(w) (*(int*)((w) * CARD_WINDOW_STRIDE + (int)d2_WindowMetricsView))
#define CARD_CONTROL_WIDTH(id) (*(int*)(((char*)&((D2_CONTROL_TL*)d2_Controls)[id].width)))
#endif

#if defined(REBREW_GOLD)
#define d2_EqualizeWindowButtonWidths d2_ShowTxt
#endif

/* ADDRESS: GOLDTL 0x0058bfd0 */
/* ADDRESS: GOLDDE 0x00571c90 */
void __cdecl d2_RenderCandidateStatCards(int* ctx)
{
	int i;
	int saved;
	int n;
	int* v1;
	int v9;
	int v10;
	int v11;
	char buf[256];
	char buf2[256];
	int e;
	int j;
	int h;
	int y;
	int* r;

	n = 0;
	v1 = (int*) ctx[7];
	i = g_6652f8[v1[0]];
	if (i > 0) {
		e = 0;
		r = ctx + 0xc;
		do {
			if (*(int*) ((char*) v1[4] + e) != -1) {
				r[-1] = v1[4] + e;
				n++;
				h = *(int*) ((char*) v1[4] + e);
				r[-2] = -1;
				r[0] = h;
				r += 3;
			}
			e += 0x44;
		} while (--i);
	}
	if (n < 8) {
		r = ctx + n * 3 + 0xc;
		i = 8 - n;
		do {
			r[-1] = 0;
			*r = -1;
			r[-2] = -1;
			r += 3;
		} while (--i);
	}
	saved = *(int*) (ctx[2] * CARD_WINDOW_STRIDE + ADDR_1016198);
	d2_SetForm(ctx[0], 2);
	io_AppendText(str_dollar_C);
	d2_SetForm(ctx[0], 3);
	io_AppendText(str_dollar_C);
	d2_SetForm(ctx[0], 5);
	io_AppendText(str_dollar_C);
	d2_CreateWindowScrollbar(0, 0, ctx[4], ctx[2], CARD_ROW_HEIGHT(ctx[2]),
	             &v9, &v11, &v10);
	d2_SetForm(ctx[0], 2);
	i = 0;
	if (n > 0) {
		r = ctx + 0xb;
		do {
			h = CARD_WINDOW_WIDTH(ctx[2]);
			y = (h - *(short*) (d2_FileObjTable + 0x2399c)) / 2;
			r[-1] = d2_AddElementToWindow(y,
			                     CARD_ROW_HEIGHT(ctx[2]) * i + 2,
			                     0x6c7, ctx[2]);
			h = d2_AddElementToWindow(y + 2,
			                 CARD_ROW_HEIGHT(ctx[2]) * i + 4,
			                 *(int*) (*r + 0x3c), ctx[2]);
			r[-1] = h;
			*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[h].value_05c)) = 1;
			*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[r[-1]].flags_1d0)) = 3;
			d2_FormatWorkerFullName((void*) *r, buf);
			d2_FormatCandidateRolePair((char*) *r, buf2);
			y = CARD_ROW_HEIGHT(ctx[2]) * i + 0x38;
			h = d2_EqualizeWindowButtonWidths(0, y, buf, ctx[2]);
			*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[h].value_06c)) = 1;
			CARD_CONTROL_WIDTH(h) =
			    CARD_WINDOW_WIDTH(ctx[2]);
			d2_SetElementFont(h, 0x54);
			y += 0xd;
			h = d2_EqualizeWindowButtonWidths(0, y, buf2, ctx[2]);
			*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[h].value_06c)) = 1;
			CARD_CONTROL_WIDTH(h) =
			    CARD_WINDOW_WIDTH(ctx[2]);
			d2_SetElementFont(h, 0x54);
			y += 0x12;
			j = 0;
			do {
				io_FormatTextBuffer(buf, "%s:", 0x16b7 + j);
				h = d2_EqualizeWindowButtonWidths(0x28, y, buf, ctx[2]);
				CARD_CONTROL_WIDTH(h) = 0x12c;
				d2_SetElementFont(h, 0x54);
				d2_DrawSegmentedBar(0xa0, y,
				             *(unsigned char*) (*r + 0x24 + j), 0x4df);
				j++;
				y += 0xd;
			} while (j < 5);
			i++;
			r += 3;
		} while (i < n);
	}
	*(int*) (ctx[2] * CARD_WINDOW_STRIDE + ADDR_1016198) = saved;
	d2_SetForm(ctx[0], 5);
	io_AppendText(str_dollar_C);
	io_FormatTextBuffer(buf, "%1N3",
	             *(unsigned short*) (gm_EntitySlotTable +
	                                 (unsigned int) gm_LocalPlayerSlot * 0x21c));
	io_AppendText("$7<$R%s$0<$4>$L%s$A$0>", 0x4101, buf);
	io_FormatTextBuffer(buf, "AD %i", *(unsigned short*) ((char*) v1 + 0xa) + 0x578);
	io_AppendText("$7<$R%s$0<$4>$L%s$A$0>", 0x4102, buf);
	io_FormatTextBuffer(buf, "%i %%",
	             (int) ((float) *(unsigned char*) ((char*) v1 + 0xc) *
	                    0.0039215689f * flt_100_0));
	io_AppendText("$7<$R%s$0<$4>$L%s$A$0>", 0x4103, buf);
}
