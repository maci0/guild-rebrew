#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern int sv_ClickedObjekt;
extern int g_14ab9d0;
extern char str_ob_KERKERPLAN[];

int __cdecl main_RunFrameLoop(void*, int);
int __cdecl RegisterStatusText(char*, int, int);
extern char gm_InWorldHud;
extern char io_LastKeyScancode;
extern char str_Pause[];
extern char str_empty[];

void __cdecl d2_ShowStatusBanner(char*);
int __cdecl main_RunFrameLoop(void*, int);

/* ADDRESS: GOLDTL 0x005acf90 */
/* ADDRESS: GOLDDE 0x00591aa0 */
void __cdecl d2_RunKerkerplanHotspot(int a)
{
	int x;

	d2_ClearStatusTextSlots();
	while (main_RunFrameLoop(d2_RunKerkerplanHotspot, 0x67fff) != 0) {
		x = RegisterStatusText(str_ob_KERKERPLAN, g_14ab9d0, 0x16);
		if (sv_ClickedObjekt != 0 && sv_ClickedObjekt == x) {
			d2_RunKerkerplanDialog(a);
		}
	}
}

/* ADDRESS: GOLD 0x005d7fe0 */
/* ADDRESS: GOLDTL 0x005e4c50 */
/* ADDRESS: GOLDDE 0x005c5f10 */
void __cdecl d2_PauseGameLoop(void)
{
	int flags;

	flags = (main_LoopFlags & ~0x2000) | 0x100000;
	tb_TimerPaused = 1;
	d2_ShowStatusBanner(str_Pause);
	(*(unsigned char*)&gm_InWorldHud) = 0;
	while (main_RunFrameLoop(0, flags) != 0) {
		if (io_LastKeyScancode == 0x39) {
			break;
		}
	}
	d2_ShowStatusBanner(str_empty);
	tb_TimerPaused = 0;
	(*(unsigned char*)&gm_InWorldHud) = 1;
}
