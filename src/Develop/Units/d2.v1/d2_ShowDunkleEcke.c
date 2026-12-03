#include <string.h>

extern int d2_CurrentWindowId;
extern char* d2_FileObjTable;
extern char* d2_CurrentWindow;
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d2_DialogButtonAction;
extern unsigned char gm_ActiveTownIndex;

/* Slot row passed to d2_BuildPersonStatusDesc/d2_DrawPersonCard. */
struct sel {
	char* who;
	char pad4[0x0c];
	int x10;
	int x14;
	char pad18[0x18];
	int used;
	char pad34[4];
};
/* SIZE 0x38 */

int __cdecl d2_LoadForm(int a, int b, char* name);
void __cdecl d2_CenterDialogWindows(int handle);
void __cdecl d2_SetForm(int handle, int page);
void __cdecl d2_InitWindowBounds(int a);
void __cdecl d2_SetOverlayAnimation(int a, int b);
int __cdecl gm_GetStraftatEvidenceOffer(int id, char* record, int* out1, int* out2, int* idx);
void __cdecl d2_ClearWindowChildren(int a, int b);
int __cdecl io_AppendText(char*, ...);
int __cdecl d2_BuildPersonStatusDesc(struct sel* s);
void __cdecl d2_DrawPersonCard(int x, int y, int a, int b, struct sel* s, int c);
void __cdecl io_FormatTextBuffer(char* buf, int id, ...);
void __cdecl d2_ShowWrappedText(char* buf, int x, int y, int a, int b);
void __cdecl d2_ShowModalMessageBox(char* text, int value);
int __cdecl gm_CheckEntityStock(char* record, unsigned int value, char flag);
void __cdecl cm_SendLogAction(char* text);
void __cdecl cm_SendTraceEnd(char* text);
void __cdecl cm_RequestElectionOrTrade(void* msg);
void __cdecl cm_RequestLinkEvidence(int a, unsigned int b);
void __cdecl cm_RequestTransferCurrencyNoKill(unsigned int a, unsigned int b, int c, unsigned int d);
int __cdecl main_RunFrameLoop(void* fn, int id);
void __cdecl d2_DestroyForm(int handle);
void __cdecl d2_RunDunkleEckeOwnerDialog(char* a, char* b, char* c);

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
void __cdecl d2_UpdateWindowSpriteBounds(int);
#define gm_EntitySlotTable ((char*) 0x770b80)
#define gm_EntityIdField ((char*) 0x770b84)
#define d2_FileObjTable (*(char**) 0x6ed918)
#define d2_CurrentWindow (*(char**) 0x6ed980)
#define EVIDENCE_FORM ((char*) 0x62b81c)
#define EVIDENCE_WINDOW_WIDTH (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->width)
#define EVIDENCE_LOG ((char*) 0x600f00)
#define EVIDENCE_GONE_MESSAGE ((char*) 0x62b83c)
#define EVIDENCE_CALLBACK ((void*) 0x5993a0)
#define EVIDENCE_BOUNDS d2_UpdateWindowSpriteBounds
#else
#define EVIDENCE_FORM "locations\\Wirtshaus\\DUNKLEECKE"
#define EVIDENCE_WINDOW_WIDTH (*(int*) (d2_CurrentWindow + 0xc))
#define EVIDENCE_LOG "buy dunkle ecke"
#define EVIDENCE_GONE_MESSAGE "$Z$NDiese Information steht nicht mehr zum verkauf!"
#define EVIDENCE_CALLBACK d2_RunDunkleEckeOwnerDialog
#define EVIDENCE_BOUNDS d2_InitWindowBounds
#endif
/* ADDRESS: GOLD 0x00599790 */
/* ADDRESS: GOLDTL 0x005a2970 */
/* ADDRESS: GOLDDE 0x005877f0 */
void __cdecl d2_ShowDunkleEcke(char* building, char* a1)
{
	struct sel sel[3];
	unsigned int out2[6];
	char buf[512];
	int seen[3];
	int vals[3];
	int idx[3];
	int out1;
	int handle;
	int changed;
	int line;
	int x;
	int height;
	int j;
	int i;
	int found;
	int* q;
	char* p;

	vals[0] = 0;
	vals[1] = 0;
	vals[2] = 0;
	seen[0] = -1;
	seen[1] = -1;
	seen[2] = -1;
	memset(sel, 0, sizeof(sel));
	handle = d2_LoadForm(0, 0, EVIDENCE_FORM);
	d2_CenterDialogWindows(handle);
	d2_SetForm(handle, 0);
	EVIDENCE_BOUNDS(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	memset(sel, 0, sizeof(sel));
	changed = 1;
	do {
		for (j = 0; j < 3; j++) {
			q = (int*) (a1 + 0x1c + j * 4);
			if (gm_GetStraftatEvidenceOffer(*q, ((*(unsigned short*) (building + 0x27)) * 0x21c + gm_EntitySlotTable),
				&out1, out2, &idx[j])) {
				if (seen[j] != *q)
					changed = 1;
				seen[j] = *q;
				vals[j] = out1;
				sel[j].who = ((out2[0] & 0xffff) * 0x21c + gm_EntitySlotTable);
			} else if (seen[j] != -1) {
				changed = 1;
				sel[j].who = 0;
				seen[j] = -1;
				vals[j] = 0;
			}
		}
		if (changed) {
			d2_SetForm(handle, 1);
			d2_ClearWindowChildren(d2_CurrentWindowId, 1);
			io_AppendText((char*) (0x18a3));
			line = 0x46;
			x = EVIDENCE_WINDOW_WIDTH / 2;
			height = *(short*) (d2_FileObjTable + 0x1ebd8);
			for (j = 0; j < 3; j++) {
				sel[j].x14 = line - 0x1e;
				sel[j].x10 = (x - height) - 0x28;
				sel[j].used = (sel[j].who != 0);
				d2_BuildPersonStatusDesc(&sel[j]);
				d2_DrawPersonCard(sel[j].x10, sel[j].x14, d2_CurrentWindowId, 0x54, &sel[j], 1);
				if (seen[j] != -1)
					io_FormatTextBuffer(buf, 0x18a5, idx[j] * 5 + 0x13fd, vals[j]);
				else
					io_FormatTextBuffer(buf, 0x18a6);
				d2_ShowWrappedText(buf, x, line, 0xf0, 0x54);
				line += 0x69;
			}
			changed = 0;
		}
		if (d2_DialogButtonAction != -1) {
			for (j = 0; j < 3; j++) {
				if (d2_CurrentElementId == *(int*) sel[j].pad4)
					break;
			}
			if (3 > j) {
				for (i = 0; i < 3; i++) {
					if (*(int*) (a1 + 0x1c + i * 4) == seen[j]) {
						if (gm_CheckEntityStock((gm_LocalPlayerSlot * 0x21c + gm_EntitySlotTable),
							vals[j], gm_ActiveTownIndex)) {
							out2[1] = 0x62757920;
							out2[2] = *(unsigned int*) (gm_LocalPlayerSlot * 0x21c + gm_EntityIdField);
							out2[3] = *(unsigned int*) (building + 1);
							out2[4] = seen[j];
							out2[5] = vals[j];
							cm_SendLogAction(EVIDENCE_LOG);
							cm_RequestElectionOrTrade(&out2[1]);
							cm_RequestLinkEvidence(seen[j],
								*(unsigned int*) (gm_LocalPlayerSlot * 0x21c + gm_EntityIdField));
							cm_RequestTransferCurrencyNoKill(
								*(unsigned int*) ((*(unsigned short*) (building + 0x27)) * 0x21c + gm_EntityIdField),
								*(unsigned int*) (gm_LocalPlayerSlot * 0x21c + gm_EntityIdField), 0, vals[j]);
							cm_SendTraceEnd(EVIDENCE_LOG);
						}
						break;
					}
				}
				if (j == 3)
					d2_ShowModalMessageBox(EVIDENCE_GONE_MESSAGE, 0);
			}
		} else if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(EVIDENCE_CALLBACK, 0x677c7) != 0);
	d2_DestroyForm(handle);
}
