#include <string.h>
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
extern pos14_7f4c00 gm_GameTime;
extern char* txt_TextEntries[];
extern int d2_CurrentWindowId, d2_DialogButtonAction, io_RightButtonReleased, d2_DialogCloseRequested,
	d2_CurrentElementId; extern char* d2_Controls; extern unsigned short gm_LocalPlayerSlot; extern unsigned char gm_ActiveTownIndex;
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
#define d2_Controls g_00f8f080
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

int __cdecl gm_CalcPersonWealth(unsigned short);
void* __cdecl d2_OpenTargetPicker(void*, int, int, int);
int __cdecl amt_GetRoleLevel(int);
int __cdecl d2_LoadForm(int, int, char*);
void __cdecl d2_SetOverlayAnimation(int, int);
void __cdecl d2_CenterDialogWindows(int);
void __cdecl d2_SetForm(int, int);
void __cdecl d2_InitWindowBounds(int);
int __cdecl d2_EqualizeWindowButtonWidths(int, int, int, int);
void __cdecl d2_SetElementFont(int, int);
int __cdecl d2_AddWindowValueGauge(int, int, int, int, int, int, int, int);
void __cdecl d2_CreateGuiWindow(int, int, int, int, int);
void __cdecl d2_SetValueGaugeStepLabels(int, int, int, int, int);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_GetWindowListItem(int, int, int);
int __cdecl d2_GetControlValue(int);
int __cdecl main_RunFrameLoop(void*, int);
void __cdecl d2_DestroyForm(int);
int __cdecl gm_CheckEntityStock(char*, int, char);
int __cdecl d2_CheckActionBlocker(char*, int);
int __cdecl he_HasNoActiveAssassinAction(void*);
ENTITY_TABLE_ENTRY* __cdecl gm_GetEntityTableEntry(char*);
void __cdecl cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
void __cdecl gm_ModifyHealth(int, int);
int __cdecl ai_FindEntityInFavorRange(unsigned short*, int, FAVOR_MASK_FILTER, int, float, int*);
int __cdecl cm_SendCopyEntityData(FORGE_EVIDENCE_REQ*);
int __cdecl cm_GetCommandStatus(int);
void __cdecl d3snd_PlaySoundEffect(int, int, char*, int);
void __cdecl d3_EndCameraAndUiMode(void);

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
void __cdecl d2_RunBeweiseFaelschenDialog(FORGE_BUILDING* building)
{
	FORGE_ENTITY* selectedEntity;
	FORGE_EVIDENCE_REQ req;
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
	selectedEntity = (FORGE_ENTITY*) d2_OpenTargetPicker(&q, (int) txt_TextEntries[0x400d], 0, 0);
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
	elem = d2_EqualizeWindowButtonWidths(0, 3, (int) txt_TextEntries[0x4010], d2_CurrentWindowId);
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
	d2_CreateGuiWindow(elem, 0, 2, 0, 1);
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
				    he_HasNoActiveAssassinAction((void*) building) != 0) {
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
							ai_FindEntityInFavorRange(
							    (unsigned short*) (gm_EntitySlotTable +
							                       (unsigned int) gm_LocalPlayerSlot *
							                           0x21c),
							    0, f, 0, 100.0f, &n);
							req.f58 = n;
						}
					}
					id = cm_SendCopyEntityData(&req);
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
