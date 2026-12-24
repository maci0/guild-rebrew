/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/vfs/txt_text_ids.h"
/* clang-format on */

int d2_CheckOwnerBlocked(int);
typedef struct PickResult PickResult;
void d2_RunGraveyardPickerDialog(
	PickResult* result,
	char* graveyard,
	int titleId,
	int mode,
	void (*callback)(char*, PickResult*)
);

/* ADDRESS: GOLDDETL 0x00575820 */
/* ADDRESS: GOLDDE 0x00587300 */
void d2_StartGrabpflege(int a)
{
	if (d2_CheckOwnerBlocked(a) == 0) {
		d2_RunGraveyardPickerDialog(
			0,
			(char*) a,
			(int) txt_TextEntries[TXT_GRABPFLEGE_TITLE],
			1,
			(void (*)(char*, PickResult*)) d2_ConfirmGrabpflege
		);
		d3_EndCameraAndUiMode();
	}
}
unsigned char _dpad_14b52fc[1180];
