/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/Units/d2.v1/d2_training_rows.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
/* SIZE 0x40 */

/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_state.h"
/* clang-format on */

int d2_LoadForm(int, int, char*);
void d2_ResetTrainingRows(char*);
int d2_CheckOwnerBlocked(char*);
void d2_SetOverlayAnimation(int, int);
void d2_UpdateTrainingRows(int, int);

int d2_GetControlValue(int);
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

int main_RunFrameLoop(void*, int);
void d2_DestroyForm(int);

void d2_RunDiebesgildeTraining(char* e)
{
	int dlg;
	int i;

	if (d2_CheckOwnerBlocked(e) == 0) {
		dlg = d2_LoadForm(0, 0, "locations\\diebesgilde\\diebesgilde_trainieren");
		d2_ResetTrainingRows(e);
		d2_SetOverlayAnimation(0, 0);
		do {
			d2_UpdateTrainingRows(dlg, 2);
			if (io_RightButtonReleased != 0) {
				if (CountDisplayCounters() == 0) {
					d2_DialogCloseRequested = 1;
				}
				else {
					for (i = 0; i < 32; i++) {
						if (d2_TrainingRows[i].row_element != -1 &&
							d2_GetControlValue(d2_TrainingRows[i].row_element) != 0) {
							d2_SetElementValue(d2_TrainingRows[i].row_element, 0);
						}
					}
					ResetDisplayCounters();
				}
			}
			if (d2_DialogButtonAction != -1 && d2_DialogButtonAction == 0x113) {
				for (i = 0; i < 32; i++) {
					if (d2_TrainingRows[i].row_element != -1 &&
						d2_GetControlValue(d2_TrainingRows[i].row_element) != 0) {
						d2_SetElementValue(d2_TrainingRows[i].row_element, 0);
					}
				}
				ResetDisplayCounters();
			}
		} while (main_RunFrameLoop((void*) d2_RunDiebesgildeTraining, 0x677c7) != 0);
		d2_DestroyForm(dlg);
		d3_EndCameraAndUiMode();
	}
}
