#include "Develop/Units/d2.v1/client_dialog_helpers.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d3/d3_object.h"


int d2_CheckOwnerBlocked(int);
void d2_RunGraveyardPickerDialog(int, int, int, int, void*);

/* ADDRESS: GOLDDE 0x00575820 */
void d2_StartGrabpflege(int a)
{
	if (d2_CheckOwnerBlocked(a) == 0) {
		d2_RunGraveyardPickerDialog(0, a, d2_GrabpflegeTitleId, 1, d2_ConfirmGrabpflege);
		d3_EndCameraAndUiMode();
	}
}
unsigned char _dpad_14b52fc[1180];
