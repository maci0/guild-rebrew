extern int d3_CutsceneSkyLayer;
extern int d3_CutsceneSkyDome;
extern int cut_SkipMode;
#include "Develop/DieGildeAddOn/game/game_data.h"

void d3_RemoveSkyLayer(int, int);
void d3_FreeSkyDome(int);

/* ADDRESS: GOLDDETL 0x004d1580 */
/* ADDRESS: GOLDDE 0x004e3390 */
void d3_DestroySkyLayer(void)
{
	if (cut_SkipMode == 0) {
		if (d3_CutsceneSkyLayer != 0) {
			d3_RemoveSkyLayer(d3_CutsceneSkyDome, d3_CutsceneSkyLayer);
		}
		d3_FreeSkyDome(d3_CutsceneSkyDome);
		d3_ActiveSky = 0;
	}
}
