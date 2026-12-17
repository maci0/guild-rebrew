#include "Develop/DieGildeAddOn/game/client_game_tables.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern char* lpObjektePROT;
extern int d2_ProduktionCategoryFilter;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/Units/d2.v1/d2_gui.h"
int gm_GetBuildingTypeCategory(int);
void d2_SetForm(int, int);
int gm_CollectBuildingStock(char*, void*, int);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);
int d2_CreateChildWindow(int, int, int, int, int, int);
int d2_AddElementToWindow(int, int, int, int);
void d2_SetControlText(int, int);
void d2_SetElementFont(int, int);
int io_AppendText(char*, ...);
int gm_GetSeason(int*);
#include <stdlib.h>
extern const double dbl_1_0_alt;
extern int gm_GameTime;

/* One stock row as produced by gm_CollectBuildingStock. */
typedef struct Stock {
	int max;                /* 0x00 */
	int n;                  /* 0x04 */
	int caps[16];           /* 0x08 */
	unsigned short ids[16]; /* 0x48 */
	int vals[16];           /* 0x68 */
	char pada8[0xc];        /* 0xa8 */
	char* store;            /* 0xb4 */
} Stock;

#if defined(REBREW_GOLDDETL)
#define STOCK_ADDR(tl, de) (de)
#else
#define STOCK_ADDR(tl, de) (tl)
#endif

/* 16 building rows at STOCK_ADDR(0x779160, 0x7214e0) (GOLD: 0x6f5320), stride 0x58. */
#if defined(REBREW_GOLD)
extern int gm_GameTimeHour;
void d2_DestroyGuiElement(int);
#define g_row(i) ((char*) (0x6f5320 + (i) * 0x58))
#define D2_WIN_FONT(idx) (*(short*) ((idx) * 0x3c4 + 0xf8f39c))
#define D2_CTL_V008(i) (*&((D2_CONTROL_GOLD*) d2_Controls)[(i)].resource_id)
#define D2_CTL_V03C(i) (*&((D2_CONTROL_GOLD*) d2_Controls)[(i)].value_02c)
#define D2_CTL_V05C(i) (*&((D2_CONTROL_GOLD*) d2_Controls)[(i)].value_04c)
#define D2_CTL_V1DC(i) (*&((D2_CONTROL_GOLD*) d2_Controls)[(i)].value_1cc)
#define D2_CTL_V1E0(i) (*&((D2_CONTROL_GOLD*) d2_Controls)[(i)].value_1d0)
#define D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(i) (*&((D2_CONTROL_GOLD*) d2_Controls)[(i)].overlay_sprite_resource_id)
#define D2_CTL_OVERLAY_SPRITE_OFFSET_X(i) (*&((D2_CONTROL_GOLD*) d2_Controls)[(i)].overlay_sprite_offset_x)
#define D2_CTL_OVERLAY_SPRITE_OFFSET_Y(i) (*&((D2_CONTROL_GOLD*) d2_Controls)[(i)].overlay_sprite_offset_y)
#define D2_CTL_V1F4(i) (*&((D2_CONTROL_GOLD*) d2_Controls)[(i)].value_1e4.real)
#define D2_DESTROY_ELEM d2_DestroyGuiElement
#define ADDR_6AA164 0x62b054
#define ADDR_6AA17C 0x62b06c
#define ADDR_6AA194 0x62b084
#else
#define g_row(i) ((char*) (STOCK_ADDR(0x779160, 0x7214e0) + (i) * 0x58))
#define D2_WIN_FONT(idx) (*(int*) ((idx) * 0x3cc + STOCK_ADDR(0x10161cc, 0xfbb62c)))
#define D2_CTL_V008(i) (*&((D2_CONTROL_TL*) d2_Controls)[(i)].value_008)
#define D2_CTL_V03C(i) (*&((D2_CONTROL_TL*) d2_Controls)[(i)].value_03c)
#define D2_CTL_V05C(i) (*&((D2_CONTROL_TL*) d2_Controls)[(i)].value_05c)
#define D2_CTL_V1DC(i) (*&((D2_CONTROL_TL*) d2_Controls)[(i)].value_1dc)
#define D2_CTL_V1E0(i) (*&((D2_CONTROL_TL*) d2_Controls)[(i)].value_1e0)
#define D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(i) (*&((D2_CONTROL_TL*) d2_Controls)[(i)].overlay_sprite_resource_id)
#define D2_CTL_OVERLAY_SPRITE_OFFSET_X(i) (*&((D2_CONTROL_TL*) d2_Controls)[(i)].overlay_sprite_offset_x)
#define D2_CTL_OVERLAY_SPRITE_OFFSET_Y(i) (*&((D2_CONTROL_TL*) d2_Controls)[(i)].overlay_sprite_offset_y)
#define D2_CTL_V1F4(i) (*&((D2_CONTROL_TL*) d2_Controls)[(i)].value_1f4.real)
#define D2_DESTROY_ELEM d2_DestroyElement
extern char str_C_i_ii_s_zu_A_1S[22];
extern char str_C_i_ii_1s_A_1S_ab[23];
extern char str_C_i_ii_1s_A_1S[20];
#define ADDR_6AA164 ((int) str_C_i_ii_s_zu_A_1S)
#define ADDR_6AA17C ((int) str_C_i_ii_1s_A_1S_ab)
#define ADDR_6AA194 ((int) str_C_i_ii_1s_A_1S)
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

#define g_id_field(row, ofs)                                                                                           \
	(*(unsigned short*) ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[g_row_type(row)] + (ofs)))

/* ADDRESS: GOLDTL 0x00595330 */
/* ADDRESS: GOLDDETL 0x0057adf0 */
void d2_RenderProduktionStockRows(int windowId, int formId, int rowCount, int filterId, int mode)
{
	char numbuf[32];
	char* slot;
	char* row;
	char* ent;
	HE_ACTION_RECORD* found;
	Stock stock;
	int delta;
	register int state;
	int key;
	int pick;
	int handle;
	register int idofs;
	register int imgpos;
	int status;
	int filt;
	int cnt;
	int idx;
	int j;
	int i;

	ent = 0;
	if (d2_VisitedBuilding == 0) {
		if (d2_InteriorBuilding) {
			ent = (char*) d2_InteriorBuilding;
		}
	}
	else {
		ent = d2_VisitedBuilding;
	}
	gm_GetBuildingTypeCategory((unsigned char) *ent);
	d2_SetForm(windowId, 0);
	d2_SetForm(windowId, formId);
	gm_CollectBuildingStock(ent, &stock, 1);

	if (rowCount > 0) {
		filt = d2_ProduktionCategoryFilter;
		for (idx = 0; idx < rowCount; idx++) {
			row = g_row(idx) + 0x2c;
			*(int*) row = -1;
			if (filt) {
				for (j = 0; j < 4; j++) {
					if (*(int*) (row - 0x28 + j * 4) == filt) {
						*(int*) row = j;
					}
				}
			}
		}
	}

	for (i = 0; i < rowCount; i++) {
		row = g_row(i);
		delta = 0;
		pick = 0;
		if (g_row_handle(row) < 0) {
			handle = d2_CreateChildWindow(g_row_arg0(row), g_row_arg1(row), 0xcd, 0x57, 0x10, d2_CurrentWindowId);
			g_row_handle(row) = handle;
			D2_WIN_FONT(handle) = 0x54;
			d2_AddElementToWindow(delta, delta, 0x74c, handle);
			g_row_sub(row) = d2_AddElementToWindow(0xd, 5, g_row_type(row) + 0xdf, g_row_handle(row));
			slot = row + 0x3c;
			D2_CTL_V05C(g_row_sub(row)) = 1;
			D2_CTL_OVERLAY_SPRITE_OFFSET_X(*(volatile int*) (row + 0x34)) = -1;
			D2_CTL_OVERLAY_SPRITE_OFFSET_Y(*(volatile int*) (row + 0x34)) = -1;
			for (idofs = 0x26, imgpos = 0x11; idofs < 0x2e; idofs += 2, slot += 4, imgpos += 0x31) {
				if (*(int*) (slot - 0x38)) {
					*(int*) slot = d2_AddWindowImage(imgpos, 0x3a, *(int*) (slot - 0x38) + 0xdf, g_row_handle(row), -2);
					D2_CTL_V05C(*(int*) slot) = 1;
					d2_SetElementFont(*(volatile int*) slot, 0x54);
					_itoa(g_id_field(row, idofs), numbuf, 10);
					d2_SetControlText(*(volatile int*) slot, (int) numbuf);
					D2_CTL_V1DC(*(volatile int*) slot) = -8;
					D2_CTL_V1E0(*(volatile int*) slot) = 6;
					D2_CTL_OVERLAY_SPRITE_OFFSET_X(*(volatile int*) slot) = -1;
					D2_CTL_OVERLAY_SPRITE_OFFSET_Y(*(volatile int*) slot) = -1;
				}
			}
			handle = d2_CreateChildWindow(0x43, 4, 0x88, 0x32, 0x10, g_row_handle(row));
			g_row_last(row) = handle;
			D2_WIN_FONT(handle) = 0x54;
		}

		status = 0;
		cnt = 0;
		idofs = 0x26;
		slot = row + 0x3c;
		do {
			if (*(int*) (slot - 0x38)) {
				for (idx = 0; idx < stock.n; idx++) {
					if ((unsigned int) stock.ids[idx] == (unsigned int) *(int*) (slot - 0x38)) {
						break;
					}
				}
				if (idx >= stock.n) {
					status = 2;
					D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(*(int*) slot) = 0x74f;
					if (g_row_sel(row) == cnt) {
						delta = g_id_field(row, idofs);
					}
				}
				else if (stock.vals[idx] < (int) g_id_field(row, idofs)) {
					D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(*(int*) slot) = 0x74e;
					if (status <= 1) {
						status = 1;
					}
					delta = g_id_field(row, idofs) - stock.vals[idx];
				}
				else {
					D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(*(int*) slot) = 0x74d;
				}
			}
			cnt++;
			idofs += 2;
			slot += 4;
		} while (idofs < 0x2e);
		D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(*(volatile int*) (row + 0x34)) = status + 0x750;

		found = he_StartHandlungSearch(2, 0, 4, 3, *(unsigned int*) (ent + 1));
		while (found != 0) {
			if ((unsigned int) found->f_ac.u16 == (unsigned int) *(volatile int*) row) {
				break;
			}
			found = he_fn_Handlung();
		}
		if (found == 0) {
			found = he_StartHandlungSearch(2, 0, 3, 3, *(unsigned int*) (ent + 1));
			while (found != 0) {
				if ((unsigned int) found->f_ac.u16 == (unsigned int) *(volatile int*) row) {
					break;
				}
				found = he_fn_Handlung();
			}
		}

		if (found != 0 && (found->f_14 || found->f_18)) {
			state = 0;
			idx = gm_GetSeason(&gm_GameTime);
			key = *(int*) &gm_GameTimeHour & 0xffff;
			if ((float) key >= *(float*) ((char*) gm_BuildingOpenHours + idx * 4) &&
				(float) key < *(float*) ((char*) gm_BuildingCloseHours + idx * 4) && found->kind.c == 4 &&
				found->f_c8.s32 == 0) {
				state = 0x4fc;
			}
			else if (found->kind.c == 4) {
				state = 0x50b;
			}
			else if (found->kind.c == 3) {
				state = 0x50c;
			}
			if (g_row_extra(row) >= 0 && D2_CTL_V008(g_row_extra(row)) != state) {
				D2_DESTROY_ELEM(g_row_extra(row));
				g_row_extra(row) = -1;
			}
			if (g_row_extra(row) < 0) {
				g_row_extra(row) = d2_AddElementToWindow(0xd, 5, state, g_row_handle(row));
			}
			state = found->f_18 + found->f_14;
			if (found->kind.c == 4) {
				D2_CTL_V1F4(*(volatile int*) (row + 0x34)) =
					dbl_1_0_alt - found->f_b4.f32 / *(float*) (((char*) found) + 0xb8);
			}
			else if (found->kind.c == 3) {
				D2_CTL_V1F4(*(volatile int*) (row + 0x34)) = dbl_1_0_alt - (float) found->f_b0 / found->f_b4.f32;
			}
		}
		else {
			if (g_row_extra(row) != -1) {
				D2_DESTROY_ELEM(g_row_extra(row));
				g_row_extra(row) = -1;
			}
			if (*(volatile int*) (row + 0x34) != -1) {
				D2_CTL_V1F4(*(volatile int*) (row + 0x34)) = 0.0f;
			}
			state = 0;
		}

		slot = g_row(i) + 0x3c;
		for (j = 4; j != 0; j--) {
			if (*(int*) (slot - 0x38)) {
				D2_CTL_V03C(*(volatile int*) slot) = 0;
			}
			slot += 4;
		}

		key = g_row_sel(row);
		if (key < 0) {
			d2_CurrentWindowId = g_row_last(row);
			if (mode == 0) {
				io_AppendText((char*) (ADDR_6AA194), state, 0x51e, 0xb8, g_row_type(row) * 2 + 0x9a8);
			}
			else if (mode == 1) {
				io_AppendText((char*) (ADDR_6AA17C), state, 0x51e, 0xba, g_row_type(row) * 2 + 0x9a8);
			}
			else {
				io_AppendText((char*) (ADDR_6AA164), state, 0x51e, 0xbb, g_row_type(row) * 2 + 0x9a8);
			}
		}
		else if (delta != 0) {
			D2_CTL_V03C(g_row_item(row, key)) = 1;
			d2_CurrentWindowId = g_row_last(row);
			if (g_id_field(row, 0x36) == 1) {
				switch (main_GetLanguage()) {
				case 0:
					io_AppendText(
						(char*) (0xc1),
						(unsigned int) g_id_field(g_row(i), 0x36),
						g_row_type(g_row(i)) * 2 + 0x9a8
					);
					break;
				case 1:
					io_AppendText(
						(char*) (0xc1),
						g_row_type(g_row(i)) * 2 + 0x9a8,
						(unsigned int) g_id_field(g_row(i), 0x36)
					);
					break;
				}
			}
			else {
				switch (main_GetLanguage()) {
				case 0:
					io_AppendText(
						(char*) (0xc2),
						(unsigned int) g_id_field(g_row(i), 0x36),
						g_row_type(g_row(i)) * 2 + 0x9a8
					);
					break;
				case 1:
					io_AppendText(
						(char*) (0xc2),
						g_row_type(g_row(i)) * 2 + 0x9a8,
						(unsigned int) g_id_field(g_row(i), 0x36)
					);
					break;
				}
			}
			state = g_row_val(row, key);
			if (state == 1) {
				io_AppendText((char*) (0xc3), 1, g_row_cat(row, key) * 2 + 0x9a8);
			}
			else {
				io_AppendText((char*) (0xc4), state, g_row_cat(row, key) * 2 + 0x9a8);
			}
			if (delta == 1) {
				io_AppendText((char*) (0xc5));
			}
			else {
				io_AppendText((char*) (0xc6), delta);
			}
		}
		else {
			delta = 1;
			D2_CTL_V03C(g_row_item(row, key)) = 1;
			d2_CurrentWindowId = g_row_last(row);
			if (g_id_field(row, 0x36) == 1) {
				switch (main_GetLanguage()) {
				case 0:
					io_AppendText(
						(char*) (0xc1),
						(unsigned int) g_id_field(g_row(i), 0x36),
						g_row_type(g_row(i)) * 2 + 0x9a8
					);
					break;
				case 1:
					io_AppendText(
						(char*) (0xc1),
						g_row_type(g_row(i)) * 2 + 0x9a8,
						(unsigned int) g_id_field(g_row(i), 0x36)
					);
					break;
				}
			}
			else {
				switch (main_GetLanguage()) {
				case 0:
					io_AppendText(
						(char*) (0xc2),
						(unsigned int) g_id_field(g_row(i), 0x36),
						g_row_type(g_row(i)) * 2 + 0x9a8
					);
					break;
				case 1:
					io_AppendText(
						(char*) (0xc2),
						g_row_type(g_row(i)) * 2 + 0x9a8,
						(unsigned int) g_id_field(g_row(i), 0x36)
					);
					break;
				}
			}
			state = g_row_val(row, key);
			if (state == 1) {
				io_AppendText((char*) (0xc3), delta, g_row_cat(row, key) * 2 + 0x9a8);
			}
			else {
				io_AppendText((char*) (0xc4), state, g_row_cat(row, key) * 2 + 0x9a8);
			}
		}

		d2_SetForm(windowId, formId);
	}

	if (i < 0x10) {
		slot = g_row(i) + 0x30;
		do {
			if (*(int*) slot >= 0) {
				*(int*) (slot - 4) = -1;
				D2_DESTROY_ELEM(*(int*) slot);
				*(int*) slot = -1;
				*(int*) (slot + 4) = -1;
				*(int*) (slot + 8) = -1;
				*(int*) (slot + 0xc) = -1;
				*(int*) (slot + 0x10) = -1;
				*(int*) (slot + 0x14) = -1;
				*(int*) (slot + 0x18) = -1;
				*(int*) (slot + 0x1c) = -1;
			}
			slot += 0x58;
		} while ((int) slot < (int) (g_row(16) + 0x30));
	}
}
