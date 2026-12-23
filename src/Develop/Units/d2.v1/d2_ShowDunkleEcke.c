#include "Develop/Units/d2.v1/d2_gui.h"

#include <string.h>

extern char* d2_CurrentWindow;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
extern unsigned char g_slot_table[];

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

int d2_LoadForm(int a, int b, char* name);
void d2_CenterDialogWindows(int handle);
void d2_SetForm(int handle, int page);
void d2_InitWindowBounds(int a);
void d2_SetOverlayAnimation(int a, int b);
int gm_GetStraftatEvidenceOffer(int id, short* referenceId, int* a2, short* outEntityId, int* outCode);
void d2_ClearWindowChildren(int a, int b);
int io_AppendText(char*, ...);
int d2_BuildPersonStatusDesc(struct sel* s);
void d2_DrawPersonCard(int x, int y, int a, int b, struct sel* s, int c);
void io_FormatTextBuffer(char* buf, int id, ...);
void d2_ShowWrappedText(char* buf, int x, int y, int a, int b);
void d2_ShowModalMessageBox(char* text, int value);
int gm_CheckEntityStock(char* record, unsigned int value, char flag);
void cm_SendLogAction(char* text);
void cm_SendTraceEnd(char* text);
void cm_RequestElectionOrTrade(void* msg);
void cm_RequestLinkEvidence(int a, unsigned int b);
void cm_RequestTransferCurrencyNoKill(
	unsigned int destination_entity_id,
	unsigned int source_entity_id,
	int slot_kind,
	unsigned int amount
);
int main_RunFrameLoop(void* handler_fn, int flags);
void d2_DestroyForm(int handle);

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
#define gm_EntitySlotTable ((char*) g_slot_table)
#define EVIDENCE_FORM "locations\\Wirtshaus\\DUNKLEECKE"
#define EVIDENCE_WINDOW_WIDTH (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->width)
#define EVIDENCE_LOG "buy dunkle ecke"
#define EVIDENCE_GONE_MESSAGE "$Z$NDiese Information steht nicht mehr zum verkauf!"
#define EVIDENCE_CALLBACK ((void*) d2_RunDunkleEckeOwnerDialog)
#define EVIDENCE_BOUNDS d2_InitWindowBounds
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
/* ADDRESS: GOLDDETL 0x005877f0 */
/* ADDRESS: GOLDDE 0x005996b0 */
void d2_ShowDunkleEcke(char* building, char* a1)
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
	int height;
	int x;
	int j;
	int i;
	int found;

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
			if (gm_GetStraftatEvidenceOffer(
					*(int*) (a1 + 0x1c + j * 4),
					(char*) &g_slot_table[(*(unsigned short*) (building + 0x27)) * 0x21c],
					&out1,
					out2,
					&idx[j]
				)) {
				found = *(int*) (a1 + 0x1c + j * 4);
				if (seen[j] != found) {
					changed = 1;
				}
				sel[j].who = (char*) &g_slot_table[(out2[0] & 0xffff) * 0x21c];
				seen[j] = found;
				vals[j] = out1;
			}
			else if (seen[j] != -1) {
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
			x = EVIDENCE_WINDOW_WIDTH;
			height = x / 2 - *(short*) (d2_FileObjTable + 0x1ebd8) - 0x28;
			for (line = 0x46, j = 0; line < 0x181; line += 0x69, j++) {
				sel[j].x14 = line - 0x1e;
				sel[j].x10 = height;
				sel[j].used = (sel[j].who != 0);
				d2_BuildPersonStatusDesc(&sel[j]);
				d2_DrawPersonCard(sel[j].x10, sel[j].x14, d2_CurrentWindowId, 0x54, &sel[j], 1);
				if (seen[j] == -1) {
					io_FormatTextBuffer(buf, 0x18a6);
				}
				else {
					io_FormatTextBuffer(buf, 0x18a5, idx[j] * 5 + 0x13fd, vals[j]);
				}
				d2_ShowWrappedText(buf, x / 2, line, 0xf0, 0x54);
			}
			changed = 0;
		}
		if (d2_DialogButtonAction != -1) {
			j = -1;
			for (i = 0; i < 3; i++) {
				if (d2_CurrentElementId == *(int*) sel[i].pad4) {
					j = i;
					break;
				}
			}
			if (j != -1) {
				for (i = 0; i < 3; i++) {
					if (*(int*) (a1 + 0x1c + i * 4) == seen[j]) {
						if (gm_CheckEntityStock(
								(char*) &g_slot_table[gm_LocalPlayerSlot * 0x21c],
								vals[j],
								gm_ActiveTownIndex
							)) {
							out2[1] = 0x62757920;
							out2[3] = *(unsigned int*) (building + 1);
							out2[4] = seen[j];
							out2[5] = vals[j];
							out2[2] = *(unsigned int*) &gm_EntityIdField[gm_LocalPlayerSlot * 0x21c];
							cm_SendLogAction(EVIDENCE_LOG);
							cm_RequestElectionOrTrade(&out2[1]);
							cm_RequestLinkEvidence(
								seen[j],
								*(unsigned int*) &gm_EntityIdField[gm_LocalPlayerSlot * 0x21c]
							);
							cm_RequestTransferCurrencyNoKill(
								*(unsigned int*) &gm_EntityIdField[(*(unsigned short*) (building + 0x27)) * 0x21c],
								*(unsigned int*) &gm_EntityIdField[gm_LocalPlayerSlot * 0x21c],
								0,
								vals[j]
							);
							cm_SendTraceEnd(EVIDENCE_LOG);
						}
						break;
					}
				}
				if (j == 3) {
					d2_ShowModalMessageBox(EVIDENCE_GONE_MESSAGE, 0);
				}
			}
		}
		else if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
	} while (main_RunFrameLoop(EVIDENCE_CALLBACK, 0x677c7) != 0);
	d2_DestroyForm(handle);
}
