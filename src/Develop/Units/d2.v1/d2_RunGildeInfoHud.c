extern int sv_ClickedObjekt;
extern int g_14a7c98;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char str_contact_INFORMATION[];
extern char str_ob_MEISTERBRIEF[];
extern char str_ob_PERSONALBUCH[];

int __cdecl main_RunFrameLoop(void*, int);
int __cdecl RegisterStatusText(char*, int, int);
void __cdecl d2_OpenMeisterbriefDialog(int);
void __cdecl d2_ShowPersonalbuch(int, char*);

/* ADDRESS: GOLDDE 0x00581fc0 */
void __cdecl d2_RunGildeInfoHud(int a)
{
	int x;
	int y;
	int z;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunGildeInfoHud, 0x67fff) != 0) {
		z = RegisterStatusText(str_contact_INFORMATION, g_14a7c98, 0xc);
		x = RegisterStatusText(str_ob_MEISTERBRIEF, g_14a7d28, 0xc);
		y = RegisterStatusText(str_ob_PERSONALBUCH, g_14a7b50, 0xc);
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == x) {
				d2_OpenMeisterbriefDialog(a);
			}
			else if (sv_ClickedObjekt == y) {
				d2_ShowPersonalbuch(a, str_ob_PERSONALBUCH);
			}
			else if (sv_ClickedObjekt == z) {
				d2_RunDiebesgildeInfoDialog(a);
			}
		}
	}
}
