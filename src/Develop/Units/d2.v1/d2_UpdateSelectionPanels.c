#include "Develop/DieGildeAddOn/game/building_record.h"
typedef unsigned char u8;
#include "../../DieGildeAddOn/game/game_data.h"

#include <string.h>
#if defined(REBREW_GOLD)
extern char gm_InWorldHud;
#endif
typedef struct SelectProto {
	unsigned char kind;
	unsigned char rest[0x24c];
} SelectProto;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#ifdef REBREW_GOLD
extern char* lpObjektePROT;
#endif
extern int d2_PlayerBarFormId;
extern int d2_InfoPanelPickerBtnId;
extern int d2_InfoPanelInventoryBtnId;
extern int d2_SelectionPanelDirty;
extern char* d2_SelectedBuilding;
extern int* d2_SelectedItem;
extern char* d3_FocusedEntityObject;
extern int d2_SelectedEntityUiFlags;
extern int d2_ScratchEntityUiFlags;
extern char str_empty[];
#include "Develop/DieGildeAddOn/game/object_prototype.h"
void* gm_QueryEntities(int, int, int, ...);
int gm_GetBuildingTypeCategory(int);
int gm_GetEntityUiFlags(int playerIndex, unsigned char* building, unsigned short* object, int actor);
void d2_DispatchTutorialInput(int, int, int, int);
int d2_OpenTargetPicker(char*, int, int, void*);
void d2_RunTechTreeDialog(char*, int);
void d2_RunGebaeudeOptionenDialog(BUILDING_RECORD* ent);
void d2_ShowGebaeudeOptions(char*);

/* Dispatch selection actions, then refresh changed panel state. */
/* Selection snapshot globals; each has a GOLDTL, GOLD and GOLDDETL data row. */
extern char* d2_LastFocusedEntityObject;
extern void* d2_PrevVisitedBuilding;
extern void* d2_PrevInteriorBuilding;
extern char* d2_LastSelectedBuilding;
extern void* d2_PrevSelectedBuilding;
extern unsigned short* d2_LastSelectedItem;
extern int d2_PrevSelectedPerson;
extern int d2_PrevSelectedCount;
#if defined(REBREW_GOLDDETL)
#define g_774790 g_71d8ac
#elif defined(REBREW_GOLD)
#define g_774790 g_6f23d4
#endif
extern int g_774790;
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
/* ADDRESS: GOLDDETL 0x00518130 */
/* ADDRESS: GOLDDE 0x0052a050 */
void d2_UpdateSelectionPanels(void)
{
	int query[20];
	char* selected;
	char* record;
	int count;
	int focus;
	unsigned short* item;
	int kind;

	char* pick;

	pick = 0;
	if (d2_PlayerBarFormId != -1) {
		return;
	}
	if (gm_InWorldHud == 0) {
		return;
	}
	if (d2_SelectedBuilding != 0 && gm_QueryEntities(*(int*) (d2_SelectedBuilding + 0x5d), 2, 6, 0, 0x2a) == 0 &&
		gm_QueryEntities(*(int*) (d2_SelectedBuilding + 0x5d), 2, 6, 0, 0x116) == 0) {
		d2_SetElementEnabled(d2_InfoPanelInventoryBtnId, 0);
	}
	else {
		d2_SetElementEnabled(d2_InfoPanelInventoryBtnId, 1);
	}
	if ((main_LoopFlags & 0x2000) && d2_DialogButtonAction != -1 && d2_InfoPanelTopButtonId != -1 &&
		d2_CurrentElementId == d2_InfoPanelTopButtonId) {
		if (d2_VisitedBuilding != 0) {
			d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, (u8*) d2_VisitedBuilding, 0, 0);
		}
		else if (d2_InteriorBuilding != 0) {
			if (sv_SelectedBuilding == 0) {
				d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, d2_InteriorBuilding, 0, 0);
			}
			else {
				item = gm_QueryEntities(
					*(int*) (d2_InteriorBuilding + 0x5d),
					1,
					0,
					*(unsigned short*) (d2_InteriorBuilding + 0x29)
				);
				d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, 0, item, 0);
			}
		}
		else {
			selected = d2_SelectedBuilding;
			if (selected == 0) {
				goto refresh;
			}
			d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, (u8*) selected, 0, 0);
		}
		if (d2_VisitedBuilding != 0 && (d2_ScratchEntityUiFlags & 0x10)) {
			d2_RunTechTreeDialog(d2_VisitedBuilding, *(unsigned short*) (d2_VisitedBuilding + 0x29));
		}
		else if (d2_InteriorBuilding != 0 && sv_SelectedBuilding == 0) {
			d2_RunGebaeudeOptionenDialog((BUILDING_RECORD*) d2_InteriorBuilding);
		}
		else if (d2_InteriorBuilding != 0 && (d2_ScratchEntityUiFlags & 0x10)) {
			d2_RunTechTreeDialog((char*) d2_InteriorBuilding, *(unsigned short*) sv_SelectedBuilding);
		}
		else if (d2_SelectedBuilding != 0) {
			kind = gm_GetBuildingTypeCategory(*(u8*) d2_SelectedBuilding);
			d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, (u8*) d2_SelectedBuilding, 0, 0);
			if ((kind == 3 || kind == 5) && (d2_ScratchEntityUiFlags & 0x10)) {
				d2_ShowGebaeudeOptions(d2_SelectedBuilding);
			}
			else {
				(d2_RunGebaeudeOptionenDialog)((BUILDING_RECORD*) d2_SelectedBuilding);
			}
		}
	}
	else if (
		d2_DialogButtonAction != -1 && d2_InfoPanelInventoryBtnId != -1 &&
		d2_CurrentElementId == d2_InfoPanelInventoryBtnId && (main_LoopFlags & 0x2000)
	) {
		selected = d2_SelectedBuilding;
		if (selected != 0 && *(u8*) selected != 0x47) {
			kind = gm_GetBuildingTypeCategory(*(u8*) selected);
			record = (char*) &((SelectProto*) lpGebaeudePROT)[*(u8*) selected];
			if (kind == 1 || kind == 2 || kind == 4 || kind == 7 || kind == 8 || *(u8*) record == 0x10 ||
				*(u8*) record == 0x1e) {
				if (d2_TutorialAllowsFlag(0x400) == 1) {
					d2_SelectedEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, (u8*) selected, 0, 0);
					d2_DispatchTutorialInput(0x12, (int) selected, 0, 0);
					d2_RunTradeInventoryPanel((int) selected, 1);
					d2_DispatchTutorialInput(0x12, (int) selected, 1, 0);
					d2_SelectedBuilding = selected;
					d2_ResetUiInputAndBounds();
				}
			}
		}
	}
	else if (
		d2_DialogButtonAction != -1 && d2_InfoPanelPickerBtnId != -1 &&
		d2_CurrentElementId == d2_InfoPanelPickerBtnId && (main_LoopFlags & 0x2000)
	) {
		if (d2_TutorialAllowsFlag(0x80) == 1) {
			memset(query, 0, sizeof(query));
			{
				query[1] = 0;
				query[5] = 4;
			}
			d2_DispatchTutorialInput(0xf, 0, 0, 0);
			d2_OpenTargetPicker((char*) query, (int) str_empty, (int) str_empty, (void*) d2_NoopTargetPickerCallback);
			d2_DispatchTutorialInput(0xf, 0, 1, 0);
		}
	}
refresh:
	d2_UpdateSelectionPanel();
	if (d2_SelectedBuilding == *(char**) ((int) &d2_LastSelectedBuilding) &&
		d2_InteriorBuilding == *(u8**) ((int) &d2_PrevInteriorBuilding) &&
		d2_VisitedBuilding == *(char**) ((int) &d2_PrevVisitedBuilding) &&
		sv_SelectedBuilding == *(char**) ((int) &d2_PrevSelectedBuilding) &&
		d2_SelectedItem == *(int**) ((int) &d2_LastSelectedItem) &&
		d2_SelectedPerson == *(int*) ((int) &d2_PrevSelectedPerson) &&
		(*(int*) &sv_SelectionGuardFlag & 0xff) == g_774790 &&
		sv_SelectedPersonCount == *(int*) ((int) &d2_PrevSelectedCount) && d2_SelectionPanelDirty == 0) {
		return;
	}
	d2_SelectionPanelDirty &= 0;
	d2_DestroySelectionPanel();
	item = (unsigned short*) d2_SelectedItem;
	focus = d2_SelectedPerson;
	count = sv_SelectedPersonCount;
	if (item != 0 && ((OBJECT_PROTOTYPE*) lpObjektePROT)[*item].kind == 0x1d && count == 0 && focus == 0) {
		d2_OpenTransporterInfoPanel(item);
		goto reload;
	}
	if (!sv_SelectionGuardFlag && (!d3_FocusedEntityObject)) {
		if (count == 0) {
			record = sv_SelectedBuilding;
			if (record == 0 && focus == 0) {
				d2_OpenBuildingInfoPanel();
				goto reload;
			}
			goto snapshot;
		}
	}
	else if (count == 0) {
		goto snapshot_load;
	}
person_check:
	if (focus == *(int*) ((int) &d2_PrevSelectedPerson) && *(int*) ((int) &d2_PrevSelectedCount) == count) {
		goto snapshot_load;
	}
	if (count > 1) {
		d2_OpenPersonInfoPanel(0);
	}
	else {
		d2_OpenPersonInfoPanel((char*) focus);
		*(int*) ((int) &d2_PrevSelectedPerson) = d2_SelectedPerson;
		d2_UpdateSelectionPanel();
	}
	goto reload;
reload:
	item = (unsigned short*) d2_SelectedItem;
	focus = d2_SelectedPerson;
	count = sv_SelectedPersonCount;
snapshot_load:
	record = sv_SelectedBuilding;
snapshot:
	kind = *(int*) &sv_SelectionGuardFlag & 0xff;
	g_774790 = kind;
	*(int*) ((int) &d2_PrevSelectedCount) = count;
	selected = d2_SelectedBuilding;
	kind = (int) d2_InteriorBuilding;
	if (*(char* volatile*) &d3_FocusedEntityObject == 0 && kind == 0 && d2_VisitedBuilding == 0) {
		*(unsigned short**) ((int) &d2_LastSelectedItem) = item;
		selected = d2_SelectedBuilding;
		*(u8**) ((int) &d2_PrevInteriorBuilding) = 0;
		*(char**) ((int) &d2_PrevVisitedBuilding) = 0;
		*(char**) ((int) &d2_LastFocusedEntityObject) = 0;
		*(char**) ((int) &d2_PrevSelectedBuilding) = record;
		*(int*) ((int) &d2_PrevSelectedPerson) = focus;
		*(char**) ((int) &d2_LastSelectedBuilding) = selected;
		return;
	}
	*(char**) ((int) &d2_PrevVisitedBuilding) = d2_VisitedBuilding;
	*(char**) ((int) &d2_PrevSelectedBuilding) = record;
	*(int*) ((int) &d2_PrevSelectedPerson) = focus;
	*(unsigned short**) ((int) &d2_LastSelectedItem) = item;
	*(char**) ((int) &d2_LastSelectedBuilding) = selected;
	*(u8**) ((int) &d2_PrevInteriorBuilding) = (u8*) kind;
	if ((item != 0 || record != 0) && d2_InfoPanelFormId == -1) {
		*(u8**) ((int) &d2_PrevInteriorBuilding) = (u8*) kind;
		*(char**) ((int) &d2_PrevVisitedBuilding) = d2_VisitedBuilding;
		*(char**) ((int) &d2_LastFocusedEntityObject) = *(char* volatile*) &d3_FocusedEntityObject;
		*(char**) ((int) &d2_PrevSelectedBuilding) = record;
		if (item != 0) {
			{
				char* v;
				v = *(char* volatile*) &d3_FocusedEntityObject;
				*(char**) ((int) &d2_LastFocusedEntityObject) = v;
			}
			*(unsigned short**) ((int) &d2_LastSelectedItem) = item;
			d2_ShowGebaeudeItemInfoPanel(item);
			d2_UpdateSelectionPanel();
			return;
		}
		if (record != 0) {
			*(void**) ((int) &d2_PrevSelectedBuilding) = record;
			d2_ShowGebaeudeItemInfoPanel((unsigned short*) record);
			d2_UpdateSelectionPanel();
			return;
		}
		return;
	}
	if (selected == 0 && kind == 0) {
		*(char**) ((int) &d2_LastFocusedEntityObject) = 0;
		return;
	}
	*(u8**) ((int) &d2_PrevInteriorBuilding) = (u8*) kind;
	*(void**) ((int) &d2_PrevSelectedBuilding) = record;
	*(char**) ((int) &d2_PrevVisitedBuilding) = d2_VisitedBuilding;
	*(char**) ((int) &d2_LastFocusedEntityObject) = *(char* volatile*) &d3_FocusedEntityObject;
	*(char**) ((int) &d2_LastSelectedBuilding) = selected;
	if (selected != 0) {
		pick = selected;
	}
	else if (kind != 0) {
		pick = (char*) kind;
	}
	d2_ShowBuildingInfoPanel((u8*) pick);
	d2_UpdateSelectionPanel();
}
#else
/* ADDRESS: GOLDTL 0x0052f7b0 */
void d2_UpdateSelectionPanels(void)
{
	int query[20];
	char* selected;
	char* record;
	int count;
	int focus;
	unsigned short* item;
	int kind;

	char* pick;

	pick = 0;
	if (d2_PlayerBarFormId != -1) {
		return;
	}
	if (gm_InWorldHud == 0) {
		return;
	}
	if (d2_SelectedBuilding != 0 && gm_QueryEntities(*(int*) (d2_SelectedBuilding + 0x5d), 2, 6, 0, 0x2a) == 0 &&
		gm_QueryEntities(*(int*) (d2_SelectedBuilding + 0x5d), 2, 6, 0, 0x116) == 0) {
		d2_SetElementEnabled(d2_InfoPanelInventoryBtnId, 0);
	}
	else {
		d2_SetElementEnabled(d2_InfoPanelInventoryBtnId, 1);
	}
	if ((main_LoopFlags & 0x2000) && d2_DialogButtonAction != -1 && d2_InfoPanelTopButtonId != -1 &&
		d2_CurrentElementId == d2_InfoPanelTopButtonId) {
		if (d2_VisitedBuilding != 0) {
			d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, (u8*) d2_VisitedBuilding, 0, 0);
		}
		else if (d2_InteriorBuilding != 0) {
			if (sv_SelectedBuilding == 0) {
				d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, d2_InteriorBuilding, 0, 0);
			}
			else {
				item = gm_QueryEntities(
					*(int*) (d2_InteriorBuilding + 0x5d),
					1,
					0,
					*(unsigned short*) (d2_InteriorBuilding + 0x29)
				);
				d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, 0, item, 0);
			}
		}
		else {
			selected = d2_SelectedBuilding;
			if (selected == 0) {
				goto refresh;
			}
			d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, (u8*) selected, 0, 0);
		}
		if (d2_VisitedBuilding != 0 && (d2_ScratchEntityUiFlags & 0x10)) {
			d2_RunTechTreeDialog(d2_VisitedBuilding, *(unsigned short*) (d2_VisitedBuilding + 0x29));
		}
		else if (d2_InteriorBuilding != 0 && sv_SelectedBuilding == 0) {
			d2_RunGebaeudeOptionenDialog((BUILDING_RECORD*) d2_InteriorBuilding);
		}
		else if (d2_InteriorBuilding != 0 && (d2_ScratchEntityUiFlags & 0x10)) {
			d2_RunTechTreeDialog((char*) d2_InteriorBuilding, *(unsigned short*) sv_SelectedBuilding);
		}
		else if (d2_SelectedBuilding != 0) {
			kind = gm_GetBuildingTypeCategory(*(u8*) d2_SelectedBuilding);
			d2_ScratchEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, (u8*) d2_SelectedBuilding, 0, 0);
			if ((kind == 3 || kind == 5) && (d2_ScratchEntityUiFlags & 0x10)) {
				d2_ShowGebaeudeOptions(d2_SelectedBuilding);
			}
			else {
				(d2_RunGebaeudeOptionenDialog)((BUILDING_RECORD*) d2_SelectedBuilding);
			}
		}
	}
	else if (
		d2_DialogButtonAction != -1 && d2_InfoPanelInventoryBtnId != -1 &&
		d2_CurrentElementId == d2_InfoPanelInventoryBtnId && (main_LoopFlags & 0x2000)
	) {
		selected = d2_SelectedBuilding;
		if (selected != 0 && *(u8*) selected != 0x47) {
			kind = gm_GetBuildingTypeCategory(*(u8*) selected);
			record = (char*) &((SelectProto*) lpGebaeudePROT)[*(u8*) selected];
			if (kind == 1 || kind == 2 || kind == 4 || kind == 7 || kind == 8 || *(u8*) record == 0x10 ||
				*(u8*) record == 0x1e) {
				if (d2_TutorialAllowsFlag(0x400) == 1) {
					d2_SelectedEntityUiFlags = gm_GetEntityUiFlags(gm_LocalPlayerSlot, (u8*) selected, 0, 0);
					d2_DispatchTutorialInput(0x12, (int) selected, 0, 0);
					d2_RunTradeInventoryPanel((int) selected, 1);
					d2_DispatchTutorialInput(0x12, (int) selected, 1, 0);
					d2_SelectedBuilding = selected;
					d2_ResetUiInputAndBounds();
				}
			}
		}
	}
	else if (
		d2_DialogButtonAction != -1 && d2_InfoPanelPickerBtnId != -1 &&
		d2_CurrentElementId == d2_InfoPanelPickerBtnId && (main_LoopFlags & 0x2000)
	) {
		if (d2_TutorialAllowsFlag(0x80) == 1) {
			memset(query, 0, sizeof(query));
			{
				query[1] = 0;
				query[5] = 4;
			}
			d2_DispatchTutorialInput(0xf, 0, 0, 0);
			d2_OpenTargetPicker((char*) query, (int) str_empty, (int) str_empty, (void*) d2_NoopTargetPickerCallback);
			d2_DispatchTutorialInput(0xf, 0, 1, 0);
		}
	}
refresh:
	d2_UpdateSelectionPanel();
	if (d2_SelectedBuilding == *(char**) ((int) &d2_LastSelectedBuilding) &&
		d2_InteriorBuilding == *(u8**) ((int) &d2_PrevInteriorBuilding) &&
		d2_VisitedBuilding == *(char**) ((int) &d2_PrevVisitedBuilding) &&
		sv_SelectedBuilding == *(char**) ((int) &d2_PrevSelectedBuilding) &&
		d2_SelectedItem == *(int**) ((int) &d2_LastSelectedItem) &&
		d2_SelectedPerson == *(int*) ((int) &d2_PrevSelectedPerson) &&
		(*(int*) &sv_SelectionGuardFlag & 0xff) == g_774790 &&
		sv_SelectedPersonCount == *(int*) ((int) &d2_PrevSelectedCount) && d2_SelectionPanelDirty == 0) {
		return;
	}
	d2_SelectionPanelDirty = 0;
	d2_DestroySelectionPanel();
	if (d2_SelectedItem != 0 && ((OBJECT_PROTOTYPE*) lpObjektePROT)[*(unsigned short*) d2_SelectedItem].kind == 0x1d &&
		sv_SelectedPersonCount == 0 && d2_SelectedPerson == 0) {
		d2_OpenTransporterInfoPanel((unsigned short*) d2_SelectedItem);
	}
	else if (d3_FocusedEntityObject == 0 && sv_SelectionGuardFlag == 0 && sv_SelectedPersonCount == 0) {
		if (sv_SelectedBuilding == 0 && d2_SelectedPerson == 0) {
			d2_OpenBuildingInfoPanel();
		}
	}
	else if (
		sv_SelectedPersonCount != 0 &&
		(d2_SelectedPerson != d2_PrevSelectedPerson || d2_PrevSelectedCount != sv_SelectedPersonCount)
	) {
		if (sv_SelectedPersonCount > 1) {
			d2_OpenPersonInfoPanel(0);
		}
		else {
			d2_OpenPersonInfoPanel((char*) d2_SelectedPerson);
			d2_PrevSelectedPerson = d2_SelectedPerson;
			d2_UpdateSelectionPanel();
		}
	}
	g_774790 = *(int*) &sv_SelectionGuardFlag & 0xff;
	d2_PrevSelectedCount = sv_SelectedPersonCount;
	if (d3_FocusedEntityObject == 0 && d2_InteriorBuilding == 0 && d2_VisitedBuilding == 0) {
		d2_PrevInteriorBuilding = 0;
		d2_PrevVisitedBuilding = 0;
		d2_LastFocusedEntityObject = 0;
		d2_PrevSelectedBuilding = sv_SelectedBuilding;
		d2_PrevSelectedPerson = d2_SelectedPerson;
		d2_LastSelectedItem = (unsigned short*) d2_SelectedItem;
		d2_LastSelectedBuilding = d2_SelectedBuilding;
		return;
	}
	d2_PrevInteriorBuilding = d2_InteriorBuilding;
	d2_PrevVisitedBuilding = d2_VisitedBuilding;
	d2_PrevSelectedBuilding = sv_SelectedBuilding;
	d2_PrevSelectedPerson = d2_SelectedPerson;
	d2_LastSelectedItem = (unsigned short*) d2_SelectedItem;
	d2_LastSelectedBuilding = d2_SelectedBuilding;
	if ((d2_SelectedItem != 0 || sv_SelectedBuilding != 0) && d2_InfoPanelFormId == -1) {
		d2_PrevInteriorBuilding = d2_InteriorBuilding;
		d2_PrevVisitedBuilding = d2_VisitedBuilding;
		d2_LastFocusedEntityObject = d3_FocusedEntityObject;
		d2_PrevSelectedBuilding = sv_SelectedBuilding;
		if (d2_SelectedItem != 0) {
			d2_LastFocusedEntityObject = d3_FocusedEntityObject;
			d2_LastSelectedItem = (unsigned short*) d2_SelectedItem;
			d2_ShowGebaeudeItemInfoPanel((unsigned short*) d2_SelectedItem);
			d2_UpdateSelectionPanel();
			return;
		}
		if (sv_SelectedBuilding != 0) {
			d2_PrevSelectedBuilding = sv_SelectedBuilding;
			d2_ShowGebaeudeItemInfoPanel((unsigned short*) sv_SelectedBuilding);
			d2_UpdateSelectionPanel();
			return;
		}
		return;
	}
	if (d2_SelectedBuilding == 0 && d2_InteriorBuilding == 0) {
		d2_LastFocusedEntityObject = 0;
		return;
	}
	d2_PrevInteriorBuilding = d2_InteriorBuilding;
	d2_PrevVisitedBuilding = d2_VisitedBuilding;
	d2_PrevSelectedBuilding = sv_SelectedBuilding;
	d2_LastFocusedEntityObject = d3_FocusedEntityObject;
	d2_LastSelectedBuilding = d2_SelectedBuilding;
	if (d2_SelectedBuilding != 0) {
		pick = d2_SelectedBuilding;
	}
	else if (d2_InteriorBuilding != 0) {
		pick = (char*) d2_InteriorBuilding;
	}
	d2_ShowBuildingInfoPanel((u8*) pick);
	d2_UpdateSelectionPanel();
}
#endif
