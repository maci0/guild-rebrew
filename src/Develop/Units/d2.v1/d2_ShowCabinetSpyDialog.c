#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/client_types.h"

#include <string.h>
struct house {
	unsigned short id;
	unsigned char type;
	char pad3;
	int owner;
	char pad8[0x214];
};
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x14];
	short width;
	char pad16[0x5c - 0x16];
	int value_06c;
	char pad60[0x2ec - 0x60];
} D2_CONTROL_TL;
#endif
struct msg {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int owner;
	int target;
	char pad10[0x18];
	pos14_7f4c00 when;
	unsigned char code;
	char pad37[0x21];
	int favored_entity_count;
	int target_entity_id_copy;
	int f60;
	int f64;
	int f68;
	int selected_offer_index;
	char pad70[0x88];
};

struct CABINET_SPY_DIALOG_CONTROLS {
	int count;
	int offer_list_control_id;
	int dismiss_button_id;
	int offer_button_id;
	int offer_amounts[3];
};

#include "Develop/DieGildeAddOn/game/client_data.h"
int gm_CalcPersonWealth(unsigned short);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int d2_EqualizeWindowButtonWidths(int, int, int, int);
void d2_SetElementFont(int, int);
int d2_AddWindowValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags, int win);
void d2_CreateGuiWindow(int, int, int, int, int);
void d2_SetValueGaugeStepLabels(int slot, int labelCount, int label1, int label2, int label3);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int d2_GetControlValue(int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
int gm_CheckEntityStock(char*, int, char);
int he_HasNoActiveAssassinAction(void*);
ENTITY_TABLE_ENTRY* gm_GetEntityTableEntry(char*);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
int ai_FindEntityInFavorRange(unsigned short*, int, int, int, float, float, int*);
int cm_SendCopyEntityData(struct msg*);
void d3snd_PlaySoundEffect(int, int, char*, int);
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_KOMMENTARE[11];
extern char str_Locations_Domizil_kabinett_spy[31];
void d2_ShowCabinetSpyDialog(char*, char*);
#define CABINET_CALLBACK ((int) d2_ShowCabinetSpyDialog)
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x56f5f0: addresses read from its body (D18) */
#define CABINET_TEXT_TABLE 0x145a300
#else
#define CABINET_TEXT_TABLE 0x14b53a0
#endif
/* ADDRESS: GOLDTL 0x00589930 */
/* ADDRESS: GOLDDE 0x0056f5f0 */
void d2_ShowCabinetSpyDialog(char* building)
{
	struct CABINET_SPY_DIALOG_CONTROLS act;
	struct msg m;
	ENTITY_TABLE_ENTRY* p;
	int dlg;
	int lst;
	int btn;
	int i;
	int amt;
	int j;
	int target;
	float f;

	act.count = gm_CalcPersonWealth(*&gm_LocalPlayerSlot);
	f = act.count;
	act.offer_amounts[0] = (f * 0.01f);
	act.offer_amounts[1] = (f * 0.015f);
	act.offer_amounts[2] = (f * 0.0199999996f);
	dlg = d2_LoadForm(0, 0, str_Locations_Domizil_kabinett_spy);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(*&d2_CurrentWindowId);
	d2_SetForm(dlg, 2);
	i = d2_EqualizeWindowButtonWidths(0, 3, *(int*) CABINET_TEXT_TABLE, *&d2_CurrentWindowId);
	((D2_CONTROL_TL*) d2_Controls)[i].value_06c = 1;
	((D2_CONTROL_TL*) d2_Controls)[i].width = ((int*) &d2_WindowMetricsView)[*&d2_CurrentWindowId * 0xf3];
	d2_SetElementFont(i, 0x54);
	lst = d2_AddWindowValueGauge(0x57, 0x14, 200, 0, 100, 0x7b, 2, *&d2_CurrentWindowId);
	act.offer_list_control_id = lst;
	d2_CreateGuiWindow(lst, 0, 2, 0, 1);
	d2_SetValueGaugeStepLabels(
		lst,
		3,
		*(int*) (CABINET_TEXT_TABLE + 4),
		*(int*) (CABINET_TEXT_TABLE + 8),
		*(int*) (CABINET_TEXT_TABLE + 12)
	);
	d2_SetForm(dlg, 3);
	btn = io_AppendText((char*) (0x4024));
	act.offer_button_id = d2_GetWindowListItem(dlg, 3, btn);
	act.dismiss_button_id = d2_GetWindowListItem(dlg, 3, btn + 1);
	*&d2_DialogButtonAction = -1;
	do {
		j = d2_GetControlValue(lst);
		d2_SetForm(dlg, 1);
		io_AppendText(str_dollar_C);
		io_AppendText((char*) (0x401e), 0x401c);
		amt = act.offer_amounts[j];
		io_AppendText((char*) (0x401f), amt);
		if (io_RightButtonReleased) {
			d2_DialogCloseRequested = 1;
		}
		else if (*&d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == act.offer_button_id) {
				if (gm_CheckEntityStock(
						(char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[*&gm_LocalPlayerSlot]

						,
						amt,
						*(char*) &gm_ActiveTownIndex
					) &&
					he_HasNoActiveAssassinAction(building)) {
					p = gm_GetEntityTableEntry(
						(char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[*&gm_LocalPlayerSlot]

					);
					if (p) {
						p->f_28 += amt;
					}
					cm_RequestTransferCurrencyNoKill(
						-1,
						((ENTITY_RECORD*) ((char*) &gm_EntityIdField - 4))[*&gm_LocalPlayerSlot].entity_id

						,
						*(char*) &gm_ActiveTownIndex,
						amt
					);
					memset(&m, 0, sizeof(m));
					m.kind = 0x99;
					m.code = 2;
					m.f60 = -1;
					m.f64 = -1;
					m.f68 = 3;
					m.selected_offer_index = j;
					act.count = -1;
					m.owner = ((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) (building + 0x27)].entity_id;
					*(int*) ((char*) &m.when + 4) = *(int*) ((char*) &gm_GameTime + 4);
					target = *(int*) (building + 1);
					*(int*) ((char*) &m.when) = *(int*) ((char*) &gm_GameTime);
					*(short*) ((char*) &m.when + 12) = *(short*) ((char*) &gm_GameTime + 12);
					*(int*) ((char*) &m.when + 8) = *(int*) ((char*) &gm_GameTime + 8);
					m.target = target;
					m.target_entity_id_copy = target;
					ai_FindEntityInFavorRange(
						(unsigned short*) &((ENTITY_RECORD*) gm_EntitySlotTable)[*&gm_LocalPlayerSlot]

						,
						0,
						0x7b4c4a0,
						0,
						0.0f,
						100.0f,
						&act.count
					);
					m.favored_entity_count = act.count;
					i = cm_SendCopyEntityData(&m);
					while (i != -1 && !cm_GetCommandStatus(i)) {
						main_RunFrameLoop(0, 0x20007);
					}
					d3snd_PlaySoundEffect(-7, 0, str_KOMMENTARE, 0);
					lst = act.offer_list_control_id;
					d2_DialogCloseRequested = 1;
				}
			}
			else if (d2_CurrentElementId == act.dismiss_button_id) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) CABINET_CALLBACK, 0x677c7));
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}
