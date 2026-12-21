/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x00507ed0 */
/* ADDRESS: GOLDDETL 0x004f3050 */
/* ADDRESS: GOLDDE 0x00504e80 */
float gm_BlendWeights(float a, float b)
{
	return (((a - b * b) * 0.6f + 0.4f) + ((a * a - b) * 0.4f + 0.6f)) * flt_0_5;
}
