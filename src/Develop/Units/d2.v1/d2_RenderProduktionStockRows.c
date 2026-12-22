#include "Develop/DieGildeAddOn/game/client_game_tables.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"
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
#include "Develop/client_types.h"

#include <stdlib.h>
extern Win_1015f40 d2_Windows[0x60];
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

/* One production row of the dialog. SIZE 0x58 */
typedef struct Panel {
	int product_id;               /* 0x00 */
	int ingredient_item_ids[4];   /* 0x04 */
	int ingredient_quantities[4]; /* 0x14 */
	int window_x;                 /* 0x24 */
	int window_y;                 /* 0x28 */
	int element_ids[4];           /* 0x2c: selected column, window, icon, action overlay */
	int ingredient_image_ids[4];  /* 0x3c */
	int detail_window_id;         /* 0x4c */
	int x50;                      /* 0x50 */
	int x54;                      /* 0x54 */
} Panel;
extern Panel d2_ProductionPanels[16];

#if defined(REBREW_GOLDDETL)
#define STOCK_ADDR(tl, de) (de)
#else
#define STOCK_ADDR(tl, de) (tl)
#endif

#if defined(REBREW_GOLD)
extern int gm_GameTimeHour;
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
#define ADDR_6AA164 "$C %i %ii %s zu$A %1S"
#define ADDR_6AA17C "$C %i %ii %1s$A %1S ab"
#define ADDR_6AA194 "$C %i %ii %1s$A %1S"
#else
#define D2_WIN_FONT(idx) (*(int*) ((idx) * 0x3cc + STOCK_ADDR(((int) d2_Windows + 0x28c), ((int) d2_Windows + 0x28c))))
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

#define PANEL_PROTO(i) (((OBJECT_PROTOTYPE*) lpObjektePROT)[d2_ProductionPanels[i].product_id])

/* ADDRESS: GOLDTL 0x00595330 */
/* ADDRESS: GOLDDETL 0x0057adf0 */
void d2_RenderProduktionStockRows(int windowId, int formId, int rowCount, int filterId, int mode)
{
	char numbuf[32];
	Stock stock;
	char* ent;
	HE_ACTION_RECORD* found;
	int category;
	int delta;
	int state;
	int key;
	int handle;
	int status;
	int idx;
	int j;
	int i;

	ent = 0;
	if (d2_VisitedBuilding != 0) {
		ent = d2_VisitedBuilding;
	}
	else if (d2_InteriorBuilding != 0) {
		ent = (char*) d2_InteriorBuilding;
	}
	category = gm_GetBuildingTypeCategory((unsigned char) *ent);
	d2_SetForm(windowId, 0);
	d2_SetForm(windowId, formId);
	gm_CollectBuildingStock(ent, &stock, 1);

	for (i = 0; i < rowCount; i++) {
		d2_ProductionPanels[i].element_ids[0] = -1;
		if (d2_ProduktionCategoryFilter) {
			for (j = 0; j < 4; j++) {
				if (d2_ProductionPanels[i].ingredient_item_ids[j] == d2_ProduktionCategoryFilter) {
					d2_ProductionPanels[i].element_ids[0] = j;
				}
			}
		}
	}

	for (i = 0; i < rowCount; i++) {
		delta = 0;
		if (d2_ProductionPanels[i].element_ids[1] < 0) {
			handle = d2_CreateChildWindow(
				d2_ProductionPanels[i].window_x,
				d2_ProductionPanels[i].window_y,
				0xcd,
				0x57,
				0x10,
				d2_CurrentWindowId
			);
			d2_ProductionPanels[i].element_ids[1] = handle;
			D2_WIN_FONT(handle) = 0x54;
			/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
			if (category == 3) {
				d2_AddElementToWindow(0, 0, 0x74c, handle);
			}
			else {
				d2_AddElementToWindow(0, 0, 0x74c, handle);
			}
			d2_ProductionPanels[i].element_ids[2] = d2_AddElementToWindow(
				0xd,
				5,
				d2_ProductionPanels[i].product_id + 0xdf,
				d2_ProductionPanels[i].element_ids[1]
			);
			D2_CTL_V05C(d2_ProductionPanels[i].element_ids[2]) = 1;
			D2_CTL_OVERLAY_SPRITE_OFFSET_X(d2_ProductionPanels[i].element_ids[2]) = -1;
			D2_CTL_OVERLAY_SPRITE_OFFSET_Y(d2_ProductionPanels[i].element_ids[2]) = -1;
			for (j = 0; j < 4; j++) {
				if (d2_ProductionPanels[i].ingredient_item_ids[j]) {
					d2_ProductionPanels[i].ingredient_image_ids[j] = d2_AddWindowImage(
						j * 0x31 + 0x11,
						0x3a,
						d2_ProductionPanels[i].ingredient_item_ids[j] + 0xdf,
						d2_ProductionPanels[i].element_ids[1],
						-2
					);
					D2_CTL_V05C(d2_ProductionPanels[i].ingredient_image_ids[j]) = 1;
					d2_SetElementFont(d2_ProductionPanels[i].ingredient_image_ids[j], 0x54);
					_itoa(PANEL_PROTO(i).ingredient_amounts[j], numbuf, 10);
					d2_SetControlText(d2_ProductionPanels[i].ingredient_image_ids[j], (int) numbuf);
					D2_CTL_V1DC(d2_ProductionPanels[i].ingredient_image_ids[j]) = -8;
					D2_CTL_V1E0(d2_ProductionPanels[i].ingredient_image_ids[j]) = 6;
					D2_CTL_OVERLAY_SPRITE_OFFSET_X(d2_ProductionPanels[i].ingredient_image_ids[j]) = -1;
					D2_CTL_OVERLAY_SPRITE_OFFSET_Y(d2_ProductionPanels[i].ingredient_image_ids[j]) = -1;
				}
			}
			handle = d2_CreateChildWindow(0x43, 4, 0x88, 0x32, 0x10, d2_ProductionPanels[i].element_ids[1]);
			d2_ProductionPanels[i].detail_window_id = handle;
			D2_WIN_FONT(handle) = 0x54;
		}

		status = 0;
		for (j = 0; j < 4; j++) {
			if (d2_ProductionPanels[i].ingredient_item_ids[j]) {
				for (idx = 0; idx < stock.n; idx++) {
					if (stock.ids[idx] == d2_ProductionPanels[i].ingredient_item_ids[j]) {
						break;
					}
				}
				if (idx >= stock.n) {
					status = 2;
					D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(d2_ProductionPanels[i].ingredient_image_ids[j]) = 0x74f;
					if (d2_ProductionPanels[i].element_ids[0] == j) {
						delta = PANEL_PROTO(i).ingredient_amounts[j];
					}
				}
				else if (stock.vals[idx] < PANEL_PROTO(i).ingredient_amounts[j]) {
					D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(d2_ProductionPanels[i].ingredient_image_ids[j]) = 0x74e;
					if (status <= 1) {
						status = 1;
					}
					delta = PANEL_PROTO(i).ingredient_amounts[j] - stock.vals[idx];
				}
				else {
					D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(d2_ProductionPanels[i].ingredient_image_ids[j]) = 0x74d;
				}
			}
		}
		D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(d2_ProductionPanels[i].element_ids[2]) = status + 0x750;

		found = he_StartHandlungSearch(2, 0, 4, 3, *(unsigned int*) (ent + 1));
		while (found != 0) {
			if (found->f_ac.u16 == d2_ProductionPanels[i].product_id) {
				break;
			}
			found = he_fn_Handlung();
		}
		if (found == 0) {
			found = he_StartHandlungSearch(2, 0, 3, 3, *(unsigned int*) (ent + 1));
			while (found != 0) {
				if (found->f_ac.u16 == d2_ProductionPanels[i].product_id) {
					break;
				}
				found = he_fn_Handlung();
			}
		}

		if (found != 0 && (found->f_14 || found->f_18)) {
			state = 0;
			idx = gm_GetSeason(&gm_GameTime);
			key = *(int*) &gm_GameTimeHour & 0xffff;
			if ((float) key >= gm_BuildingOpenHours[idx] && (float) key < gm_BuildingCloseHours[idx] &&
				found->kind.c == 4 && found->f_c8.s32 == 0) {
				state = 0x4fc;
			}
			else if (found->kind.c == 4) {
				state = 0x50b;
			}
			else if (found->kind.c == 3) {
				state = 0x50c;
			}
			if (d2_ProductionPanels[i].element_ids[3] >= 0 &&
				D2_CTL_V008(d2_ProductionPanels[i].element_ids[3]) != state) {
				D2_DESTROY_ELEM(d2_ProductionPanels[i].element_ids[3]);
				d2_ProductionPanels[i].element_ids[3] = -1;
			}
			if (d2_ProductionPanels[i].element_ids[3] < 0) {
				d2_ProductionPanels[i].element_ids[3] =
					d2_AddElementToWindow(0xd, 5, state, d2_ProductionPanels[i].element_ids[1]);
			}
			state = found->f_18 + found->f_14;
			if (found->kind.c == 4) {
				D2_CTL_V1F4(d2_ProductionPanels[i].element_ids[2]) =
					1.0 - found->f_b4.f32 / *(float*) (((char*) found) + 0xb8);
			}
			else if (found->kind.c == 3) {
				D2_CTL_V1F4(d2_ProductionPanels[i].element_ids[2]) = 1.0 - found->f_b0 / found->f_b4.f32;
			}
		}
		else {
			if (d2_ProductionPanels[i].element_ids[3] != -1) {
				D2_DESTROY_ELEM(d2_ProductionPanels[i].element_ids[3]);
				d2_ProductionPanels[i].element_ids[3] = -1;
			}
			if (d2_ProductionPanels[i].element_ids[2] != -1) {
				D2_CTL_V1F4(d2_ProductionPanels[i].element_ids[2]) = 0.0f;
			}
			state = 0;
		}

		for (j = 0; j < 4; j++) {
			if (d2_ProductionPanels[i].ingredient_item_ids[j]) {
				D2_CTL_V03C(d2_ProductionPanels[i].ingredient_image_ids[j]) = 0;
			}
		}

		if (d2_ProductionPanels[i].element_ids[0] < 0) {
			d2_CurrentWindowId = d2_ProductionPanels[i].detail_window_id;
			if (mode == 0) {
				io_AppendText((char*) (ADDR_6AA194), state, 0x51e, 0xb8, d2_ProductionPanels[i].product_id * 2 + 0x9a8);
			}
			else if (mode == 1) {
				io_AppendText((char*) (ADDR_6AA17C), state, 0x51e, 0xba, d2_ProductionPanels[i].product_id * 2 + 0x9a8);
			}
			else {
				io_AppendText((char*) (ADDR_6AA164), state, 0x51e, 0xbb, d2_ProductionPanels[i].product_id * 2 + 0x9a8);
			}
		}
		else if (delta != 0) {
			D2_CTL_V03C(d2_ProductionPanels[i].ingredient_image_ids[d2_ProductionPanels[i].element_ids[0]]) = 1;
			d2_CurrentWindowId = d2_ProductionPanels[i].detail_window_id;
			if (PANEL_PROTO(i).value_036 == 1) {
				switch (main_GetLanguage()) {
				case 0:
					io_AppendText(
						(char*) (0xc1),
						PANEL_PROTO(i).value_036,
						d2_ProductionPanels[i].product_id * 2 + 0x9a8
					);
					break;
				case 1:
					io_AppendText(
						(char*) (0xc1),
						d2_ProductionPanels[i].product_id * 2 + 0x9a8,
						PANEL_PROTO(i).value_036
					);
					break;
				}
			}
			else {
				switch (main_GetLanguage()) {
				case 0:
					io_AppendText(
						(char*) (0xc2),
						PANEL_PROTO(i).value_036,
						d2_ProductionPanels[i].product_id * 2 + 0x9a8
					);
					break;
				case 1:
					io_AppendText(
						(char*) (0xc2),
						d2_ProductionPanels[i].product_id * 2 + 0x9a8,
						PANEL_PROTO(i).value_036
					);
					break;
				}
			}
			if (d2_ProductionPanels[i].ingredient_quantities[d2_ProductionPanels[i].element_ids[0]] == 1) {
				io_AppendText(
					(char*) (0xc3),
					1,
					d2_ProductionPanels[i].ingredient_item_ids[d2_ProductionPanels[i].element_ids[0]] * 2 + 0x9a8
				);
			}
			else {
				io_AppendText(
					(char*) (0xc4),
					d2_ProductionPanels[i].ingredient_quantities[d2_ProductionPanels[i].element_ids[0]],
					d2_ProductionPanels[i].ingredient_item_ids[d2_ProductionPanels[i].element_ids[0]] * 2 + 0x9a8
				);
			}
			if (delta == 1) {
				io_AppendText((char*) (0xc5));
			}
			else {
				io_AppendText((char*) (0xc6), delta);
			}
		}
		else {
			D2_CTL_V03C(d2_ProductionPanels[i].ingredient_image_ids[d2_ProductionPanels[i].element_ids[0]]) = 1;
			d2_CurrentWindowId = d2_ProductionPanels[i].detail_window_id;
			if (PANEL_PROTO(i).value_036 == 1) {
				switch (main_GetLanguage()) {
				case 0:
					io_AppendText(
						(char*) (0xc1),
						PANEL_PROTO(i).value_036,
						d2_ProductionPanels[i].product_id * 2 + 0x9a8
					);
					break;
				case 1:
					io_AppendText(
						(char*) (0xc1),
						d2_ProductionPanels[i].product_id * 2 + 0x9a8,
						PANEL_PROTO(i).value_036
					);
					break;
				}
			}
			else {
				switch (main_GetLanguage()) {
				case 0:
					io_AppendText(
						(char*) (0xc2),
						PANEL_PROTO(i).value_036,
						d2_ProductionPanels[i].product_id * 2 + 0x9a8
					);
					break;
				case 1:
					io_AppendText(
						(char*) (0xc2),
						d2_ProductionPanels[i].product_id * 2 + 0x9a8,
						PANEL_PROTO(i).value_036
					);
					break;
				}
			}
			if (d2_ProductionPanels[i].ingredient_quantities[d2_ProductionPanels[i].element_ids[0]] == 1) {
				io_AppendText(
					(char*) (0xc3),
					1,
					d2_ProductionPanels[i].ingredient_item_ids[d2_ProductionPanels[i].element_ids[0]] * 2 + 0x9a8
				);
			}
			else {
				io_AppendText(
					(char*) (0xc4),
					d2_ProductionPanels[i].ingredient_quantities[d2_ProductionPanels[i].element_ids[0]],
					d2_ProductionPanels[i].ingredient_item_ids[d2_ProductionPanels[i].element_ids[0]] * 2 + 0x9a8
				);
			}
		}

		d2_SetForm(windowId, formId);
	}

	for (; i < 16; i++) {
		if (d2_ProductionPanels[i].element_ids[1] >= 0) {
			d2_ProductionPanels[i].element_ids[0] = -1;
			D2_DESTROY_ELEM(d2_ProductionPanels[i].element_ids[1]);
			d2_ProductionPanels[i].element_ids[1] = -1;
			d2_ProductionPanels[i].element_ids[2] = -1;
			d2_ProductionPanels[i].element_ids[3] = -1;
			for (j = 0; j < 4; j++) {
				d2_ProductionPanels[i].ingredient_image_ids[j] = -1;
			}
			d2_ProductionPanels[i].detail_window_id = -1;
		}
	}
}
