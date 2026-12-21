/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x00525e90 */
/* ADDRESS: GOLDDETL 0x0050f150 */
/* ADDRESS: GOLDDE 0x00520ec0 */
void main_SampleFrameCounter(void)
{
	float f;

	f = main_FrameCounter;
	main_FrameCounter = 0;
	main_FrameRate = f;
}
