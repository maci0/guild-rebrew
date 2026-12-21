#include "Develop/Units/d2.v1/d2_gui.h"
extern int d2_SelectedEntityUiFlags;
extern int sv_ClickedObjekt;
extern int g_14a80b8;
extern int g_14a80d8;
extern int g_14a80b0;
extern char str_ob_FLIEGENGLAS[];
extern char str_ob_TERRARIUM[];
extern char str_ob_TEICH[];

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);

/* ADDRESS: GOLDDETL 0x005841c0 */
/* ADDRESS: GOLDDE 0x00596080 */
void d2_RunAlchemistCreatureHud(int entity, int mode)
{
	int option;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunAlchemistCreatureHud, 0x67fff) != 0) {
		if (d2_SelectedEntityUiFlags & 0x200) {
			RegisterStatusText(str_ob_FLIEGENGLAS, g_14a80b8, 0x16);
			RegisterStatusText(str_ob_TERRARIUM, g_14a80d8, 0x16);
			option = RegisterStatusText(str_ob_TEICH, g_14a80b0, 0x16);
			if (sv_ClickedObjekt == option) {
				d2_RunHandelSuchenDialog(entity, mode);
			}
		}
	}
}
