#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern unsigned char gm_ActiveTownIndex;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char gm_EntitySlotTable[];
extern char gm_EntityIdField[];
extern int d2_DialogCloseRequested;
extern char g_67728c[];
extern unsigned char g_slot_table[414720];

typedef struct {
	int d;
	int pad4;
	unsigned char f8;
	char rest[0x213];
} Entry5aa;

OBJECT_INSTANCE* __cdecl gm_QueryEntities(int, int, int, int, int);
int __cdecl gm_CalcPersonWealth(unsigned short);
int __cdecl gm_AccumulateTyped2(char*);
int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_SetOverlayAnimation(int, int);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_DestroyForm(int);
int __cdecl d2_GetControlValue(int);
int __cdecl d2_GetWindowListItem(int, int, int);
void __cdecl d2_CreateGuiWindow(int, int, int, int);
void __cdecl d2_SetForm(int, int);
int __cdecl io_AppendText(char*, ...);
void __cdecl d2_InitWindowBounds(int);
void __cdecl cm_RequestMoveCredits(int, int, char, int);
void __cdecl cm_RequestCopyEntityData(int, int, int, int);
int __cdecl gm_AmountToUnits(int, unsigned char);
int __cdecl gm_ConvertUnitsToAmount(int, unsigned char);
int __cdecl gm_CheckEntityStock(void*, int, unsigned char);
void __cdecl d2_ClampAmountToRange(int, int, int, int*);
int __cdecl io_FormatTextBuffer(char*, char*, ...);
int __cdecl d2_ShowModalMessageBox(char*, int);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d3_EndCameraAndUiMode(void);

#if defined(REBREW_GOLD)
void __cdecl d2_UpdateWindowSpriteBounds(int);
void __cdecl d2_SetElementValue(int, ...);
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
#define SPEND_FORMAT g_67728c
#define SPEND_BOUNDS d2_InitWindowBounds
#define SPEND_VALUE d2_CreateGuiWindow
#define SPEND_ENTITY(n) ((char*)((n) * 0x21c + (int)gm_EntitySlotTable))
#define SPEND_ID(n) (*(int*)((n) * 0x21c + (int)gm_EntityIdField))
#define SPEND_SIDE(n) (*(unsigned char*)(gm_EntityIdField + (n) * 0x21c + 8))
#define SPEND_ID_BASE gm_EntityIdField
#define SPEND_REGIONS g_8680b4
#endif
/* ADDRESS: GOLD 0x005a1c40 */
/* ADDRESS: GOLDTL 0x005aaf60 */
/* ADDRESS: GOLDDE 0x0058fa70 */
void __cdecl d2_RunKircheSpendenDialog(char* gebaeude)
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
