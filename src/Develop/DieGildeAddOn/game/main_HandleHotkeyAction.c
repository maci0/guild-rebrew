/* clang-format off */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
/* clang-format off */
extern char io_LastKeyScancode;
extern int tp_d2_SelectedControl;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#include "Develop/Units/vfs/txt_text_ids.h"

void d2_ShowStatusBanner(char* a);

/* ADDRESS: GOLDDETL 0x00578180 */
/* ADDRESS: GOLDDE 0x00589cf0 */
void main_HandleHotkeyAction(void)
{
	int lvl;

	lvl = (io_OptGameSpeed / 40 + 0.5f);
	if (io_LastKeyScancode == 0 || d2_InsideBuildingActive == 1) {
		return;
	}
	if (io_LastKeyScancode == 0x1f) {
		d2_SaveScreenshot();
	}
	if (io_LastKeyScancode == 0x10 && tp_d2_SelectedControl == 0 && (main_LoopFlags & 0x10000) == 0) {
		ls_QuickSave();
	}
	if ((gm_ClientModeFlags & 4) == 0) {
		if (io_LastKeyScancode == 0x4e) {
			cm_RequestIncreaseGameSpeed();
			if (lvl < 4) {
				lvl++;
				io_OptGameSpeed = lvl * 40;
				gm_ApplyGameSettings();
			}
		}
		if (io_LastKeyScancode == 0x4a) {
			cm_SendDecreaseGameSpeed();
			if (lvl > 0) {
				io_OptGameSpeed = (lvl - 1) * 40;
				gm_ApplyGameSettings();
			}
		}
	}
	else if (gm_ClientModeFlags & 0x10) {
		if (io_LastKeyScancode == 0x4e) {
			cm_RequestIncreaseGameSpeed();
		}
		else if (io_LastKeyScancode == 0x4a) {
			cm_SendDecreaseGameSpeed();
		}
	}
	else if (io_LastKeyScancode == 0x4e || io_LastKeyScancode == 0x4a) {
		d2_ShowStatusBanner((int) txt_TextEntries[134]);
	}
}
unsigned char _dpad_14cf902[78];
unsigned char _dpad_14cf950[1744];
