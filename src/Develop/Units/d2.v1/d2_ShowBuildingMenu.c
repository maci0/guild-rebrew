#include "Develop/DieGildeAddOn/game/object_instance.h"
typedef struct {
	unsigned char kind;
	unsigned char remaining[0x24c];
} BuildingProto599350;
#include "Develop/DieGildeAddOn/game/building_prototype.h"
typedef struct {
	char pad0[4];
	unsigned char type;
	char pad5[3];
	int f08;
	int f0c;
	char pad10[0x18];
	int f28;
	int f2c;
	int f30;
	unsigned short f34;
	unsigned char f36;
	char pad37[0x21];
	int f58;
	int f5c;
	int f60;
	char pad64[0x1c];
	float pos[3];
	char pad8c[4];
	float rot[3];
	char name[0x3f];
	char pad_db[0x1d];
} Msg_599350;                        /* SIZE 0xf8 */

#include "Develop/Units/d2.v1/d2_gui.h"
extern unsigned char* lpGebaeudePROT;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern int d2_CurrentWindowId;
extern int d2_DialogButtonAction;
extern int d2_BuildMenuSelectedCategory;
extern int d2_CurrentElementId;
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern unsigned char g_entity_type_bytes[1];
extern int io_RightButtonReleased;
extern int d2_HudTreasuryCitySlot;
extern unsigned char gm_ActiveTownIndex;
extern char* gm_CityEntity;
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern char gm_EntitySlotTable[];
extern char* g_14a7898[];
extern char str_empty[];

int __cdecl d2_TutorialAllowsFlag(int);
void __cdecl d2_DispatchTutorialInput(int, int, int, int);
int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_CenterDialogWindows(int);
int __cdecl d2_SetForm(int, int);
int __cdecl d2_GetFormWindow(int, int);
void __cdecl d2_CreateWindowScrollbar(int, int, int, int, int, int*, int*, int*);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_AddElementToWindow(int, int, int, int);
int __cdecl gm_GetBuildingTypeCategory(int);
unsigned int __cdecl gm_CanBuildBuildingType(int, int);
#ifndef REBREW_GOLD
int __cdecl d2_ShowTxt(int, int, char*, int);
#endif
int __cdecl gm_CalcBuildingCost(unsigned char*, int);
void __cdecl d2_FormatCurrencyString(int, unsigned char, char*);
int __cdecl d2_SetElementFont(int, int);
void __cdecl d2_SetLabelText(int, const char*);
int __cdecl d2_ClearWindowChildren(int, int);
char* __cdecl gm_FindPublicTreasury(int);
int __cdecl d2_CheckFundsAndNotify(int, int, int, int);
int __cdecl gm_CheckEntityStock(void*, int, int);
void __cdecl d2_SetFormVisibility(int, int);
int __cdecl lc_GebaeudeAusrichten(int, char*);
void __cdecl d3_TransformPoint(char*, float*, float*);
void __cdecl d3_ComputeObjectYawToTarget(float*, int);
char* __cdecl strncpy(char*, const char*, unsigned int);
char* __cdecl strcpy(char*, const char*);
int __cdecl cm_SendCopyEntityData(char*);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_DestroyForm(int);

#if defined(REBREW_GOLD)
void __cdecl d2_CenterTopLevelWindows(int);
int __cdecl d2_GetWindowChildByIndex(int, int);
void __cdecl d2_AddSpinControl(int, int, int, int, int, int*, int*, int*);
unsigned int __cdecl gm_IsBuildingTypeAllowed(int, int);
int __cdecl d2_AssignElementFont(int, int);
void __cdecl d2_FreeWindowSlot(int);
#define ADDR_6AA298 0x62b188
#define ADDR_10162E8 0xf8f4b8
#define ADDR_10162EC 0xf8f4bc
#define ADDR_10162F0 0xf8f4c0
#define ADDR_10162F4 0xf8f4c4
#define ADDR_7F4E06 0x770ce6
#define BUILD_MENU_NAMES 0x143b3f8
#define BUILD_MENU_NAMES_END 0x143c738
#define D2_WIN_STRIDE 0x3c4
#define D2_CENTER_DLG d2_CenterTopLevelWindows
#define D2_GET_FORM_WIN d2_GetWindowChildByIndex
#define D2_CREATE_SCROLLBAR d2_AddSpinControl
#define GM_CAN_BUILD gm_IsBuildingTypeAllowed
#define D2_SET_ELEM_FONT d2_AssignElementFont
#define D2_DESTROY_FORM d2_FreeWindowSlot
#define D2_CTL_V038(id) (((D2_CONTROL_GOLD*)d2_Controls)[(id)].value_028)
#define D2_CTL_V03C(id) (((D2_CONTROL_GOLD*)d2_Controls)[(id)].value_02c)
#define D2_CTL_DISABLED(id) (((D2_CONTROL_GOLD*)d2_Controls)[(id)].hidden)
#define D2_CTL_V058(id) (((D2_CONTROL_GOLD*)d2_Controls)[(id)].value_048)
#define D2_CTL_V05C(id) (((D2_CONTROL_GOLD*)d2_Controls)[(id)].value_04c)
#define D2_CTL_V060(id) (*(int*)&((D2_CONTROL_GOLD*)d2_Controls)[(id)].unk_050[0])
#define D2_CTL_WIDTH(id) (((D2_CONTROL_GOLD*)d2_Controls)[(id)].width)
#define D2_CTL_V06C(id) (((D2_CONTROL_GOLD*)d2_Controls)[(id)].value_05c)
#define D2_CTL_NAME(id) ((char*)&((D2_CONTROL_GOLD*)d2_Controls)[(id)] + 0x0bc)
#define D2_CTL_V1CC(id) (*(int*)((char*)&((D2_CONTROL_GOLD*)d2_Controls)[(id)] + 0x1bc))
#define D2_CTL_FLAGS1D0(id) (((D2_CONTROL_GOLD*)d2_Controls)[(id)].flags_1c0)
#define D2_CTL_V1E0(id) (((D2_CONTROL_GOLD*)d2_Controls)[(id)].value_1d0)
#else
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x57eb00: addresses read from its body (D18) */
#define ADDR_6AA298 0x654440
#define ADDR_10162E8 0xfbb748
#define ADDR_10162EC 0xfbb74c
#define ADDR_10162F0 0xfbb750
#define ADDR_10162F4 0xfbb754
#define ADDR_7F4E06 0x79cea6
#define BUILD_MENU_NAMES 0x144b4b8
#define BUILD_MENU_NAMES_END 0x144c7f8
#else
#define ADDR_6AA298 0x6aa298
#define ADDR_10162E8 0x10162e8
#define ADDR_10162EC 0x10162ec
#define ADDR_10162F0 0x10162f0
#define ADDR_10162F4 0x10162f4
#define ADDR_7F4E06 0x7f4e06
#define BUILD_MENU_NAMES 0x14a6558
#define BUILD_MENU_NAMES_END 0x14a7898
#endif
#define D2_WIN_STRIDE 0x3cc
#define D2_CENTER_DLG d2_CenterDialogWindows
#define D2_GET_FORM_WIN d2_GetFormWindow
#define D2_CREATE_SCROLLBAR d2_CreateWindowScrollbar
#define GM_CAN_BUILD gm_CanBuildBuildingType
#define D2_SET_ELEM_FONT d2_SetElementFont
#define D2_DESTROY_FORM d2_DestroyForm
#define D2_CTL_V038(id) (*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[(id)].value_038)))
#define D2_CTL_V03C(id) (*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[(id)].value_03c)))
#define D2_CTL_DISABLED(id) (*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[(id)].disabled)))
#define D2_CTL_V058(id) (*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[(id)].value_058)))
#define D2_CTL_V05C(id) (*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[(id)].value_05c)))
#define D2_CTL_V060(id) (*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[(id)].value_060)))
#define D2_CTL_WIDTH(id) (*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[(id)].width)))
#define D2_CTL_V06C(id) (*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[(id)].value_06c)))
#define D2_CTL_NAME(id) (((char*)&((D2_CONTROL_TL*)d2_Controls)[(id)] + 0x0cc))
#define D2_CTL_V1CC(id) (*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[(id)].value_1cc)))
#define D2_CTL_FLAGS1D0(id) (*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[(id)].flags_1d0)))
#define D2_CTL_V1E0(id) (*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[(id)].value_1e0)))
#endif
/* ADDRESS: GOLDTL 0x00599350 */
/* ADDRESS: GOLDDE 0x0057eb00 */
void __cdecl d2_ShowBuildingMenu(void)
{
	char path[0x104];
	char buf[0x80];
	Msg_599350 msg;
	int ids[10];
	int flag;
	int count;
	int i;
	int ida;
	int idb;
	int idc;
	int hwnd;
	int prevIdx;
	int off;
	BUILDING_PROTOTYPE* p;
	char* mode;
	int prev;
	int id;
	int idx;
	int txt;
	char* obj;
	unsigned char v;
	unsigned int avail;

	prevIdx = -1;
	prev = -1;
	mode = 0;
	if (!d2_TutorialAllowsFlag(0x40)) {
		return;
	}
	d2_DispatchTutorialInput(0xe, 0, 0, 0);
	hwnd = d2_LoadForm(0, 0, (char*) ADDR_6AA298);
	D2_CENTER_DLG(hwnd);
	d2_SetForm(hwnd, 0);
	i = d2_CurrentWindowId * D2_WIN_STRIDE;
	*(int*) (i + ADDR_10162E8) = 0x18;
	*(int*) (i + ADDR_10162EC) = 0x18;
	*(int*) (i + ADDR_10162F0) = 0x18;
	*(int*) (i + ADDR_10162F4) = 0x18;
	D2_CREATE_SCROLLBAR(0x20c, 0x168, d2_CurrentWindowId, D2_GET_FORM_WIN(hwnd, 3), 0x5a, &ida, &idc, &idb);
	d2_SetForm(hwnd, 1);
	io_AppendText((char*) (0x17eb));
	d2_SetForm(hwnd, 2);
	count = 0;
	flag = 0;
	for (i = 1; i < 10; i++) {
		if (i == 2 || i == 5) {
			continue;
		}
		if (i == 3) {
			v = *(unsigned char*) (gm_LocalPlayerSlot * 0x21c + ADDR_7F4E06);
			if (v != 0x0f && v != 0x0a) {
				flag = 1;
			}
		} else {
			if (i == 7) {
				v = *(gm_LocalPlayerSlot * 0x21c + g_entity_type_bytes);
				if (v < 0x34 || v > 0x39) {
					flag = 1;
				}
			}
		}
		id = d2_AddElementToWindow((count % 2) * 0x46 + 0x30, (count / 2) * 0x5a + 0x0f, i + 0x6d4, d2_CurrentWindowId);
		ids[i] = id;
		if (flag == 0) {
			D2_CTL_V05C(id) = 1;
			strcpy(D2_CTL_NAME(id), g_14a7898[i]);
			D2_CTL_FLAGS1D0(id) = 3;
			D2_CTL_V1CC(id) = 0x54;
			D2_CTL_V1E0(id) = -1;
		} else {
			D2_CTL_DISABLED(id) = 1;
			D2_CTL_V060(id) = 1;
		}
		count++;
		flag = 0;
	}
	D2_CTL_V038(ids[d2_BuildMenuSelectedCategory]) = 1;
	do {
		if (d2_DialogButtonAction >= 0x6d4 && d2_DialogButtonAction < 0x6de) {
			d2_BuildMenuSelectedCategory = d2_DialogButtonAction - 0x6d4;
			D2_CTL_V038(ids[d2_BuildMenuSelectedCategory]) = 1;
			if (prev != -1) {
				D2_CTL_V038(ids[prev]) = 0;
			}
		}
		if (d2_BuildMenuSelectedCategory != prev) {
			char* rec;

			d2_SetForm(hwnd, 3);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			mode = 0;
			if (d2_BuildMenuSelectedCategory == 3) {
				d2_HudTreasuryCitySlot = 1;
				mode = gm_FindPublicTreasury(1);
			} else {
				d2_HudTreasuryCitySlot = 0;
			}
			count = 0;
			off = 0;
			idx = 0;
			rec = (char*) BUILD_MENU_NAMES;
			do {
				if (gm_GetBuildingTypeCategory(idx) == d2_BuildMenuSelectedCategory) {
					p = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[idx];
					avail = GM_CAN_BUILD(idx, gm_LocalPlayerSlot);
					if (avail == 1) {
						if (p->category != 0x0f && p->category != 6) {
							id = d2_AddElementToWindow((count % 3) * 0x46 + 0x30, (count / 3) * 0x5a + 0x0f, idx + 0x427, d2_CurrentWindowId);
							D2_CTL_V058(id) = 1;
							strcpy(D2_CTL_NAME(id), *(char**) rec);
							D2_CTL_FLAGS1D0(id) = 3;
							D2_CTL_V1CC(id) = 0x54;
							d2_FormatCurrencyString(gm_CalcBuildingCost((unsigned char*) (gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c), idx), gm_ActiveTownIndex, buf);
							txt = d2_ShowTxt((count % 3) * 0x46 + 2, (count / 3) * 0x5a + 0x3f, str_empty, d2_CurrentWindowId);
							D2_SET_ELEM_FONT(txt, 0x54);
							d2_SetLabelText(txt, buf);
							D2_CTL_WIDTH(txt) = 0x8c;
							D2_CTL_V06C(txt) = 1;
							count++;
						}
					} else {
						if (avail == 2) {
							id = d2_AddElementToWindow((count % 3) * 0x46 + 0x30, (count / 3) * 0x5a + 0x0f, 0x4fb, d2_CurrentWindowId);
							*(D2_CTL_NAME(id)) = str_empty[0];
							D2_CTL_FLAGS1D0(id) = 3;
							D2_CTL_V1CC(id) = 0x54;
							count++;
						}
					}
				}
				rec += 0x38;
				off += 0x24d;
				idx++;
			} while ((int) rec < (int) BUILD_MENU_NAMES_END);
			prev = d2_BuildMenuSelectedCategory;
		}
		if (d2_DialogButtonAction >= 0x427 && d2_DialogButtonAction <= 0x47f) {
			i = d2_DialogButtonAction - 0x427;
			if (prevIdx != -1) {
				D2_CTL_V038(prevIdx) = 0;
				D2_CTL_V03C(prevIdx) = 0;
			}
			prevIdx = d2_CurrentElementId;
			if (mode != 0) {
				txt = gm_CalcBuildingCost((unsigned char*) (gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c), i);
				if (!d2_CheckFundsAndNotify((int) mode, ((OBJECT_INSTANCE*) mode)->children, txt, gm_ActiveTownIndex)) {
					goto skip_place;
				}
			} else {
				txt = gm_CalcBuildingCost((unsigned char*) (gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c), i);
				if (!gm_CheckEntityStock(gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c, txt, gm_ActiveTownIndex)) {
					goto skip_place;
				}
			}
			d2_SetFormVisibility(hwnd, 0);
			obj = (char*) lc_GebaeudeAusrichten(i, path);
			if (obj != 0) {
				msg.f28 = gm_GameTime;
				msg.type = 0x0d;
				msg.f2c = gm_GameTimeHour;
				msg.f36 = 2;
				msg.f30 = gm_GameTimeSliceDword;
				msg.f34 = gm_GameTimeTailWord;
				id = *(int*) (gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c + 4);
				msg.f08 = id;
				msg.f0c = id;
				if (d2_BuildMenuSelectedCategory == 3) {
					msg.f58 = *(int*) (gm_CityEntity + 4);
				} else {
					msg.f58 = id;
				}
				msg.f5c = i;
				msg.f60 = gm_CalcBuildingCost((unsigned char*) (gm_EntitySlotTable + gm_LocalPlayerSlot * 0x21c), i);
				d3_TransformPoint(obj, (float*) (obj + 0x4c), msg.pos);
				d3_ComputeObjectYawToTarget(msg.rot, (int) obj);
				strncpy(msg.name, path, 0x3f);
				cm_SendCopyEntityData((char*) &msg);
				d2_DialogCloseRequested = 1;
			} else {
				d2_SetFormVisibility(hwnd, 1);
			}
		}
skip_place:
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(d2_ShowBuildingMenu, 0x657c7) != 0);
	if (hwnd != -1) {
		D2_DESTROY_FORM(hwnd);
	}
	d2_HudTreasuryCitySlot = 0;
	d2_DispatchTutorialInput(0xe, 0, 1, 0);
}
