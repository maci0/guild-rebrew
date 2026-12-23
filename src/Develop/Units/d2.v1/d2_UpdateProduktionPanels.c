#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/client_types.h"
/* Panel table entry. The 0x58 entry stride comes from the entry addressing in
 * this body (index * 0x58). The named fields are the offsets this body reads
 * or writes; bytes that no access reaches stay padding. */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"
typedef struct {
	int product_id;
	int ingredient_item_ids[4];
	char pad14[0x24 - 0x14];
	int window_x;
	int window_y;
	int element_ids[4];
	int ingredient_image_ids[4];
	int detail_window_id;
	char pad50[0x58 - 0x50];
} Panel;

/* Stock list filled by gm_CollectBuildingStock (0xb8 bytes). */
typedef struct {
	int f_0;
	int n;
	char pad8[0x48 - 0x8];
	unsigned short ids[16];
	int vals[20];
} Stock;

extern Panel d2_ProductionPanels[16];
extern char gm_GameTime[];

int d2_SetForm(int k, int i);
int gm_CollectBuildingStock(char* o, void* out, int producers);
#if defined(REBREW_GOLD)
int d2_CreateChildWindow(short x, short y, short width, short height, int flags, int parent);
int d2_AddElementToWindow(short x, short y, int image, int window);
#else
int d2_CreateChildWindow(int x, int y, int cx, int cy, int flags, int win);
int d2_AddElementToWindow(int x, int y, int a3, int win);
#endif
int gm_GetElapsedMinutes(void* a, void* b);
HE_ACTION_RECORD* he_StartHandlungSearch(int n, ...);
HE_ACTION_RECORD* he_fn_Handlung(void);
int io_AppendText(char*, ...);
#include "Develop/Units/d2.v1/d2_gui.h"
#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
#define lpObjektePROT g_item_def_table
#define D2_WIN_FONT(w) (d2_Windows[(w)].font)
#define D2_CTL_V05C(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].value_04c)
#define D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].overlay_sprite_resource_id)
#define D2_CTL_OVERLAY_SPRITE_OFFSET_X(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].overlay_sprite_offset_x)
#define D2_CTL_OVERLAY_SPRITE_OFFSET_Y(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].overlay_sprite_offset_y)
#define D2_CTL_V1F4(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].value_1e4.real)
#define D2_CTL_V1F4_BITS(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].value_1e4.bits)
#define D2_DESTROY_ELEM d2_DestroyElement
#else
extern Win_1015f40 d2_Windows[0x60];
#if defined(REBREW_GOLDDETL)
#define D2_WIN_FONT(w) (*(int*) (((int) d2_Windows + 0x28c) + (w) * 0x3cc))
#else
extern int g_10161cc[];
#define D2_WIN_FONT(w) (g_10161cc[(w) * 243])
#endif
#define D2_CTL_V05C(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_05c)
#define D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].overlay_sprite_resource_id)
#define D2_CTL_OVERLAY_SPRITE_OFFSET_X(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].overlay_sprite_offset_x)
#define D2_CTL_OVERLAY_SPRITE_OFFSET_Y(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].overlay_sprite_offset_y)
#define D2_CTL_V1F4(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_1f4.real)
#define D2_CTL_V1F4_BITS(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_1f4.bits)
#define D2_DESTROY_ELEM d2_DestroyElement
#endif
#define PANEL_PROTO(i) (((OBJECT_PROTOTYPE*) lpObjektePROT)[d2_ProductionPanels[i].product_id])
/* ADDRESS: GOLDTL 0x00594de0 */
/* ADDRESS: GOLD 0x0058c760 */
/* ADDRESS: GOLDDE 0x0058c680 */
/* ADDRESS: GOLDDETL 0x0057a8a0 */
void d2_UpdateProduktionPanels(int formIdArg, int formTabArg, int panelCountArg, char* unusedArg)
{
	Stock stock;
	unsigned char* obj;
	HE_ACTION_RECORD* row;
	float t1;
	int amount;
	int font;
	int w;
	int status;
	int n;
	int j;
	int i;

	obj = 0;
	if (d2_VisitedBuilding != 0) {
		obj = (unsigned char*) d2_VisitedBuilding;
	}
	else if (d2_InteriorBuilding != 0) {
		obj = d2_InteriorBuilding;
	}
	d2_SetForm(formIdArg, 0);
	d2_SetForm(formIdArg, formTabArg);
	gm_CollectBuildingStock((char*) obj, &stock, 1);

	for (i = 0; i < panelCountArg; i++) {
		if (d2_ProductionPanels[i].element_ids[1] < 0) {
			w = d2_CreateChildWindow(
				d2_ProductionPanels[i].window_x,
				d2_ProductionPanels[i].window_y,
				0xcd,
				0x57,
				0x10,
				d2_CurrentWindowId
			);
			d2_ProductionPanels[i].element_ids[1] = w;
			font = 0x54;
			D2_WIN_FONT(w) = font;
			d2_AddElementToWindow(0, 0, 0x749, w);
			if (i == 0) {
				d2_ProductionPanels[0].element_ids[2] =
					d2_AddElementToWindow(0xd, 5, 0x74a, d2_ProductionPanels[0].element_ids[1]);
			}
			else {
				d2_ProductionPanels[i].element_ids[2] = d2_AddElementToWindow(
					0xd,
					5,
					d2_ProductionPanels[i].product_id + 0xdf,
					d2_ProductionPanels[i].element_ids[1]
				);
			}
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
					D2_CTL_OVERLAY_SPRITE_OFFSET_X(d2_ProductionPanels[i].ingredient_image_ids[j]) = -1;
					D2_CTL_OVERLAY_SPRITE_OFFSET_Y(d2_ProductionPanels[i].ingredient_image_ids[j]) = -1;
				}
			}
			w = d2_CreateChildWindow(0x43, 4, 0x88, 0x32, 0x10, d2_ProductionPanels[i].element_ids[1]);
			d2_ProductionPanels[i].detail_window_id = w;
			D2_WIN_FONT(w) = font;
		}

		status = 0;
		for (j = 0; j < 4; j++) {
			if (d2_ProductionPanels[i].ingredient_item_ids[j]) {
				for (n = 0; n < stock.n; n++) {
					if (stock.ids[n] == d2_ProductionPanels[i].ingredient_item_ids[j]) {
						break;
					}
				}
				if (n >= stock.n) {
					status = 2;
					D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(d2_ProductionPanels[i].ingredient_image_ids[j]) = 0x74f;
				}
				else if (stock.vals[n] < PANEL_PROTO(i).ingredient_amounts[j]) {
					D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(d2_ProductionPanels[i].ingredient_image_ids[j]) = 0x74e;
					if (status <= 1) {
						status = 1;
					}
				}
				else {
					D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(d2_ProductionPanels[i].ingredient_image_ids[j]) = 0x74d;
				}
			}
		}
		D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(d2_ProductionPanels[i].element_ids[2]) = status + 0x750;

		if (i == 0) {
			row = he_StartHandlungSearch(2, 0, 9, 3, *(int*) (obj + 1));
		}
		else {
			row = he_StartHandlungSearch(2, 0, 8, 3, *(int*) (obj + 1));
			while (row != 0) {
				if (row->f_ac.u16 == d2_ProductionPanels[i].product_id) {
					break;
				}
				row = he_fn_Handlung();
			}
		}
		if (row != 0 && (row->f_14 || row->f_18)) {
			if (d2_ProductionPanels[i].element_ids[3] < 0) {
				d2_ProductionPanels[i].element_ids[3] =
					d2_AddElementToWindow(0xd, 5, 0x4fd, d2_ProductionPanels[i].element_ids[1]);
			}
			amount = row->f_14 + row->f_18;
			t1 = gm_GetElapsedMinutes(((char*) row + 0x44), ((char*) row + 0x52));
			D2_CTL_V1F4(d2_ProductionPanels[i].element_ids[2]) =
				gm_GetElapsedMinutes(((char*) row + 0x44), gm_GameTime) / t1;
		}
		else {
			if (d2_ProductionPanels[i].element_ids[3] != -1) {
				D2_DESTROY_ELEM(d2_ProductionPanels[i].element_ids[3]);
				d2_ProductionPanels[i].element_ids[3] = -1;
			}
			if (d2_ProductionPanels[i].element_ids[2] != -1) {
				D2_CTL_V1F4_BITS(d2_ProductionPanels[i].element_ids[2]) = 0;
			}
			amount = 0;
		}

		if (i == 0) {
			d2_CurrentWindowId = d2_ProductionPanels[0].detail_window_id;
			io_AppendText((char*) (0xc8), amount, 0x51e);
		}
		else {
			d2_CurrentWindowId = d2_ProductionPanels[i].detail_window_id;
			io_AppendText((char*) (0xc9), amount, 0x51e, d2_ProductionPanels[i].product_id * 2 + 0x9a8);
		}
		d2_SetForm(formIdArg, formTabArg);
	}

	/* Tear down the remaining entries. */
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
