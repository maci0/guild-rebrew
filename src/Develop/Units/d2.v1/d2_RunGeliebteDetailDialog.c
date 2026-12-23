#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include <string.h>
extern char* d2_CurrentWindow;
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/client_dialog_state.h"

#include "Develop/Units/vfs/txt_text_ids.h"
extern int io_RightButtonReleased;
extern int gm_TargetPersonTypeMask;
extern int gm_TargetPersonFilter;

int d2_LoadForm(int a, int b, const char* name);
void d2_SetForm(int dialog, int slot);
void d2_InitWindowBounds(int screen);
void d2_CenterDialogWindows(int dialog);
void d2_SetOverlayAnimation(int a, int b);
int io_AppendText(char*, ...);
void d2_CreateButtonRow(int screen, int a, int* out, int count, int b, int c);
void d2_BuildPersonStatusDesc(void* desc);
void d2_DrawPersonCard(int x, int y, int screen, int id, void* desc, int flag);
int gm_LookupEntityRecordById(unsigned int id);
int he_StartHandlungSearch(int a, int b, int c);
void d2_SetElementEnabled(int value, int flag);
char* io_FormatTextBuffer(char* buf, int id, ...);
int d2_ShowModalMessageBox(char* text, int flag);
void* d2_OpenTargetPicker(void* desc, int a, int b, int c);
int d2_CheckActionBlocker(void* p, int flag);
int cm_SendSetHE(int mode, int arg);
void gm_ModifyHealth(int handle, int value);
void cm_RequestCopyEntityData(int targetId, int sourceId, int value, int mode);
int cm_GetCommandStatus(int handle);
int main_RunFrameLoop(int handler_fn, int flags);

#if defined(REBREW_GOLD)
#include "Develop/Units/d2.v1/gold_window.h"
#define RESIDENCE_WINDOW_WIDTH (((GOLD_GUI_WINDOW*) d2_CurrentWindow)->width)
#else
#define RESIDENCE_WINDOW_WIDTH (*(int*) (d2_CurrentWindow + 0xc))
#endif

/* ADDRESS: GOLDTL 0x0059fa80 */
/* ADDRESS: GOLDDETL 0x00584900 */
/* ADDRESS: GOLDDE 0x005967c0 */
void d2_RunGeliebteDetailDialog(int local_player_entity, unsigned short* partner_entity, int relationship_action)
{
	unsigned int partner_entity_id;
	unsigned int relationship_action_id;
	unsigned int local_player_slot;
	int pair[2];
	int id_a;
	int id_b;
	int relationship_is_active;
	int dialog;
	int command_handle;
	int active_action;
	unsigned short* displayed_partner;
	unsigned short* picked_target;
	unsigned int flags[20];
	char text[512];
	char buf[64];
	char title[512];
	char cmd[0x40];

	active_action = relationship_action;
	displayed_partner = partner_entity;
	relationship_action_id = *(unsigned int*) (relationship_action + 4);
	partner_entity_id = *(unsigned int*) &partner_entity[2];
	dialog = d2_LoadForm(0, 0, "locations\\wohnsitz\\geliebte2");
	d2_SetForm(dialog, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_CenterDialogWindows(dialog);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dialog, 1);
	io_AppendText("$C$Z$[%1N3$]", *displayed_partner);
	d2_SetForm(dialog, 3);
	d2_CreateButtonRow(d2_CurrentWindowId, 0, pair, 2, (int) txt_TextEntries[6748], (int) txt_TextEntries[6749]);
	id_a = pair[0];
	id_b = pair[1];
	d2_SetForm(dialog, 2);
	*(int*) (cmd + 0x10) = (RESIDENCE_WINDOW_WIDTH - (int) *(short*) (d2_FileObjTable + 0x1ebd8)) / 2;
	*(int*) (cmd + 0x14) = 0x19;
	*(unsigned int*) cmd = (unsigned int) displayed_partner;
	*(unsigned int*) (cmd + 0x30) = 0;
	d2_BuildPersonStatusDesc(cmd);
	d2_DrawPersonCard(*(int*) (cmd + 0x10), *(int*) (cmd + 0x14), d2_CurrentWindowId, 0x54, cmd, 1);
	d2_DialogButtonAction = -1;
	for (;;) {
		relationship_is_active =
			gm_LookupEntityRecordById(partner_entity_id) && he_StartHandlungSearch(1, 1, relationship_action_id);
		if (relationship_is_active && ((HE_ACTION_RECORD*) active_action)->f_bc < gm_GameTime.a) {
			d2_SetElementEnabled(id_b, 1);
		}
		else {
			d2_SetElementEnabled(id_b, 0);
		}
		if (!io_RightButtonReleased && relationship_is_active) {
			if (d2_DialogButtonAction != -1) {
				if (d2_CurrentElementId == id_a) {
					if (!*(char*) ((unsigned int) gm_LocalPlayerSlot * 0x21c + ((int) &gm_GameTime + 0xa9))) {
						io_FormatTextBuffer(text, 0x1a57, *displayed_partner);
					}
					else {
						io_FormatTextBuffer(text, 0x1a58, *displayed_partner);
					}
					if (d2_ShowModalMessageBox(text, 1)) {
						*(pos14_7f4c00*) (active_action + 0x52) = gm_GameTime;

						((HE_ACTION_RECORD*) active_action)->f_bc = gm_GameTime.a;
						command_handle = cm_SendSetHE(1, active_action);
						while (command_handle != -1 && !cm_GetCommandStatus(command_handle)) {
							main_RunFrameLoop(0, 0x20007);
						}
						d2_DialogCloseRequested = 1;
					}
				}
				else if (d2_CurrentElementId == id_b) {
					memset(flags, 0, sizeof(flags));
					flags[1] = 0x20400;
					flags[4] = 6;
					flags[2] = gm_TargetPersonTypeMask;
					flags[3] = gm_TargetPersonFilter;
					io_FormatTextBuffer(cmd, 0x1a53);
					io_FormatTextBuffer(buf, 0x1a54);
					picked_target = d2_OpenTargetPicker(flags, (int) txt_TextEntries[6746], 0, 0);
					if (picked_target != 0) {
						io_FormatTextBuffer(title, 0x1a5b, 2, *displayed_partner, *picked_target);
						if (d2_ShowModalMessageBox(title, 1) &&
							(local_player_slot = gm_LocalPlayerSlot,
							 d2_CheckActionBlocker(
								 (char*) (local_player_slot * 0x21c + ((int) &gm_GameTime + 0xa0)),
								 2
							 ))) {
							((HE_ACTION_RECORD*) active_action)->f_bc = gm_GameTime.a;
							cm_SendSetHE(3, active_action);
							gm_ModifyHealth(*(unsigned int*) (local_player_entity + 4), 0xfffffffe);
							cm_RequestCopyEntityData(
								((ENTITY_SLOT*) picked_target)->entity_id.u32,
								*(unsigned int*) &displayed_partner[2],
								0xffffffdf,
								1
							);
							d2_DialogCloseRequested = 1;
						}
					}
				}
			}
		}
		else {
			d2_DialogCloseRequested = 1;
		}
		if (!main_RunFrameLoop((int) d2_RunGeliebteDetailDialog, 0x677c7)) {
			d2_DestroyForm(dialog);
			return;
		}
	}
}
