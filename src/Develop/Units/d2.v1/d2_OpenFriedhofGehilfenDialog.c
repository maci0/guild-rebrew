/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
#include "Develop/Units/vfs/txt_text_ids.h"

int d2_CheckOwnerBlocked(char*);
typedef struct PickResult PickResult;
void d2_RunGraveyardPickerDialog(
	PickResult* result,
	char* graveyard,
	int titleId,
	int mode,
	void (*callback)(char*, PickResult*)
);
int d2_ShowFriedhofGehilfenDialog();

/* ADDRESS: GOLD 0x00587600 */
/* ADDRESS: GOLDDETL 0x00575860 */
/* ADDRESS: GOLDDE 0x00587340 */
void d2_OpenFriedhofGehilfenDialog(char* e)
{
	if (d2_CheckOwnerBlocked(e) == 0) {
		d2_RunGraveyardPickerDialog(
			0,
			e,
			(int) txt_TextEntries[16689],
			0,
			(void (*)(char*, PickResult*)) d2_ShowFriedhofGehilfenDialog
		);
	}
	d3_EndCameraAndUiMode();
}
