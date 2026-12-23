/*
 * Scripted scene driver, one step per frame.
 *
 * Creates a script object, runs its state through 0x4693b0 and then drives
 * the three side objects through the 0x471af0 gate while the selected slot
 * at 0x102cbc0 + index * 0x8c reports a state. The object table at 0x777d14
 * (stride 0x18) is refreshed for every entry whose stored handle no longer
 * matches the live handle, and the frame is re-run while 0x5373e0 accepts
 * this function.
 */
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_ScrollbarUpButtonId;
extern int d2_ScrollbarDownButtonId;
extern int d2_PlayerStatsBuildingCount;
int d2_TutorialAllowsFlag(int);
void d2_DispatchTutorialInput(int, int, int, int);
int d2_LoadForm(int, int, char*);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
void d2_CreateButtonRow(int, int, int*, int, int, int, int);
int d2_RunGeldInfoDialog(void);
int d2_CreateGebaeudeListPanel(void);
int d2_RunMeisterListeDialog(void);
int d2_CreateRadioGroup(int n, ...);
void d2_SelectRadioGroup(int, int);
void d2_SetElementEnabled(int, int);
void d2_SetFormVisibility(int, int);
void d2_PopulateInventoryGrid(int, char*, int, int, int);
void d2_SetGroupVisibility(int, int);
void d2_ShowBuildingStatsDetail(int);
#include "Develop/Units/d2.v1/d2_form_window.h"
void d2_ScrollWindow(int, int, int);
int d2_GetControlValue(int);
int gm_ConvertUnitsToAmount(int, char);
void cm_BeginPacketFieldDelta(int, int);
void cm_AppendPacketFieldDelta(int, int, unsigned short, int*);
void cm_AppendPacketFieldValue(int, int, int, int*);
void cm_RequestChangeAttribute(void);
int gm_FindBuildingOwner(int);
int main_RunFrameLoop(int, int);
void d2_ClearRadioGroup(int);
void d2_DestroyForm(int);
#include "Develop/DieGildeAddOn/command/client_packet_builder.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char d2_GeldInfoSlots[];
typedef struct {
	int unknown_00;
	int control;
	int unknown_08[2];
	int amount;
	int entity;
} MEISTER_LIST_ROW;
extern MEISTER_LIST_ROW d2_MeisterListeRows[128];
extern int d2_GebaeudeListControlIds[128];
extern char* txt_TextEntries[];
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x5aaaa0: addresses read from its body (D18) */
#define PLAYER_STATS_BUTTON_TEXT ((int) txt_TextEntries + 0xff74)
#define ADDR_776AA0 ((int) &d2_GeldInfoSlots)
#define ADDR_7F4E18 ((int) gm_EntitySlotTable + 0x178)
#define ADDR_778900 ((int) d2_GebaeudeListControlIds)
#elif defined(REBREW_GOLD) /* Gold twin GOLD 0x5bcdc0: addresses read from its body */
#define PLAYER_STATS_BUTTON_TEXT ((int) txt_TextEntries + 0xff74)
#define ADDR_776AA0 ((int) &d2_GeldInfoSlots)
#define ADDR_7F4E18 ((int) gm_EntitySlotTable + 0x178)
#define ADDR_778900 ((int) d2_GebaeudeListControlIds)
#else
#define PLAYER_STATS_BUTTON_TEXT ((int) txt_TextEntries + 0xff74)
#define ADDR_776AA0 ((int) &d2_GeldInfoSlots)
#define ADDR_7F4E18 ((int) gm_EntitySlotTable + 0x178)
#define ADDR_778900 ((int) d2_GebaeudeListControlIds)
#endif
/* ADDRESS: GOLDTL 0x005c8c40 */
/* ADDRESS: GOLDDETL 0x005aaaa0 */
/* ADDRESS: GOLDDE 0x005bcc70 */
void d2_OpenPlayerStats(void)
{
	int state;
	int t1;
	int out[3];
	int delta;
	int n;
	int i;
	int v3;
	int cur;
	int h;
	int t2;
	int meister_list_form;
	int vars[3];
	int obj;
	int firstWindow;

	if (d2_TutorialAllowsFlag(0x800) == 0) {
		return;
	}
	d2_DispatchTutorialInput(0x13, 0, 0, 0);
	vars[1] = 0;
	vars[0] = d2_LoadForm(0, 0, "Panel\\player_stats");
	d2_CenterDialogWindows(vars[0]);
	d2_SetForm(vars[0], 0);
	d2_InitWindowBounds(*&d2_CurrentWindowId);
	d2_SetForm(vars[0], 3);
	d2_CreateButtonRow(
		*&d2_CurrentWindowId,
		0,
		out,
		3,
		*(int*) PLAYER_STATS_BUTTON_TEXT,
		*(int*) (PLAYER_STATS_BUTTON_TEXT + 4),
		*(int*) (PLAYER_STATS_BUTTON_TEXT + 8)
	);
	firstWindow = d2_RunGeldInfoDialog();
	v3 = d2_CreateGebaeudeListPanel();
	meister_list_form = d2_RunMeisterListeDialog();
	vars[2] = d2_CreateRadioGroup(3, out[0], out[1], out[2]);
	vars[1] = vars[2] * 0x8c;
	*(int*) (vars[1] + (unsigned long) &d2_RadioGroups) = *(int*) (vars[1] + (unsigned long) &d2_RadioGroups) | 1;
	d2_SelectRadioGroup(vars[2], d2_PlayerStatsActiveTab);
	if (meister_list_form == -1) {
		d2_SetElementEnabled(out[2], 0);
	}
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		state = *(int*) (vars[1] + (unsigned long) &d2_RadioGroupItems);
		if (state == 0) {
			d2_SetFormVisibility(firstWindow, 1);
			d2_SetFormVisibility(v3, 0);
			d2_SetFormVisibility(meister_list_form, 0);
		}
		else if (state == 1) {
			d2_SetFormVisibility(v3, 1);
			d2_SetFormVisibility(firstWindow, 0);
			d2_SetFormVisibility(meister_list_form, 0);
		}
		else if (state == 2) {
			d2_SetFormVisibility(meister_list_form, 1);
			d2_SetFormVisibility(v3, 0);
			d2_SetFormVisibility(firstWindow, 0);
		}
		if (firstWindow != -1) {
			d2_SetForm(firstWindow, 1);
			d2_PopulateInventoryGrid(
				*(int*) (ADDR_7F4E18 + (*&gm_LocalPlayerSlot) * 0x21c),
				(char*) ADDR_776AA0,
				firstWindow,
				1,
				0
			);
		}
		if (v3 != -1 && *&d2_DialogButtonAction != -1) {
			for (i = 0; i < d2_PlayerStatsBuildingCount; i++) {
				if (d2_CurrentElementId == *(int*) (ADDR_778900 + i * 4)) {
					d2_SetGroupVisibility(vars[0], 0);
#if defined(REBREW_GOLD)
					d2_ShowBuildingStatsDetail(
						*(int*) (&((D2_CONTROL_GOLD*) d2_Controls)[d2_CurrentElementId].unknown_2e8)
					);
#else
					d2_ShowBuildingStatsDetail(
						*(int*) (&((D2_CONTROL_TL*) (*(int*) &d2_Controls))[d2_CurrentElementId].associated_object)
					);
#endif
					d2_SetGroupVisibility(vars[0], 1);
					break;
				}
			}
		}
		if (meister_list_form != -1) {
			d2_SetForm(meister_list_form, 0);
			if (*&d2_DialogButtonAction != -1) {
				t1 = D2_GET_FORM_WINDOW(meister_list_form, 3);
				t2 = D2_GET_FORM_WINDOW(meister_list_form, 2);
				if (d2_CurrentElementId == d2_ScrollbarDownButtonId) {
					d2_ScrollWindow(0, 0x3e, t1);
					d2_ScrollWindow(0, 0x3e, t2);
				}
				else if (d2_CurrentElementId == d2_ScrollbarUpButtonId) {
					d2_ScrollWindow(0, -0x3e, t1);
					d2_ScrollWindow(0, -0x3e, t2);
				}
			}
			for (i = 0; i < 128; i++) {
				h = d2_MeisterListeRows[i].control;
				if (h != -1) {
					cur = d2_GetControlValue(h);
					if (d2_MeisterListeRows[i].amount != cur) {
						n = gm_ConvertUnitsToAmount(
							d2_GetControlValue(d2_MeisterListeRows[i].control),
							gm_ActiveTownIndex
						);
						obj = d2_MeisterListeRows[i].entity;
						cm_BeginPacketFieldDelta(obj, *(int*) (obj + 1));
						delta = *(unsigned short*) &d2_MeisterListeRows[i].entity -
								*(unsigned short*) &cm_PacketDeltaBase + 0x39;
						cm_AppendPacketFieldDelta(4, 1, delta, &n);
						cm_RequestChangeAttribute();
						t2 = gm_FindBuildingOwner(d2_MeisterListeRows[i].entity);
						n = n - *(int*) (d2_MeisterListeRows[i].entity + 0x39);
						cm_BeginPacketFieldDelta(t2, ((ENTITY_SLOT*) t2)->entity_id.s32);
						cm_AppendPacketFieldValue(4, 1, (t2 - *(int*) &cm_PacketDeltaBase) + 0x1b8, &n);
						cm_RequestChangeAttribute();
						d2_MeisterListeRows[i].amount = d2_GetControlValue(d2_MeisterListeRows[i].control);
					}
				}
			}
		}
	} while (main_RunFrameLoop((int) d2_OpenPlayerStats, 0x657c7) != 0);
	d2_PlayerStatsActiveTab = *(int*) (vars[1] + (unsigned long) &d2_RadioGroupItems);
	d2_ClearRadioGroup(vars[2]);
	d2_DestroyForm(vars[0]);
	if (firstWindow != -1) {
		d2_DestroyForm(firstWindow);
	}
	if (v3 != -1) {
		d2_DestroyForm(v3);
	}
	if (meister_list_form != -1) {
		d2_DestroyForm(meister_list_form);
	}
	d2_DispatchTutorialInput(0x13, 0, 1, 0);
}
