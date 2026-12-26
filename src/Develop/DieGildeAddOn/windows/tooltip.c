/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h"
#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_gui_control.h"
#include "Develop/Units/d2.v1/d2_win.h"
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
/* clang-format on */

#define CLEARED_BLOCK ((int) d2_InteractionScratchTable)

#if defined(REBREW_GOLD)
#define TOOLTIP_MOUSE_X g_f8a674
#define TOOLTIP_MOUSE_Y g_f8a676
#endif

#if !defined(REBREW_GOLD)
#define TOOLTIP_MOUSE_X g_100f1e8
#define TOOLTIP_MOUSE_Y g_100f1ec
#endif

#if defined(REBREW_GOLD)
#define D2_FORM_WIN0(w) (*(int*) ((char*) d2_FormPageWindows + (w) * 0x2ac))
#endif

#if !defined(REBREW_GOLD)
#define D2_FORM_WIN0(w) (d2_FormPageWindows[(w)].i[0])
#endif
#define IS_CLAY(id) (((id) == 0x225 || (id) == 0x226 || (id) == 0x227) ? 1 : 0)
#define IS_GEM(id) (((id) == 0x293 || (id) == 0x294 || (id) == 0x295) ? 1 : 0)
#define IS_CLAY_OR_GEM(id)                                                                                             \
	(((id) == 0x225 || (id) == 0x226 || (id) == 0x227 || (id) == 0x293 || (id) == 0x294 || (id) == 0x295) ? 1 : 0)
#define IS_WOOD(id) (((id) == 0x1c1 || (id) == 0x1c2 || (id) == 0x1c3) ? 1 : 0)
#define IS_HERB(id) ((id) == 0x1c7 || (id) == 0x1c4 || (id) == 0x1c5 || (id) == 0x1c6 || (id) == 0x2af || (id) == 0x2b0)

#if defined(REBREW_GOLD)
#define D2_FORM_STRIDE 684
#endif

#if !defined(REBREW_GOLD)
#define D2_FORM_STRIDE 700
#endif

#if defined(REBREW_GOLD)
typedef struct D2_WIN {
	char pad00[4];
	short left;
	short top;
	short width;
	short height;
	char pad0c[0x26c - 0x0c];
	int slot;
	char pad270[0x3c4 - 0x270];
} D2_WIN;

#endif
/* 0x007e2aa0 */
typedef struct TOOLTIP_ENTITY {
	char pad000[4];
	int id; /* 0x004 */
	char pad008[0x16c - 0x008];
	int home; /* 0x16c */
	char pad170[0x21c - 0x170];
} TOOLTIP_ENTITY;

struct sel {
	char* who;
	char pad4[0x34];
};

extern char d2_InteractionScratchTable[16384];
extern int d2_HoverLatchedFlag;
extern int d2_TooltipHoveredObject;
extern int d2_SceneTooltipVisible;

#if defined(REBREW_GOLD)
extern unsigned short* sv_HoveredObjekt;
#endif
extern unsigned char g_entity_base[];
extern unsigned char* lpGebaeudeINST;

#if defined(REBREW_GOLD)
extern unsigned char* lpObjekteINST;
#endif
void io_SetMouseCursorPos(int, int);

#if defined(REBREW_GOLD)
extern short g_f8a674;
extern short g_f8a676;
#endif

#if !defined(REBREW_GOLD)
extern int g_100f1e8;
extern int g_100f1ec;
#endif
int d2_LoadForm(int, int, char*);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_AddElementToWindow(int, int, int, int);
int gm_CalcBuildingCost(void*, int);
/* 0x007746c8 */
extern int d2_SelectedBuilding;
extern GM_RECIPE_ENTRY gm_RecipeTable[37];
int* gm_LookupWeaponSpec(int);

#if defined(REBREW_GOLD)
void d2_PositionControl(short, short, int);
#endif

#if !defined(REBREW_GOLD)
void d2_PositionControl(int, int, int);
#endif
float eval_ObjektPreis2Credits(int, int);
float gm_GetSeasonPrice(int, unsigned char);
int gm_GetBuildingTechEffect(int, int, int);
int gm_FindBuildingOwner(int);
float gm_CalcBuildingProductivity(int, int, int*);
extern D2_FORM_RECORD d2_Forms[];
int txt_FindEntryIndex(char*);
int d2_BuildPersonStatusDesc(struct sel*);
float gm_GetEntityAge(unsigned short);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int);
HE_ACTION_RECORD* he_fn_Handlung(void);
void io_FormatTextBuffer(char*, char*, ...);

#if defined(REBREW_GOLD)
void d2_DispatchTutorialInput(int, int, int, int);
#endif
int main_RunFrameLoop(void*, int);

#if !defined(REBREW_GOLD)
void d2_DispatchTutorialInput(int, char*, int, int);
#endif
int d2_ShowContactTooltip(char* name);

#if defined(REBREW_GOLD)
int d2_CreatePersonTooltip(ENTITY_SLOT* entity);
#endif

#if !defined(REBREW_GOLD)
int d2_ShowPersonTooltip(ENTITY_SLOT* w);
#endif

int d2_SceneTooltipFormId = -1;
int d2_SceneTooltipEntityId = -1;
int d2_SceneTooltipWindowId = -1;
int d2_TooltipHoveredObject = 0;
int d2_SceneTooltipVisible = 0;
char d2_InteractionScratchTable[16384];

/* ADDRESS: GOLDTL 0x00590650 */
/* ADDRESS: GOLDDETL 0x00576300 */
/* ADDRESS: GOLD 0x005880b0 */
/* ADDRESS: GOLDDE 0x00587de0 */
void main_ClearStartupBuffer(void)
{
	memset((void*) CLEARED_BLOCK, 0, 0x4000);
}

#if defined(REBREW_GOLD)
#define d2_ShowPersonTooltip d2_CreatePersonTooltip
#endif
#if !defined(REBREW_GOLD)
#define sv_HoveredObjekt (*(unsigned short**) &sv_HoveredObjekt)
#endif
#if !defined(REBREW_GOLD)
#define lpObjekteINST (*(unsigned char**) &lpObjekteINST)
#endif
#if defined(REBREW_GOLD)
#define d2_CreatePersonTooltip ((int (*)(unsigned short*)) d2_CreatePersonTooltip)
#endif
#if !defined(REBREW_GOLD)
#define d2_ShowPersonTooltip ((int (*)(unsigned short*)) d2_ShowPersonTooltip)
#endif
/* ADDRESS: GOLDTL 0x00590670 */
/* ADDRESS: GOLDDETL 0x00576320 */
/* ADDRESS: GOLDDE 0x00587e00 */
void d2_UpdateSceneTooltip(void)
{
	int building_id;
	int contact_id;
	unsigned short* p;
	unsigned short* q;
	int object_id;
	unsigned char* def;

	building_id = 0;
	p = 0;
	contact_id = 0;
	object_id = 0;
	if ((d2_HoverLatchedFlag == -1 && d2_SceneTooltipEntityId != -1) ||
		(d2_TooltipHoveredObject != 0 && io_MiddleButtonHeld == 0 && d2_SceneTooltipFormId != -1)) {
		d2_DestroyForm(d2_SceneTooltipFormId);
		d2_SceneTooltipFormId = -1;
		d2_SceneTooltipWindowId = -1;
		d2_SceneTooltipEntityId = -1;
		d2_TooltipHoveredObject = 0;
		contact_id = 0;
		CursorOsBypass = 1;
		io_SetMouseCursorPos(TOOLTIP_MOUSE_X, TOOLTIP_MOUSE_Y);
	}
	if (((int) d2_HoveredSceneObject) != 0 && d2_TooltipHoveredObject != ((int) d2_HoveredSceneObject) &&
		io_MiddleButtonHeld != 0) {
		object_id = sv_HoveredObjekt != 0 ? *sv_HoveredObjekt : 0;
		if (object_id == 0) {
			contact_id = ((int) d2_HoveredSceneObject);
		}
		d2_TooltipHoveredObject = ((int) d2_HoveredSceneObject);
		d2_SceneTooltipEntityId = -1;
	}
	if (d2_HoverLatchedFlag != -1 && d2_HoverLatchedFlag != d2_SceneTooltipEntityId) {
		q = ((D2_GUI_CONTROL*) d2_Controls)[d2_CurrentElementId].associated_object;
		if (q != 0) {
			if ((unsigned int) q >= (unsigned int) gm_EntitySlotTable &&
				(unsigned int) q < (unsigned int) g_entity_base) {
				p = q;
				if (*q == 0xffff) {
					p = 0;
				}
			}
			else if (
				(unsigned int) q >= (unsigned int) lpGebaeudeINST &&
				(unsigned int) q < (unsigned int) lpGebaeudeINST + 0xa900
			) {
				building_id = *(unsigned char*) q;
				if (building_id >= 0x58) {
					building_id = 0;
				}
			}
			else if (
				(unsigned int) q >= (unsigned int) lpGebaeudePROT &&
				(unsigned int) q < (unsigned int) lpGebaeudePROT + 0xca78
			) {
				building_id = ((int) q - (int) lpGebaeudePROT) / 0x24d;
			}
			else if (
				(unsigned int) q >= (unsigned int) lpObjekteINST &&
				(unsigned int) q < (unsigned int) lpObjekteINST + 0x14f218
			) {
				object_id = *q;
				if (object_id >= 0x2dc) {
					object_id = 0;
				}
			}
			else if (
				(unsigned int) q >= (unsigned int) ((unsigned char*) lpObjektePROT) &&
				(unsigned int) q < (unsigned int) ((unsigned char*) lpObjektePROT) + 0xb9dc
			) {
				object_id = ((int) q - (int) ((unsigned char*) lpObjektePROT)) / 0x41;
			}
		}
		else if (d2_HoverLatchedFlag >= 0xdf && d2_HoverLatchedFlag < 0x427) {
			object_id = d2_HoverLatchedFlag - 0xdf;
		}
		else if (d2_HoverLatchedFlag >= 0x427 && d2_HoverLatchedFlag < 0x47f) {
			building_id = d2_HoverLatchedFlag - 0x427;
		}
		d2_TooltipHoveredObject = 0;
	}
	if (object_id != 0 || building_id != 0 || contact_id != 0 || p != 0) {
		if (d2_SceneTooltipFormId != -1) {
			d2_DestroyForm(d2_SceneTooltipFormId);
			d2_SceneTooltipFormId = -1;
			d2_SceneTooltipWindowId = -1;
		}
		if (object_id != 0) {
			def = ((unsigned char*) lpObjektePROT) + object_id * 0x41;
			if (*def == 0x20 || *def == 0x17 || *def == 0x25 || *def == 0x27) {
				d2_SceneTooltipFormId = d2_ShowObjectTooltip(object_id);
			}
			else {
				d2_SceneTooltipFormId = d2_OpenObjektUpgradeTooltip(object_id);
			}
		}
		else if (building_id != 0) {
			d2_SceneTooltipFormId = d2_CreateGebaeudeTooltip(building_id);
		}
		else if (contact_id != 0) {
			d2_SceneTooltipFormId = d2_ShowContactTooltip((char*) contact_id);
		}
		else if (p != 0) {
			d2_SceneTooltipFormId = d2_ShowPersonTooltip(p);
		}
		if (d2_SceneTooltipFormId != -1) {
			d2_SceneTooltipEntityId = d2_HoverLatchedFlag;
			d2_SceneTooltipWindowId = *(int*) (((char*) d2_FormPageWindows) + d2_SceneTooltipFormId * D2_FORM_SIZE);
			if (io_MiddleButtonHeld != 0) {
				CursorOsBypass = 0;
			}
		}
		else {
			d2_SceneTooltipEntityId = -1;
			d2_TooltipHoveredObject = 0;
		}
	}
	if (d2_SceneTooltipFormId != -1) {
		d2_SuppressOverlay = 1;
		d2_SceneTooltipVisible = 1;
		d2_BringFormToFront(d2_SceneTooltipFormId);
		return;
	}
	if (d2_SceneTooltipVisible != 0) {
		d2_SuppressOverlay = 0;
		d2_SceneTooltipVisible = 0;
	}
}
#if !defined(REBREW_GOLD)
#undef d2_ShowPersonTooltip
#endif
#if defined(REBREW_GOLD)
#undef d2_CreatePersonTooltip
#endif
#if !defined(REBREW_GOLD)
#undef lpObjekteINST
#endif
#if !defined(REBREW_GOLD)
#undef sv_HoveredObjekt
#endif
#if defined(REBREW_GOLD)
#undef d2_ShowPersonTooltip
#endif

/* ADDRESS: GOLDDETL 0x00576680 */
/* ADDRESS: GOLDDE 0x00588160 */
int d2_CreateGebaeudeTooltip(int i)
{
	char roman[7][4] = {"", "I", "II", "III", "IV", "V", "VI"};
	char* rec;
	int dlg;

	rec = ((char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[i]);
	dlg = d2_LoadForm(0, 0, "ToolTip\\ToolTip_Gebaeude");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(0, 1);
	if (rec[0] != 10) {
		io_AppendText((char*) (0x27), i * 14 + 0x48e, roman[(unsigned char) rec[0x247]]);
	}
	else {
		io_AppendText((char*) (i * 14 + 0x48e));
	}
	d2_SetForm(0, 2);
	d2_AddElementToWindow(0, 0, i + 0x427, d2_CurrentWindowId);
	io_AppendText((char*) (i * 14 + 0x48f));
	if (rec[0] != 10) {
		d2_SetForm(0, 3);
		io_AppendText((char*) (0x2a), roman[(unsigned char) rec[0x247]]);
		io_AppendText(
			(char*) (0x28),
			gm_CalcBuildingCost(((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot]), i)
		);
		io_AppendText((char*) (0x29), *(int*) (rec + 0x243));
	}
	return dlg;
}

#if defined(REBREW_GOLD)
#define d2_AddWindowImage ((int (*)(short, short, int, int, int)) d2_AddWindowImage)
#endif
#if !defined(REBREW_GOLD)
#define d2_AddWindowImage ((int (*)(int, int, int, int, int)) d2_AddWindowImage)
#endif
/* ADDRESS: GOLD 0x005885e0 */
/* ADDRESS: GOLDTL 0x00590b80 */
/* ADDRESS: GOLDDETL 0x00576830 */
/* ADDRESS: GOLDDE 0x00588310 */
int d2_ShowObjectTooltip(int itemId)
{
	int arr[32];
	char* def;
	int* rec;
	int* ent;
	int win;
	int slot;
	int count;
	int i;
	int n;
	int item;
	char* p;
	unsigned short k;
	int v;
	int val;
	D2_WIN* w;
	float quality;
	float bonus;

	rec = gm_LookupWeaponSpec(itemId);
	def = g_item_def_table + itemId * 0x41;
	if (rec != 0 && *rec != 0) {
		win = d2_LoadForm(0, 0, "ToolTip\\ToolTip_Objekte_Waffen");
	}
	else {
		win = d2_LoadForm(0, 0, "ToolTip\\ToolTip_Objekte_Handelsgut");
	}
	d2_CenterDialogWindows(win);
	w = &((D2_WIN*) d2_Windows)[D2_FORM_WIN0(win)];
	if (w->left + w->width > d2_ViewportWidth - 16) {
		d2_PositionControl(d2_ViewportWidth - w->width - 16, w->top, w->slot);
	}
	d2_SetForm(0, 2);
	d2_AddElementToWindow(0, 0, itemId + 0xdf, d2_CurrentWindowId);
	io_AppendText((char*) (itemId * 2 + 0x9a9));
	d2_SetForm(0, 1);
	io_AppendText((char*) (itemId * 2 + 0x9a8));
	d2_SetForm(0, 3);
	if (def[0x40] != 0) {
		io_AppendText((char*) (0x21), (unsigned char) def[0x40]);
	}
	else {
		io_AppendText(
			(char*) (0x1f),
			(int) gm_GetSeasonPrice(itemId, gm_ActiveTownIndex),
			(int) eval_ObjektPreis2Credits(itemId, 100)
		);
	}
	ent = (int*) (((int) d2_VisitedBuilding)    ? ((int) d2_VisitedBuilding)
				  : ((int) d2_InteriorBuilding) ? ((int) d2_InteriorBuilding)
												: d2_SelectedBuilding);
	d2_SetForm(win, 4);
	if (ent == 0) {
		io_AppendText((char*) (0x20), *(int*) (def + 0x22));
	}
	else {
		slot = 0;
		gm_GetBuildingTechEffect((int) ent, 1, 1);
		p = (char*) gm_FindBuildingOwner((int) ent);
		for (k = 0; k < 0x300; k++) {
			if (((TOOLTIP_ENTITY*) gm_EntitySlotTable)[k].home == (int) ent &&
				&((TOOLTIP_ENTITY*) gm_EntitySlotTable)[k] != (TOOLTIP_ENTITY*) p) {
				arr[slot++] = ((TOOLTIP_ENTITY*) gm_EntitySlotTable)[k].id;
			}
		}
		quality = gm_CalcBuildingProductivity((int) ent, slot, arr);
		p = (char*) gm_FindBuildingOwner((int) ent);
		if (p == 0) {
			p = gm_EntitySlotTable + *(unsigned short*) ((char*) ent + 0x27) * 0x21c;
		}
		bonus = *(unsigned char*) (p + 0x81) * 0.000992063492063492;
		io_AppendText(
			(char*) (0x22),
			(int) (*(unsigned int*) (def + 0x22) / (bonus + quality)),
			*(unsigned int*) (def + 0x22)
		);
	}
	d2_SetForm(0, 4);
	io_AppendText((char*) (0x25));
	n = 0;
	for (i = 0; i < 4; i++) {
		val = ((unsigned short*) (def + 0x2e))[i];
		v = ((unsigned short*) (def + 0x26))[i];
		if (val != 0) {
			d2_AddWindowImage(0, n * 0x16 + 0x28, val + 0xdf, d2_CurrentWindowId, -2);
			io_AppendText("%i %s$N", v, val * 2 + 0x9a8);
			n++;
		}
	}
	d2_SetForm(0, 3);
	io_AppendText((char*) (0x26));
	n = 0;
	for (i = 0; i < 37; i++) {
		for (count = 0; count < 10; count++) {
			if (gm_RecipeTable[i].ids[count] == itemId && itemId != 0x1cd) {
				d2_AddWindowImage(6, n * 0x16 + 0x28, gm_RecipeTable[i].k + 0x427, d2_CurrentWindowId, -2);
				io_AppendText("%s$N", gm_RecipeTable[i].k * 0xe + 0x48e);
				n++;
			}
		}
	}
	slot = 0;
	if (def[0] == 0x17 || def[0] == 0x25) {
		if (IS_CLAY_OR_GEM(itemId)) {
			if (IS_CLAY(itemId)) {
				arr[slot++] = 0x48;
				arr[slot++] = 0x49;
				arr[slot++] = 0x4a;
			}
			else if (IS_GEM(itemId)) {
				arr[slot++] = 0x4e;
				arr[slot++] = 0x4f;
				arr[slot++] = 0x50;
			}
		}
		else if (IS_WOOD(itemId)) {
			arr[slot++] = 0x18;
			arr[slot++] = 0x19;
		}
		else if (
			itemId != 0x1c7 &&
			(itemId == 0x1c4 || itemId == 0x1c5 || itemId == 0x1c6 || itemId == 0x2af || itemId == 0x2b0)
			/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
		) {
			arr[slot++] = 0x1e;
		}
		else if ((itemId >= 0x1d0 && itemId <= 0x1d2) || (itemId >= 0x1bd && itemId <= 0x1c0)) {
			arr[slot++] = 0x20;
		}
		else if ((itemId >= 0x1b7 && itemId <= 0x1b9) || (itemId >= 0x1ca && itemId <= 0x1cc)) {
			arr[slot++] = 0x1e;
		}
		else if ((itemId >= 0x1cd && itemId <= 0x1cf) || itemId == 0x1ba || (itemId >= 0x1bb && itemId <= 0x1bc)) {
			arr[slot++] = 0x1f;
		}
	}
	for (i = 0; i < slot; i++) {
		item = arr[i];
		d2_AddWindowImage(6, n * 0x16 + 0x28, item + 0x427, d2_CurrentWindowId, -2);
		io_AppendText("%s$N", item * 0xe + 0x48e);
		n++;
	}
	if (((itemId != 0x1c1 && itemId != 0x1c2 && itemId != 0x1c3 &&
		  (itemId == 0x1c7 ||
		   (itemId != 0x1c4 && itemId != 0x1c5 && itemId != 0x1c6 && itemId != 0x2af && itemId != 0x2b0))) ||
		 itemId == 0x1c7) &&
		(def[0] == 0x17 || def[0] == 0x25)) {
		d2_AddWindowImage(6, n * 0x16 + 0x28, 0x444, d2_CurrentWindowId, -2);
		io_AppendText("%s$N", 0x624);
		n++;
	}
	if (n == 0) {
		io_AppendText("$C");
	}
	return win;
}
#if !defined(REBREW_GOLD)
#undef d2_AddWindowImage
#endif
#if defined(REBREW_GOLD)
#undef d2_AddWindowImage
#endif

#if defined(REBREW_GOLD)
#define d2_Windows (*(Win_1015f40(*)[0x60]) d2_Windows)
#endif
/* ADDRESS: GOLDDETL 0x00576e40 */
/* ADDRESS: GOLDDE 0x00588950 */
int d2_OpenObjektUpgradeTooltip(int id)
{
	int dlg;
	D2_WIN* p;
	char* rec;
	unsigned char* sel;
	char* r;
	int k;
	int a;
	int b;
	float f;

	if ((*(char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[id].kind) == 0x1d) {
		return -1;
	}
	dlg = d2_LoadForm(0, 0, "ToolTip\\ToolTip_Objekte_Upgrades");
	d2_CenterDialogWindows(dlg);
	p = &((D2_WIN*) d2_Windows)[*(int*) (((char*) d2_Forms) + dlg * D2_FORM_STRIDE + 4)];
	if (p->left + p->width > d2_ViewportWidth - 16) {
		d2_PositionControl(d2_ViewportWidth - p->width - 16, p->top, p->slot);
	}
	d2_SetForm(0, 2);
	d2_AddElementToWindow(0, 0, id + 0xdf, d2_CurrentWindowId);
	io_AppendText((char*) (id * 2 + 0x9a9));
	d2_SetForm(0, 1);
	io_AppendText((char*) (id * 2 + 0x9a8));
	rec = ((char*) &((OBJECT_PROTOTYPE*) lpObjektePROT)[id]);
	d2_SetForm(0, 3);
	if (rec[0x40] != 0) {
		io_AppendText((char*) (0x21), (unsigned char) rec[0x40]);
	}
	else {
		f = (gm_DifficultyLevel * 0.25 + 0.5);
		io_AppendText((char*) (0x23), (int) (eval_ObjektPreis2Credits(id, 100) * f));
	}
	io_AppendText((char*) (0x20), *(int*) (rec + 0x22));
	sel = ((unsigned char*) d2_VisitedBuilding);
	if (sel == 0) {
		sel = d2_InteriorBuilding;
	}
	if (sel == 0) {
		sel = ((unsigned char*) ((char*) d2_SelectedBuilding));
	}
	if (sel != 0 && rec[0] != 2 && rec[0] != 6) {
		r = (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*sel];
		for (k = 0; k < 64; k++) {
			if ((((BUILDING_PROTOTYPE*) r)->components[k] & 0x7fff) == id) {
				a = ((BUILDING_PROTOTYPE*) r)->component_kind[k];
				b = ((BUILDING_PROTOTYPE*) r)->component_value[k];
				if (a != 0 && a != -1 && a != 0xff) {
					io_AppendText((char*) (0x24));
					if (a == 3) {
						io_AppendText((char*) ((int) "+%a %s$N"), b, 0xf9e);
					}
					else if (a == 0x24) {
						io_AppendText((char*) ((int) "+%i %s$N"), b, 0xfe0);
					}
					else {
						io_AppendText((char*) ((int) "%i%% %s$N"), b, a * 2 + 0xf98);
					}
				}
				break;
			}
		}
	}
	return dlg;
}
#if defined(REBREW_GOLD)
#undef d2_Windows
#endif

/* ADDRESS: GOLDDETL 0x00577090 */
/* ADDRESS: GOLDDE 0x00588bb0 */
int d2_ShowContactTooltip(char* name)
{
	char base[0x80];
	char path[0x100];
	int idx;
	int h;

	strcpy(base, name);
	strupr(base);
	sprintf(path, "_HILFE_%s+0", base);
	idx = txt_FindEntryIndex(path);
	if (idx == -1) {
		return -1;
	}
	h = d2_LoadForm(0, 0, "ToolTip\\ToolTip_Contact");
	d2_CenterDialogWindows(h);
	d2_SetForm(0, 1);
	io_AppendText("$Z$[%s$]", idx);
	d2_SetForm(0, 2);
	io_AppendText((char*) (idx + 1));
	return h;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLDDE 0x00588c60 */
int d2_CreatePersonTooltip(ENTITY_SLOT* entity)
{
	int dlg;
	struct sel info;
	char buf[0x100];
	ENTITY_SLOT* target;
	HE_ACTION_RECORD* action;
	int any;
	int i;
	int roleOffset;

	dlg = d2_LoadForm(0, 0, "ToolTip\\ToolTip_Personen");
	d2_CenterDialogWindows(dlg);
	d2_SetForm(0, 1);
	io_AppendText("$Z$[%1N3$]", entity->entity_index.u16);
	d2_SetForm(0, 4);
	info.who = (char*) entity;
	if (d2_BuildPersonStatusDesc(&info) != 0) {
		d2_DrawPersonTile(0xa6, 5, d2_CurrentWindowId, &info);
	}
	d2_SetForm(0, 2);
	if (entity->entity_state.c != 0x14) {
		io_AppendText((char*) (0x2b), (int) gm_GetEntityAge(entity->entity_index.u16));
	}
	if (entity->f_166.c == 0 && entity->grade.c == 0 && (entity->entity_flags.s32 & 0xe00) == 0) {
		if ((entity->entity_flags.s32 & 0x3000) != 0) {
			if ((entity->entity_flags.s32 & 0x1000) != 0) {
				roleOffset = 0x26;
			}
			else if ((entity->entity_flags.s32 & 0x2000) != 0) {
				roleOffset = 0x27;
			}
			else if ((entity->entity_flags.s32 & 0x800) != 0) {
				roleOffset = 0x25;
			}
			else if ((entity->entity_flags.s32 & 0x400) != 0) {
				roleOffset = 0x24;
			}
			else {
				roleOffset = (entity->entity_flags.s32 & 0x200) != 0 ? 0x23 : 0;
			}
			io_AppendText((char*) (0x2d));
			io_AppendText("$3>%s$A", (entity->gender.c != 0 ? 0x27b : 0x253) + roleOffset);
			io_AppendText("$A");
		}
		else {
			io_AppendText(
				(char*) (0x2c),
				(entity->gender.c != 0 ? 0x18f : 0x130) + entity->occupation_code.u8,
				gm_GetOppositeStatIndex(entity->occupation_code.u8)
			);
		}
	}
	else {
		if ((entity->entity_flags.s32 & 0x1000) != 0) {
			roleOffset = 0x26;
		}
		else if ((entity->entity_flags.s32 & 0x2000) != 0) {
			roleOffset = 0x27;
		}
		else if ((entity->entity_flags.s32 & 0x800) != 0) {
			roleOffset = 0x25;
		}
		else if ((entity->entity_flags.s32 & 0x400) != 0) {
			roleOffset = 0x24;
		}
		else {
			roleOffset = (entity->entity_flags.s32 & 0x200) != 0 ? 0x23 : 0;
		}
		io_AppendText(
			(char*) (0x2c),
			(entity->gender.c != 0 ? 0x18f : 0x130) + entity->occupation_code.u8,
			gm_GetOppositeStatIndex(entity->occupation_code.u8)
		);
		io_AppendText((char*) (0x2d));
		if ((entity->entity_flags.s32 & 0xe00) != 0) {
			io_AppendText("$3>%s$A", (entity->gender.c != 0 ? 0x27b : 0x253) + roleOffset);
		}
		if (entity->f_166.c != 0) {
			io_AppendText("$3>%s$A", (entity->gender.c != 0 ? 0x27b : 0x253) + entity->f_166.u8);
		}
		if (entity->grade.c != 0) {
			io_AppendText("$3>%s$A", (entity->gender.c != 0 ? 0x27b : 0x253) + entity->grade.u8);
		}
	}
	if ((entity->entity_flags.s32 & 0x3000) == 0) {
		io_AppendText((char*) (0x37), (entity->gender.c != 0 ? 0x11e : 0x114) + entity->is_active.u8);
	}
	io_AppendText((char*) (0x2e), gm_CalcPersonWealth(entity->entity_index.u16));
	if ((entity->entity_flags.s32 & 0x3000) == 0) {
		io_AppendText((char*) (0x2f));
		target = gm_LookupEntityRecordById(entity->spouse_entity_id);
		if (target != 0 && target->health.u8 > 0) {
			io_AppendText((char*) (0x30), target->entity_index.u16);
		}
		else {
			for (action = he_StartHandlungSearch(1, 0, 0x41); action != 0; action = he_fn_Handlung()) {
				if (action->f_ac.s32 == entity->entity_id.s32) {
					break;
				}
			}
			if (action != 0 && (target = gm_LookupEntityRecordById(action->f_b0)) != 0) {
				io_AppendText((char*) (0x31), target->entity_index.u16);
			}
			else {
				io_AppendText((char*) (0x32));
			}
		}
	}
	io_AppendText((char*) (0x33), entity->side.u8 + 0x486);
	if ((entity->entity_flags.s32 & 0x3000) == 0) {
		any = 0;
		io_AppendText((char*) (0x34));
		for (i = 0; i < 5; i++) {
			target = gm_LookupEntityRecordById(((int*) (((char*) entity) + 0x68))[i]);
			if (target != 0) {
				io_AppendText("$3>%1N1$A", target->entity_index.u16);
				any = 1;
			}
		}
		if (any == 0) {
			io_AppendText("$3>%s$A", 0x35);
		}
	}
	d2_SetForm(0, 3);
	for (i = 0; i < 5; i++) {
		io_FormatTextBuffer(buf, "%s:", i + 0x16b7);
		d2_ShowTxt(0, i * 15, buf, d2_CurrentWindowId);
		d2_DrawSkillBar(0x64, i * 15 + 2, (char*) entity, i, 0x4df);
	}
	d2_DispatchTutorialInput(7, (int) entity, 0, 0);
	return dlg;
}

/* ADDRESS: GOLDDE 0x005890c0 */
void ShowPersonTooltip(ENTITY_SLOT* w)
{
	int h;
	struct sel info;
	char buf[0x100];
	ENTITY_SLOT* q;
	HE_ACTION_RECORD* e;
	int any;
	int i;

	if (w->entity_state.u8 >= 10) {
		return;
	}
	h = d2_LoadForm(0, 0, "ToolTip\\ToolTip_Personen");
	d2_CenterDialogWindows(h);
	d2_SetForm(0, 1);
	io_AppendText("$Z$[%1N3$]", w->entity_index.u16);
	d2_SetForm(0, 4);
	memset(&info, 0, sizeof(info));
	info.who = (char*) w;
	if (d2_BuildPersonStatusDesc(&info) != 0) {
		d2_DrawPersonTile(0xa6, 5, d2_CurrentWindowId, &info);
	}
	d2_SetForm(0, 2);
	if (w->entity_state.c != 0x14) {
		io_AppendText((char*) (0x2b), (int) gm_GetEntityAge(w->entity_index.u16));
	}
	io_AppendText(
		(char*) (0x2c),
		(w->gender.c != 0 ? 0x18f : 0x130) + w->occupation_code.u8,
		gm_GetOppositeStatIndex(w->occupation_code.u8)
	);
	io_AppendText((char*) (0x2d));
	if (w->f_166.c == 0 && w->grade.c == 0) {
		io_AppendText("$3>%s$A", 0x253);
	}
	else {
		if (w->f_166.c != 0) {
			io_AppendText("$3>%s$A", (w->gender.c != 0 ? 0x27b : 0x253) + w->f_166.u8);
		}
		if (w->grade.c != 0) {
			io_AppendText("$3>%s$A", (w->gender.c != 0 ? 0x27b : 0x253) + w->grade.u8);
		}
	}
	io_AppendText((char*) (0x37), (w->gender.c != 0 ? 0x11e : 0x114) + w->is_active.u8);
	io_AppendText((char*) (0x2e), gm_CalcPersonWealth(w->entity_index.u16));
	io_AppendText((char*) (0x2f));
	q = gm_LookupEntityRecordById(w->spouse_entity_id);
	if (q != 0 && q->health.u8 > 0) {
		io_AppendText((char*) (0x30), q->entity_index.u16);
	}
	else {
		for (e = he_StartHandlungSearch(1, 0, 0x41); e != 0; e = he_fn_Handlung()) {
			if (e->f_ac.s32 == w->entity_id.s32) {
				break;
			}
		}
		if (e != 0 && (q = gm_LookupEntityRecordById(e->f_b0)) != 0) {
			io_AppendText((char*) (0x31), q->entity_index.u16);
		}
		else {
			io_AppendText((char*) (0x32));
		}
	}
	io_AppendText((char*) (0x33), w->side.u8 + 0x486);
	any = 0;
	io_AppendText((char*) (0x34));
	for (i = 0; i < 5; i++) {
		q = gm_LookupEntityRecordById(((int*) (((char*) w) + 0x68))[i]);
		if (q != 0) {
			io_AppendText("$3>%1N1$A", q->entity_index.u16);
			any = 1;
		}
	}
	if (any == 0) {
		io_AppendText("$3>%s$A", 0x35);
	}
	d2_SetForm(0, 3);
	for (i = 0; i < 5; i++) {
		io_FormatTextBuffer(buf, "%s:", i + 0x16b7);
		d2_ShowTxt(0, i * 15, buf, d2_CurrentWindowId);
		d2_DrawSkillBar(0x64, i * 15 + 2, (char*) w, i, 0x4df);
	}
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(ShowPersonTooltip, 0x677c7) != 0);
	d2_ResetUiInputAndBounds();
	d2_DestroyForm(h);
}

#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x00577140 */
int d2_ShowPersonTooltip(ENTITY_SLOT* w)
{
	int h;
	struct sel info;
	char buf[0x100];
	ENTITY_SLOT* q;
	HE_ACTION_RECORD* e;
	int any;
	int i;
	int y;
	int t;

	h = d2_LoadForm(0, 0, "ToolTip\\ToolTip_Personen");
	d2_CenterDialogWindows(h);
	d2_SetForm(0, 1);
	io_AppendText("$Z$[%1N3$]", w->entity_index.u16);
	d2_SetForm(0, 4);
	info.who = (char*) w;
	if (d2_BuildPersonStatusDesc(&info) != 0) {
		d2_DrawPersonTile(0xa6, 5, d2_CurrentWindowId, &info);
	}
	d2_SetForm(0, 2);
	if (w->entity_state.c != 0x14) {
		io_AppendText((char*) (0x2b), (int) gm_GetEntityAge(w->entity_index.u16));
	}
	if (w->f_166.c == 0 && w->grade.c == 0 && (w->entity_flags.s32 & 0xe00) == 0) {
		if ((w->entity_flags.s32 & 0x3000) != 0) {
			if ((w->entity_flags.s32 & 0x1000) != 0) {
				t = 0x26;
			}
			else if ((w->entity_flags.s32 & 0x2000) != 0) {
				t = 0x27;
			}
			else if ((w->entity_flags.s32 & 0x800) != 0) {
				t = 0x25;
			}
			else if ((w->entity_flags.s32 & 0x400) != 0) {
				t = 0x24;
			}
			else {
				t = (w->entity_flags.s32 & 0x200) != 0 ? 0x23 : 0;
			}
			io_AppendText((char*) (0x2d));
			io_AppendText("$3>%s$A", (w->gender.c != 0 ? 0x27b : 0x253) + t);
			io_AppendText("$A");
		}
		else {
			io_AppendText(
				(char*) (0x2c),
				(w->gender.c != 0 ? 0x18f : 0x130) + w->occupation_code.u8,
				gm_GetOppositeStatIndex(w->occupation_code.u8)
			);
		}
	}
	else {
		if ((w->entity_flags.s32 & 0x1000) != 0) {
			t = 0x26;
		}
		else if ((w->entity_flags.s32 & 0x2000) != 0) {
			t = 0x27;
		}
		else if ((w->entity_flags.s32 & 0x800) != 0) {
			t = 0x25;
		}
		else if ((w->entity_flags.s32 & 0x400) != 0) {
			t = 0x24;
		}
		else {
			t = (w->entity_flags.s32 & 0x200) != 0 ? 0x23 : 0;
		}
		io_AppendText(
			(char*) (0x2c),
			(w->gender.c != 0 ? 0x18f : 0x130) + w->occupation_code.u8,
			gm_GetOppositeStatIndex(w->occupation_code.u8)
		);
		io_AppendText((char*) (0x2d));
		if ((w->entity_flags.s32 & 0xe00) != 0) {
			io_AppendText("$3>%s$A", (w->gender.c != 0 ? 0x27b : 0x253) + t);
		}
		if (w->f_166.c != 0) {
			io_AppendText("$3>%s$A", (w->gender.c != 0 ? 0x27b : 0x253) + w->f_166.u8);
		}
		if (w->grade.c != 0) {
			io_AppendText("$3>%s$A", (w->gender.c != 0 ? 0x27b : 0x253) + w->grade.u8);
		}
	}
	if ((w->entity_flags.s32 & 0x3000) == 0) {
		io_AppendText((char*) (0x37), (w->gender.c != 0 ? 0x11e : 0x114) + w->is_active.u8);
	}
	io_AppendText((char*) (0x2e), gm_CalcPersonWealth(w->entity_index.u16));
	if ((w->entity_flags.s32 & 0x3000) == 0) {
		io_AppendText((char*) (0x2f));
		q = gm_LookupEntityRecordById(w->spouse_entity_id);
		if (q != 0 && q->health.u8 > 0) {
			io_AppendText((char*) (0x30), q->entity_index.u16);
		}
		else {
			for (e = he_StartHandlungSearch(1, 0, 0x41); e != 0; e = he_fn_Handlung()) {
				if (e->f_ac.s32 == w->entity_id.s32) {
					break;
				}
			}
			if (e != 0 && (q = gm_LookupEntityRecordById(e->f_b0)) != 0) {
				io_AppendText((char*) (0x31), q->entity_index.u16);
			}
			else {
				io_AppendText((char*) (0x32));
			}
		}
	}
	io_AppendText((char*) (0x33), w->side.u8 + 0x486);
	if ((w->entity_flags.s32 & 0x3000) == 0) {
		any = 0;
		io_AppendText((char*) (0x34));
		for (i = 0; i < 5; i++) {
			q = gm_LookupEntityRecordById(((int*) (((char*) w) + 0x68))[i]);
			if (q != 0) {
				io_AppendText("$3>%1N1$A", q->entity_index.u16);
				any = 1;
			}
		}
		if (any == 0) {
			io_AppendText("$3>%s$A", 0x35);
		}
	}
	d2_SetForm(0, 3);
	for (i = 0, y = 0; y < 0x4b; i++, y += 0xf) {
		io_FormatTextBuffer(buf, "%s:", i + 0x16b7);
		d2_ShowTxt(0, y, buf, d2_CurrentWindowId);
		d2_DrawSkillBar(0x64, y + 2, (char*) w, i, 0x4df);
	}
	d2_DispatchTutorialInput(7, (char*) w, 0, 0);
	return h;
}

/* ADDRESS: GOLDDETL 0x005775a0 */
void d2_RunPersonDialog(ENTITY_SLOT* w)
{
	int h;
	struct sel info;
	char buf[0x100];
	ENTITY_SLOT* q;
	HE_ACTION_RECORD* e;
	int any;
	int i;
	int y;

	if (w->entity_state.u8 >= 10) {
		return;
	}
	h = d2_LoadForm(0, 0, "ToolTip\\ToolTip_Personen");
	d2_CenterDialogWindows(h);
	d2_SetForm(0, 1);
	io_AppendText("$Z$[%1N3$]", w->entity_index.u16);
	d2_SetForm(0, 4);
	memset(&info, 0, sizeof(info));
	info.who = (char*) w;
	if (d2_BuildPersonStatusDesc(&info) != 0) {
		d2_DrawPersonTile(0xa6, 5, d2_CurrentWindowId, &info);
	}
	d2_SetForm(0, 2);
	if (w->entity_state.c != 0x14) {
		io_AppendText((char*) (0x2b), (int) gm_GetEntityAge(w->entity_index.u16));
	}
	io_AppendText(
		(char*) (0x2c),
		(w->gender.c != 0 ? 0x18f : 0x130) + w->occupation_code.u8,
		gm_GetOppositeStatIndex(w->occupation_code.u8)
	);
	io_AppendText((char*) (0x2d));
	if (w->f_166.c == 0 && w->grade.c == 0) {
		io_AppendText("$3>%s$A", 0x253);
	}
	else {
		if (w->f_166.c != 0) {
			io_AppendText("$3>%s$A", (w->gender.c != 0 ? 0x27b : 0x253) + w->f_166.u8);
		}
		if (w->grade.c != 0) {
			io_AppendText("$3>%s$A", (w->gender.c != 0 ? 0x27b : 0x253) + w->grade.u8);
		}
	}
	io_AppendText((char*) (0x37), (w->gender.c != 0 ? 0x11e : 0x114) + w->is_active.u8);
	io_AppendText((char*) (0x2e), gm_CalcPersonWealth(w->entity_index.u16));
	io_AppendText((char*) (0x2f));
	q = gm_LookupEntityRecordById(w->spouse_entity_id);
	if (q != 0 && q->health.u8 > 0) {
		io_AppendText((char*) (0x30), q->entity_index.u16);
	}
	else {
		for (e = he_StartHandlungSearch(1, 0, 0x41); e != 0; e = he_fn_Handlung()) {
			if (e->f_ac.s32 == w->entity_id.s32) {
				break;
			}
		}
		if (e != 0 && (q = gm_LookupEntityRecordById(e->f_b0)) != 0) {
			io_AppendText((char*) (0x31), q->entity_index.u16);
		}
		else {
			io_AppendText((char*) (0x32));
		}
	}
	io_AppendText((char*) (0x33), w->side.u8 + 0x486);
	any = 0;
	io_AppendText((char*) (0x34));
	for (i = 0; i < 5; i++) {
		q = gm_LookupEntityRecordById(((int*) (((char*) w) + 0x68))[i]);
		if (q != 0) {
			io_AppendText("$3>%1N1$A", q->entity_index.u16);
			any = 1;
		}
	}
	if (any == 0) {
		io_AppendText("$3>%s$A", 0x35);
	}
	d2_SetForm(0, 3);
	for (i = 0, y = 0; y < 0x4b; i++, y += 0xf) {
		io_FormatTextBuffer(buf, "%s:", i + 0x16b7);
		d2_ShowTxt(0, y, buf, d2_CurrentWindowId);
		d2_DrawSkillBar(0x64, y + 2, (char*) w, i, 0x4df);
	}
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(d2_RunPersonDialog, 0x677c7) != 0);
	d2_ResetUiInputAndBounds();
	d2_DestroyForm(h);
}

#endif
