#include <string.h>
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
extern pos14_7f4c00 gm_GameTime;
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

#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x56f9c0: addresses read from its body (D18) */
#define ADDR_6A9514 0x6536b8
#define ADDR_6A9508 0x6536ac
#elif defined(REBREW_GOLD)
#define ADDR_6A9514 0x62a3f8
#define ADDR_6A9508 0x62a3ec
#else
#define ADDR_6A9514 0x6a9514
#define ADDR_6A9508 0x6a9508
#endif
#if defined(REBREW_GOLD)
#define FORGE_PICKER_TEXT 0x144a1f4
#define FORGE_CONTROL_TEXT 0x144a200
#define FORGE_STEP_A 0x144a204
#define FORGE_STEP_B 0x144a208
#define FORGE_STEP_C 0x144a20c
#define FORGE_CALLBACK 0x5816c0
#else
#define FORGE_PICKER_TEXT 0x14b5354
#define FORGE_CONTROL_TEXT 0x14b5360
#define FORGE_STEP_A 0x14b5364
#define FORGE_STEP_B 0x14b5368
#define FORGE_STEP_C 0x14b536c
#define FORGE_CALLBACK 0x589d00
#endif

/* ADDRESS: GOLDTL 0x00589d00 */
/* ADDRESS: GOLDDE 0x0056f9c0 */
void __cdecl d2_RunBeweiseFaelschenDialog(int building)
{
	char* selectedEntity;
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
	selectedEntity = d2_OpenTargetPicker(&q, *(int*) FORGE_PICKER_TEXT, 0, 0);
	if (selectedEntity == 0)
		return;
	total += gm_CalcPersonWealth(*(unsigned short*) selectedEntity);
	n = amt_GetRoleLevel(*(unsigned char*) (selectedEntity + 0x166)) / 3 + 2;
	amt[0] = (float) n;
	amt[1] = (1.5f * (float) n);
	amt[2] = ((float) n + (float) n);
	ids[0] = (0.01f * (float) total);
	ids[1] = (0.015f * (float) total);
	ids[2] = ((float) total * 0.02f);
	dlg = d2_LoadForm(0, 0, (char*) ADDR_6A9514);
	d2_SetOverlayAnimation(0, 0);
	d2_CenterDialogWindows(dlg);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetForm(dlg, 2);
	elem = d2_EqualizeWindowButtonWidths(0, 3, *(int*) FORGE_CONTROL_TEXT, d2_CurrentWindowId);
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
	d2_SetValueGaugeStepLabels(elem, 3, *(int*) FORGE_STEP_A, *(int*) FORGE_STEP_B,
	             *(int*) FORGE_STEP_C);
	d2_SetForm(dlg, 3);
	btn = io_AppendText((char*) (0x4014));
	no = d2_GetWindowListItem(dlg, 3, btn);
	yes = d2_GetWindowListItem(dlg, 3, btn + 1);
	d2_DialogButtonAction = -1;
	do {
		sel = d2_GetControlValue(elem);
		d2_SetForm(dlg, 1);
		io_AppendText(str_dollar_C);
		io_AppendText((char*) (0x400e), 0x400c, *(unsigned short*) selectedEntity);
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
					             (unsigned int) *(unsigned short*) (building + 0x27) *
					                 0x21c);
					id = *(int*) (building + 1);
					req.when = gm_GameTime;
					req.target = id;
					req.f5c = id;
					req.f60 = *(int*) (selectedEntity + 4);
					if (*(int*) (selectedEntity + 0x170) != 0) {
						req.f58 = *(int*) (*(int*) (selectedEntity + 0x170) + 1);
					} else if (*(int*) (selectedEntity + 0x16c) != 0) {
						req.f58 = *(int*) (*(int*) (selectedEntity + 0x16c) + 1);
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
					id = cm_SendCopyEntityData(&req);
					if (id != -1) {
						do {
							if (cm_GetCommandStatus(id) != 0)
								break;
							main_RunFrameLoop(0, 0x20007);
						} while (1);
					}
					d3snd_PlaySoundEffect(-7, 0, (char*) ADDR_6A9508, 0);
					d2_DialogCloseRequested = 1;
				}
			} else if (pick == yes) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop((void*) FORGE_CALLBACK, 0x677c7) != 0);
	d2_DestroyForm(dlg);
	d3_EndCameraAndUiMode();
}
