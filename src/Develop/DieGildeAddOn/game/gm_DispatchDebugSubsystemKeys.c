/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern int main_D2TickEnabled;
extern int main_ScriptTickEnabled;
/* clang-format on */
void d2_ShowStatusBanner(char*);
void d2_RunTradeRouteEditor(char*);
unsigned short* gm_QueryEntities(int, int, ...);
void cm_RequestSysMessage(char, char*);

extern int* d2_SelectedItem;
/* ADDRESS: GOLDTL 0x00535bd0 */
void gm_DispatchDebugSubsystemKeys(void)
{
	char* object_entry;
	int i;
	char dialog_buf[124];

	switch (*(unsigned char*) &io_LastKeyScancode) {
	case 37:
		object_entry = *(void**) &d2_SelectedItem;
		if (object_entry) {
			d2_BroadcastCutscene0xa2(object_entry);
		}
		break;
	case 35:
		if (he_ActionsTickEnabled = (he_ActionsTickEnabled == 0)) {
			d2_ShowStatusBanner("Update He on");
		}
		else {
			d2_ShowStatusBanner("Update He off");
		}
		break;
	case 19:
		object_entry = *(void**) &d2_SelectedItem;
		if (object_entry) {
			d2_RunTradeRouteEditor(object_entry);
		}
		else {
			d2_RunTradeRouteEditor((char*) gm_QueryEntities(0, 2, 7, 4, 0x1d));
		}
		break;
	case 23:
		if (gm_PopulationTickEnabled = (gm_PopulationTickEnabled == 0)) {
			d2_ShowStatusBanner("main_update_sim on");
		}
		else {
			d2_ShowStatusBanner("main_update_sim off");
		}
		break;
	case 30:
		if (ai_TickEnabled = (ai_TickEnabled == 0)) {
			d2_ShowStatusBanner("main_update_ai on");
		}
		else {
			d2_ShowStatusBanner("main_update_ai off");
		}
		break;
	case 32:
		if (main_D2TickEnabled = (main_D2TickEnabled == 0)) {
			d2_ShowStatusBanner("main_update_d2 on");
		}
		else {
			d2_ShowStatusBanner("main_update_d2 off");
		}
		break;
	case 46:
		if (ch_UpdateCharactersEnabled = (ch_UpdateCharactersEnabled == 0)) {
			d2_ShowStatusBanner("update_character on");
		}
		else {
			d2_ShowStatusBanner("update_character off");
		}
		break;
	case 20:
		gm_ApplyEntityHealthDelta(gm_LocalPlayerSlot, -1000);
		break;
	case 21:
		if (gm_ClientModeFlags & 4) {
			for (i = 0; i < 31; i++) {
				((int*) dialog_buf)[i] = 0;
			}
			*(int*) dialog_buf = -1;
			cm_RequestSysMessage(0x11, dialog_buf);
		}
		break;
	case 18:
		if (main_ScriptTickEnabled = (main_ScriptTickEnabled == 0)) {
			d2_ShowStatusBanner("update_script on");
		}
		else {
			d2_ShowStatusBanner("update_script off");
		}
		break;
	case 4:
		if (main_RenderSceneLayerFlag = (main_RenderSceneLayerFlag == 0)) {
			d2_ShowStatusBanner("update_d3 on");
		}
		else {
			d2_ShowStatusBanner("update_d3 off");
		}
		break;
	case 25:
		if (main_RenderHudLayerFlag = (main_RenderHudLayerFlag == 0)) {
			d2_ShowStatusBanner("update_panel on");
		}
		else {
			d2_ShowStatusBanner("update_panel off");
		}
		break;
	default:
		break;
	}
}
