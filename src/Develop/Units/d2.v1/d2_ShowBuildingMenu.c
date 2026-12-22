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
	int player_entity_id;
	int building_owner_entity_id;
	char pad10[0x18];
	int game_time;
	int game_time_hour;
	int game_time_slice;
	unsigned short game_time_tail_word;
	unsigned char f36;
	char pad37[0x21];
	int context_entity_id;
	int building_type;
	int building_cost;
	char pad64[0x1c];
	float pos[3];
	char pad8c[4];
	float rot[3];
	char name[0x3f];
	char pad_db[0x1d];
} Msg_599350; /* SIZE 0xf8 */

#include "Develop/Units/d2.v1/d2_gui.h"
extern unsigned char* lpGebaeudePROT;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern int d2_BuildMenuSelectedCategory;
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/client_types.h"
extern Win_1015f40 d2_Windows[0x60];
extern char* txt_TextEntries[];
extern unsigned char gm_EntityOccupationCode[1];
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

void d2_DispatchTutorialInput(int, int, int, int);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
int d2_SetForm(int, int);
int d2_GetFormWindow(int, int);
void d2_CreateWindowScrollbar(int, int, int, int, int, int*, int*, int*);
int io_AppendText(char*, ...);
int d2_AddElementToWindow(int, int, int, int);
int gm_GetBuildingTypeCategory(int);
unsigned int gm_CanBuildBuildingType(int, int);
#ifndef REBREW_GOLD
#endif
int gm_CalcBuildingCost(unsigned char*, int);
void d2_FormatCurrencyString(int value, unsigned char mode, char* dst);
int d2_SetElementFont(int, int);
void d2_SetLabelText(int, const char*);
int d2_ClearWindowChildren(int, int);
char* gm_FindPublicTreasury(int);
int d2_CheckFundsAndNotify(int, int, int, int);
int gm_CheckEntityStock(void*, int, int);
void d2_SetFormVisibility(int, int);
int lc_GebaeudeAusrichten(int, char*);
void d3_TransformPoint(char*, float*, float*);
void d3_ComputeObjectYawToTarget(float*, int);
char* strncpy(char*, const char*, unsigned int);
char* strcpy(char*, const char*);
int cm_SendCopyEntityData(char*);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

#if defined(REBREW_GOLD)
void d2_AddSpinControl(int, int, int, int, int, int*, int*, int*);
unsigned int gm_IsBuildingTypeAllowed(int, int);
int d2_AssignElementFont(int, int);
#define ADDR_6AA298 "BAUEN\\GEB_BAUEN"
#define ADDR_10162E8 ((int) d2_Windows + 0x398)
#define ADDR_10162EC ((int) d2_Windows + 0x39c)
#define ADDR_10162F0 ((int) d2_Windows + 0x3a0)
#define ADDR_10162F4 ((int) d2_Windows + 0x3a4)
#define ADDR_7F4E06 ((int) gm_EntitySlotTable + 0x166)
#define BUILD_MENU_NAMES ((int) txt_TextEntries + 0x1238)
#define BUILD_MENU_NAMES_END 0x143c738
#define D2_WIN_STRIDE 0x3c4
#define D2_CENTER_DLG d2_CenterTopLevelWindows
#define D2_GET_FORM_WIN d2_GetWindowChildByIndex
#define D2_CREATE_SCROLLBAR d2_AddSpinControl
#define GM_CAN_BUILD gm_IsBuildingTypeAllowed
#define D2_SET_ELEM_FONT d2_AssignElementFont
#define D2_DESTROY_FORM d2_FreeWindowSlot
#define D2_CTL_V038(id) (((D2_CONTROL_GOLD*) d2_Controls)[(id)].value_028)
#define D2_CTL_V03C(id) (((D2_CONTROL_GOLD*) d2_Controls)[(id)].value_02c)
#define D2_CTL_DISABLED(id) (((D2_CONTROL_GOLD*) d2_Controls)[(id)].hidden)
#define D2_CTL_V058(id) (((D2_CONTROL_GOLD*) d2_Controls)[(id)].value_048)
#define D2_CTL_V05C(id) (((D2_CONTROL_GOLD*) d2_Controls)[(id)].value_04c)
#define D2_CTL_V060(id) (*(int*) &((D2_CONTROL_GOLD*) d2_Controls)[(id)].unk_050[0])
#define D2_CTL_WIDTH(id) (((D2_CONTROL_GOLD*) d2_Controls)[(id)].width)
#define D2_CTL_V06C(id) (((D2_CONTROL_GOLD*) d2_Controls)[(id)].value_05c)
#define D2_CTL_NAME(id) ((char*) &((D2_CONTROL_GOLD*) d2_Controls)[(id)] + 0x0bc)
#define D2_CTL_V1CC(id) (*(int*) ((char*) &((D2_CONTROL_GOLD*) d2_Controls)[(id)] + 0x1bc))
#define D2_CTL_FLAGS1D0(id) (((D2_CONTROL_GOLD*) d2_Controls)[(id)].flags_1c0)
#define D2_CTL_V1E0(id) (((D2_CONTROL_GOLD*) d2_Controls)[(id)].value_1d0)
#else
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x57eb00: addresses read from its body (D18) */
#define ADDR_6AA298 "BAUEN\\GEB_BAUEN"
#define ADDR_10162E8 ((int) d2_Windows + 0x3a8)
#define ADDR_10162EC ((int) d2_Windows + 0x3ac)
#define ADDR_10162F0 ((int) d2_Windows + 0x3b0)
#define ADDR_10162F4 ((int) d2_Windows + 0x3b4)
#define ADDR_7F4E06 ((int) gm_EntitySlotTable + 0x166)
#define BUILD_MENU_NAMES ((int) txt_TextEntries + 0x1238)
#define BUILD_MENU_NAMES_END 0x144c7f8
#else
#define ADDR_6AA298 "BAUEN\\GEB_BAUEN"
#define ADDR_10162E8 ((int) d2_Windows + 0x3a8)
#define ADDR_10162EC ((int) d2_Windows + 0x3ac)
#define ADDR_10162F0 ((int) d2_Windows + 0x3b0)
#define ADDR_10162F4 ((int) d2_Windows + 0x3b4)
#define ADDR_7F4E06 ((int) gm_EntitySlotTable + 0x166)
#define BUILD_MENU_NAMES ((int) txt_TextEntries + 0x1238)
#define BUILD_MENU_NAMES_END 0x14a7898
#endif
#define D2_WIN_STRIDE 0x3cc
#define D2_CENTER_DLG d2_CenterDialogWindows
#define D2_GET_FORM_WIN d2_GetFormWindow
#define D2_CREATE_SCROLLBAR d2_CreateWindowScrollbar
#define GM_CAN_BUILD gm_CanBuildBuildingType
#define D2_SET_ELEM_FONT d2_SetElementFont
#define D2_DESTROY_FORM d2_DestroyForm
#define D2_CTL_V038(id) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(id)].value_038)))
#define D2_CTL_V03C(id) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(id)].value_03c)))
#define D2_CTL_DISABLED(id) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(id)].disabled)))
#define D2_CTL_V058(id) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(id)].value_058)))
#define D2_CTL_V05C(id) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(id)].value_05c)))
#define D2_CTL_V060(id) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(id)].value_060)))
#define D2_CTL_WIDTH(id) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(id)].width)))
#define D2_CTL_V06C(id) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(id)].value_06c)))
#define D2_CTL_NAME(id) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(id)] + 0x0cc))
#define D2_CTL_V1CC(id) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(id)].value_1cc)))
#define D2_CTL_FLAGS1D0(id) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(id)].flags_1d0)))
#define D2_CTL_V1E0(id) (*(int*) (((char*) &((D2_CONTROL_TL*) d2_Controls)[(id)].value_1e0)))
#endif
/* ADDRESS: GOLDTL 0x00599350 */
/* ADDRESS: GOLDDETL 0x0057eb00 */
/* ADDRESS: GOLDDE 0x005909a0 */
void d2_ShowBuildingMenu(void)
{
	int gm_CheckEntityStock(void*, int, unsigned char);
	int d2_CheckFundsAndNotify(int, int, int, unsigned char);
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
	flag = 0;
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
	i = 1;
	count = 0;
	flag = 0;
	for (; i < 10; i++) {
		if (i == 2 || i == 5) {
			continue;
		}
		if (i == 3) {
			v = *(unsigned char*) (gm_LocalPlayerSlot * 0x21c + ADDR_7F4E06);
			if (v != 0x0f && v != 0x0a) {
				flag = 1;
			}
		}
		else {
			if (i == 7) {
				v = gm_EntityOccupationCode[gm_LocalPlayerSlot * 0x21c];
				if (v >= 0x34 && v <= 0x39) {
				}
				else {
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
		}
		else {
			D2_CTL_DISABLED(id) = 1;
			D2_CTL_V060(id) = 1;
		}
		count++;
		flag = 0;
	}
	flag = i - 10;
	i = 1;
	D2_CTL_V038(ids[d2_BuildMenuSelectedCategory]) = i;
	while (1) {
		if (0x6d4 <= d2_DialogButtonAction && d2_DialogButtonAction < 0x6de) {
			d2_BuildMenuSelectedCategory = d2_DialogButtonAction - 0x6d4;
			D2_CTL_V038(ids[d2_BuildMenuSelectedCategory]) = i;
			if (prev != -1) {
				D2_CTL_V038(ids[prev]) = flag;
			}
		}
		if (d2_BuildMenuSelectedCategory != prev) {
			char* rec;

			d2_SetForm(hwnd, 3);
			d2_ClearWindowChildren(d2_CurrentWindowId, i);
			mode = flag;
			if (d2_BuildMenuSelectedCategory == 3) {
				d2_HudTreasuryCitySlot = i;
				mode = gm_FindPublicTreasury(i);
			}
			else {
				d2_HudTreasuryCitySlot = flag;
			}
			count = 0;
			off = 0;
			rec = (char*) BUILD_MENU_NAMES;
			idx = 0;
			do {
				if (gm_GetBuildingTypeCategory(idx) == d2_BuildMenuSelectedCategory) {
					p = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[idx];
					avail = GM_CAN_BUILD(idx, gm_LocalPlayerSlot);
					if (avail == 1) {
						if (p->category != 0x0f && p->category != 6) {
							id = d2_AddElementToWindow(
								(count % 3) * 0x46 + 0x30,
								(count / 3) * 0x5a + 0x0f,
								idx + 0x427,
								d2_CurrentWindowId
							);
							D2_CTL_V058(id) = 1;
							strcpy(D2_CTL_NAME(id), *(char**) rec);
							D2_CTL_FLAGS1D0(id) = 3;
							D2_CTL_V1CC(id) = 0x54;
							d2_FormatCurrencyString(
								gm_CalcBuildingCost(
									(unsigned char*) &gm_EntitySlotTable[gm_LocalPlayerSlot * 0x21c],
									idx
								),
								gm_ActiveTownIndex,
								buf
							);
							txt = d2_ShowTxt(
								(count % 3) * 0x46 + 2,
								(count / 3) * 0x5a + 0x3f,
								str_empty,
								d2_CurrentWindowId
							);
							D2_SET_ELEM_FONT(txt, 0x54);
							d2_SetLabelText(txt, buf);
							D2_CTL_WIDTH(txt) = 0x8c;
							D2_CTL_V06C(txt) = 1;
							count++;
						}
					}
					else {
						if (avail == 2) {
							id = d2_AddElementToWindow(
								(count % 3) * 0x46 + 0x30,
								(count / 3) * 0x5a + 0x0f,
								0x4fb,
								d2_CurrentWindowId
							);
							*(D2_CTL_NAME(id)) = str_empty[0];
							D2_CTL_FLAGS1D0(id) = 3;
							D2_CTL_V1CC(id) = 0x54;
							count++;
						}
					}
				}
				idx++;
				off += 0x24d;
				rec += 0x38;
			} while ((int) rec < (int) BUILD_MENU_NAMES_END);
			flag = 0;
			prev = d2_BuildMenuSelectedCategory;
		}
		if (0x427 <= d2_DialogButtonAction && d2_DialogButtonAction <= 0x47f) {
			i = d2_DialogButtonAction - 0x427;
			if (prevIdx != -1) {
				D2_CTL_V038(prevIdx) = flag;
				D2_CTL_V03C(prevIdx) = flag;
			}
			prevIdx = d2_CurrentElementId;
			if (mode != 0) {
				if (d2_CheckFundsAndNotify(
						(int) mode,
						((OBJECT_INSTANCE*) mode)->children,
						gm_CalcBuildingCost((unsigned char*) &gm_EntitySlotTable[gm_LocalPlayerSlot * 0x21c], i),
						gm_ActiveTownIndex
					)) {
					goto do_place;
				}
				goto skip_place;
			}
			else {
				if (!gm_CheckEntityStock(
						&gm_EntitySlotTable[gm_LocalPlayerSlot * 0x21c],
						gm_CalcBuildingCost((unsigned char*) &gm_EntitySlotTable[gm_LocalPlayerSlot * 0x21c], i),
						gm_ActiveTownIndex
					)) {
					goto skip_place;
				}
			}
		do_place:
			d2_SetFormVisibility(hwnd, flag);
			obj = (char*) lc_GebaeudeAusrichten(i, path);
			if (obj != 0) {
				msg.game_time = gm_GameTime;
				id = *(int*) (&gm_EntitySlotTable[gm_LocalPlayerSlot * 0x21c] + 4);
				msg.type = 0x0d;
				msg.game_time_hour = gm_GameTimeHour;
				msg.game_time_slice = gm_GameTimeSliceDword;
				msg.f36 = 2;
				msg.game_time_tail_word = gm_GameTimeTailWord;
				msg.player_entity_id = id;
				msg.building_owner_entity_id = id;
				if (d2_BuildMenuSelectedCategory == 3) {
					msg.context_entity_id = *(int*) (gm_CityEntity + 4);
				}
				else {
					msg.context_entity_id = id;
				}
				msg.building_type = i;
				msg.building_cost =
					gm_CalcBuildingCost((unsigned char*) &gm_EntitySlotTable[gm_LocalPlayerSlot * 0x21c], i);
				d3_TransformPoint(obj, (float*) (obj + 0x4c), msg.pos);
				d3_ComputeObjectYawToTarget(msg.rot, (int) obj);
				strncpy(msg.name, path, 0x3f);
				cm_SendCopyEntityData((char*) &msg);
				d2_DialogCloseRequested = 1;
			}
			else {
				d2_SetFormVisibility(hwnd, 1);
			}
			flag = 0;
		}
	skip_place:
		i = 1;
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = i;
		}
		if (main_RunFrameLoop(d2_ShowBuildingMenu, 0x657c7) == 0) {
			break;
		}
	}
	if (hwnd != -1) {
		D2_DESTROY_FORM(hwnd);
	}
	d2_HudTreasuryCitySlot = flag;
	d2_DispatchTutorialInput(0xe, flag, i, flag);
}
