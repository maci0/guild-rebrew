#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern char* txt_TextEntries[];
extern int d2_GroundplanDirtyFlag;
#if defined(REBREW_GOLD)
extern char io_LastKeyScancode;
extern char gm_InWorldHud;
#endif
int d2_LoadForm(int, int, char*);
void d2_CenterForm(int, int);
int d2_SetForm(int, int);
void d2_InitWindowBounds(int);
void d2_SetOverlayAnimation(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
void d2_SetSlotVisibility(int, int);
#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_gold_gauge_calls.h"
#else
void d2_SetValueGaugeLabel(int, int);
void d2_SetValueGaugeStepLabels(int slot, int labelCount, ...);
#endif
void d2_CreateButtonRow(int, int, int*, int, ...);
int main_RunFrameLoop(void*, int);
void d2_SetFormVisibility(int, int);
int d2_GetControlValue(int);
void d2_DestroyForm(int);

extern char str_menu_options_game[18];
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x5c4a70: addresses read from its body (D18) */
#define GAME_OPTIONS_GROUNDPLAN_DIRTY ((int) &d2_GroundplanDirtyFlag)
#define GAME_OPTIONS_TEXT_TABLE ((int) txt_TextEntries + 0x71d8)
#elif defined(REBREW_GOLD)
#define GAME_OPTIONS_GROUNDPLAN_DIRTY ((int) &d2_GroundplanDirtyFlag)
#define GAME_OPTIONS_TEXT_TABLE ((int) txt_TextEntries + 0x71d8)
#else
#define GAME_OPTIONS_GROUNDPLAN_DIRTY ((int) &d2_GroundplanDirtyFlag)
#define GAME_OPTIONS_TEXT_TABLE ((int) txt_TextEntries + 0x71d8)
#endif
/* ADDRESS: GOLDTL 0x005e3520 */
/* ADDRESS: GOLD 0x005d6aa0 */
/* ADDRESS: GOLDDETL 0x005c4a70 */
/* ADDRESS: GOLDDE 0x005d6950 */
void d2_ShowGameOptions(void)
{
	int apply_settings, accept_button_id, cancel_button_id, button_ids[2];
	unsigned int dialog_id, game_speed_control, mouse_speed_control, scroll_speed_control, camera_speed_control,
		invert_mouse_control, cursor_text_control, building_info_control, panel_mode_control, help_events_control,
		hints_control, panel_help_control, clicked_control_id, frame_flags_or_panel_mode;
	apply_settings = 0;
	frame_flags_or_panel_mode = *(unsigned int*) &main_LoopFlags & ~0x2000;
	dialog_id = d2_LoadForm(0, 0, str_menu_options_game);
	d2_UpdateViewportCenter(frame_flags_or_panel_mode);
	d2_PositionFormWindows(dialog_id, 1);
	d2_CenterForm(dialog_id, 2);
	d2_SetForm(dialog_id, 0);
	d2_InitWindowBounds(*(unsigned int*) &d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dialog_id, 2);
	io_AppendText((char*) 0x1c59);
	d2_SetForm(dialog_id, 1);
	game_speed_control = d2_GetWindowListItem(dialog_id, 1, 0);
	mouse_speed_control = d2_GetWindowListItem(dialog_id, 1, 1);
	scroll_speed_control = d2_GetWindowListItem(dialog_id, 1, 2);
	camera_speed_control = d2_GetWindowListItem(dialog_id, 1, 3);
	invert_mouse_control = d2_GetWindowListItem(dialog_id, 1, 4);
	cursor_text_control = d2_GetWindowListItem(dialog_id, 1, 5);
	building_info_control = d2_GetWindowListItem(dialog_id, 1, 6);
	panel_mode_control = d2_GetWindowListItem(dialog_id, 1, 9);
	help_events_control = d2_GetWindowListItem(dialog_id, 1, 10);
	hints_control = d2_GetWindowListItem(dialog_id, 1, 0xb);
	panel_help_control = d2_GetWindowListItem(dialog_id, 1, 0xc);
	d2_SetElementValue(game_speed_control, 0, 0xa0, io_OptGameSpeed);
	d2_SetValueGaugeFlags(game_speed_control, 0x882);
	d2_SetValueGaugeLabel(game_speed_control, *(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x80));
	d2_SetElementValue(mouse_speed_control, 0, 500, io_OptMouseSpeed);
	d2_SetValueGaugeFlags(mouse_speed_control, 0x882);
	d2_SetValueGaugeLabel(mouse_speed_control, *(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x84));
	d2_SetElementValue(scroll_speed_control, 0, 100, io_OptScrollSpeed);
	d2_SetValueGaugeFlags(scroll_speed_control, 0x882);
	d2_SetValueGaugeLabel(scroll_speed_control, *(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x88));
	d2_SetElementValue(camera_speed_control, 0, 100, *(unsigned int*) &io_OptCameraSpeed & 0xff);
	d2_SetValueGaugeFlags(camera_speed_control, 0x882);
	d2_SetValueGaugeLabel(camera_speed_control, *(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x8c));
	d2_SetElementValue(invert_mouse_control, 0, 1, *(unsigned int*) &io_OptInvertMouse & 0xff);
	d2_SetValueGaugeFlags(invert_mouse_control, 0x82);
	d2_SetValueGaugeLabel(invert_mouse_control, *(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x90));
	d2_SetValueGaugeStepLabels(
		invert_mouse_control,
		2,
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x14),
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x18)
	);
	d2_SetSlotVisibility(invert_mouse_control, 0);
	d2_SetElementValue(cursor_text_control, 0, 1, io_OptShowCursorTxt);
	d2_SetValueGaugeFlags(cursor_text_control, 0x82);
	d2_SetValueGaugeLabel(cursor_text_control, *(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x94));
	d2_SetValueGaugeStepLabels(
		cursor_text_control,
		2,
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x14),
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x18)
	);
	d2_SetElementValue(building_info_control, 0, 1, io_OptShowGebInfo);
	d2_SetValueGaugeFlags(building_info_control, 0x82);
	d2_SetValueGaugeLabel(building_info_control, *(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x98));
	d2_SetValueGaugeStepLabels(
		building_info_control,
		2,
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x14),
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x18)
	);
	d2_SetElementValue(panel_mode_control, 0, 4, *(unsigned int*) &io_OptPanelMode & 0xff);
	d2_SetValueGaugeFlags(panel_mode_control, 0x82);
	d2_SetValueGaugeLabel(panel_mode_control, *(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x9c));
	d2_SetValueGaugeStepLabels(
		panel_mode_control,
		5,
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x00),
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x04),
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x08),
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x0c),
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x10)
	);
	d2_SetElementValue(help_events_control, 0, 1, io_OptHelpEvents);
	d2_SetValueGaugeFlags(help_events_control, 0x82);
	d2_SetValueGaugeLabel(help_events_control, *(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0xa0));
	d2_SetValueGaugeStepLabels(
		help_events_control,
		2,
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x14),
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x18)
	);
	d2_SetSlotVisibility(help_events_control, 0);
	d2_SetElementValue(panel_help_control, 0, 1, *(unsigned int*) &io_OptPanelHelp & 0xff);
	d2_SetValueGaugeFlags(panel_help_control, 0x82);
	d2_SetValueGaugeLabel(panel_help_control, *(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0xac));
	d2_SetValueGaugeStepLabels(
		panel_help_control,
		2,
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x14),
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x18)
	);
	d2_SetElementValue(hints_control, 0, 1, io_OptHints);
	d2_SetValueGaugeFlags(hints_control, 0x82);
	d2_SetValueGaugeLabel(hints_control, *(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0xa8));
	d2_SetValueGaugeStepLabels(
		hints_control,
		2,
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x14),
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0x18)
	);
	d2_SetForm(dialog_id, 3);
	d2_CreateButtonRow(
		*(unsigned int*) &d2_CurrentWindowId,
		0,
		&button_ids[0],
		2,
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0xb0),
		*(unsigned int*) (GAME_OPTIONS_TEXT_TABLE + 0xb4)
	);
	accept_button_id = button_ids[0];
	cancel_button_id = button_ids[1];
	if (main_RunFrameLoop((void*) d2_ShowGameOptions, frame_flags_or_panel_mode)) {
		do {
			if ((*(unsigned int*) &io_RightButtonReleased) || (*(unsigned char*) &io_LastKeyScancode == 1)) {
				*(unsigned int*) &d2_DialogCloseRequested = 1;
			}
			if (d2_DialogButtonAction != -1) {
				clicked_control_id = *(unsigned int*) &d2_CurrentElementId;
				if (clicked_control_id == accept_button_id) {
					apply_settings = 1;
					*(unsigned int*) &d2_DialogCloseRequested = 1;
				}
				else if (clicked_control_id == cancel_button_id) {
					*(unsigned int*) &d2_DialogCloseRequested = 1;
				}
			}
		} while (main_RunFrameLoop((void*) d2_ShowGameOptions, frame_flags_or_panel_mode));
		if (apply_settings) {
			io_OptGameSpeed = d2_GetControlValue(game_speed_control);
			io_OptCameraSpeed = d2_GetControlValue(camera_speed_control);
			io_OptMouseSpeed = d2_GetControlValue(mouse_speed_control);
			io_OptScrollSpeed = d2_GetControlValue(scroll_speed_control);
			io_OptInvertMouse = 0;
			io_OptShowCursorTxt = d2_GetControlValue(cursor_text_control);
			io_OptShowGebInfo = d2_GetControlValue(building_info_control);
			io_OptHelpEvents = d2_GetControlValue(help_events_control);
			io_OptHints = d2_GetControlValue(hints_control);
			io_OptPanelHelp = d2_GetControlValue(panel_help_control);
			frame_flags_or_panel_mode = d2_GetControlValue(panel_mode_control);
			if (frame_flags_or_panel_mode != (*(unsigned int*) &io_OptPanelMode & 0xff)) {
				io_OptPanelMode = d2_GetControlValue(panel_mode_control);
				d2_SetFormVisibility(dialog_id, 0);
				if (*(unsigned char*) &gm_InWorldHud) {
					d2_DestroyAllHudPanels();
					d2_InitHudPanels((char*) d2_GetHudThemeResourceId());
					d2_EnterMenuScreen();
					*(unsigned int*) GAME_OPTIONS_GROUNDPLAN_DIRTY = 1;
				}
			}
			io_SaveIniSettings();
			gm_ApplyGameSettings();
		}
	}
	d2_DestroyForm(dialog_id);
}
