#include "Develop/DieGildeAddOn/game/game_data.h"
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
#endif

#include "Develop/DieGildeAddOn/game/game_player.h"
extern float flt_100_0;

int d2_SetForm(int win, int layer);
#if defined(REBREW_GOLD)
int d2_AddElementToWindow(short x, short y, int id, int win);
#else
int d2_AddElementToWindow(int x, int y, int id, int win);
#endif
int d2_EqualizeWindowButtonWidths(int x, int y, char* text, int win);
void d2_SetElementFont(int element, int value);
int io_AppendText(char*, ...);
void io_FormatTextBuffer(char* buf, char* fmt, ...);
#include "Develop/Units/d2.v1/d2_window_scrollbar.h"

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x571c90: addresses read from its body (D18) */
#define CARD_SCROLL_POSITION_BASE 0xfbb5f8
#define CARD_WINDOW_HEIGHT_BASE 0xfbb3b0
#elif defined(REBREW_GOLD)
#define CARD_SCROLL_POSITION_BASE 0xf8f368
#define CARD_WINDOW_HEIGHT_BASE 0xf8f12a
#else
#define CARD_SCROLL_POSITION_BASE 0x1016198
#define CARD_WINDOW_HEIGHT_BASE 0x1015f50
#endif
#if defined(REBREW_GOLD)
#define CARD_WINDOW_STRIDE 0x3c4
#define CARD_ROW_HEIGHT(w) (*(short*) ((w) * CARD_WINDOW_STRIDE + CARD_WINDOW_HEIGHT_BASE))
#define CARD_WINDOW_WIDTH(w) (*(short*) ((w) * CARD_WINDOW_STRIDE + (int) d2_WindowMetricsView))
#define CARD_CONTROL_WIDTH(id) (((D2_CONTROL_TL*) d2_Controls)[id].width)
#else
#define CARD_WINDOW_STRIDE 0x3cc
#define CARD_ROW_HEIGHT(w) (*(int*) ((w) * CARD_WINDOW_STRIDE + CARD_WINDOW_HEIGHT_BASE))
#define CARD_WINDOW_WIDTH(w) (*(int*) ((w) * CARD_WINDOW_STRIDE + (int) d2_WindowMetricsView))
#define CARD_CONTROL_WIDTH(id) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[id].width)))
#endif

#if defined(REBREW_GOLD)
#define d2_EqualizeWindowButtonWidths d2_ShowTxt
#endif

/* ADDRESS: GOLDTL 0x0058bfd0 */
/* ADDRESS: GOLDDE 0x00571c90 */
void d2_RenderCandidateStatCards(int* ctx)
{
	int i;
	int saved_scroll;
	int candidate_count;
	int* candidate_group;
	int down_button_id;
	int count_label_id;
	int up_button_id;
	char display_text[256];
	char role_text[256];
	int record_offset;
	int stat_index;
	int h;
	int y;
	int* row_cursor;

	candidate_count = 0;
	candidate_group = (int*) ctx[7];
	i = gm_PowerOfTwoMasks[candidate_group[0]];
	if (i > 0) {
		record_offset = 0;
		row_cursor = ctx + 0xc;
		do {
			if (*(int*) ((char*) candidate_group[4] + record_offset) != -1) {
				row_cursor[-1] = candidate_group[4] + record_offset;
				candidate_count++;
				h = *(int*) ((char*) candidate_group[4] + record_offset);
				row_cursor[-2] = -1;
				row_cursor[0] = h;
				row_cursor += 3;
			}
			record_offset += 0x44;
		} while (--i);
	}
	if (candidate_count < 8) {
		row_cursor = ctx + candidate_count * 3 + 0xc;
		i = 8 - candidate_count;
		do {
			row_cursor[-2] = -1;
			*row_cursor = -1;
			row_cursor[-1] = 0;
			row_cursor += 3;
		} while (--i);
	}
	saved_scroll = *(int*) (ctx[2] * CARD_WINDOW_STRIDE + CARD_SCROLL_POSITION_BASE);
	d2_SetForm(ctx[0], 2);
	io_AppendText(str_dollar_C);
	d2_SetForm(ctx[0], 3);
	io_AppendText(str_dollar_C);
	d2_SetForm(ctx[0], 5);
	io_AppendText(str_dollar_C);
	D2_WINDOW_SCROLLBAR(0, 0, ctx[4], ctx[2], CARD_ROW_HEIGHT(ctx[2]), &down_button_id, &up_button_id, &count_label_id);
	d2_SetForm(ctx[0], 2);
	i = 0;
	if (candidate_count > 0) {
		row_cursor = ctx + 0xb;
		do {
			h = CARD_WINDOW_WIDTH(ctx[2]);
			y = (h - *(short*) (d2_FileObjTable + 0x2399c)) / 2;
			row_cursor[-1] = d2_AddElementToWindow(y, CARD_ROW_HEIGHT(ctx[2]) * i + 2, 0x6c7, ctx[2]);
			h = d2_AddElementToWindow(y + 2, CARD_ROW_HEIGHT(ctx[2]) * i + 4, *(int*) (*row_cursor + 0x3c), ctx[2]);
			row_cursor[-1] = h;
			*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[h].value_05c)) = 1;
			*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[row_cursor[-1]].flags_1d0)) = 3;
			d2_FormatWorkerFullName((void*) *row_cursor, display_text);
			d2_FormatCandidateRolePair((char*) *row_cursor, role_text);
			y = CARD_ROW_HEIGHT(ctx[2]) * i + 0x38;
			h = d2_EqualizeWindowButtonWidths(0, y, display_text, ctx[2]);
			*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[h].value_06c)) = 1;
			CARD_CONTROL_WIDTH(h) = CARD_WINDOW_WIDTH(ctx[2]);
			d2_SetElementFont(h, 0x54);
			y += 0xd;
			h = d2_EqualizeWindowButtonWidths(0, y, role_text, ctx[2]);
			*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[h].value_06c)) = 1;
			CARD_CONTROL_WIDTH(h) = CARD_WINDOW_WIDTH(ctx[2]);
			d2_SetElementFont(h, 0x54);
			y += 0x12;
			stat_index = 0;
			do {
				io_FormatTextBuffer(display_text, "%s:", 0x16b7 + stat_index);
				h = d2_EqualizeWindowButtonWidths(0x28, y, display_text, ctx[2]);
				CARD_CONTROL_WIDTH(h) = 0x12c;
				d2_SetElementFont(h, 0x54);
				d2_DrawSegmentedBar(0xa0, y, *(unsigned char*) (*row_cursor + 0x24 + stat_index), 0x4df);
				stat_index++;
				y += 0xd;
			} while (stat_index < 5);
			i++;
			row_cursor += 3;
		} while (i < candidate_count);
	}
	*(int*) (ctx[2] * CARD_WINDOW_STRIDE + CARD_SCROLL_POSITION_BASE) = saved_scroll;
	d2_SetForm(ctx[0], 5);
	io_AppendText(str_dollar_C);
	io_FormatTextBuffer(
		display_text,
		"%1N3",
		*(unsigned short*) (gm_EntitySlotTable + (unsigned int) gm_LocalPlayerSlot * 0x21c)
	);
	io_AppendText("$7<$R%s$0<$4>$L%s$A$0>", 0x4101, display_text);
	io_FormatTextBuffer(display_text, "AD %i", *(unsigned short*) ((char*) candidate_group + 0xa) + 0x578);
	io_AppendText("$7<$R%s$0<$4>$L%s$A$0>", 0x4102, display_text);
	io_FormatTextBuffer(
		display_text,
		"%i %%",
		(int) ((float) *(unsigned char*) ((char*) candidate_group + 0xc) * 0.0039215689f * flt_100_0)
	);
	io_AppendText("$7<$R%s$0<$4>$L%s$A$0>", 0x4103, display_text);
}
