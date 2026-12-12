#include <string.h>
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#pragma intrinsic(memset)
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* Entity action dialog for one entity record. Opens the panel, rebuilds its
 * controls while the record or the hovered slot changes, dispatches the
 * dialog message ids, then runs the close/cleanup sequence.
 * ent is the entity record: kind byte at +0, action id at +1, short at
 * +0x25 and +0x27, flags at +0x5a/+0x5b, side byte at +0x5c, byte at
 * +0x65, int at +0x69. */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/DieGildeAddOn/command/command.h"
typedef struct {
	int len;
	int other;
	int h18;
	int h1c;
	int h20;
	int mode;
	int h28;
	char* rec;
	int h30;
	int h34;
	int h38;
	int h3c;
	int ptr;
	int h44;
	int h48;
	int h4c;
	int hover;
	int h54;
	int h58;
	int h5c;
	int prev;
	int id;
} Vars;

/* Dialog message packet, SIZE 0xf8. */
typedef struct {
	char f0[4];
	char f04;
	char f05[3];
	int f08;
	int f0c;
	char f10[0x18];
	int f28;
	int f2c;
	int f30;
	unsigned short f34;
	char f36;
	char f37[0x21];
	int f58;
	char f5c[0x9c];
} Msg;

extern unsigned char* lpGebaeudePROT;
extern unsigned short gm_LocalPlayerSlot;
extern signed char gm_ClientModeFlags;
extern unsigned char gm_ActiveTownIndex;
extern int g_14ab294;
extern int gm_AllEntitiesControllable;
extern int io_RightButtonReleased;
extern int tp_d2_SelectedControl;
extern int gm_CityEntity;
extern int cm_PacketDeltaBase;
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern float flt_0_1;
extern float flt_9_0;

void d2_DispatchTutorialInput(int a, int b, int c, int d);
int gm_GetBuildingTypeCategory(int a);
int d2_LoadForm(int a, int b, char* name);
void d2_CenterDialogWindows(int a);
void d2_SetOverlayAnimation(int a, int b);
int gm_CalculateGebaeudeValue(char* ent, int kind);
int gm_CanBuildBuildingType(int a, int b);
int he_StartHandlungSearch(int a, int b, int c);
int he_fn_Handlung(void);
void* gm_SearchTable67(int a);
int gm_GetEntityMood(char* ent);
void d2_SetForm(int a, int b);
int io_AppendText(int id, ...);
void io_FormatTextBuffer(char* out, int id, ...);
int d2_ShowModalMessageBox(char* text, int mode);
int d2_GetWindowListItem(int dlg, int a, int b);
void d2_SetElementEnabled(int a, int b);
void d2_SetFormVisibility(int a, int b);
void d2_DestroyForm(int a);
int d2_GetControlValue(int a);
void cm_BeginPacketFieldDelta(char* ent, int id);
void cm_AppendCommandSyncField(int a, int b, int c, void* d);
void cm_RequestMoveCredits(int a, int b, int c, int d);
void cm_RequestChangeAttribute(void);
void cm_SendCopyEntityData(void* msg);
void cm_SendSetGebBesitzer(int a, int b, int c);
void gm_BuyBuilding(int a, int b, int c, int d, int e);
int gm_AccumulateTyped2(char* a);
void d2_RunTechTreeDialog(char* a0, int a1);
void d2_ShowSellGebaeudeDialog(char* a);
#include "Develop/DieGildeAddOn/game/spiel.h"
extern char str_Panel_gebaeude_optionen_pergament[34];
void d2_RunBuildingUpgradeDialog(BUILDING_RECORD* buildingEntry);
void d2_RunSellGebaeudeDialog(char* a);
void d2_ShowTechTreeEffects(int a);
void d2_RunFireExtinguishDialog(char* a);
int main_RunFrameLoop(void* fn, int message);

/* ADDRESS: GOLDTL 0x005c3f10 */
/* ADDRESS: GOLD 0x005b8640 */
/* ADDRESS: GOLDDE 0x005a6350 */
void d2_RunGebaeudeOptionenDialog(BUILDING_RECORD* ent)
{
	Vars v;
	Msg st;
	char name[0x80];
	char text1[0x200];
	char text2[0x200];
	char text3[0x400];
	char* s;
	char* d;
	char c;
	int changed;
	int dlg;
	int h;
	int n2;

	v.prev = -1;
	v.h34 = -1;
	v.h3c = -1;
	v.h1c = -1;
	v.h30 = -1;
	v.h54 = -1;
	v.h44 = -1;
	v.h20 = -1;
	v.h4c = -1;
	v.h28 = -1;
	v.h18 = -1;
	v.h38 = -1;
	v.h5c = -1;
	v.h48 = -1;
	v.h58 = -1;
	changed = 1;
	v.rec = (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned char) ent->type.c];
	v.other = 0;
	v.hover = 0;
	v.id = ent->entity_id.s32;
	if ((ent->f_5a.u16 & 0x400) != 0) {
		return;
	}
	if (ent->filter_25.u16 == gm_LocalPlayerSlot) {
		if (d2_TutorialAllowsFlag(0x100) == 0) {
			return;
		}
		if (ent->filter_25.u16 == gm_LocalPlayerSlot) {
			d2_DispatchTutorialInput(0x10, (int) ent, 0, 0);
		}
	}
	else {
		if (d2_TutorialAllowsFlag(0x4000) == 0) {
			return;
		}
	}
	v.mode = gm_GetBuildingTypeCategory((unsigned char) ent->type.c);
	dlg = d2_LoadForm(0, 0, str_Panel_gebaeude_optionen_pergament);
	d2_CenterDialogWindows(dlg);
	d2_SetOverlayAnimation(0, 0);
	v.ptr = gm_CalculateGebaeudeValue((char*) ent, ent->f_5c.c);
	gm_CanBuildBuildingType((unsigned char) ent->type.c, gm_LocalPlayerSlot);
	if ((ent->f_5a.u8[0] & 2) != 0 && ent->filter_25.u16 != gm_LocalPlayerSlot) {
		v.other = he_StartHandlungSearch(1, 0, 0x1b);
		while (v.other != 0 && *(int*) (v.other + 0xac) != ent->entity_id.s32) {
			v.other = he_fn_Handlung();
		}
	}
	do {
		if ((ent->f_5a.u8[1] & 4) != 0 || gm_SearchTable67(v.id) == 0) {
			d2_DialogCloseRequested = 1;
		}
		if (ent->f_5a.u16 != v.prev) {
			changed = 1;
		}
		if (gm_LocalPlayerSlot == ent->slot_index.u16) {
			h = he_StartHandlungSearch(1, 0, 0x4f);
			while (h != 0 && ((HE_ACTION_RECORD*) h)->f_ac.s32 != ent->entity_id.s32) {
				h = he_fn_Handlung();
			}
			if (h != v.hover) {
				changed = 1;
				v.hover = h;
			}
		}
		v.prev = ent->f_5a.u16;
		if (changed) {
			v.h34 = -1;
			v.h3c = -1;
			v.h1c = -1;
			v.h30 = -1;
			v.h54 = -1;
			v.h44 = -1;
			v.h20 = -1;
			v.h4c = -1;
			v.h28 = -1;
			v.h18 = -1;
			v.h38 = -1;
			v.h48 = -1;
			v.h58 = -1;
			d2_SetForm(dlg, 1);
			v.len = gm_GetEntityMood((char*) ent);
			if (ent->slot_index.u16 != gm_LocalPlayerSlot && ent->filter_25.u16 != gm_LocalPlayerSlot) {
				n2 = (flt_9_0 - (double) v.len * flt_0_1 + 0.5);
				if (v.rec[0] == 0x21) {
					io_AppendText(0x17fb, ent->filter_25.u16, (int) ent, n2 + 0x17b1, n2 + 0x17bb, v.ptr);
				}
				else {
					io_AppendText(0x17a0, ent->filter_25.u16, (int) ent, n2 + 0x17b1, n2 + 0x17bb, v.ptr);
				}
				if (v.rec[0] == 1) {
					io_AppendText(0x17a2, (unsigned char) ent->f_65.c);
				}
				if (v.mode != 3 && v.mode != 5 && v.rec[0] != 1) {
					if (v.other != 0) {
						v.h54 = d2_GetWindowListItem(dlg, 1, io_AppendText(0x17aa));
					}
					else if (v.mode != 2 || v.rec[0] == 0x10) {
						v.h20 = d2_GetWindowListItem(dlg, 1, io_AppendText(0x17ad));
					}
					if ((ent->f_5a.u8[1] & 2) != 0) {
						d2_SetElementEnabled(v.h20, 0);
					}
				}
			}
			if (ent->filter_25.u16 == gm_LocalPlayerSlot || ent->slot_index.u16 == gm_LocalPlayerSlot) {
				goto build_other;
			}
			goto after_build;
			if (v.rec[0] == 1) {
				io_AppendText(0x17a2, (unsigned char) ent->f_65.c);
			}
			if (v.mode != 3 && v.mode != 5 && v.rec[0] != 1) {
				if (v.other != 0) {
					v.h54 = d2_GetWindowListItem(dlg, 1, io_AppendText(0x17aa));
				}
				else if (v.mode != 2 || v.rec[0] == 0x10) {
					v.h20 = d2_GetWindowListItem(dlg, 1, io_AppendText(0x17ad));
				}
				if ((ent->f_5a.u8[1] & 2) != 0) {
					d2_SetElementEnabled(v.h20, 0);
				}
			}
			goto after_build;
			if (v.rec[0] == 1) {
				io_AppendText(0x17a2, (unsigned char) ent->f_65.c);
			}
			if (v.mode != 3 && v.mode != 5 && v.rec[0] != 1) {
				if (v.other != 0) {
					v.h54 = d2_GetWindowListItem(dlg, 1, io_AppendText(0x17aa));
				}
				else if (v.mode != 2 || v.rec[0] == 0x10) {
					v.h20 = d2_GetWindowListItem(dlg, 1, io_AppendText(0x17ad));
				}
				if ((ent->f_5a.u8[1] & 2) != 0) {
					d2_SetElementEnabled(v.h20, 0);
				}
			}
			goto after_build;
		build_other:
			n2 = (flt_9_0 - (double) v.len * flt_0_1 + 0.5);
			if (v.rec[0] == 0x21) {
				io_AppendText(0x17f9, (int) ent, n2 + 0x17b1, n2 + 0x17bb, v.ptr);
			}
			else {
				io_AppendText(0x179e, (int) ent, n2 + 0x17b1, n2 + 0x17bb, v.ptr);
			}
			if (ent->filter_25.u16 == gm_LocalPlayerSlot) {
				if (v.rec[0] == 0x21) {
					v.h38 = d2_GetWindowListItem(dlg, 1, io_AppendText(0x17fc, ((char*) ent) + 5));
				}
				else {
					v.h38 = d2_GetWindowListItem(dlg, 1, io_AppendText(0x17a1, ((char*) ent) + 5));
				}
				d2_SetBildArgument(v.h38, 0x10);
			}
			if (v.rec[0] == 1) {
				io_AppendText(0x17a2, (unsigned char) ent->f_65.c);
			}
			if (v.mode == 2) {
				v.h48 = d2_GetWindowListItem(dlg, 1, io_AppendText(0x17af));
			}
			else {
				if ((ent->f_5a.u8[0] & 2) != 0) {
					v.h44 = d2_GetWindowListItem(dlg, 1, io_AppendText(0x17a7));
				}
				else {
					v.h1c = d2_GetWindowListItem(dlg, 1, io_AppendText(0x17a4));
				}
			}
			v.h3c = d2_GetWindowListItem(dlg, 1, io_AppendText(0x17a5));
			if ((ent->f_5a.u8[0] & 0x18) == 0 && v.mode != 2 && v.rec[0] != 0x10) {
				v.h30 = d2_GetWindowListItem(dlg, 1, io_AppendText(0x17a6));
			}
			if (v.rec[0] != 3 && v.rec[0] != 0x21) {
				v.h34 = d2_GetWindowListItem(dlg, 1, io_AppendText(0x17ac));
			}
			if ((unsigned char) v.rec[0x21] > 1) {
				v.h28 = d2_GetWindowListItem(dlg, 1, io_AppendText(0x17a8));
			}
			else {
				v.h28 = -1;
			}
			if (v.mode != 2) {
				v.h18 = d2_GetWindowListItem(dlg, 1, io_AppendText(0x17ab));
			}
			if (v.hover != 0) {
				v.h58 = d2_GetWindowListItem(dlg, 1, io_AppendText(0x17b0));
			}
			if (ent->slot_index.u16 == gm_LocalPlayerSlot) {
				d2_SetForm(dlg, 1);
				if (v.rec[0] == 2 &&
					*(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(unsigned int) gm_LocalPlayerSlot]

							 + 0x170) != (int) ent) {
					v.h4c = d2_GetWindowListItem(dlg, 1, io_AppendText(0x17a9));
				}
			}
		after_build:
			if (gm_AllEntitiesControllable != 0) {
				v.h5c = d2_GetWindowListItem(dlg, 1, io_AppendText(0x1ba7));
			}
			changed = 0;
		}
		if ((ent->f_5a.u8[0] & 4) != 0) {
			d2_SetElementEnabled(v.h34, 0);
			d2_SetElementEnabled(v.h3c, 0);
			d2_SetElementEnabled(v.h30, 0);
			d2_SetElementEnabled(v.h1c, 0);
		}
		if (v.h18 != -1) {
			if ((ent->f_5a.u8[0] & 0x40) != 0) {
				d2_SetElementEnabled(v.h18, 0);
			}
			else {
				d2_SetElementEnabled(v.h18, 1);
			}
		}
		if (io_RightButtonReleased != 0 && tp_d2_SelectedControl == 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == -1) {
			goto loop_test;
		}
		if (d2_CurrentElementId == v.h34) {
			d2_SetFormVisibility(dlg, 0);
			d2_RunTechTreeDialog((char*) ent, 0xfd);
			d2_SetFormVisibility(dlg, 1);
			goto loop_test;
		}
		if (d2_CurrentElementId == v.h1c && gm_ClientModeFlags >= 0) {
			d2_SetFormVisibility(dlg, 0);
			d2_ShowSellGebaeudeDialog((char*) ent);
			goto tail_on;
		}
		if (d2_CurrentElementId == v.h3c && gm_ClientModeFlags >= 0) {
			d2_SetFormVisibility(dlg, 0);
			d2_ShowRenovationDialog((unsigned char*) ent);
			goto tail_on;
		}
		if (d2_CurrentElementId == v.h20 && gm_ClientModeFlags >= 0) {
			d2_SetFormVisibility(dlg, 0);
			d2_RunSellGebaeudeDialog((char*) ent);
			goto tail_on;
		}
		if (d2_CurrentElementId == v.h44 && gm_ClientModeFlags >= 0) {
			d2_SetFormVisibility(dlg, 0);
			d2_ShowGebaeudeSaleDialog((int) ent);
			goto tail_on;
		}
		if (d2_CurrentElementId == v.h28 && gm_ClientModeFlags >= 0) {
			d2_SetFormVisibility(dlg, 0);
			d2_RunRoomUpgradeDialog((unsigned char*) ent);
			goto tail_on;
		}
		if (d2_CurrentElementId == v.h4c) {
			d2_SetFormVisibility(dlg, 0);
			cm_RequestSetWohnsitz(
				*(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(unsigned int) gm_LocalPlayerSlot] + 4),
				ent->entity_id.s32
			);
			d2_SetFormVisibility(dlg, 1);
			goto tail_changed;
		}
		if (d2_CurrentElementId == v.h18 && gm_ClientModeFlags >= 0) {
			d2_SetFormVisibility(dlg, 0);
			d2_RunBuildingUpgradeDialog((BUILDING_RECORD*) ent);
			goto tail_on;
		}
		if (d2_CurrentElementId == v.h30 && gm_ClientModeFlags >= 0) {
			io_FormatTextBuffer(text1, 0x17c7, (int) ent);
			d2_SetFormVisibility(dlg, 0);
			if (d2_ShowModalMessageBox(text1, 1) != 0) {
				memset(&st, 0, sizeof(st));
				st.f04 = 0x20;
				st.f08 =
					*(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(unsigned int) gm_LocalPlayerSlot] + 4);
				st.f0c = ent->entity_id.s32;
				st.f28 = gm_GameTime;
				st.f2c = gm_GameTimeHour;
				st.f30 = gm_GameTimeSliceDword;
				st.f34 = gm_GameTimeTailWord;
				st.f36 = 1;
				st.f58 = ent->entity_id.s32;
				cm_SendCopyEntityData(&st);
				d2_DialogCloseRequested = 1;
			}
			d2_SetFormVisibility(dlg, 1);
			goto tail_changed;
		}
		if (d2_CurrentElementId == v.h54 && gm_ClientModeFlags >= 0) {
			if (gm_CanBuildBuildingType((unsigned char) ent->type.c, gm_LocalPlayerSlot) != 1) {
				d2_ShowModalMessageBox((char*) g_14ab294, 0);
				goto loop_test;
			}
			d2_SetFormVisibility(dlg, 0);
			if (gm_AccumulateTyped2((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(unsigned int) gm_LocalPlayerSlot]) >
				*(int*) (v.other + 0xb0)) {
				io_FormatTextBuffer(text2, 0x17db, ent->filter_25.u16, (int) ent, *(int*) (v.other + 0xb0));
				if (d2_ShowModalMessageBox(text2, 1) != 0) {
					gm_BuyBuilding(
						ent->entity_id.s32,
						*(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(unsigned int) gm_LocalPlayerSlot]

								 + 4),
						*(int*) (v.other + 0xb0),
						v.other,
						0
					);
				}
			}
			d2_SetFormVisibility(dlg, 1);
			goto tail_changed;
		}
		if (d2_CurrentElementId == -1) {
			d2_SetFormVisibility(dlg, 0);
			d2_ShowTechTreeEffects((int) ent);
			goto tail_on;
		}
		if (d2_CurrentElementId == v.h5c) {
			cm_SendSetGebBesitzer(
				ent->entity_id.s32,
				*(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(unsigned int) gm_LocalPlayerSlot] + 4),
				*(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(unsigned int) gm_LocalPlayerSlot] + 4)
			);
			goto tail_changed;
		}
		if (d2_CurrentElementId == v.h48) {
			v.len = ent->f_69.s32 + ent->f_65.s32;
			v.len = ((double) v.len * 0.5);
			d2_SetFormVisibility(dlg, 0);
			io_FormatTextBuffer(text3, 0x17e3, (int) ent, (int) ent, v.len);
			if (d2_ShowModalMessageBox(text3, 1) != 0) {
				cm_RequestMoveCredits(
					*(int*) ((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(unsigned int) gm_LocalPlayerSlot]

							 + 4),
					-1,
					gm_ActiveTownIndex,
					v.len
				);
				cm_SendSetGebBesitzer(ent->entity_id.s32, *(int*) (gm_CityEntity + 4), *(int*) (gm_CityEntity + 4));
				cm_BeginPacketFieldDelta((char*) ent, ent->entity_id.s32);
				cm_AppendCommandSyncField(4, 1, (int) ent - cm_PacketDeltaBase + 0x65, &v.len);
				cm_RequestChangeAttribute();
				d2_DialogCloseRequested = 1;
			}
			d2_SetFormVisibility(dlg, 1);
			goto tail_changed;
		}
		if (d2_CurrentElementId == v.h58) {
			d2_SetFormVisibility(dlg, 0);
			d2_RunFireExtinguishDialog((char*) ent);
			goto tail_on;
		}
		goto loop_test;
	tail_on:
		d2_SetFormVisibility(dlg, 1);
	tail_changed:
		changed = 1;
	loop_test:;
	} while (main_RunFrameLoop((void*) d2_RunGebaeudeOptionenDialog, 0x657c7) != 0);

	if (v.h38 != -1) {
		s = (char*) d2_GetControlValue(v.h38);
		d = name;
		do {
			c = *s++;
			*d++ = c;
		} while (c != 0);
		cm_BeginPacketFieldDelta((char*) ent, ent->entity_id.s32);
		cm_AppendCommandSyncField(1, 0x20, 5, name);
		cm_SendSetAttribute();
	}
	d2_DestroyForm(dlg);
	if (ent->filter_25.u16 == gm_LocalPlayerSlot) {
		d2_DispatchTutorialInput(0x10, (int) ent, 1, 0);
	}
}
