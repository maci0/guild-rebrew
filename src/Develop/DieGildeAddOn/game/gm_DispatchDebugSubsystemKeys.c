#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char str_Update_He_on[13];
extern char str_Update_He_off[14];
extern char str_main_update_sim_on[19];
extern char str_main_update_sim_off[20];
extern char str_main_update_ai_on[18];
extern char str_main_update_ai_off[19];
extern char str_main_update_d2_on[18];
extern char str_main_update_d2_off[19];
extern char str_update_character_on[20];
extern char str_update_character_off[21];
extern char str_update_script_on[17];
extern char str_update_script_off[18];
extern char str_update_d3_on[13];
extern char str_update_d3_off[14];
extern char str_update_panel_on[16];
extern char str_update_panel_off[17];
void d2_ShowStatusBanner(char *);
int d2_RunTradeRouteEditor(char *);
unsigned short * gm_QueryEntities(int, int, ...);
void cm_RequestSysMessage(char, char *);

extern int * d2_SelectedItem;
extern int he_ActionsTickEnabled;
extern int gm_PopulationTickEnabled;
extern int ai_TickEnabled;
extern int ch_UpdateCharactersEnabled;
extern int main_RenderSceneLayerFlag;
extern int main_RenderHudLayerFlag;
/* ADDRESS: GOLDTL 0x00535bd0 */
void gm_DispatchDebugSubsystemKeys(void)
{
    char *object_entry;
    int i;
    char dialog_buf[124];

    switch (*(unsigned char *) &io_LastKeyScancode) {
    case 37:
        object_entry = *(void **) &d2_SelectedItem;
        if (object_entry)
            d2_BroadcastCutscene0xa2(object_entry);
        break;
    case 35:
        if (he_ActionsTickEnabled = (he_ActionsTickEnabled == 0)) {
            d2_ShowStatusBanner(str_Update_He_on);
        } else
            d2_ShowStatusBanner(str_Update_He_off);
        break;
    case 19:
        object_entry = *(void **) &d2_SelectedItem;
        if (object_entry)
            d2_RunTradeRouteEditor(object_entry);
        else
            d2_RunTradeRouteEditor((char *)gm_QueryEntities(0, 2, 7, 4, 0x1d));
        break;
    case 23:
        if (gm_PopulationTickEnabled = (gm_PopulationTickEnabled == 0)) {
            d2_ShowStatusBanner(str_main_update_sim_on);
        } else
            d2_ShowStatusBanner(str_main_update_sim_off);
        break;
    case 30:
        if (ai_TickEnabled = (ai_TickEnabled == 0)) {
            d2_ShowStatusBanner(str_main_update_ai_on);
        } else
            d2_ShowStatusBanner(str_main_update_ai_off);
        break;
    case 32:
        if (*(int *)0x6a343c = (*(int *)0x6a343c == 0)) {
            d2_ShowStatusBanner(str_main_update_d2_on);
        } else
            d2_ShowStatusBanner(str_main_update_d2_off);
        break;
    case 46:
        if (ch_UpdateCharactersEnabled = (ch_UpdateCharactersEnabled == 0)) {
            d2_ShowStatusBanner(str_update_character_on);
        } else
            d2_ShowStatusBanner(str_update_character_off);
        break;
    case 20:
        gm_ApplyEntityHealthDelta(gm_LocalPlayerSlot, -1000);
        break;
    case 21:
        if (gm_ClientModeFlags & 4) {
            for (i = 0; i < 31; i++)
                ((int *)dialog_buf)[i] = 0;
            *(int *)dialog_buf = -1;
            cm_RequestSysMessage(0x11, dialog_buf);
        }
        break;
    case 18:
        if (*(int *)0x6a2c10 = (*(int *)0x6a2c10 == 0)) {
            d2_ShowStatusBanner(str_update_script_on);
        } else
            d2_ShowStatusBanner(str_update_script_off);
        break;
    case 4:
        if (main_RenderSceneLayerFlag = (main_RenderSceneLayerFlag == 0)) {
            d2_ShowStatusBanner(str_update_d3_on);
        } else
            d2_ShowStatusBanner(str_update_d3_off);
        break;
    case 25:
        if (main_RenderHudLayerFlag = (main_RenderHudLayerFlag == 0)) {
            d2_ShowStatusBanner(str_update_panel_on);
        } else
            d2_ShowStatusBanner(str_update_panel_off);
        break;
    default:
        break;
    }
}
