#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#if defined(REBREW_GOLDDETL)
#define BRIBERY_VA(tl, de) (de)
#else
#define BRIBERY_VA(tl, de) (tl)
#endif
#if defined(REBREW_GOLD)
#define BRIBERY_ENTITY_BEGIN ((int) gm_EntitySlotTable + 0x4)
#define BRIBERY_ENTITY_END ((int) &gm_EntitySlotTable + 0x65404)
#else
#define BRIBERY_ENTITY_BEGIN BRIBERY_VA(((int) gm_EntitySlotTable + 0x4), ((int) gm_EntitySlotTable + 0x4))
#define BRIBERY_ENTITY_END BRIBERY_VA(((int) &gm_EntitySlotTable + 0x65404), ((int) &gm_EntitySlotTable + 0x65404))
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/d3/d3_object.h"
#if defined(REBREW_GOLD)
extern int g_144094c;
#else
extern int g_14abaac;
#endif
int he_HasNoActiveAction0x62(char* obj);
OBJECT_INSTANCE* gm_QueryEntities(int container_id, int arg_count, ...);
#include "Develop/DieGildeAddOn/game/entity_record.h"
OBJECT_INSTANCE* gm_NextEntityQueryMatch(void);
HE_ACTION_RECORD* he_StartHandlungSearch(int a, int b, int c, int d, int e);
HE_ACTION_RECORD* he_fn_Handlung(void);
void io_FormatTextBuffer(char* buf, int id, ...);
void d2_ShowModalMessageBox(char* buf, int flag);
int d2_LoadForm(int a, int b, char* name);
void d2_CenterDialogWindows(int dlg);
void d2_SetOverlayAnimation(int a, int b);
void d2_SetForm(int dlg, int flag);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int dlg, int a, int b);
void cm_SendCopyEntityData(int packet);
int main_RunFrameLoop(int handler_fn, int flags);
void d2_DestroyForm(int dlg);
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* ADDRESS: GOLDTL 0x0059d6b0 */
/* ADDRESS: GOLDDETL 0x00582950 */
/* ADDRESS: GOLDDE 0x00594810 */
/* ADDRESS: GOLD 0x005948f0 */
void d2_ShowBriberyDialog(unsigned int id, char* obj)
{
	char msg[0x400];
	char msg2[0x100];
	char* list[16];
	char packet[0xf8];
	unsigned char* profile;
	int count;
	int extra;
	int entity;
	int other;
	int index;
	ENTITY_SLOT* choice;
	int option;
	int i;
	extra = 0;
	if (obj == 0) {
		return;
	}
	if (*(unsigned short*) (obj + 0x27) == 0xffff) {
		return;
	}
	if (he_HasNoActiveAction0x62(obj) == 0) {
		io_FormatTextBuffer(msg, 0x1a92, *(unsigned short*) (obj + 0x27), obj);
		d2_ShowModalMessageBox(msg, 0);
		return;
	}
	count = 0;
	profile = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[*(unsigned char*) obj];
	entity = (int) d2_VisitedBuilding;
	if (d2_VisitedBuilding != 0 || (entity = (int) d2_InteriorBuilding) != 0) {
		other = (int) gm_QueryEntities(*(int*) (entity + 0x5d), 1, 0, 0xca);
		while (other != 0) {
			if (*(int*) (other + 0x2a) != *(int*) (obj + 1)) {
				list[count] = (char*) other;
				count++;
			}
			other = (int) gm_NextEntityQueryMatch();
		}
	}
	other = (int) he_StartHandlungSearch(2, 2, gm_LocalPlayerSlot, 0, 0x40);
	while (other != 0) {
		for (index = 0; index < count; index++) {
			if (*(int*) (other + 0xac) == *(int*) (list[index] + 0x2a)) {
				break;
			}
		}
		if (index >= count) {
			extra++;
		}
		other = (int) he_fn_Handlung();
	}
	count += extra;
	if (count >= profile[0x247] * 2) {
		io_FormatTextBuffer(msg2, 0x19fa, count, d2_InteriorBuilding);
		d2_ShowModalMessageBox(msg2, 0);
		return;
	}
	choice = (ENTITY_SLOT*) &((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) (obj + 0x27)];
	option = d2_LoadForm(0, 0, "misc\\Bestechung");
	d2_CenterDialogWindows(option);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(option, 1);
	index = io_AppendText((char*) (0x19f7), choice->entity_index.u16, obj);
	other = d2_GetWindowListItem(option, 1, index);
	index = d2_GetWindowListItem(option, 1, index + 1);
	d2_DialogButtonAction = -1;
	do {
		if (io_RightButtonReleased != 0) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == other) {
				for (i = 0; i < 8; i++) {
					((unsigned int*) (packet + 0x38))[i] = 0xffffffff;
				}
				packet[4] = 0x40;
				packet[0x36] = 1;
				((HE_MESSAGE_HEADER*) packet)->f_8.s32 = *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c);
				*(int*) (packet + 0x58) = *(int*) (obj + 1);
				*(int*) (packet + 0x5c) = *(int*) (d2_InteriorBuilding + 1);
				i = 0;
				for (entity = BRIBERY_ENTITY_BEGIN; entity < BRIBERY_ENTITY_END && i < 8; entity += 0x21c) {
					if (*(char*) (entity + 0x184) != 0) {
						((unsigned int*) (packet + 0x38))[i] = *(unsigned int*) entity;
						i++;
					}
				}
				if (i != 0) {
					cm_SendCopyEntityData((int) packet);
					d3snd_PlayWorkerOrderVoice();
					sv_ClearObjectSelection();
				}
				else {
#if defined(REBREW_GOLD)
					d2_ShowModalMessageBox((char*) g_144094c, 0);
#else
					d2_ShowModalMessageBox((char*) g_14abaac, 0);
#endif
				}
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == index) {
				d2_DialogCloseRequested = 1;
			}
		}
	} while (main_RunFrameLoop(((int) d2_ShowBriberyDialog), 0x677c7));
	d2_DestroyForm(option);
}
