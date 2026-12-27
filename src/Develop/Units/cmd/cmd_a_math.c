/* clang-format off */
#include <math.h>
#include "Units/units_storage.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDTL 0x0040c3b0 */
float sinus(float* value)
{
	float result;

	result = sin(*value);
	script_Storage.evt_NativeMathResultBits = *(int*) (&result);
	return result;
}

void evt_RegisterSinusCommand(void)
{
	evt_ImportCommand("sinus", (void*) sinus, 7, 1, 7);
}
