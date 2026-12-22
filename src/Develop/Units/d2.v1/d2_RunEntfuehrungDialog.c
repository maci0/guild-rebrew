#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d3/d3_object.h"
extern int g_14abaac;
/* Kidnapping message handler: validates the request against the current
 * location slot, builds and posts the stealing-guild packet, and pumps the
 * message queue until the dialog reports no further action. */
#include "Develop/DieGildeAddOn/game/entity_record.h"
typedef struct F8 {
	int mask;
	int b;
} F8;
/* SIZE 0x8 */

int d2_CheckActionBlocker(char* entity, int required_value);
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int filter_argument);
int d2_LoadForm(int a1, int a2, char* text);
void d2_CenterDialogWindows(int form_index);
void d2_SetOverlayAnimation(int unused_arg, int resource_id);
void d2_SetForm(int form_index, int window_index);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int a1, int a2, int a3);
int main_RunFrameLoop(void* handler_fn, int flags);
void d2_DestroyForm(int dialogIndex);
void io_FormatTextBuffer(char* buf, int id, ...);
int d2_ShowModalMessageBox(void* text, int flags);
void cm_SendCopyEntityData(char* msg);
void gm_TryRecordCrime(int idx, int id, int actorId, int targetId, int locationId);
void sv_ClearObjectSelection(void);
#include "Develop/DieGildeAddOn/game/game_data.h"
/* ADDRESS: GOLDTL 0x005ae6a0 */
/* ADDRESS: GOLDDETL 0x005930a0 */
/* ADDRESS: GOLDDE 0x005a5120 */
/* ADDRESS: GOLD 0x005a5270 */
int d2_RunEntfuehrungDialog(void* target_entity)
{
	char msg[0xf8];
	char text[2048];
	F8 f;
	BUILDING_RECORD* p;
	int found;
	int dialogId;
	int text_index;
	int cancel_button_id;
	int confirm_button_id;
	int k;
	int i;
	int res;

	res = 0;
	if (target_entity == 0) {
		return 0;
	}
	if (d2_CheckActionBlocker((char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[*&gm_LocalPlayerSlot], 3) != 0 &&
		(*(int*) ((char*) target_entity + 0x16c) == 0 ||
		 *(unsigned short*) (*(int*) ((char*) target_entity + 0x16c) + 0x27) != *(unsigned short*) target_entity)) {
		if (*(unsigned char*) ((char*) target_entity + 0x1b1) != 0) {
			io_FormatTextBuffer(text, 0x19ba, *(unsigned short*) target_entity);
			d2_ShowModalMessageBox(text, 0);
			return 0;
		}
		if (*(void**) ((char*) target_entity + 0x170) == 0) {
			f.mask = 0x4080a0;
			f.b = 0;
			if (((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
					 ai_FindEntityInFavorRange)(target_entity, 0, f, 0, 100.0f, &found) == 0) {
				return 0;
			}
			p = gm_StartFilteredEntitySearch(1, 1, found);
		}
		else {
			p = *(void**) ((char*) target_entity + 0x170);
		}
		dialogId = d2_LoadForm(0, 0, "locations\\diebesgilde\\diebesgilde_entfuehrung");
		d2_CenterDialogWindows(dialogId);
		d2_SetOverlayAnimation(0, 0);
		d2_SetForm(dialogId, 1);
		text_index =
			io_AppendText((char*) (0x19b9), *(unsigned short*) target_entity, 3, *(unsigned short*) target_entity);
		confirm_button_id = d2_GetWindowListItem(dialogId, 1, text_index);
		cancel_button_id = d2_GetWindowListItem(dialogId, 1, text_index + 1);
		*&d2_DialogButtonAction = -1;
		do {
			if (io_RightButtonReleased != 0) {
				d2_DialogCloseRequested = 1;
			}
			if (*&d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == confirm_button_id) {
					k = 0;
					for (i = 0; i < 0x3e; i++) {
						((int*) msg)[i] = 0;
					}
					((HE_MESSAGE_HEADER*) msg)->f_4.u8 = 0x3c;
					((HE_MESSAGE_HEADER*) msg)->f_36.u8 = 1;
					((HE_MESSAGE_HEADER*) msg)->f_8.s32 =
						((ENTITY_RECORD*) ((char*) &gm_EntityIdField - 4))[*&gm_LocalPlayerSlot].entity_id;
					*(int*) (msg + 0x58) = *(int*) ((char*) target_entity + 4);
					*(int*) (msg + 0x5c) = p->entity_id.s32;
					*(int*) (msg + 0x60) = *(int*) (*(int*) &d2_VisitedBuilding + 1);
					for (i = 0; i < 8; i++) {
						*(int*) (msg + 0x38 + i * 4) = -1;
					}
					for (i = 0; i < 768; i++) {
						if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].unk_17c[0x0c] != 0) {
							*(int*) (msg + 0x38 + k * 4) = ((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_id;
							k++;
						}
					}
					if (k == 0) {
						d2_ShowModalMessageBox((void*) g_14abaac, 0);
						*&d2_DialogButtonAction = -1;
					}
					else {
						cm_SendCopyEntityData(msg);
						cm_RequestModifyHealth(
							((ENTITY_RECORD*) ((char*) &gm_EntityIdField - 4))[*&gm_LocalPlayerSlot].entity_id,
							-3
						);
						gm_TryRecordCrime(
							0x1a,
							1,
							((ENTITY_RECORD*) ((char*) &gm_EntityIdField - 4))[*&gm_LocalPlayerSlot].entity_id,
							*(int*) ((char*) target_entity + 4),
							-1
						);
						d3snd_PlayWorkerOrderVoice();
						sv_ClearObjectSelection();
						res = 1;
						d2_DialogCloseRequested = 3;
					}
				}
				else if (d2_CurrentElementId == cancel_button_id) {
					d2_DialogCloseRequested = 1;
				}
			}
		} while (main_RunFrameLoop((void*) d2_RunEntfuehrungDialog, 0x677c7) != 0);
		d2_DestroyForm(dialogId);
		return res;
	}
	return 0;
}
