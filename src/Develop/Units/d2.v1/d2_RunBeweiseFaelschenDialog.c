#include <string.h>
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/command/command.h"
extern char* txt_TextEntries[];
#include "Develop/Units/d3/d3_object.h"
extern pos14_7f4c00 gm_GameTime;
extern int d2_CurrentWindowId, d2_DialogButtonAction, io_RightButtonReleased, d2_DialogCloseRequested,
	d2_CurrentElementId; extern unsigned short gm_LocalPlayerSlot; extern unsigned char gm_ActiveTownIndex;
#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_WindowMetricsView[1];
#ifdef REBREW_GOLD
typedef struct D2_CONTROL_TL {
	char pad00[0x14];
	short width;
	char pad16[0x5c - 0x16];
	int value_06c;
	char pad60[0x2ec - 0x60];
} D2_CONTROL_TL;
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"
typedef struct { int mask; int b; } FAVOR_MASK_FILTER;
typedef struct { int f0; int f4; int pad8[2]; int f10; int pad14[2]; int f1c[8]; int pad3c[5]; } ENTITY_QUERY_PARAMS;
typedef struct {
	char pad0[4];
	unsigned char kind;
	char pad5[3];
	int owner;
	int target;
	char pad10[0x18];
	pos14_7f4c00 when;
	unsigned char code;
	char pad37[0x21];
	int f58;
	int f5c;
	int f60;
	int f64;
	int f68;
	int f6c;
	char pad70[0x88];
} FORGE_EVIDENCE_REQ;

int gm_CalcPersonWealth(unsigned short);
void* d2_OpenTargetPicker(void*, int, int, int);
int d2_LoadForm(int, int, char*);
void d2_SetOverlayAnimation(int, int);
void d2_CenterDialogWindows(int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int d2_EqualizeWindowButtonWidths(int, int, int, int);
void d2_SetElementFont(int, int);
int d2_AddWindowValueGauge(int, int, int, int, int, int, int, int);
void d2_CreateGuiWindow(int, int, int, int, int);
void d2_SetValueGaugeStepLabels(int, int, int, int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
int d2_GetControlValue(int);
int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);
int gm_CheckEntityStock(char*, int, char);
int d2_CheckActionBlocker(char*, int);
ENTITY_TABLE_ENTRY* gm_GetEntityTableEntry(char*);
void cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
void gm_ModifyHealth(int, int);
int ai_FindEntityInFavorRange(unsigned short* entity, int kind, int filterLo, int filterHi, float minimum, float maximum, int* resultId);
int cm_SendCopyEntityData(FORGE_EVIDENCE_REQ*);
void d3snd_PlaySoundEffect(int, int, char*, int);

#pragma pack(push, 1)
typedef struct FORGE_ENTITY {
	unsigned short slot;
	char pad02[2];
	int id;
	char pad08[0x15e];
	unsigned char role;
	char pad167[5];
	int f16c;
	int f170;
} FORGE_ENTITY;

typedef struct FORGE_BUILDING {
	char pad00[1];
	int id;
	char pad05[0x22];
	unsigned short owner;
} FORGE_BUILDING;
#pragma pack(pop)

/* ADDRESS: GOLDTL 0x00589d00 */
/* ADDRESS: GOLDDE 0x0056f9c0 */
/* ADDRESS: GOLD 0x005816c0 */
void d2_RunBeweiseFaelschenDialog(FORGE_BUILDING* building)
{
	FORGE_ENTITY* selectedEntity; /* picked target */
	ENTITY_QUERY_PARAMS q;
	int amt[3];
	int dlg;
	int no;
	int yes;
	int ids[3];
	int total;
	int n;
	int elem;
	int btn;
	int sel;
	int pick;
	int id;
	FAVOR_MASK_FILTER f;

	total = gm_CalcPersonWealth(gm_LocalPlayerSlot);
	memset(&q, 0, sizeof(q));
	memset(q.f1c, -1, sizeof(q.f1c));
	q.f0 = 1;
	q.f4 = 0x400;
	q.f10 = 6;
	selectedEntity = d2_OpenTargetPicker(&q, (int) txt_TextEntries[0x400d], 0, 0);
	if (selectedEntity == 0)
		return;
	total += gm_CalcPersonWealth(selectedEntity->slot);
	n = amt_GetRoleLevel(selectedEntity->role) / 3 + 2;
	amt[0] = (float) n;
	amt[1] = (1.5f * (float) n);
	amt[2] = ((float) n + (float) n);
	ids[0] = (0.01f * (float) total);
	ids[1] = (0.015f * (float) total);
	ids[2] = ((float) total * 0.02f);
	dlg = d2_LoadForm(0, 0, "Locations\\Domizil\\kabinett_spy");
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 2);
#if defined(REBREW_GOLD)
	elem = d2_ShowTxt(0, 3, txt_TextEntries[0x4010], d2_CurrentWindowId);
#else
	elem = d2_EqualizeWindowButtonWidths(0, 3, (int) txt_TextEntries[0x4010], d2_CurrentWindowId);
#endif
	*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[elem].value_06c)) = 1;
#if defined(REBREW_GOLD)
	((D2_CONTROL_TL*)d2_Controls)[elem].width =
	    *(short*) (d2_CurrentWindowId * 0x3c4 + (int) d2_WindowMetricsView);
#else
	*(int*) (((char*)&((D2_CONTROL_TL*)d2_Controls)[elem].width)) =
	    *(int*) (d2_CurrentWindowId * 0x3cc + (int) d2_WindowMetricsView);
#endif
	d2_SetElementFont(elem, 0x54);
	elem = d2_AddWindowValueGauge(0x57, 0x14, 0xc8, 0, 0x64, 0x7b, 2, d2_CurrentWindowId);
#if defined(REBREW_GOLD)
	d2_SetElementValue(elem, 0, 2, 0, 1);
#else
	d2_CreateGuiWindow(elem, 0, 2, 0, 1);
#endif
	d2_SetValueGaugeStepLabels(elem, 3, (int) txt_TextEntries[0x4011], (int) txt_TextEntries[0x4012],
	             (int) txt_TextEntries[0x4013]);
	d2_SetForm(dlg, 3);
	btn = io_AppendText((char*) (0x4014));
	no = d2_GetWindowListItem(dlg, 3, btn);
	yes = d2_GetWindowListItem(dlg, 3, btn + 1);
	d2_DialogButtonAction = -1;
	do {
		sel = d2_GetControlValue(elem);
		d2_SetForm(dlg, 1);
		io_AppendText(str_dollar_C);
		io_AppendText((char*) (0x400e), 0x400c, selectedEntity->slot);
		io_AppendText((char*) (0x400f), amt[sel], ids[sel]);
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		} else if (d2_DialogButtonAction != -1) {
			pick = d2_CurrentElementId;
			if (pick == no) {
				ENTITY_TABLE_ENTRY* p;

				if (gm_CheckEntityStock(
				        (gm_EntitySlotTable +
				                 (unsigned int) gm_LocalPlayerSlot *
				                     0x21c),
				        ids[sel], gm_ActiveTownIndex) != 0 &&
				    d2_CheckActionBlocker(
				        (gm_EntitySlotTable +
				                 (unsigned int) gm_LocalPlayerSlot *
				                     0x21c),
				        amt[sel]) == 1 &&
				    he_HasNoActiveAssassinAction(building) != 0) {
					p = gm_GetEntityTableEntry(
					    (gm_EntitySlotTable +
					             (unsigned int) gm_LocalPlayerSlot *
					                 0x21c));
					if (p != 0)
						p->f_28 += ids[sel];
					cm_RequestTransferCurrencyNoKill(
					    -1,
					    *(int*) (gm_EntityIdField +
					             (unsigned int) gm_LocalPlayerSlot *
					                 0x21c),
					    gm_ActiveTownIndex, ids[sel]);
					gm_ModifyHealth(
					    *(int*) (gm_EntityIdField +
					             (unsigned int) gm_LocalPlayerSlot *
					                 0x21c),
					    -amt[sel]);
					{
					FORGE_EVIDENCE_REQ req;
					memset(&req, 0, sizeof(req));
					req.kind = 0x99;
					req.code = 2;
					req.f64 = -1;
					req.f68 = 2;
					req.f6c = sel;
					req.owner =
					    *(int*) (gm_EntityIdField +
					             (unsigned int) building->owner *
					                 0x21c);
					id = building->id;
					req.target = id;
					req.when = gm_GameTime;
					req.f5c = id;
					{
						int p170 = selectedEntity->f170;
						req.f60 = selectedEntity->id;
						if (p170 != 0) {
							req.f58 = *(int*) (p170 + 1);
						} else if (selectedEntity->f16c != 0) {
							req.f58 = *(int*) (selectedEntity->f16c + 1);
						} else {
							n = -1;
							f.mask = 0x7b4c4a0;
							f.b = 0;
							((int (*)(unsigned short*, int, FAVOR_MASK_FILTER, int, float, int*)) ai_FindEntityInFavorRange)(
							    (unsigned short*) (gm_EntitySlotTable +
							                       (unsigned int) gm_LocalPlayerSlot *
							                           0x21c),
							    0, f, 0, 100.0f, &n);
							req.f58 = n;
						}
					}
					id = cm_SendCopyEntityData(&req);
					}
					if (id != -1) {
						do {
							if (cm_GetCommandStatus(id) != 0)
								break;
							main_RunFrameLoop(0, 0x20007);
						} while (1);
					}
					d3snd_PlaySoundEffect(-7, 0, "KOMMENTARE", 0);
					d2_DialogCloseRequested = 1;
				}
			} else if (pick == yes) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) d2_RunBeweiseFaelschenDialog, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}
