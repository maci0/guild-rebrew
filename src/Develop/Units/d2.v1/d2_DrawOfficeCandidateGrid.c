#if defined(REBREW_GOLD)
/* Item cell used by the candidate grid. */
typedef struct D2_OFFICE_CARD_ITEM {
	int* obj;          /* +0x00 */
	int win;           /* +0x04 */
	int win2;          /* +0x08 */
	int text;          /* +0x0c */
	int x;             /* +0x10 */
	int y;             /* +0x14 */
	int cw18;          /* +0x18 */
	int cw1c;          /* +0x1c */
	int cw20;          /* +0x20 */
	int cw24;          /* +0x24 */
	int cw28;          /* +0x28 */
	int pad2c[3];      /* +0x2c */
} D2_OFFICE_CARD_ITEM; /* SIZE 0x38 */
#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
int d2_AddWindowValueGauge();
int d2_AddElementToWindow(short, short, int, int);
#else
int d2_AddWindowValueGauge();
int d2_AddElementToWindow();
#endif
#include "d2_gui.h"
extern char str_1N7[5];
extern char str_s_1N7[8];
extern char str_1N5[5];
#if defined(REBREW_GOLD)
#else
int d2_SetElementEnabled();
#endif
float gm_CalcEntityFavor(unsigned int, unsigned int, unsigned int);
int io_FormatTextBuffer();
#if defined(REBREW_GOLD)
int d2_ShowCenteredTxt();
#else
int d2_ShowCenteredText();
#endif
int gm_MatchesTargetFilter(unsigned short, unsigned short, unsigned char*, int);
#if defined(REBREW_GOLD)
#define d2_ShowCenteredText d2_ShowCenteredTxt
#endif
/* ADDRESS: GOLD 0x005bdcb0 */
int d2_DrawOfficeCandidateGrid(int unused_window_id, int layout_mode, int target_filter_address, int candidate_count, void* itemsArg, unsigned short* reference_entity)
{
	D2_OFFICE_CARD_ITEM* items = (D2_OFFICE_CARD_ITEM*) itemsArg;
	D2_OFFICE_CARD_ITEM* item;
	int valid_layout;
	int row;
	int x;
	int y;
	int left;
	int title;
	char buf[256];

	if (layout_mode != 1 && layout_mode != 2 && layout_mode != 3) {
		if (layout_mode != 4 && layout_mode != 5 && layout_mode != 6) {
			if (layout_mode == 8) {
				items[0].x = 0x12f;
				items[1].x = 0x65;
				items[2].x = 0xca;
				items[3].x = 0x12f;
				items[4].x = 0x65;
				items[0].y = 0;
				items[1].y = 0;
				items[2].y = 0x80;
				items[4].y = 0x100;
				items[3].y = 0x100;
				valid_layout = 1;
			}
			else {
				valid_layout = 0;
			}
		}
		else {
			items[0].x = 0xca;
			items[1].x = 0x65;
			items[2].x = 0x12f;
			items[3].x = 0;
			items[4].x = 0xca;
			items[5].x = 0x194;
			items[0].y = 0;
			items[1].y = 0x80;
			items[2].y = 0x80;
			items[4].y = 0x100;
			items[5].y = 0x100;
			items[3].y = 0x100;
			valid_layout = 1;
		}
	}
	else {
		items[0].x = 0xca;
		items[1].x = 0xca;
		items[2].x = 0x65;
		items[3].x = 0x12f;
		items[0].y = 0;
		items[1].y = 0x80;
		items[2].y = 0x100;
		items[3].y = 0x100;
		valid_layout = 1;
	}
	for (row = 0; row < candidate_count; row++) {
		if (!valid_layout) {
			break;
		}
		item = &items[row];
		x = item->x + 0x65;
		y = item->y + 0x23;
		left = x - (int) *(short*) (d2_FileObjTable + 0x1ebd8) / 2;
		item->win = d2_AddElementToWindow(left, y, 0x5da, d2_CurrentWindowId);
		item->win2 = -1;
		if (item->obj != 0) {
			if (*(char*) ((int) item->obj + 2) == 6 || *(char*) ((int) item->obj + 2) == 7 ||
				*(char*) ((int) item->obj + 2) == 5) {
				d2_AddElementToWindow(left - 0x20, y, *(int*) ((int) item->obj + 0x54), d2_CurrentWindowId);
			}
			item->cw18 = d2_AddElementToWindow(
				x - (int) *(short*) (d2_FileObjTable + 0x50 + *(int*) ((int) item->obj + 0x18c) * 0x54) / 2 - 3,
				y + 1,
				*(int*) ((int) item->obj + 0x18c),
				d2_CurrentWindowId
			);
			d2_AddElementToWindow(left + 3, y + 3, item->cw1c, d2_CurrentWindowId);
			if (item->cw20 != 0) {
				d2_AddElementToWindow(
					left + 3,
#if defined(REBREW_GOLD)
					(short) (*(short*) (d2_FileObjTable + 0x1ebda) + y) - 0x13,
#else
					(int) *(short*) (d2_FileObjTable + 0x1ebda) - 0x13 + y,
#endif
					item->cw20,
					d2_CurrentWindowId
				);
			}
			if (item->cw24 != 0) {
				d2_AddElementToWindow(
#if defined(REBREW_GOLD)
					(short) (*(short*) (d2_FileObjTable + 0x1ebd8) + left) - 0x10,
#else
					(int) *(short*) (d2_FileObjTable + 0x1ebd8) - 0x10 + (left),
#endif
					y + 3,
					item->cw24,
					d2_CurrentWindowId
				);
			}
			d2_AddElementToWindow(
#if defined(REBREW_GOLD)
				(short) (*(short*) (d2_FileObjTable + 0x1ebd8) + left) - 0x10,
				(short) (*(short*) (d2_FileObjTable + 0x1ebda) + y) - 0x13,
#else
				(int) *(short*) (d2_FileObjTable + 0x1ebd8) - 0x10 + (left),
				(int) *(short*) (d2_FileObjTable + 0x1ebda) - 0x13 + y,
#endif
				item->cw28,
				d2_CurrentWindowId
			);
			if (layout_mode != 8) {
				io_FormatTextBuffer(
					buf,
					(int) str_s_1N7,
					(*(char*) ((int) item->obj + 9) ? 0x11e : 0x114) +
						(unsigned int) *(unsigned char*) ((int) item->obj + 0xd),
					*(unsigned short*) item->obj
				);
				d2_ShowCenteredText(buf, x, item->y, 0xca, 0x56);
				io_FormatTextBuffer(buf, (int) str_1N5, *(unsigned short*) item->obj);
				d2_ShowCenteredText(buf, x, item->y + 0xf, 0xca, 0x56);
			}
			else {
				if (*(int*) ((int) item->obj + 0x1cc) & 0x1000) {
					title = 0x26;
				}
				else if (*(int*) ((int) item->obj + 0x1cc) & 0x2000) {
					title = 0x27;
				}
				else if (*(int*) ((int) item->obj + 0x1cc) & 0x800) {
					title = 0x25;
				}
				else if (*(int*) ((int) item->obj + 0x1cc) & 0x400) {
					title = 0x24;
				}
				else {
					title = (*(int*) ((int) item->obj + 0x1cc) & 0x200) ? 0x23 : 0;
				}
				io_FormatTextBuffer(buf, (int) str_1N7, *(unsigned short*) item->obj);
				d2_ShowCenteredText(buf, x, item->y, 0xca, 0x56);
				io_FormatTextBuffer(
					buf,
					(int) str_fmt_s,
					(*(char*) ((int) item->obj + 9) ? 0x27b : 0x253) + title
				);
				d2_ShowCenteredText(buf, x, item->y + 0xf, 0xca, 0x56);
			}
			if (item->obj != (int*) reference_entity && *(char*) ((int) item->obj + 2) != 6) {
				item->win2 = d2_AddWindowValueGauge(
					x - 0x23,
					(int) *(short*) (d2_FileObjTable + 0x1ebda) + 5 + y,
					0x40,
					0,
					100,
					0x75,
					0x442,
					d2_CurrentWindowId
				);
				if (*(char*) ((int) item->obj + 2) == 7) {
					d2_SetElementValue(item->win2, 0, 100, 0, 1);
				}
				else {
					d2_SetElementValue(
						item->win2,
						0,
						100,
						(int) gm_CalcEntityFavor(*reference_entity, *(unsigned short*) item->obj, 1)
					);
				}
				d2_SetElementEnabled(item->win2, 1);
#if defined(REBREW_GOLD)
				((D2_CONTROL_GOLD*) d2_Controls)[item->win2].value_04c = 1;
#else
				((D2_CONTROL_TL*) (*(int*) &d2_Controls))[item->win2].value_05c = 1;
#endif
			}
			if (reference_entity != 0 && *(char*) &reference_entity[1] == 6 &&
				*(int*) ((int) item->obj + 0x210) == *(int*) &reference_entity[2]) {
				d2_AddElementToWindow(
					(int) *(short*) (d2_FileObjTable + 0x1ebd8) + (left),
					y,
					0x6d3,
					d2_CurrentWindowId
				);
			}
			if (target_filter_address == 0 || gm_MatchesTargetFilter(
												  gm_LocalPlayerSlot,
												  *(unsigned short*) item->obj,
												  (unsigned char*) target_filter_address,
												  0
											  ) != 0) {
#if defined(REBREW_GOLD)
				((D2_CONTROL_GOLD*) d2_Controls)[item->win].value_04c = 1;
				((D2_CONTROL_GOLD*) d2_Controls)[item->win].flags_1c0 = 3;
				*(int*) &((D2_CONTROL_GOLD*) d2_Controls)[item->win].unknown_2e8 = (int) item->obj;
#else
				((D2_CONTROL_TL*) (*(int*) &d2_Controls))[item->win].value_05c = 1;
				((D2_CONTROL_TL*) (*(int*) &d2_Controls))[item->win].flags_1d0 = 3;
				*(int*) &((D2_CONTROL_TL*) (*(int*) &d2_Controls))[item->win].associated_object = (int) item->obj;
#endif
			}
		}
		else {
			d2_AddElementToWindow(
				x - (int) *(short*) (d2_FileObjTable + 0x1a2ac) / 2 - 3,
				y + 1,
				0x4fb,
				d2_CurrentWindowId
			);
			io_FormatTextBuffer(buf, (int) str_fmt_s, item->text + 0x253);
			d2_ShowCenteredText(buf, x, item->y, 0xca, 0x56);
#if defined(REBREW_GOLD)
			((D2_CONTROL_GOLD*) d2_Controls)[item->win].value_04c = 1;
			*(int*) &((D2_CONTROL_GOLD*) d2_Controls)[item->win].unknown_2e8 = 0;
#else
			((D2_CONTROL_TL*) (*(int*) &d2_Controls))[item->win].value_05c = 1;
			*(int*) &((D2_CONTROL_TL*) (*(int*) &d2_Controls))[item->win].associated_object = 0;
#endif
			d2_SetElementEnabled(item->win, 0);
		}
	}
	return 0;
}
#else
/* Item cell used by the candidate grid. */
typedef struct D2_OFFICE_CARD_ITEM {
	int* obj;          /* +0x00 */
	int win;           /* +0x04 */
	int win2;          /* +0x08 */
	int text;          /* +0x0c */
	int x;             /* +0x10 */
	int y;             /* +0x14 */
	int cw18;          /* +0x18 */
	int cw1c;          /* +0x1c */
	int cw20;          /* +0x20 */
	int cw24;          /* +0x24 */
	int cw28;          /* +0x28 */
	int pad2c[3];      /* +0x2c */
} D2_OFFICE_CARD_ITEM; /* SIZE 0x38 */
#include "Develop/DieGildeAddOn/game/game_data.h"
int d2_AddWindowValueGauge();
int d2_AddElementToWindow();
#include "d2_gui.h"
extern char str_1N7[5];
extern char str_s_1N7[8];
extern char str_1N5[5];
float gm_CalcEntityFavor(unsigned int, unsigned int, unsigned int);
int io_FormatTextBuffer();
int d2_ShowCenteredText();
int gm_MatchesTargetFilter(unsigned short, unsigned short, unsigned char*, int);

/* ADDRESS: GOLDTL 0x005c9f10 */
/* ADDRESS: GOLDDETL 0x005ab9a0 */
/* ADDRESS: GOLDDE 0x005bdb60 */
int d2_DrawOfficeCandidateGrid(
	int unused_window_id,
	int layout_mode,
	int target_filter_address,
	int candidate_count,
	void* itemsArg,
	unsigned short* reference_entity
)
{
	D2_OFFICE_CARD_ITEM* items = (D2_OFFICE_CARD_ITEM*) itemsArg;
	D2_OFFICE_CARD_ITEM* item;
	int valid_layout;
	int row;
	int x;
	int y;
	int left;
	int title;
	char buf[256];

	if (layout_mode != 1 && layout_mode != 2 && layout_mode != 3) {
		if (layout_mode != 4 && layout_mode != 5 && layout_mode != 6) {
			if (layout_mode == 8) {
				items[0].x = 0x12f;
				items[1].x = 0x65;
				items[2].x = 0xca;
				items[3].x = 0x12f;
				items[4].x = 0x65;
				items[0].y = 0;
				items[1].y = 0;
				items[2].y = 0x80;
				items[4].y = 0x100;
				items[3].y = 0x100;
				valid_layout = 1;
			}
			else {
				valid_layout = 0;
			}
		}
		else {
			items[0].x = 0xca;
			items[1].x = 0x65;
			items[2].x = 0x12f;
			items[3].x = 0;
			items[4].x = 0xca;
			items[5].x = 0x194;
			items[0].y = 0;
			items[1].y = 0x80;
			items[2].y = 0x80;
			items[4].y = 0x100;
			items[5].y = 0x100;
			items[3].y = 0x100;
			valid_layout = 1;
		}
	}
	else {
		items[0].x = 0xca;
		items[1].x = 0xca;
		items[2].x = 0x65;
		items[3].x = 0x12f;
		items[0].y = 0;
		items[1].y = 0x80;
		items[2].y = 0x100;
		items[3].y = 0x100;
		valid_layout = 1;
	}
	for (row = 0; row < candidate_count; row++) {
		if (!valid_layout) {
			break;
		}
		item = &items[row];
		x = item->x + 0x65;
		y = item->y + 0x23;
		left = x - (int) *(short*) (d2_FileObjTable + 0x1ebd8) / 2;
		item->win = d2_AddElementToWindow(left, y, 0x5da, d2_CurrentWindowId);
		item->win2 = -1;
		if (item->obj != 0) {
			if (*(char*) ((int) item->obj + 2) == 6 || *(char*) ((int) item->obj + 2) == 7 ||
				*(char*) ((int) item->obj + 2) == 5) {
				d2_AddElementToWindow(left - 0x20, y, *(int*) ((int) item->obj + 0x54), d2_CurrentWindowId);
			}
			item->cw18 = d2_AddElementToWindow(
				x - (int) *(short*) (d2_FileObjTable + 0x50 + *(int*) ((int) item->obj + 0x18c) * 0x54) / 2 - 3,
				y + 1,
				*(int*) ((int) item->obj + 0x18c),
				d2_CurrentWindowId
			);
			d2_AddElementToWindow(left + 3, y + 3, item->cw1c, d2_CurrentWindowId);
			if (item->cw20 != 0) {
				d2_AddElementToWindow(
					left + 3,
					(int) *(short*) (d2_FileObjTable + 0x1ebda) - 0x13 + y,
					item->cw20,
					d2_CurrentWindowId
				);
			}
			if (item->cw24 != 0) {
				d2_AddElementToWindow(
					(int) *(short*) (d2_FileObjTable + 0x1ebd8) - 0x10 + (left),
					y + 3,
					item->cw24,
					d2_CurrentWindowId
				);
			}
			d2_AddElementToWindow(
				(int) *(short*) (d2_FileObjTable + 0x1ebd8) - 0x10 + (left),
				(int) *(short*) (d2_FileObjTable + 0x1ebda) - 0x13 + y,
				item->cw28,
				d2_CurrentWindowId
			);
			if (layout_mode != 8) {
				io_FormatTextBuffer(
					buf,
					(int) str_s_1N7,
					(*(char*) ((int) item->obj + 9) ? 0x11e : 0x114) +
						(unsigned int) *(unsigned char*) ((int) item->obj + 0xd),
					*(unsigned short*) item->obj
				);
				d2_ShowCenteredText(buf, x, item->y, 0xca, 0x56);
				io_FormatTextBuffer(buf, (int) str_1N5, *(unsigned short*) item->obj);
				d2_ShowCenteredText(buf, x, item->y + 0xf, 0xca, 0x56);
			}
			else {
				if (*(int*) ((int) item->obj + 0x1cc) & 0x1000) {
					title = 0x26;
				}
				else if (*(int*) ((int) item->obj + 0x1cc) & 0x2000) {
					title = 0x27;
				}
				else if (*(int*) ((int) item->obj + 0x1cc) & 0x800) {
					title = 0x25;
				}
				else if (*(int*) ((int) item->obj + 0x1cc) & 0x400) {
					title = 0x24;
				}
				else {
					title = (*(int*) ((int) item->obj + 0x1cc) & 0x200) ? 0x23 : 0;
				}
				io_FormatTextBuffer(buf, (int) str_1N7, *(unsigned short*) item->obj);
				d2_ShowCenteredText(buf, x, item->y, 0xca, 0x56);
				io_FormatTextBuffer(buf, (int) str_fmt_s, (*(char*) ((int) item->obj + 9) ? 0x27b : 0x253) + title);
				d2_ShowCenteredText(buf, x, item->y + 0xf, 0xca, 0x56);
			}
			if (item->obj != (int*) reference_entity && *(char*) ((int) item->obj + 2) != 6) {
				item->win2 = d2_AddWindowValueGauge(
					x - 0x23,
					(int) *(short*) (d2_FileObjTable + 0x1ebda) + 5 + y,
					0x40,
					0,
					100,
					0x75,
					0x442,
					d2_CurrentWindowId
				);
				if (*(char*) ((int) item->obj + 2) == 7) {
					d2_SetElementValue(item->win2, 0, 100, 0, 1);
				}
				else {
					d2_SetElementValue(
						item->win2,
						0,
						100,
						(int) gm_CalcEntityFavor(*reference_entity, *(unsigned short*) item->obj, 1)
					);
				}
				d2_SetElementEnabled(item->win2, 1);
#if defined(REBREW_GOLD)
				((D2_CONTROL_GOLD*) d2_Controls)[item->win2].value_04c = 1;
#else
				((D2_CONTROL_TL*) (*(int*) &d2_Controls))[item->win2].value_05c = 1;
#endif
			}
			if (reference_entity != 0 && *(char*) &reference_entity[1] == 6 &&
				*(int*) ((int) item->obj + 0x210) == *(int*) &reference_entity[2]) {
				d2_AddElementToWindow(
					(int) *(short*) (d2_FileObjTable + 0x1ebd8) + (left),
					y,
					0x6d3,
					d2_CurrentWindowId
				);
			}
			if (target_filter_address == 0 || gm_MatchesTargetFilter(
												  gm_LocalPlayerSlot,
												  *(unsigned short*) item->obj,
												  (unsigned char*) target_filter_address,
												  0
											  ) != 0) {
#if defined(REBREW_GOLD)
				((D2_CONTROL_GOLD*) d2_Controls)[item->win].value_04c = 1;
				((D2_CONTROL_GOLD*) d2_Controls)[item->win].flags_1c0 = 3;
				*(int*) &((D2_CONTROL_GOLD*) d2_Controls)[item->win].unknown_2e8 = (int) item->obj;
#else
				((D2_CONTROL_TL*) (*(int*) &d2_Controls))[item->win].value_05c = 1;
				((D2_CONTROL_TL*) (*(int*) &d2_Controls))[item->win].flags_1d0 = 3;
				*(int*) &((D2_CONTROL_TL*) (*(int*) &d2_Controls))[item->win].associated_object = (int) item->obj;
#endif
			}
		}
		else {
			d2_AddElementToWindow(
				x - (int) *(short*) (d2_FileObjTable + 0x1a2ac) / 2 - 3,
				y + 1,
				0x4fb,
				d2_CurrentWindowId
			);
			io_FormatTextBuffer(buf, (int) str_fmt_s, item->text + 0x253);
			d2_ShowCenteredText(buf, x, item->y, 0xca, 0x56);
#if defined(REBREW_GOLD)
			((D2_CONTROL_GOLD*) d2_Controls)[item->win].value_04c = 1;
			*(int*) &((D2_CONTROL_GOLD*) d2_Controls)[item->win].unknown_2e8 = 0;
#else
			((D2_CONTROL_TL*) (*(int*) &d2_Controls))[item->win].value_05c = 1;
			*(int*) &((D2_CONTROL_TL*) (*(int*) &d2_Controls))[item->win].associated_object = 0;
#endif
			d2_SetElementEnabled(item->win, 0);
		}
	}
	return 0;
}
#endif
