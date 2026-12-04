#include "Develop/Units/d3/d3_object.h"
extern int g_14b57e4;

int __cdecl d2_CheckOwnerBlocked(char*);
void __cdecl d2_RunGraveyardPickerDialog(int, char*, int, int, void*);
int __cdecl d2_ShowFriedhofGehilfenDialog();

/* ADDRESS: GOLDDE 0x00575860 */
void __cdecl d2_OpenFriedhofGehilfenDialog(char* e)
{
	if (d2_CheckOwnerBlocked(e) == 0) {
		d2_RunGraveyardPickerDialog(0, e, g_14b57e4, 0, d2_ShowFriedhofGehilfenDialog);
	}
	d3_EndCameraAndUiMode();
}
