#include "Develop/DieGildeAddOn/game/client_game_tables.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern char* lpObjektePROT;
extern int d2_ProduktionCategoryFilter;
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
int __cdecl gm_GetBuildingTypeCategory(int);
void __cdecl d2_SetForm(int, int);
int __cdecl gm_CollectBuildingStock(char*, void*, int);
HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, int, int, int, int);
HE_ACTION_RECORD* __cdecl he_fn_Handlung(void);
int __cdecl d2_CreateChildWindow(int, int, int, int, int, int);
int __cdecl d2_AddElementToWindow(int, int, int, int);
void __cdecl d2_SetControlText(int, int);
void __cdecl d2_SetElementFont(int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl gm_GetSeason(int*);
#include <stdlib.h>
extern const double dbl_1_0_alt;
extern int gm_GameTime;

/* One stock row as produced by gm_CollectBuildingStock. */
typedef struct Stock {
	int max;		/* 0x00 */
	int n;			/* 0x04 */
	int caps[16];		/* 0x08 */
	unsigned short ids[16];	/* 0x48 */
	int vals[16];		/* 0x68 */
	char pada8[0xc];	/* 0xa8 */
	char* store;		/* 0xb4 */
} Stock;

#if defined(REBREW_GOLDDE)
#define STOCK_ADDR(tl, de) (de)
#else
#define STOCK_ADDR(tl, de) (tl)
#endif

/* 16 building rows at STOCK_ADDR(0x779160, 0x7214e0) (GOLD: 0x6f5320), stride 0x58. */
#if defined(REBREW_GOLD)
extern int gm_GameTimeHour;
void __cdecl d2_DestroyGuiElement(int);
#define g_row(i) ((char*) (0x6f5320 + (i) * 0x58))
#define D2_WIN_FONT(idx) (*(short*) ((idx) * 0x3c4 + 0xf8f39c))
#define D2_CTL_V008(i) (*&((D2_CONTROL_GOLD*)d2_Controls)[(i)].resource_id)
#define D2_CTL_V03C(i) (*&((D2_CONTROL_GOLD*)d2_Controls)[(i)].value_02c)
#define D2_CTL_V05C(i) (*&((D2_CONTROL_GOLD*)d2_Controls)[(i)].value_04c)
#define D2_CTL_V1DC(i) (*&((D2_CONTROL_GOLD*)d2_Controls)[(i)].value_1cc)
#define D2_CTL_V1E0(i) (*&((D2_CONTROL_GOLD*)d2_Controls)[(i)].value_1d0)
#define D2_CTL_V1E4(i) (*&((D2_CONTROL_GOLD*)d2_Controls)[(i)].value_1d4)
#define D2_CTL_V1E8(i) (*&((D2_CONTROL_GOLD*)d2_Controls)[(i)].value_1d8)
#define D2_CTL_V1EC(i) (*&((D2_CONTROL_GOLD*)d2_Controls)[(i)].value_1dc)
#define D2_CTL_V1F4(i) (*&((D2_CONTROL_GOLD*)d2_Controls)[(i)].value_1e4.real)
#define D2_DESTROY_ELEM d2_DestroyGuiElement
#define ADDR_6AA164 0x62b054
#define ADDR_6AA17C 0x62b06c
#define ADDR_6AA194 0x62b084
#else
#define g_row(i) ((char*) (STOCK_ADDR(0x779160, 0x7214e0) + (i) * 0x58))
#define D2_WIN_FONT(idx) (*(int*) ((idx) * 0x3cc + STOCK_ADDR(0x10161cc, 0xfbb62c)))
#define D2_CTL_V008(i) (*&((D2_CONTROL_TL*)d2_Controls)[(i)].value_008)
#define D2_CTL_V03C(i) (*&((D2_CONTROL_TL*)d2_Controls)[(i)].value_03c)
#define D2_CTL_V05C(i) (*&((D2_CONTROL_TL*)d2_Controls)[(i)].value_05c)
#define D2_CTL_V1DC(i) (*&((D2_CONTROL_TL*)d2_Controls)[(i)].value_1dc)
#define D2_CTL_V1E0(i) (*&((D2_CONTROL_TL*)d2_Controls)[(i)].value_1e0)
#define D2_CTL_V1E4(i) (*&((D2_CONTROL_TL*)d2_Controls)[(i)].value_1e4)
#define D2_CTL_V1E8(i) (*&((D2_CONTROL_TL*)d2_Controls)[(i)].value_1e8)
#define D2_CTL_V1EC(i) (*&((D2_CONTROL_TL*)d2_Controls)[(i)].value_1ec)
#define D2_CTL_V1F4(i) (*&((D2_CONTROL_TL*)d2_Controls)[(i)].value_1f4.real)
#define D2_DESTROY_ELEM d2_DestroyElement
#define ADDR_6AA164 STOCK_ADDR(0x6aa164, 0x65430c)
#define ADDR_6AA17C STOCK_ADDR(0x6aa17c, 0x654324)
#define ADDR_6AA194 STOCK_ADDR(0x6aa194, 0x65433c)
#endif
#define g_row_type(r) (*(int*) ((r) + 0x00))
#define g_row_cat(r, k) (*(int*) ((r) + 0x04 + (k) * 4))
#define g_row_val(r, k) (*(int*) ((r) + 0x14 + (k) * 4))
#define g_row_arg0(r) (*(int*) ((r) + 0x24))
#define g_row_arg1(r) (*(int*) ((r) + 0x28))
#define g_row_sel(r) (*(int*) ((r) + 0x2c))
#define g_row_handle(r) (*(int*) ((r) + 0x30))
#define g_row_sub(r) (*(int*) ((r) + 0x34))
#define g_row_extra(r) (*(int*) ((r) + 0x38))
#define g_row_item(r, k) (*(int*) ((r) + 0x3c + (k) * 4))
#define g_row_last(r) (*(int*) ((r) + 0x4c))

#define g_id_field(row, ofs) (*(unsigned short*) ((char *)&((OBJECT_PROTOTYPE *)lpObjektePROT)[g_row_type(row)] + (ofs)))

/* ADDRESS: GOLDTL 0x00595330 */
/* ADDRESS: GOLDDE 0x0057adf0 */
void __cdecl d2_RenderProduktionStockRows(int windowId, int formId, int rowCount, int filterId, int mode)
{
	char numbuf[32];
	char* slot;
	char* row;
	char* ent;
	HE_ACTION_RECORD* found;
	Stock stock;
	int state;
	int status;
	int delta;
	int pick;
	int cnt;
	int idx;
	int key;
	int j;
	int i;

	ent = 0;
	if (d2_VisitedBuilding == 0) {
		if (d2_InteriorBuilding) {
			ent = (char*) d2_InteriorBuilding;
		}
	} else {
		ent = d2_VisitedBuilding;
	}
	gm_GetBuildingTypeCategory((unsigned char) *ent);
	d2_SetForm(windowId, 0);
	d2_SetForm(windowId, formId);
	gm_CollectBuildingStock(ent, &stock, 1);

	if (rowCount > 0) {
		row = g_row(0);
		for (i = rowCount; i > 0; i--) {
			g_row_sel(row) = -1;
			if (d2_ProduktionCategoryFilter) {
				for (j = 0; j < 4; j++) {
					if (g_row_cat(row, j) == d2_ProduktionCategoryFilter) {
						g_row_sel(row) = j;
					}
				}
			}
			row += 0x58;
		}
	}

	for (i = 0; i < rowCount; i++) {
		delta = 0;
		pick = 0;
		if (g_row_handle(g_row(i)) < 0) {
			idx = d2_CreateChildWindow(g_row_arg0(g_row(i)), g_row_arg1(g_row(i)), 0xcd, 0x57, 0x10,
			                   d2_CurrentWindowId);
			g_row_handle(g_row(i)) = idx;
			D2_WIN_FONT(idx) = 0x54;
			d2_AddElementToWindow(0, 0, 0x74c, idx);
			g_row_sub(g_row(i)) = d2_AddElementToWindow(0xd, 5, g_row_type(g_row(i)) + 0xdf,
			                              g_row_handle(g_row(i)));
			key = 0x26;
			delta = 0x11;
			slot = g_row(i) + 0x3c;
			D2_CTL_V05C(g_row_sub(g_row(i))) = 1;
			D2_CTL_V1E8(g_row_sub(g_row(i))) = -1;
			D2_CTL_V1EC(g_row_sub(g_row(i))) = -1;
			do {
				if (*(int*) (slot - 0x38)) {
					*(int*) slot = d2_AddWindowImage(delta, 0x3a,
					                            *(int*) (slot - 0x38) + 0xdf,
					                            g_row_handle(g_row(i)), -2);
					D2_CTL_V05C(*(int*) slot) = 1;
					d2_SetElementFont(*(int*) slot, 0x54);
					_itoa(g_id_field(g_row(i), key), numbuf, 10);
					d2_SetControlText(*(int*) slot, (int) numbuf);
					D2_CTL_V1DC(*(int*) slot) = -8;
					D2_CTL_V1E0(*(int*) slot) = 6;
					D2_CTL_V1E8(*(int*) slot) = -1;
					D2_CTL_V1EC(*(int*) slot) = -1;
				}
				key += 2;
				slot += 4;
				delta += 0x31;
			} while (key < 0x2e);
			idx = d2_CreateChildWindow(0x43, 4, 0x88, 0x32, 0x10, g_row_handle(g_row(i)));
			g_row_last(g_row(i)) = idx;
			D2_WIN_FONT(idx) = 0x54;
		}

		key = 0x26;
		status = 0;
		cnt = 0;
		slot = g_row(i) + 0x3c;
		do {
			if (*(int*) (slot - 0x38)) {
				for (idx = 0; idx < stock.n; idx++) {
					if ((unsigned int) stock.ids[idx] == (unsigned int) *(int*) (slot - 0x38)) {
						break;
					}
				}
				if (idx < stock.n) {
					if ((int) g_id_field(g_row(i), key) <= stock.vals[idx]) {
						D2_CTL_V1E4(*(int*) slot) = 0x74d;
						pick = delta;
					} else {
						D2_CTL_V1E4(*(int*) slot) = 0x74e;
						if (status <= 1) {
							status = 1;
						}
						delta = (unsigned int) g_id_field(g_row(i), key) - stock.vals[idx];
						pick = delta;
					}
				} else {
					status = 2;
					D2_CTL_V1E4(*(int*) slot) = 0x74f;
					if (g_row_sel(g_row(i)) == cnt) {
						delta = (unsigned int) g_id_field(g_row(i), key);
						pick = delta;
					}
				}
			}
			key += 2;
			cnt++;
			slot += 4;
		} while (key < 0x2e);
		D2_CTL_V1E4(g_row_sub(g_row(i))) = status + 0x750;

		found = he_StartHandlungSearch(2, 0, 4, 3, *(unsigned int*) (ent + 1));
		while (found != 0) {
			if ((unsigned int) found->f_ac.u16 == (unsigned int) g_row_type(g_row(i))) {
				break;
			}
			found = he_fn_Handlung();
		}
		if (found == 0) {
			found = he_StartHandlungSearch(2, 0, 3, 3, *(unsigned int*) (ent + 1));
			while (found != 0) {
				if ((unsigned int) found->f_ac.u16 == (unsigned int) g_row_type(g_row(i))) {
					break;
				}
				found = he_fn_Handlung();
			}
		}

		if (found != 0 && (found->f_14 || found->f_18)) {
			state = 0;
			idx = gm_GetSeason(&gm_GameTime);
			key = *(int*) &gm_GameTimeHour & 0xffff;
			if ((float) key >= *(float*) (idx * 4 + (int) gm_BuildingOpenHours)
			    && (float) key < *(float*) (idx * 4 + (int) gm_BuildingCloseHours)) {
				if (found->kind.c == 4 && found->f_c8.s32 == 0) {
					state = 0x4fc;
				} else if (found->kind.c == 4) {
					state = 0x50b;
				} else if (found->kind.c == 3) {
					state = 0x50c;
				}
			} else {
				if (found->kind.c == 4) {
					state = 0x50b;
				} else if (found->kind.c == 3) {
					state = 0x50c;
				}
			}
			if (g_row_extra(g_row(i)) >= 0
			    && D2_CTL_V008(g_row_extra(g_row(i))) != state) {
				D2_DESTROY_ELEM(g_row_extra(g_row(i)));
				g_row_extra(g_row(i)) = -1;
			}
			if (g_row_extra(g_row(i)) <= -1) {
				g_row_extra(g_row(i)) = d2_AddElementToWindow(0xd, 5, state, g_row_handle(g_row(i)));
			}
			delta = found->f_18 + found->f_14;
			if (found->kind.c == 4) {
				D2_CTL_V1F4(g_row_sub(g_row(i))) =
					dbl_1_0_alt - found->f_b4.f32 / *(float*) (((char *) found) + 0xb8);
			} else if (found->kind.c == 3) {
				D2_CTL_V1F4(g_row_sub(g_row(i))) =
					dbl_1_0_alt - (float) found->f_b0 / found->f_b4.f32;
			}
		} else {
			if (g_row_extra(g_row(i)) != -1) {
				D2_DESTROY_ELEM(g_row_extra(g_row(i)));
				g_row_extra(g_row(i)) = -1;
			}
			if (g_row_sub(g_row(i)) != -1) {
				D2_CTL_V1F4(g_row_sub(g_row(i))) = 0.0f;
			}
			idx = 0;
		}

		slot = g_row(i) + 0x3c;
		for (j = 4; j != 0; j--) {
			if (*(int*) (slot - 0x38)) {
				D2_CTL_V03C(*(int*) slot) = 0;
			}
			slot += 4;
		}

		key = g_row_sel(g_row(i));
		if (key <= -1) {
			d2_CurrentWindowId = g_row_last(g_row(i));
			if (mode != 0) {
				if (mode != 1) {
					io_AppendText((char*) (ADDR_6AA164), delta, 0x51e, 0xbb, g_row_type(g_row(i)) * 2 + 0x9a8);
				} else {
					io_AppendText((char*) (ADDR_6AA17C), delta, 0x51e, 0xba, g_row_type(g_row(i)) * 2 + 0x9a8);
				}
			} else {
				io_AppendText((char*) (ADDR_6AA194), delta, 0x51e, 0xb8, g_row_type(g_row(i)) * 2 + 0x9a8);
			}
		} else if (pick != 0) {
			D2_CTL_V03C(g_row_item(g_row(i), key)) = 1;
			d2_CurrentWindowId = g_row_last(g_row(i));
			if (g_id_field(g_row(i), 0x36) == 1) {
				switch (main_GetLanguage()) {
				case 0:
					io_AppendText((char*) (0xc1), (unsigned int) g_id_field(g_row(i), 0x36),
					             g_row_type(g_row(i)) * 2 + 0x9a8);
					break;
				case 1:
					io_AppendText((char*) (0xc1), g_row_type(g_row(i)) * 2 + 0x9a8,
					             (unsigned int) g_id_field(g_row(i), 0x36));
					break;
				}
			} else {
				switch (main_GetLanguage()) {
				case 0:
					io_AppendText((char*) (0xc2), g_row_type(g_row(i)) * 2 + 0x9a8,
					             (unsigned int) g_id_field(g_row(i), 0x36));
					break;
				case 1:
					io_AppendText((char*) (0xc2), (unsigned int) g_id_field(g_row(i), 0x36),
					             g_row_type(g_row(i)) * 2 + 0x9a8);
					break;
				}
			}
			state = g_row_val(g_row(i), key);
			if (state == 1) {
				io_AppendText((char*) (0xc3), state, g_row_cat(g_row(i), key) * 2 + 0x9a8);
			} else {
				io_AppendText((char*) (0xc4), state, g_row_cat(g_row(i), key) * 2 + 0x9a8);
			}
			if (pick == 1) {
				io_AppendText((char*) (0xc5));
			} else {
				io_AppendText((char*) (0xc6), pick);
			}
		} else {
			pick = 1;
			D2_CTL_V03C(g_row_item(g_row(i), key)) = 1;
			d2_CurrentWindowId = g_row_last(g_row(i));
			if (g_id_field(g_row(i), 0x36) == 1) {
				switch (main_GetLanguage()) {
				case 0:
					io_AppendText((char*) (0xc1), (unsigned int) g_id_field(g_row(i), 0x36),
					             g_row_type(g_row(i)) * 2 + 0x9a8);
					break;
				case 1:
					io_AppendText((char*) (0xc1), g_row_type(g_row(i)) * 2 + 0x9a8,
					             (unsigned int) g_id_field(g_row(i), 0x36));
					break;
				}
			} else {
				switch (main_GetLanguage()) {
				case 0:
					io_AppendText((char*) (0xc2), g_row_type(g_row(i)) * 2 + 0x9a8,
					             (unsigned int) g_id_field(g_row(i), 0x36));
					break;
				case 1:
					io_AppendText((char*) (0xc2), (unsigned int) g_id_field(g_row(i), 0x36),
					             g_row_type(g_row(i)) * 2 + 0x9a8);
					break;
				}
			}
			state = g_row_val(g_row(i), key);
			if (state == 1) {
				io_AppendText((char*) (0xc3), pick, g_row_cat(g_row(i), key) * 2 + 0x9a8);
			} else {
				io_AppendText((char*) (0xc4), state, g_row_cat(g_row(i), key) * 2 + 0x9a8);
			}
		}

		d2_SetForm(windowId, formId);
	}

	if (i >= 0x10) {
		return;
	}
	for (; i < 0x10; i++) {
		row = g_row(i);
		if (g_row_handle(row) >= 0) {
			g_row_sel(row) = -1;
			D2_DESTROY_ELEM(g_row_handle(row));
			g_row_handle(row) = -1;
			g_row_sub(row) = -1;
			g_row_extra(row) = -1;
			g_row_item(row, 0) = -1;
			g_row_item(row, 1) = -1;
			g_row_item(row, 2) = -1;
			g_row_item(row, 3) = -1;
			g_row_last(row) = -1;
		}
	}
}
