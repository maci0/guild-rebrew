#include "Develop/DieGildeAddOn/game/game_data.h"

#include <math.h>
#include <stdlib.h>

extern float gv_GraveOwnerShare[];

int gm_CalcPersonWealth(unsigned short raw_idx);
int gm_AmountToUnits(int a, unsigned char k);
int gm_ConvertUnitsToAmount(int a, unsigned char k);

/* ADDRESS: GOLD 0x004f2330 */
/* ADDRESS: GOLDTL 0x004f4440 */
/* ADDRESS: GOLDDETL 0x004e0500 */
/* ADDRESS: GOLDDE 0x004f2330 */
int gv_CalcGravePrice(int handle, unsigned char value, int mode, int flag, int* out)
{
	double v;
	double f;
	double bright;
	int r;

	v = gm_AmountToUnits(gm_CalcPersonWealth(*(unsigned short*) handle), gm_ActiveTownIndex);
	v = __max(__min(1000000.0, v), 10000.0);

	f = log10(v);
	v = 100.0 * f * f;
	if (mode == 0) {
		v *= 0.25;
	}
	else if (mode == 1) {
		v *= 0.5;
	}
	else if (mode == 2) {
		v *= 0.75;
	}
	if (flag == 0) {
		bright = (double) (value & 0xff) / 255.0;
		bright = bright * 0.7f + 0.3f;
		v = bright * (v * 0.75f);
	}
	r = gm_ConvertUnitsToAmount(v, gm_ActiveTownIndex);
	*out = (r * gv_GraveOwnerShare[mode]);
	return r;
}
