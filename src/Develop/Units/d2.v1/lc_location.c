/* clang-format off */
extern char io_LastKeyScancode;
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#if defined(REBREW_GOLD)
extern char gm_InWorldHud;
#endif
/* clang-format off */
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */
extern int sv_ClickedObjekt;
extern int g_14ab9d0;
extern char str_ob_KERKERPLAN[];

int main_RunFrameLoop(void*, int);
int RegisterStatusText(char*, int, int);
extern char str_Pause[];
extern char str_empty[];

void d2_ShowStatusBanner(char*);

/* ADDRESS: GOLD 0x005a3c70 */
/* ADDRESS: GOLDTL 0x005acf90 */
/* ADDRESS: GOLDDETL 0x00591aa0 */
/* ADDRESS: GOLDDE 0x005a3b20 */
void d2_RunKerkerplanHotspot(int a, void* msg)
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
/* ADDRESS: GOLDDETL 0x005c5f10 */
/* ADDRESS: GOLDDE 0x005d7e90 */
void d2_PauseGameLoop(void)
{
	int flags;

	flags = (main_LoopFlags & ~0x2000) | 0x100000;
	tb_TimerPaused = 1;
	d2_ShowStatusBanner(str_Pause);
	(*(unsigned char*) &gm_InWorldHud) = 0;
	while (main_RunFrameLoop(0, flags) != 0) {
		if (io_LastKeyScancode == 0x39) {
			break;
		}
	}
	d2_ShowStatusBanner(str_empty);
	tb_TimerPaused = 0;
	(*(unsigned char*) &gm_InWorldHud) = 1;
}
