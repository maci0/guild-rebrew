extern unsigned char gm_PlayerCount;
extern int io_RightButtonReleased;
extern int d2_DialogButtonAction;
extern char io_LastKeyScancode;
extern int d2_DialogCloseRequested;
extern int d2_CurrentElementId;
extern signed char gm_SelectedMissionIndex;
extern int main_LoopFlags;

int d2_RunChooseMissionDialogGold(void);
int d2_LoadForm(int, int, char*);
void d2_CenterTopLevelWindows(int);
void d2_SetForm(int, int);
int io_AppendText();
int d2_GetWindowListItem(int, int, int);
int d2_CreateRadioGroup(int, ...);
void d2_SelectRadioGroup(int, int);
void d2_AddToRadioGroup(int, int);
int main_RunFrameLoop(int (*)(void), int);
void d2_UpdateRadioGroup(int);
int d2_ChooseMission(int);
void d2_ClearRadioGroup(int);
void d2_FreeWindowSlot(int);
/* ADDRESS: GOLD 0x004b4040 */
/* ADDRESS: GOLDDE 0x004b4040 */
int d2_RunChooseMissionDialogGold(void)
{
	int dialog;
	int list_base_or_mission_four_control;
	int default_mission_control;
	int mission_zero_control;
	int mission_one_control;
	int mission_two_control;
	int mission_three_control;
	int label_index_or_radio_group;
	int back_control_or_frame_result;
	int selection_result;
	int multiplayer_mission_control;

	selection_result = 0;
	multiplayer_mission_control = -1;
	dialog = d2_LoadForm(0, 0, "Menu\\CHOOSEHISTORY");
	d2_CenterTopLevelWindows(dialog);
	d2_SetForm(dialog, 0);
	list_base_or_mission_four_control = io_AppendText(0x1ac5, 0x1ac7, 0x1ac8, 0x1ac9, 0x1aca, 0x1acb, 0x1acc);
	default_mission_control = d2_GetWindowListItem(dialog, 0, list_base_or_mission_four_control);
	mission_zero_control = d2_GetWindowListItem(dialog, 0, list_base_or_mission_four_control + 1);
	mission_one_control = d2_GetWindowListItem(dialog, 0, list_base_or_mission_four_control + 2);
	mission_two_control = d2_GetWindowListItem(dialog, 0, list_base_or_mission_four_control + 3);
	mission_three_control = d2_GetWindowListItem(dialog, 0, list_base_or_mission_four_control + 4);
	list_base_or_mission_four_control = d2_GetWindowListItem(dialog, 0, list_base_or_mission_four_control + 5);
	if (1 < gm_PlayerCount) {
		label_index_or_radio_group = io_AppendText("%it[%s]", 0, 0x1acd);
		multiplayer_mission_control = d2_GetWindowListItem(dialog, 0, label_index_or_radio_group);
	}
	label_index_or_radio_group = d2_CreateRadioGroup(
		6,
		default_mission_control,
		mission_zero_control,
		mission_one_control,
		mission_two_control,
		mission_three_control,
		list_base_or_mission_four_control
	);
	d2_SelectRadioGroup(label_index_or_radio_group, 0);
	back_control_or_frame_result = io_AppendText(0x7e);
	back_control_or_frame_result = d2_GetWindowListItem(dialog, 0, back_control_or_frame_result);
	d2_AddToRadioGroup(label_index_or_radio_group, back_control_or_frame_result);
	back_control_or_frame_result = main_RunFrameLoop(d2_RunChooseMissionDialogGold, main_LoopFlags);
	while (back_control_or_frame_result != 0) {
		d2_UpdateRadioGroup(label_index_or_radio_group);
		if (((io_RightButtonReleased != 0) || (io_LastKeyScancode == 1)) || (d2_DialogButtonAction == 1)) {
			selection_result = 0xff;
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction == 0) {
			if (d2_CurrentElementId == default_mission_control) {
				gm_SelectedMissionIndex = -1;
				selection_result = 0;
			}
			else {
				if (d2_CurrentElementId == mission_zero_control) {
					gm_SelectedMissionIndex = 0;
				}
				else if (d2_CurrentElementId == mission_one_control) {
					gm_SelectedMissionIndex = 1;
				}
				else if (d2_CurrentElementId == mission_two_control) {
					gm_SelectedMissionIndex = 2;
				}
				else if (d2_CurrentElementId == mission_three_control) {
					gm_SelectedMissionIndex = 3;
				}
				else if (d2_CurrentElementId == list_base_or_mission_four_control) {
					gm_SelectedMissionIndex = 4;
				}
				else if (d2_CurrentElementId == multiplayer_mission_control) {
					gm_SelectedMissionIndex = 5;
				}
				d2_SelectRadioGroup(label_index_or_radio_group, 0);
				selection_result = d2_ChooseMission((int) gm_SelectedMissionIndex);
				if (selection_result == 0xff) {
					goto next_frame;
				}
			}
			d2_DialogCloseRequested = 1;
		}
	next_frame:
		back_control_or_frame_result = main_RunFrameLoop(d2_RunChooseMissionDialogGold, main_LoopFlags);
	}
	d2_ClearRadioGroup(label_index_or_radio_group);
	d2_FreeWindowSlot(dialog);
	return selection_result;
}
