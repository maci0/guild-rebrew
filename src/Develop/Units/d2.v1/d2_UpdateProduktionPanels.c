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

extern char d2_ProductionPanels[];
extern char gm_GameTime[];

int d2_SetForm(int k, int i);
int gm_CollectBuildingStock(char* o, void* out, int producers);
int d2_CreateChildWindow(int x, int y, int cx, int cy, int flags, int win);
int d2_AddElementToWindow(int x, int y, int a3, int win);
int d2_AddWindowImage(int x, int y, int a3, int win, int a5);
int gm_GetElapsedMinutes(void* a, void* b);
HE_ACTION_RECORD* he_StartHandlungSearch(int n, ...);
HE_ACTION_RECORD* he_fn_Handlung(void);
int io_AppendText(char*, ...);
#include "Develop/Units/d2.v1/d2_gui.h"
extern Win_1015f40 d2_Windows[0x60];
#if defined(REBREW_GOLD)
#define D2_WIN_FONT(w) (*(short*) (0xf8f39c + (w) * 0x3c4))
#define D2_CTL_V05C(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].value_04c)
#define D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].overlay_sprite_resource_id)
#define D2_CTL_OVERLAY_SPRITE_OFFSET_X(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].overlay_sprite_offset_x)
#define D2_CTL_OVERLAY_SPRITE_OFFSET_Y(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].overlay_sprite_offset_y)
#define D2_CTL_V1F4(i) (((D2_CONTROL_GOLD*) (d2_Controls))[(i)].value_1e4.real)
#define D2_DESTROY_ELEM d2_DestroyGuiElement
#else
#if defined(REBREW_GOLDDETL)
#define D2_WIN_FONT(w) (*(int*) (((int) d2_Windows + 0x28c) + (w) * 0x3cc))
#else
#define D2_WIN_FONT(w) (*(int*) (((int) d2_Windows + 0x28c) + (w) * 0x3cc))
#endif
#define D2_CTL_V05C(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_05c)
#define D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].overlay_sprite_resource_id)
#define D2_CTL_OVERLAY_SPRITE_OFFSET_X(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].overlay_sprite_offset_x)
#define D2_CTL_OVERLAY_SPRITE_OFFSET_Y(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].overlay_sprite_offset_y)
#define D2_CTL_V1F4(i) (((D2_CONTROL_TL*) (d2_Controls))[(i)].value_1f4.real)
#define D2_DESTROY_ELEM d2_DestroyElement
#endif
/* ADDRESS: GOLDTL 0x00594de0 */
/* ADDRESS: GOLDDETL 0x0057a8a0 */
void d2_UpdateProduktionPanels(int formIdArg, int formTabArg, int panelCountArg)
{
	int stock[0xb8 / 4];
	unsigned char* obj;
	HE_ACTION_RECORD* row;
	int* dp;
	int y;
	int n;
	int status;
	int off;
	int w;
	float t1;
	int t2;
	int i;
	int k;
	unsigned short* prot;

	/* List record buffer: gm_CollectBuildingStock fills 0xb8 bytes. Only the count at
	 * +4, the item ids at +0x48 and the values at +0x68 are read here. */
	obj = 0;
	if (d2_VisitedBuilding != 0) {
		obj = (unsigned char*) d2_VisitedBuilding;
	}
	else if (d2_InteriorBuilding != 0) {
		obj = d2_InteriorBuilding;
	}
	d2_SetForm(formIdArg, 0);
	d2_SetForm(formIdArg, formTabArg);
	gm_CollectBuildingStock((char*) obj, stock, 1);

	for (i = 0; i < panelCountArg; i++) {
		if (((Panel*) d2_ProductionPanels)[i].element_ids[1] < 0) {
			w = d2_CreateChildWindow(
				((Panel*) d2_ProductionPanels)[i].window_x,
				((Panel*) d2_ProductionPanels)[i].window_y,
				0xcd,
				0x57,
				0x10,
				d2_CurrentWindowId
			);
			((Panel*) d2_ProductionPanels)[i].element_ids[1] = w;
			t2 = 0x54;
			D2_WIN_FONT(w) = t2;
			d2_AddElementToWindow(0, 0, 0x749, w);
			if (i == 0) {
				((Panel*) d2_ProductionPanels)[i].element_ids[2] =
					d2_AddElementToWindow(0xd, 5, 0x74a, ((Panel*) d2_ProductionPanels)[i].element_ids[1]);
			}
			else {
				((Panel*) d2_ProductionPanels)[i].element_ids[2] = d2_AddElementToWindow(
					0xd,
					5,
					((Panel*) d2_ProductionPanels)[i].product_id + 0xdf,
					((Panel*) d2_ProductionPanels)[i].element_ids[1]
				);
			}
			D2_CTL_V05C(((Panel*) d2_ProductionPanels)[i].element_ids[2]) = 1;
			D2_CTL_OVERLAY_SPRITE_OFFSET_X(((Panel*) d2_ProductionPanels)[i].element_ids[2]) = -1;
			D2_CTL_OVERLAY_SPRITE_OFFSET_Y(((Panel*) d2_ProductionPanels)[i].element_ids[2]) = -1;
			for (y = 0x11, dp = ((Panel*) d2_ProductionPanels)[i].ingredient_image_ids; y < 0xd5; y += 0x31, dp++) {
				if (dp[-14] != 0) {
					w = d2_AddWindowImage(
						y,
						0x3a,
						dp[-14] + 0xdf,
						((Panel*) d2_ProductionPanels)[i].element_ids[1],
						-2
					);
					*dp = w;
					D2_CTL_V05C(*dp) = 1;
					D2_CTL_OVERLAY_SPRITE_OFFSET_X(*dp) = -1;
					D2_CTL_OVERLAY_SPRITE_OFFSET_Y(*dp) = -1;
				}
			}
			w = d2_CreateChildWindow(0x43, 4, 0x88, 0x32, 0x10, ((Panel*) d2_ProductionPanels)[i].element_ids[1]);
			((Panel*) d2_ProductionPanels)[i].detail_window_id = w;
			D2_WIN_FONT(w) = t2;
		}

		status = 0;
		for (off = 0x26, dp = ((Panel*) d2_ProductionPanels)[i].ingredient_image_ids; off < 0x2e; off += 2, dp++) {
			if (dp[-14] == 0) {
				continue;
			}
			for (n = 0; n < stock[1]; n++) {
				if ((int) *(unsigned short*) ((unsigned char*) stock + 0x48 + n * 2) == dp[-14]) {
					break;
				}
			}
			if (n >= stock[1]) {
				status = 2;
				D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(*dp) = 0x74f;
			}
			else {
				w = off + (((Panel*) d2_ProductionPanels)[i].product_id << 6);
				prot = (unsigned short*) ((unsigned char*) lpObjektePROT + w +
										  ((Panel*) d2_ProductionPanels)[i].product_id);
				if (*(int*) ((unsigned char*) stock + 0x68 + n * 4) < (int) *prot) {
					D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(*dp) = 0x74e;
					if (status <= 1) {
						status = 1;
					}
				}
				else {
					D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(*dp) = 0x74d;
				}
			}
		}
		D2_CTL_OVERLAY_SPRITE_RESOURCE_ID(((Panel*) d2_ProductionPanels)[i].element_ids[2]) = status + 0x750;
		stock[0] = 0;
		status = *(volatile int*) stock;

		if (i == status) {
			row = he_StartHandlungSearch(2, status, 9, 3, *(int*) (obj + 1));
		}
		else {
			row = he_StartHandlungSearch(2, status, 8, 3, *(int*) (obj + 1));
			while ((HE_ACTION_RECORD*) status != row &&
				   (int) row->f_ac.u16 != ((Panel*) d2_ProductionPanels)[i].product_id) {
				row = he_fn_Handlung();
			}
		}
		if ((HE_ACTION_RECORD*) status != row && (row->f_14 != status || row->f_18 != status)) {
			if (((Panel*) d2_ProductionPanels)[i].element_ids[3] < 0) {
				((Panel*) d2_ProductionPanels)[i].element_ids[3] =
					d2_AddElementToWindow(0xd, 5, 0x4fd, ((Panel*) d2_ProductionPanels)[i].element_ids[1]);
			}
			status = row->f_18 + row->f_14;
			t1 = gm_GetElapsedMinutes(((char*) row + 0x44), ((char*) row + 0x52));
			D2_CTL_V1F4(((Panel*) d2_ProductionPanels)[i].element_ids[2]) =
				gm_GetElapsedMinutes(((char*) row + 0x44), gm_GameTime) / t1;
		}
		else {
			if (((Panel*) d2_ProductionPanels)[i].element_ids[3] != -1) {
				D2_DESTROY_ELEM(((Panel*) d2_ProductionPanels)[i].element_ids[3]);
				((Panel*) d2_ProductionPanels)[i].element_ids[3] = -1;
			}
			if (((Panel*) d2_ProductionPanels)[i].element_ids[2] != -1) {
				D2_CTL_V1F4(((Panel*) d2_ProductionPanels)[i].element_ids[2]) = (float) status;
			}
		}

		if (i == 0) {
			d2_CurrentWindowId = ((Panel*) d2_ProductionPanels)[i].detail_window_id;
			io_AppendText((char*) (0xc8), status, 0x51e);
		}
		else {
			d2_CurrentWindowId = ((Panel*) d2_ProductionPanels)[i].detail_window_id;
			io_AppendText((char*) (0xc9), status, 0x51e, ((Panel*) d2_ProductionPanels)[i].product_id * 2 + 0x9a8);
		}
		d2_SetForm(formIdArg, formTabArg);
	}

	/* Tear down the remaining entries. The reference stops when the c[1]
	 * field address reaches 0x779710, which is 16 entries of 0x58 from
	 * 0x779160, so the index bound is 16. */
	if (i < 0x10) {
		dp = &((Panel*) d2_ProductionPanels)[i].element_ids[1];
		k = i;
		while (dp < &((Panel*) d2_ProductionPanels)[0x10].element_ids[1]) {
			if (*dp >= 0) {
				dp[-1] = -1;
				D2_DESTROY_ELEM(*dp);
				dp[0] = -1;
				dp[1] = -1;
				dp[3] = -1;
				dp[2] = -1;
				dp[4] = -1;
				dp[5] = -1;
				dp[6] = -1;
				dp[7] = -1;
			}
			dp = (int*) ((char*) dp + sizeof(Panel));
		}
	}
}
