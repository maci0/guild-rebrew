#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_win.h"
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
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#define D2_FORM_WIN0(w) (*(int*) ((char*) d2_FormPageWindows + (w) * 0x2ac))
#define ADDR_7F4CA0 0x770b80
#define ADDR_699058 0x61a328
#define ADDR_699059 0x61a329
#else
#include "Develop/Units/d2.v1/d2_screen_dimensions.h" /* 0x01040494 */
#define D2_FORM_WIN0(w) (d2_FormPageWindows[(w)].i[0])
#if defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x576830: paired native operands (D18) */
#define ADDR_7F4CA0 0x79cd40
#define ADDR_699058 0x6435d8
#define ADDR_699059 0x6435d9
#else
#define ADDR_7F4CA0 0x7f4ca0
#define ADDR_699058 0x699058
#define ADDR_699059 0x699059
#endif
#endif
/*
 * Rebuild the trade-goods tooltip list for object a0: item name, weight,
 * quality bar and the "contains" product rows, then place the window.
 */

extern char* g_item_def_table;           /* 0x0099ec10 */
extern unsigned char gm_ActiveTownIndex; /* 0x00773d75 */
extern int d2_VisitedBuilding;           /* 0x007746c4 */
extern int d2_InteriorBuilding;          /* 0x007746c8 */
extern int d2_SelectedBuilding;          /* 0x007e2aa0 */

extern char s_6811b0[]; /* "$C" */
extern char s_6a9a28[]; /* "%s$N" */
extern char s_6a9a30[]; /* "%i %s$N" */
extern char s_6a9a38[]; /* "ToolTip\\ToolTip_Objekte_Handelsgut" */
extern char s_6a9a5c[]; /* "ToolTip\\ToolTip_Objekte_Waffen" */

int* gm_LookupWeaponSpec(int);
void d2_PositionControl(int, int, int);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int d2_AddElementToWindow(int, int, int, int);
int io_AppendText(char*, ...);
float eval_ObjektPreis2Credits(int, int);
float gm_GetSeasonPrice(int, unsigned char);
int gm_GetBuildingTechEffect(int, int, int);
int gm_FindBuildingOwner(int);
float gm_CalcBuildingProductivity(int, int, int*);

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
	int v;
	int val;
	int v2;
	float quality;

	rec = gm_LookupWeaponSpec(itemId);
	def = g_item_def_table + itemId * 0x41;
	if (rec != 0 && *rec != 0) {
		win = d2_LoadForm(0, 0, s_6a9a5c);
	}
	else {
		win = d2_LoadForm(0, 0, s_6a9a38);
	}
	d2_CenterDialogWindows(win);
	n = D2_FORM_WIN0(win);
	ent = (int*) &((D2_WIN*) d2_Windows)[n];
	val = ((D2_WIN*) ent)->width;
	if (((D2_WIN*) ent)->left + val <= d2_ViewportWidth - 0x10) {
	}
	else {
		d2_PositionControl(d2_ViewportWidth - 0x10 - val, ((D2_WIN*) ent)->top, ((D2_WIN*) ent)->slot);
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
	ent = (int*) d2_VisitedBuilding;
	if (ent == 0) {
		ent = (int*) d2_InteriorBuilding;
		if (ent == 0) {
			ent = (int*) d2_SelectedBuilding;
		}
	}
	d2_SetForm(win, 4);
	if (ent == 0) {
		io_AppendText((char*) (0x20), *(int*) (def + 0x22));
	}
	else {
		slot = 0;
		gm_GetBuildingTechEffect((int) ent, 1, 1);
		p = (char*) gm_FindBuildingOwner((int) ent);
		count = ADDR_7F4CA0;
		for (i = 0x300; i != 0; i--) {
			if (*(int*) (count + 0x16c) == (int) ent && count != (int) p) {
				arr[slot] = *(int*) (count + 4);
				slot++;
			}
			count += 0x21c;
		}
		quality = gm_CalcBuildingProductivity((int) ent, slot, arr);
		p = (char*) gm_FindBuildingOwner((int) ent);
		if (p == 0) {
			p = (char*) (ADDR_7F4CA0 + *(unsigned short*) ((char*) ent + 0x27) * 0x21c);
		}
		v = *(int*) (def + 0x22);
		v2 = (unsigned char) *(char*) (p + 0x81);
		io_AppendText((char*) (0x22), (int) ((double) (__int64) v / ((double) v2 * 0.000992063492063492 + quality)));
	}
	d2_SetForm(0, 4);
	io_AppendText((char*) (0x25));
	item = 0x28;
	p = def + 0x26;
	for (i = 4; i != 0; i--) {
		val = *(unsigned short*) (p + 8);
		v = *(unsigned short*) p;
		if (val != 0) {
			d2_AddWindowImage(0, item, val + 0xdf, d2_CurrentWindowId, -2);
			io_AppendText((char*) ((int) s_6a9a30), v, val * 2 + 0x9a8);
			item += 0x16;
		}
		p += 2;
	}
	d2_SetForm(0, 3);
	io_AppendText((char*) (0x26));
	slot = 0;
	p = (char*) ADDR_699059;
	for (i = 0; i < 0x309; i += 0x15) {
		val = slot * 0x16 + 0x28;
		for (n = 10; n != 0; n--) {
			if (*(unsigned short*) p == itemId && itemId != 0x1cd) {
				v2 = (unsigned char) *(char*) (ADDR_699058 + i);
				d2_AddWindowImage(6, val, v2 + 0x427, d2_CurrentWindowId, -2);
				v = (unsigned char) *(char*) (ADDR_699058 + i);
				io_AppendText((char*) ((int) s_6a9a28), v * 0xe + 0x48e);
				slot++;
				val += 0x16;
			}
			p += 2;
		}
	}
	i = 0;
	if (def[0] == 0x17 || def[0] == 0x25) {
		if (itemId == 0x225 || itemId == 0x226 || itemId == 0x227) {
			arr[0] = 0x48;
			arr[1] = 0x49;
			arr[2] = 0x4a;
			i = 3;
		}
		else if (itemId == 0x293 || itemId == 0x294 || itemId == 0x295) {
			arr[0] = 0x4e;
			arr[2] = 0x50;
			arr[1] = 0x4f;
			i = 3;
		}
		else if (itemId == 0x1c1 || itemId == 0x1c2 || itemId == 0x1c3) {
			arr[0] = 0x18;
			arr[1] = 0x19;
			i = 2;
		}
		else if (itemId != 0x1c7) {
			if (itemId == 0x1c4 || itemId == 0x1c5 || itemId == 0x1c6 || itemId == 0x2af || itemId == 0x2b0) {
				arr[0] = 0x1e;
				i = 1;
			}
			else if ((0x1d0 <= itemId && itemId <= 0x1d2) || (0x1bd <= itemId && itemId <= 0x1c0)) {
				arr[0] = 0x20;
				i = 1;
			}
			else if ((0x1b7 <= itemId && itemId <= 0x1b9) || (0x1ca <= itemId && itemId <= 0x1cc)) {
				arr[0] = 0x1e;
				i = 1;
			}
			else if ((0x1cd <= itemId && itemId <= 0x1cf) || itemId == 0x1ba || (0x1bb <= itemId && itemId <= 0x1bc)) {
				arr[0] = 0x1f;
				i = 1;
			}
		}
	}
	n = slot + i;
	val = slot * 0x16 + 0x28;
	for (count = 0; count < i; count++) {
		item = arr[count];
		d2_AddWindowImage(6, val, item + 0x427, d2_CurrentWindowId, -2);
		io_AppendText((char*) ((int) s_6a9a28), item * 0xe + 0x48e);
		val += 0x16;
	}
	if (itemId != 0x1c1 && itemId != 0x1c2 && itemId != 0x1c3 && itemId != 0x1c7 && itemId != 0x1c4 &&
		itemId != 0x1c5 && itemId != 0x1c6 && itemId != 0x2af && itemId != 0x2b0) {
	}
	else if (itemId == 0x1c7) {
	}
	else {
		goto done2;
	}
	if (def[0] == 0x17 || def[0] == 0x25) {
		d2_AddWindowImage(6, n * 0x16 + 0x28, 0x444, d2_CurrentWindowId, -2);
		io_AppendText((char*) ((int) s_6a9a28), 0x624);
		n++;
	}
done2:
done:
	if (n == 0) {
		io_AppendText((char*) ((int) s_6811b0));
	}
	return win;
}
#else
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d2.v1/d2_win.h"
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
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"
#define D2_FORM_WIN0(w) (*(int*) ((char*) d2_FormPageWindows + (w) * 0x2ac))
#define ADDR_7F4CA0 0x770b80
#define ADDR_699058 0x61a328
#define ADDR_699059 0x61a329
#else
#include "Develop/Units/d2.v1/d2_screen_dimensions.h" /* 0x01040494 */
#define D2_FORM_WIN0(w) (d2_FormPageWindows[(w)].i[0])
#if defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x576830: paired native operands (D18) */
#define ADDR_7F4CA0 0x79cd40
#define ADDR_699058 0x6435d8
#define ADDR_699059 0x6435d9
#else
#define ADDR_7F4CA0 0x7f4ca0
#define ADDR_699058 0x699058
#define ADDR_699059 0x699059
#endif
#endif
/*
 * Rebuild the trade-goods tooltip list for object a0: item name, weight,
 * quality bar and the "contains" product rows, then place the window.
 */

extern char* g_item_def_table;           /* 0x0099ec10 */
extern unsigned char gm_ActiveTownIndex; /* 0x00773d75 */
extern int d2_VisitedBuilding;           /* 0x007746c4 */
extern int d2_InteriorBuilding;          /* 0x007746c8 */
extern int d2_SelectedBuilding;          /* 0x007e2aa0 */

/* one production recipe: the building kind and its ten goods (unaligned u16) */
typedef struct {
	unsigned char kind;
	unsigned char goods[20];
} Rec15_699058;
extern Rec15_699058 gm_BuildingDefaultsTable[37]; /* 0x00699058 */
extern char gm_EntitySlotTable[];                 /* 0x007f4ca0 */

typedef struct {
	unsigned short index;
	char pad2[2];
	int id;
	char pad8[0x16c - 8];
	int building;
	char pad170[0x21c - 0x170];
} TOOLTIP_ENTITY;

/* the goods groups that name their producing buildings directly */
#define IS_GROUP_225(id) (((id) == 0x225 || (id) == 0x226 || (id) == 0x227) ? 1 : 0)
#define IS_GROUP_293(id) (((id) == 0x293 || (id) == 0x294 || (id) == 0x295) ? 1 : 0)
#define IS_GROUP_225_293(id)                                                                                           \
	(((id) == 0x225 || (id) == 0x226 || (id) == 0x227 || (id) == 0x293 || (id) == 0x294 || (id) == 0x295) ? 1 : 0)
#define IS_GROUP_1C1(id) (((id) == 0x1c1 || (id) == 0x1c2 || (id) == 0x1c3) ? 1 : 0)

extern char s_6811b0[]; /* "$C" */
extern char s_6a9a28[]; /* "%s$N" */
extern char s_6a9a30[]; /* "%i %s$N" */
extern char s_6a9a38[]; /* "ToolTip\\ToolTip_Objekte_Handelsgut" */
extern char s_6a9a5c[]; /* "ToolTip\\ToolTip_Objekte_Waffen" */

int* gm_LookupWeaponSpec(int);
void d2_PositionControl(int, int, int);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
int d2_AddElementToWindow(int, int, int, int);
int io_AppendText(char*, ...);
float eval_ObjektPreis2Credits(int, int);
float gm_GetSeasonPrice(int, unsigned char);
int gm_GetBuildingTechEffect(int, int, int);
int gm_FindBuildingOwner(int);
float gm_CalcBuildingProductivity(int, int, int*);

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
		win = d2_LoadForm(0, 0, s_6a9a5c);
	}
	else {
		win = d2_LoadForm(0, 0, s_6a9a38);
	}
	d2_CenterDialogWindows(win);
	w = &((D2_WIN*) d2_Windows)[D2_FORM_WIN0(win)];
	if (w->left + w->width > d2_ViewportWidth - 0x10) {
		d2_PositionControl(d2_ViewportWidth - w->width - 0x10, w->top, w->slot);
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
	ent = (int*) d2_VisitedBuilding;
	if (ent == 0) {
		ent = (int*) d2_InteriorBuilding;
		if (ent == 0) {
			ent = (int*) d2_SelectedBuilding;
		}
	}
	d2_SetForm(win, 4);
	if (ent == 0) {
		io_AppendText((char*) (0x20), *(int*) (def + 0x22));
	}
	else {
		slot = 0;
		gm_GetBuildingTechEffect((int) ent, 1, 1);
		p = (char*) gm_FindBuildingOwner((int) ent);
		for (k = 0; k < 0x300; k++) {
			if (((TOOLTIP_ENTITY*) gm_EntitySlotTable)[k].building == (int) ent &&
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
		val = ((unsigned short*) (def + 0x26))[i + 4];
		v = ((unsigned short*) (def + 0x26))[i];
		if (val != 0) {
			d2_AddWindowImage(0, n * 0x16 + 0x28, val + 0xdf, d2_CurrentWindowId, -2);
			io_AppendText(s_6a9a30, v, val * 2 + 0x9a8);
			n++;
		}
	}
	d2_SetForm(0, 3);
	io_AppendText((char*) (0x26));
	n = 0;
	for (i = 0; i < 37; i++) {
		for (count = 0; count < 10; count++) {
			if (((unsigned short*) gm_BuildingDefaultsTable[i].goods)[count] == itemId && itemId != 0x1cd) {
				d2_AddWindowImage(6, n * 0x16 + 0x28, gm_BuildingDefaultsTable[i].kind + 0x427, d2_CurrentWindowId, -2);
				io_AppendText(s_6a9a28, gm_BuildingDefaultsTable[i].kind * 0xe + 0x48e);
				n++;
			}
		}
	}
	slot = 0;
	if (def[0] == 0x17 || def[0] == 0x25) {
		if (IS_GROUP_225_293(itemId)) {
			if (IS_GROUP_225(itemId)) {
				arr[slot++] = 0x48;
				arr[slot++] = 0x49;
				arr[slot++] = 0x4a;
			}
			else if (IS_GROUP_293(itemId)) {
				arr[slot++] = 0x4e;
				arr[slot++] = 0x4f;
				arr[slot++] = 0x50;
			}
		}
		else if (IS_GROUP_1C1(itemId)) {
			arr[slot++] = 0x18;
			arr[slot++] = 0x19;
		}
		else if (
			itemId != 0x1c7 &&
			(itemId == 0x1c4 || itemId == 0x1c5 || itemId == 0x1c6 || itemId == 0x2af || itemId == 0x2b0)
		) { /* NOLINT(bugprone-branch-clone) */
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
		io_AppendText(s_6a9a28, item * 0xe + 0x48e);
		n++;
	}
	if (((itemId != 0x1c1 && itemId != 0x1c2 && itemId != 0x1c3 &&
		  (itemId == 0x1c7 ||
		   (itemId != 0x1c4 && itemId != 0x1c5 && itemId != 0x1c6 && itemId != 0x2af && itemId != 0x2b0))) ||
		 itemId == 0x1c7) &&
		(def[0] == 0x17 || def[0] == 0x25)) {
		d2_AddWindowImage(6, n * 0x16 + 0x28, 0x444, d2_CurrentWindowId, -2);
		io_AppendText(s_6a9a28, 0x624);
		n++;
	}
	if (n == 0) {
		io_AppendText((char*) ((int) s_6811b0));
	}
	return win;
}
#endif
