#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
extern int g_14abaac;
/* Kidnapping message handler: validates the request against the current
 * location slot, builds and posts the stealing-guild packet, and pumps the
 * message queue until the dialog reports no further action. */
#include "Develop/DieGildeAddOn/game/entity_record.h"
typedef struct F8 {
	int mask;
	int b;
} F8;
// SIZE 0x8

int __cdecl d2_CheckActionBlocker(char* a1, int a2);
int __cdecl ai_FindEntityInFavorRange(char* p, int kind, F8 f, int c, float r, int* out);
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int a1, int a2, int a3);
int __cdecl d2_LoadForm(int a1, int a2, char* text);
void __cdecl d2_CenterDialogWindows(int a1);
void __cdecl d2_SetOverlayAnimation(int a1, int a2);
void __cdecl d2_SetForm(int a1, int a2);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_GetWindowListItem(int a1, int a2, int a3);
int __cdecl main_RunFrameLoop(void* a1, int a2);
void __cdecl d2_DestroyForm(int a1);
void __cdecl io_FormatTextBuffer(char* buf, int id, ...);
int __cdecl d2_ShowModalMessageBox(void* a1, int a2);
void __cdecl cm_SendCopyEntityData(char* msg);
void __cdecl cm_RequestModifyHealth(int a1, int a2);
void __cdecl gm_TryRecordCrime(int a1, int a2, int a3, int a4, int a5);
void __cdecl d3snd_PlayWorkerOrderVoice(void);
void __cdecl sv_ClearObjectSelection(void);
#include "Develop/DieGildeAddOn/game/game_data.h"
/* ADDRESS: GOLDTL 0x005ae6a0 */
/* ADDRESS: GOLDDE 0x005930a0 */
int __cdecl d2_RunEntfuehrungDialog(void* a0)
{
	char msg[0xf8];
	char text[2048];
	F8 f;
	BUILDING_RECORD* p;
	int found;
	int dialogId;
	int v9;
	int v10;
	int k;
	int i;
	int res;

	res = 0;
	if (a0 != 0 &&
	    d2_CheckActionBlocker((char*)&((ENTITY_RECORD*)gm_EntitySlotTable)[*(unsigned short*)&gm_LocalPlayerSlot], 3) != 0 &&
	    (*(int*) ((char*) a0 + 0x16c) == 0 ||
	     *(unsigned short*) (*(int*) ((char*) a0 + 0x16c) + 0x27) != *(unsigned short*) a0)) {
	if (*(unsigned char*) ((char*) a0 + 0x1b1) != 0) {
		io_FormatTextBuffer(text, 0x19ba, *(unsigned short*) a0);
		d2_ShowModalMessageBox(text, 0);
		return 0;
	}
	if (*(void**) ((char*) a0 + 0x170) == 0) {
		f.mask = 0x4080a0;
		f.b = 0;
		if (ai_FindEntityInFavorRange((char*) a0, 0, f, 0, 100.0f, &found) == 0)
			return 0;
		p = gm_StartFilteredEntitySearch(1, 1, found);
	} else {
		p = *(void**) ((char*) a0 + 0x170);
	}
	dialogId = d2_LoadForm(0, 0, "locations\\diebesgilde\\diebesgilde_entfuehrung");
	d2_CenterDialogWindows(dialogId);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dialogId, 1);
	v9 = io_AppendText((char*) (0x19b9), *(unsigned short*) a0, 3, *(unsigned short*) a0);
	v10 = d2_GetWindowListItem(dialogId, 1, v9);
	v9 = d2_GetWindowListItem(dialogId, 1, v9 + 1);
	*(int*) &d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0)
			d2_DialogCloseRequested = 1;
		if (*(int*) &d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == v10) {
				k = 0;
				for (i = 0; i < 0x3e; i++)
					((int*) msg)[i] = 0;
				*(unsigned char*) (msg + 4) = 0x3c;
				*(unsigned char*) (msg + 0x36) = 1;
				*(int*) (msg + 8) = ((ENTITY_RECORD*)((char*)&gm_EntityIdField - 4))[*(unsigned short*)&gm_LocalPlayerSlot].entity_id;
				*(int*) (msg + 0x58) = *(int*) ((char*) a0 + 4);
				*(int*) (msg + 0x5c) = p->entity_id.s32;
				*(int*) (msg + 0x60) = *(int*) (*(int*) &d2_VisitedBuilding + 1);
				for (i = 0; i < 8; i++)
					*(int*) (msg + 0x38 + i * 4) = -1;
				for (i = 0; i < 768; i++) {
					if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].unk_17c[0x0c] != 0) {
						*(int*) (msg + 0x38 + k * 4) = ((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_id;
						k++;
					}
				}
				if (k == 0) {
					d2_ShowModalMessageBox((void*) g_14abaac, 0);
					*(int*) &d2_DialogButtonAction = -1;
				} else {
					cm_SendCopyEntityData(msg);
					cm_RequestModifyHealth(((ENTITY_RECORD*)((char*)&gm_EntityIdField - 4))[*(unsigned short*)&gm_LocalPlayerSlot].entity_id, -3);
					gm_TryRecordCrime(0x1a, 1, ((ENTITY_RECORD*)((char*)&gm_EntityIdField - 4))[*(unsigned short*)&gm_LocalPlayerSlot].entity_id,
						*(int*) ((char*) a0 + 4), -1);
					d3snd_PlayWorkerOrderVoice();
					sv_ClearObjectSelection();
					res = 1;
					d2_DialogCloseRequested = 3;
				}
			} else if (d2_CurrentElementId == v9)
				d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop((void*) d2_RunEntfuehrungDialog, 0x677c7) != 0);
	d2_DestroyForm(dialogId);
	return res;
	}
	return 0;
}
