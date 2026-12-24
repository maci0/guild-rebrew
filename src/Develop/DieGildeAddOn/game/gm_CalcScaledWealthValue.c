#include "Develop/DieGildeAddOn/game/game_data.h"
#if !defined(REBREW_SERVERDE)
#include "Develop/DieGildeAddOn/game/spiel.h"
#endif

#define MAXV(a, b) (((a) > (b)) ? (a) : (b))
#define MINV(a, b) (((a) < (b)) ? (a) : (b))

double log10(double x);
int gm_AmountToUnits(int a, unsigned char k);
int gm_ConvertUnitsToAmount(int a, unsigned char k);

/* ADDRESS: GOLDTL 0x004f45b0 */
/* ADDRESS: GOLD 0x004f24a0 */
/* ADDRESS: GOLDDETL 0x004e0670 */
/* ADDRESS: GOLDDE 0x004f24a0 */
int gm_CalcScaledWealthValue(unsigned short* e)
{
	double x;
	int pr;

	pr = gm_AmountToUnits(gm_CalcPersonWealth(*e), gm_ActiveTownIndex);
	x = pr;
	x = MAXV(MINV(100000.0, x), 10000.0);
	x = x / (log10(x) + 1.0) * 0.1f;
	return gm_ConvertUnitsToAmount(x, gm_ActiveTownIndex);
}
