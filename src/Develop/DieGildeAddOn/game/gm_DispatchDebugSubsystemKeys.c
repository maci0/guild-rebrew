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
void __cdecl d2_ShowStatusBanner(char *);
void __cdecl d2_BroadcastCutscene0xa2(char *);
int __cdecl d2_RunTradeRouteEditor(char *);
unsigned short * __cdecl gm_QueryEntities(int, int, ...);
float __cdecl gm_ApplyEntityHealthDelta(unsigned short, int);
void __cdecl cm_RequestSysMessage(char, char *);

extern int * d2_SelectedItem;
extern unsigned char gm_ClientModeFlags;
extern unsigned short gm_LocalPlayerSlot;
extern char io_LastKeyScancode;
/* ADDRESS: GOLDTL 0x00535bd0 */
void __cdecl gm_DispatchDebugSubsystemKeys(void)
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
        if (*(int *)0x6a3438 = (*(int *)0x6a3438 == 0)) {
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
        if (*(int *)0x6a3434 = (*(int *)0x6a3434 == 0)) {
            d2_ShowStatusBanner(str_main_update_sim_on);
        } else
            d2_ShowStatusBanner(str_main_update_sim_off);
        break;
    case 30:
        if (*(int *)0x6a3430 = (*(int *)0x6a3430 == 0)) {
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
        if (*(int *)0x6a2c04 = (*(int *)0x6a2c04 == 0)) {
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
        if (*(int *)0x6a2c08 = (*(int *)0x6a2c08 == 0)) {
            d2_ShowStatusBanner(str_update_d3_on);
        } else
            d2_ShowStatusBanner(str_update_d3_off);
        break;
    case 25:
        if (*(int *)0x6a2c0c = (*(int *)0x6a2c0c == 0)) {
            d2_ShowStatusBanner(str_update_panel_on);
        } else
            d2_ShowStatusBanner(str_update_panel_off);
        break;
    default:
        break;
    }
}
