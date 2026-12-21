/* clang-format off */
extern unsigned char gm_PlayerCount;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
/* clang-format on */

void d2_SetOverlayAnimation(int, int);
void d2_ClearSurface(int);
void d2_SetBackdropResource(int);

/* ADDRESS: GOLDDETL 0x00525f80 */
/* ADDRESS: GOLDDE 0x00537930 */
int d2_StartSinglePlayerChooseCity(void)
{
	int r;

	(*(int*) &gm_ClientModeFlags) = 0;
	d2_SetOverlayAnimation(0, 0);
	(*(char*) &gm_PlayerCount) = 1;
	r = d2_RunChooseCityDialog(1, 0);
	if (r == 0) {
		d2_ClearSurface(d2_ScreenSurface);
		d2_SetBackdropResource(0x797);
	}
	return r;
}
