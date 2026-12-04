#include "Develop/Units/d2.v1/d2_gui.h"
extern int sv_ClickedObjekt;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_ob_MEISTERBRIEF[];
extern char str_ob_PERSONALBUCH[];

int __cdecl main_RunFrameLoop(void*, int);
int __cdecl RegisterStatusText(char*, int, int);
void __cdecl d2_OpenMeisterbriefDialog(int);
void __cdecl d2_ShowPersonalbuch(int, char*);

/* ADDRESS: GOLDDE 0x005803d0 */
void __cdecl d2_RunWorkshopBookHud(int a)
{
	int x;
	int y;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunWorkshopBookHud, 0x67fff) != 0) {
		x = RegisterStatusText(str_ob_MEISTERBRIEF, g_14a7d28, 0xc);
		y = RegisterStatusText(str_ob_PERSONALBUCH, g_14a7b50, 0xc);
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == x) {
				d2_OpenMeisterbriefDialog(a);
			}
			else if (sv_ClickedObjekt == y) {
				d2_ShowPersonalbuch(a, str_ob_PERSONALBUCH);
			}
		}
	}
}
