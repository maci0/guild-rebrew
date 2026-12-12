#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
extern unsigned char gm_ActiveTownIndex;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_s_s_2[];
extern unsigned char g_slot_table[414720];

typedef struct {
	int d;
	int pad4;
	unsigned char f8;
	char rest[0x213];
} Entry5aa;

OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int, int);
int gm_CalcPersonWealth(unsigned short);
int gm_AccumulateTyped2(char*);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_DestroyForm(int);
int d2_GetControlValue(int);
int d2_GetWindowListItem(int, int, int);
void d2_CreateGuiWindow(int, int, int, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_InitWindowBounds(int);
void cm_RequestMoveCredits(int, int, char, int);
void cm_RequestCopyEntityData(int, int, int, int);
int gm_AmountToUnits(int, unsigned char);
int gm_ConvertUnitsToAmount(int, unsigned char);
int gm_CheckEntityStock(void*, int, unsigned char);
void d2_ClampAmountToRange(int, int, int, int*);
int io_FormatTextBuffer(char*, char*, ...);
int d2_ShowModalMessageBox(char*, int);
int main_RunFrameLoop(void*, int);

#if defined(REBREW_GOLD)
extern char g_62beb8[];
extern char g_5f320c[];
extern char g_7e3f94[];
void d2_UpdateWindowSpriteBounds(int);
void d2_SetElementValue(int, ...);
#define SPEND_FORM g_62beb8
#define SPEND_FORMAT g_5f320c
#define SPEND_BOUNDS d2_UpdateWindowSpriteBounds
#define SPEND_VALUE d2_SetElementValue
#define SPEND_ENTITIES ((ENTITY_SLOT*) g_slot_table)
#define SPEND_ENTITY(n) ((char*)&SPEND_ENTITIES[n])
#define SPEND_ID(n) (SPEND_ENTITIES[n].entity_id.s32)
#define SPEND_SIDE(n) (SPEND_ENTITIES[n].side.u8)
#define SPEND_ID_BASE gm_EntityIdField
#define SPEND_REGIONS g_7e3f94
#else
#define SPEND_FORM "Locations\\Kirche\\Spenden"
#define SPEND_FORMAT str_s_s_2
#define SPEND_BOUNDS d2_InitWindowBounds
#define SPEND_VALUE d2_CreateGuiWindow
#define SPEND_ENTITY(n) ((char*)((n) * 0x21c + (int)gm_EntitySlotTable))
#define SPEND_ID(n) (*(int*)((n) * 0x21c + (int)gm_EntityIdField))
#define SPEND_SIDE(n) (*(unsigned char*)(gm_EntityIdField + (n) * 0x21c + 8))
#define SPEND_ID_BASE gm_EntityIdField
#define SPEND_REGIONS g_8680b4
#endif
/* ADDRESS: GOLD 0x005a1c40 */
void d2_RunKircheSpendenDialog(char* gebaeude)
{
#if defined(REBREW_GOLD)
	char buf[512];
	int ok;
	struct {
		int a;
		int c;
		OBJECT_INSTANCE* h;
		int dlg;
	} controls;
	struct {
		union {
			int balance;
			int product;
			float fraction;
			float scale;
		} work;
		union {
			int sum[1];
			float amount;
		} total;
		int b;
	} donation;
	int m;
	int n;
	int cnt;
	int d;
	int i;
#define dlg controls.dlg
#define h controls.h
#define c controls.c
#define a controls.a
#define b donation.b
#define v donation.work.balance
#define frac donation.work.fraction
#define scale donation.work.scale
#else
	char buf[512];
	int dlg;
	int ok;
	OBJECT_INSTANCE* h;
	int c;
	int a;
	int b;
	float total;
	float frac;
	int m;
	int n;
	int cnt;
	int v;
	int d;
	int i;
	float scale;
#endif

	ok = 0;
	c = -1;
	a = -1;
	b = -1;
	if (gebaeude == 0) {
		return;
	}
	if (((BUILDING_RECORD*)gebaeude)->slot_index.u16 == 0xffff) {
		return;
	}
	if (((BUILDING_RECORD*)gebaeude)->slot_index.u16 == gm_LocalPlayerSlot) {
		return;
	}
	h = gm_QueryEntities(((BUILDING_RECORD*)gebaeude)->f_5d.s32, 2, 6, 0, 0xe8);
	if (h == 0) {
		return;
	}
	m = gm_CalcPersonWealth(gm_LocalPlayerSlot) > 1 ? gm_CalcPersonWealth(gm_LocalPlayerSlot) : 1;
	n = gm_CalcPersonWealth(((BUILDING_RECORD*)gebaeude)->slot_index.u16) > 1
		? gm_CalcPersonWealth(((BUILDING_RECORD*)gebaeude)->slot_index.u16) : 1;
#if defined(REBREW_GOLD)
	donation.total.sum[0] = m + n;
	cnt = (donation.total.amount = (float)donation.total.sum[c + 1]) * 0.01f;
#else
	cnt = ((total = (m + n)) * 0.01f);
#endif
	v = gm_AccumulateTyped2(SPEND_ENTITY(gm_LocalPlayerSlot));
	if (v >= cnt) {
		ok = 1;
	}
	dlg = d2_LoadForm(0, 0, SPEND_FORM);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	SPEND_BOUNDS(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1986));
	if (!ok) {
		io_AppendText((char*) (0x1987), gm_LocalPlayerSlot,
			*(unsigned short*) (SPEND_REGIONS + gm_ActiveTownIndex * 0x2f4) * 2 + 0x9a8);
	} else {
		c = io_AppendText((char*) (0x1988), gm_LocalPlayerSlot, ((BUILDING_RECORD*)gebaeude)->slot_index.u16, 0x48c,
			*(unsigned short*) (SPEND_REGIONS + gm_ActiveTownIndex * 0x2f4) * 2 + 0x9a8);
		d2_ClampAmountToRange(cnt, v, 0x20, &b);
		c = d2_GetWindowListItem(dlg, 1, c);
		SPEND_VALUE(c, gm_AmountToUnits(cnt, gm_ActiveTownIndex), gm_AmountToUnits(b, gm_ActiveTownIndex),
			gm_AmountToUnits(cnt, gm_ActiveTownIndex));
		d2_SetForm(dlg, 2);
		n = io_AppendText((char*) (0x1989));
		a = d2_GetWindowListItem(dlg, 2, n);
		b = d2_GetWindowListItem(dlg, 2, n + 1);
	}
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == a) {
				d = d2_GetControlValue(c);
				d = gm_ConvertUnitsToAmount(d, gm_ActiveTownIndex);
				if (gm_CheckEntityStock(SPEND_ENTITY(gm_LocalPlayerSlot), d,
					gm_ActiveTownIndex) != 0) {
					cm_RequestMoveCredits(h->entity_id.s32, SPEND_ID(gm_LocalPlayerSlot),
						gm_ActiveTownIndex, d);
#if defined(REBREW_GOLD)
					donation.work.product = d * 255;
					frac = (float)donation.work.product / donation.total.amount;
#else
					frac = (float) (d * 255) / total;
#endif
					cm_RequestCopyEntityData(SPEND_ID(gm_LocalPlayerSlot),
						SPEND_ID(((BUILDING_RECORD*)gebaeude)->slot_index.u16), frac, 1);
					scale = frac * 0.2f;
					for (i = 0; i < 0x300; i++) {
						Entry5aa* ent;
						if (i == gm_LocalPlayerSlot) {
							continue;
						}
						ent = (Entry5aa*) SPEND_ID_BASE;
						d = ent[i].d;
						if (d == -1) {
							continue;
						}
						if (d == SPEND_ID(((BUILDING_RECORD*)gebaeude)->slot_index.u16)) {
							continue;
						}
						if (SPEND_SIDE(((BUILDING_RECORD*)gebaeude)->slot_index.u16) != ent[i].f8) {
							continue;
						}
						cm_RequestCopyEntityData(SPEND_ID(gm_LocalPlayerSlot), d, scale, 1);
					}
					io_FormatTextBuffer(buf, SPEND_FORMAT, 0x1986, 0x198a);
					d2_ShowModalMessageBox(buf, 0);
					d2_DialogCloseRequested = 1;
				}
			} else if (d2_CurrentElementId == b) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunKircheSpendenDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}
#if defined(REBREW_GOLD)
#undef dlg
#undef h
#undef c
#undef a
#undef b
#undef v
#undef frac
#undef scale
#endif
#else
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_s_s_2[];
extern unsigned char g_slot_table[];

typedef struct {
	int d;
	int pad4;
	unsigned char f8;
	char rest[0x213];
} Entry5aa;

OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int, int);
int gm_CalcPersonWealth(unsigned short);
int gm_AccumulateTyped2(char*);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_DestroyForm(int);
int d2_GetControlValue(int);
int d2_GetWindowListItem(int, int, int);
void d2_CreateGuiWindow(int, int, int, int);
void d2_SetForm(int, int);
int io_AppendText(char*, ...);
void d2_InitWindowBounds(int);
void cm_RequestMoveCredits(int, int, char, int);
void cm_RequestCopyEntityData(int, int, int, int);
int gm_AmountToUnits(int, unsigned char);
int gm_ConvertUnitsToAmount(int, unsigned char);
int gm_CheckEntityStock(void*, int, unsigned char);
void d2_ClampAmountToRange(int, int, int, int*);
int io_FormatTextBuffer(char*, char*, ...);
int d2_ShowModalMessageBox(char*, int);
int main_RunFrameLoop(void*, int);

#if defined(REBREW_GOLD)
void d2_UpdateWindowSpriteBounds(int);
void d2_SetElementValue(int, ...);
#define SPEND_FORM ((char*)0x62beb8)
#define SPEND_FORMAT ((char*)0x5f320c)
#define SPEND_BOUNDS d2_UpdateWindowSpriteBounds
#define SPEND_VALUE d2_SetElementValue
#define SPEND_ENTITIES ((ENTITY_SLOT*) g_slot_table)
#define SPEND_ENTITY(n) ((char*)&SPEND_ENTITIES[n])
#define SPEND_ID(n) (SPEND_ENTITIES[n].entity_id.s32)
#define SPEND_SIDE(n) (SPEND_ENTITIES[n].side.u8)
#define SPEND_ID_BASE gm_EntityIdField
#define SPEND_REGIONS ((char*)0x7e3f94)
#else
#define SPEND_FORM "Locations\\Kirche\\Spenden"
#define SPEND_FORMAT str_s_s_2
#define SPEND_BOUNDS d2_InitWindowBounds
#define SPEND_VALUE d2_CreateGuiWindow
#define SPEND_ENTITY(n) ((char*)((n) * 0x21c + (int)gm_EntitySlotTable))
#define SPEND_ID(n) (*(int*)((n) * 0x21c + (int)gm_EntityIdField))
#define SPEND_SIDE(n) (*(unsigned char*)(gm_EntityIdField + (n) * 0x21c + 8))
#define SPEND_ID_BASE gm_EntityIdField
#define SPEND_REGIONS gm_TownRegionTable
#endif
/* ADDRESS: GOLDTL 0x005aaf60 */
/* ADDRESS: GOLDDE 0x0058fa70 */
void d2_RunKircheSpendenDialog(char* gebaeude)
{
	char buf[512];
	int dlg;
	int ok;
	OBJECT_INSTANCE* h;
	int c;
	int a;
	int b;
	float total;
	float frac;
	int m;
	int n;
	int cnt;
	int v;
	int d;
	int i;
	float scale;

	ok = 0;
	c = -1;
	a = -1;
	b = -1;
	if (gebaeude == 0) {
		return;
	}
	if (((BUILDING_RECORD*)gebaeude)->slot_index.u16 == 0xffff) {
		return;
	}
	if (((BUILDING_RECORD*)gebaeude)->slot_index.u16 == gm_LocalPlayerSlot) {
		return;
	}
	h = gm_QueryEntities(((BUILDING_RECORD*)gebaeude)->f_5d.s32, 2, 6, 0, 0xe8);
	if (h == 0) {
		return;
	}
	m = gm_CalcPersonWealth(gm_LocalPlayerSlot) > 1 ? gm_CalcPersonWealth(gm_LocalPlayerSlot) : 1;
	n = gm_CalcPersonWealth(((BUILDING_RECORD*)gebaeude)->slot_index.u16) > 1
		? gm_CalcPersonWealth(((BUILDING_RECORD*)gebaeude)->slot_index.u16) : 1;
	cnt = ((total = (m + n)) * 0.01f);
	v = gm_AccumulateTyped2(SPEND_ENTITY(gm_LocalPlayerSlot));
	if (v >= cnt) {
		ok = 1;
	}
	dlg = d2_LoadForm(0, 0, SPEND_FORM);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	SPEND_BOUNDS(d2_CurrentWindowId);
	d2_SetForm(dlg, 1);
	io_AppendText((char*) (0x1986));
	if (!ok) {
		io_AppendText((char*) (0x1987), gm_LocalPlayerSlot,
			*(unsigned short*) (SPEND_REGIONS + gm_ActiveTownIndex * 0x2f4) * 2 + 0x9a8);
	} else {
		c = io_AppendText((char*) (0x1988), gm_LocalPlayerSlot, ((BUILDING_RECORD*)gebaeude)->slot_index.u16, 0x48c,
			*(unsigned short*) (SPEND_REGIONS + gm_ActiveTownIndex * 0x2f4) * 2 + 0x9a8);
		d2_ClampAmountToRange(cnt, v, 0x20, &b);
		c = d2_GetWindowListItem(dlg, 1, c);
		SPEND_VALUE(c, gm_AmountToUnits(cnt, gm_ActiveTownIndex), gm_AmountToUnits(b, gm_ActiveTownIndex),
			gm_AmountToUnits(cnt, gm_ActiveTownIndex));
		d2_SetForm(dlg, 2);
		n = io_AppendText((char*) (0x1989));
		a = d2_GetWindowListItem(dlg, 2, n);
		b = d2_GetWindowListItem(dlg, 2, n + 1);
	}
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == a) {
				d = d2_GetControlValue(c);
				d = gm_ConvertUnitsToAmount(d, gm_ActiveTownIndex);
				if (gm_CheckEntityStock(SPEND_ENTITY(gm_LocalPlayerSlot), d,
					gm_ActiveTownIndex) != 0) {
					cm_RequestMoveCredits(h->entity_id.s32, SPEND_ID(gm_LocalPlayerSlot),
						gm_ActiveTownIndex, d);
					frac = (float) (d * 255) / total;
					cm_RequestCopyEntityData(SPEND_ID(gm_LocalPlayerSlot),
						SPEND_ID(((BUILDING_RECORD*)gebaeude)->slot_index.u16), frac, 1);
					scale = frac * 0.2f;
					for (i = 0; i < 0x300; i++) {
						Entry5aa* ent;
						if (i == gm_LocalPlayerSlot) {
							continue;
						}
						ent = (Entry5aa*) SPEND_ID_BASE;
						d = ent[i].d;
						if (d == -1) {
							continue;
						}
						if (d == SPEND_ID(((BUILDING_RECORD*)gebaeude)->slot_index.u16)) {
							continue;
						}
						if (SPEND_SIDE(((BUILDING_RECORD*)gebaeude)->slot_index.u16) != ent[i].f8) {
							continue;
						}
						cm_RequestCopyEntityData(SPEND_ID(gm_LocalPlayerSlot), d, scale, 1);
					}
					io_FormatTextBuffer(buf, SPEND_FORMAT, 0x1986, 0x198a);
					d2_ShowModalMessageBox(buf, 0);
					d2_DialogCloseRequested = 1;
				}
			} else if (d2_CurrentElementId == b) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunKircheSpendenDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}
#endif
