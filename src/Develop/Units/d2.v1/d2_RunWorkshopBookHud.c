#include "Develop/Units/d2.v1/d2_gui.h"
extern int sv_ClickedObjekt;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char str_ob_MEISTERBRIEF[];
extern char str_ob_PERSONALBUCH[];

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
void d2_OpenMeisterbriefDialog(int);
void d2_ShowPersonalbuch(int, char*);

/* ADDRESS: GOLDDETL 0x005803d0 */
/* ADDRESS: GOLDDE 0x00592290 */
void d2_RunWorkshopBookHud(int a)
{
	int x;
	int y;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunWorkshopBookHud, 0x67fff) != 0) {
		x = RegisterStatusText(str_ob_MEISTERBRIEF, d2_MeisterbriefTextId, 0xc);
		y = RegisterStatusText(str_ob_PERSONALBUCH, d2_PersonalbuchTextId, 0xc);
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
