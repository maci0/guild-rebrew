


extern int sv_ClickedObjekt;
extern int g_14a7c98;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char g_6aa450[];
extern char g_6a9924[];
extern char g_6aa34c[];

void d2_ClearStatusTextSlots(void);
int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
void d2_OpenMeisterbriefDialog(int);
void d2_ShowPersonalbuch(int, char*);

/* ADDRESS: GOLDDE 0x00581fc0 */
void d2_RunGildeInfoHud(int a)
{
	int x;
	int y;
	int z;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunGildeInfoHud, 0x67fff) != 0) {
		z = RegisterStatusText(g_6aa450, g_14a7c98, 0xc);
		x = RegisterStatusText(g_6a9924, g_14a7d28, 0xc);
		y = RegisterStatusText(g_6aa34c, g_14a7b50, 0xc);
		if (sv_ClickedObjekt != 0) {
			if (sv_ClickedObjekt == x) {
				d2_OpenMeisterbriefDialog(a);
			}
			else if (sv_ClickedObjekt == y) {
				d2_ShowPersonalbuch(a, g_6aa34c);
			}
			else if (sv_ClickedObjekt == z) {
				d2_RunDiebesgildeInfoDialog(a);
			}
		}
	}
}
