#include "Develop/DieGildeAddOn/game/client_game_tables.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char* lpObjektePROT;
extern int g_7798a0;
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
int __cdecl d2_AddWindowImage(int, int, int, int, int);
void __cdecl d2_SetControlText(int, int);
void __cdecl d2_SetElementFont(int, int);
void __cdecl d2_DestroyElement(int);
int __cdecl io_AppendText(char*, ...);
int __cdecl gm_GetSeason(int*);
int __cdecl main_GetLanguage(void);
#include <stdlib.h>
extern const double g_6629c8;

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

/* 16 building rows at 0x779160, stride 0x58. */
#define g_row(i) ((char*) (0x779160 + (i) * 0x58))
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

#define g_object(idx) ((char*)&((D2_CONTROL_TL*)d2_Controls)[(idx)])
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
		ent = (char*) d2_VisitedBuilding;
	}
	gm_GetBuildingTypeCategory((unsigned char) *ent);
	d2_SetForm(windowId, 0);
	d2_SetForm(windowId, formId);
	gm_CollectBuildingStock(ent, &stock, 1);

	if (rowCount > 0) {
		row = g_row(0);
		for (i = rowCount; i > 0; i--) {
			g_row_sel(row) = -1;
			if (g_7798a0) {
				for (j = 0; j < 4; j++) {
					if (g_row_cat(row, j) == g_7798a0) {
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
			*(int*) (idx * 0x3cc + 0x10161cc) = 0x54;
			d2_AddElementToWindow(0, 0, 0x74c, idx);
			g_row_sub(g_row(i)) = d2_AddElementToWindow(0xd, 5, g_row_type(g_row(i)) + 0xdf,
			                              g_row_handle(g_row(i)));
			key = 0x26;
			delta = 0x11;
			slot = g_row(i) + 0x3c;
			*(int*)&((D2_CONTROL_TL*)d2_Controls)[g_row_sub(g_row(i))].value_05c = 1;
			*(int*)&((D2_CONTROL_TL*)d2_Controls)[g_row_sub(g_row(i))].value_1e8 = -1;
			*(int*)&((D2_CONTROL_TL*)d2_Controls)[g_row_sub(g_row(i))].value_1ec = -1;
			do {
				if (*(int*) (slot - 0x38)) {
					*(int*) slot = d2_AddWindowImage(delta, 0x3a,
					                            *(int*) (slot - 0x38) + 0xdf,
					                            g_row_handle(g_row(i)), -2);
					*(int*)&((D2_CONTROL_TL*)d2_Controls)[*(int*) slot].value_05c = 1;
					d2_SetElementFont(*(int*) slot, 0x54);
					_itoa(g_id_field(g_row(i), key), numbuf, 10);
					d2_SetControlText(*(int*) slot, (int) numbuf);
					*(int*)&((D2_CONTROL_TL*)d2_Controls)[*(int*) slot].value_1dc = -8;
					*(int*)&((D2_CONTROL_TL*)d2_Controls)[*(int*) slot].value_1e0 = 6;
					*(int*)&((D2_CONTROL_TL*)d2_Controls)[*(int*) slot].value_1e8 = -1;
					*(int*)&((D2_CONTROL_TL*)d2_Controls)[*(int*) slot].value_1ec = -1;
				}
				key += 2;
				slot += 4;
				delta += 0x31;
			} while (key < 0x2e);
			idx = d2_CreateChildWindow(0x43, 4, 0x88, 0x32, 0x10, g_row_handle(g_row(i)));
			g_row_last(g_row(i)) = idx;
			*(int*) (idx * 0x3cc + 0x10161cc) = 0x54;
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
						*(int*)&((D2_CONTROL_TL*)d2_Controls)[*(int*) slot].value_1e4 = 0x74d;
						pick = delta;
					} else {
						*(int*)&((D2_CONTROL_TL*)d2_Controls)[*(int*) slot].value_1e4 = 0x74e;
						if (status <= 1) {
							status = 1;
						}
						delta = (unsigned int) g_id_field(g_row(i), key) - stock.vals[idx];
						pick = delta;
					}
				} else {
					status = 2;
					*(int*)&((D2_CONTROL_TL*)d2_Controls)[*(int*) slot].value_1e4 = 0x74f;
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
		*(int*)&((D2_CONTROL_TL*)d2_Controls)[g_row_sub(g_row(i))].value_1e4 = status + 0x750;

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
			idx = gm_GetSeason((int*) 0x7f4c00);
			key = *(int*) 0x7f4c04 & 0xffff;
			if ((float) key >= *(float*) (idx * 4 + (int) g_696540)
			    && (float) key < *(float*) (idx * 4 + (int) g_696550)) {
				if (found->kind.c == 4 && found->f_c8 == 0) {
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
			    && *(int*)&((D2_CONTROL_TL*)d2_Controls)[g_row_extra(g_row(i))].value_008 != state) {
				d2_DestroyElement(g_row_extra(g_row(i)));
				g_row_extra(g_row(i)) = -1;
			}
			if (g_row_extra(g_row(i)) <= -1) {
				g_row_extra(g_row(i)) = d2_AddElementToWindow(0xd, 5, state, g_row_handle(g_row(i)));
			}
			delta = found->f_18 + found->f_14;
			if (found->kind.c == 4) {
				*(float*)&((D2_CONTROL_TL*)d2_Controls)[g_row_sub(g_row(i))].value_1f4.real =
					g_6629c8 - found->f_b4.f32 / *(float*) (((char *) found) + 0xb8);
			} else if (found->kind.c == 3) {
				*(float*)&((D2_CONTROL_TL*)d2_Controls)[g_row_sub(g_row(i))].value_1f4.real =
					g_6629c8 - (float) found->f_b0 / found->f_b4.f32;
			}
		} else {
			if (g_row_extra(g_row(i)) != -1) {
				d2_DestroyElement(g_row_extra(g_row(i)));
				g_row_extra(g_row(i)) = -1;
			}
			if (g_row_sub(g_row(i)) != -1) {
				*(float*)&((D2_CONTROL_TL*)d2_Controls)[g_row_sub(g_row(i))].value_1f4.real = 0.0f;
			}
			idx = 0;
		}

		slot = g_row(i) + 0x3c;
		for (j = 4; j != 0; j--) {
			if (*(int*) (slot - 0x38)) {
				*(int*)&((D2_CONTROL_TL*)d2_Controls)[*(int*) slot].value_03c = 0;
			}
			slot += 4;
		}

		key = g_row_sel(g_row(i));
		if (key <= -1) {
			d2_CurrentWindowId = g_row_last(g_row(i));
			if (mode != 0) {
				if (mode != 1) {
					io_AppendText((char*) (0x6aa164), delta, 0x51e, 0xbb, g_row_type(g_row(i)) * 2 + 0x9a8);
				} else {
					io_AppendText((char*) (0x6aa17c), delta, 0x51e, 0xba, g_row_type(g_row(i)) * 2 + 0x9a8);
				}
			} else {
				io_AppendText((char*) (0x6aa194), delta, 0x51e, 0xb8, g_row_type(g_row(i)) * 2 + 0x9a8);
			}
		} else if (pick != 0) {
			*(int*)&((D2_CONTROL_TL*)d2_Controls)[g_row_item(g_row(i), key)].value_03c = 1;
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
			*(int*)&((D2_CONTROL_TL*)d2_Controls)[g_row_item(g_row(i), key)].value_03c = 1;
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
			d2_DestroyElement(g_row_handle(row));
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
