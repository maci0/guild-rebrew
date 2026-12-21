#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"

/* k indexes both arrays, so the out address is derived from the weight
   pointer; the product goes through a float temporary, so its load issues
   before the out store. */
/* ADDRESS: GOLD 0x4f9d40 */
/* ADDRESS: GOLDDETL 0x004e7f10 */
/* ADDRESS: GOLD 0x004f9d40 */
/* ADDRESS: GOLDDE 0x004f9d40 */
float gm_CalcWeightedLawFactor(int* out)
{
	float sum = 0;
	GM_LAW_ENTRY buf;
	float w[12] = {0.06f, 0.05f, 0.08f, 0.04f, 0.13f, 0.1f, 0.13f, 0.12f, 0.14f, 0.15f};
	float f;
	int i;
	int k;

	for (k = 0, i = 0x11; i < 0x1d; i++, k++) {
		gm_GetLawEntry(i, &buf);
		f = buf.value * w[k];
		out[k] = buf.value;
		sum += f;
	}
	return sum;
}
