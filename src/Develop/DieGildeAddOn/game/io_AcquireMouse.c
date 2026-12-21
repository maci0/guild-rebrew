/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_input.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x00410450 */
/* ADDRESS: GOLDDE 0x00410740 */
int io_AcquireMouse(int enable)
{
	INPUT_DEVICE* obj;

#ifdef REBREW_GOLD
	obj = io_KeyboardDevice;
#elif defined(REBREW_GOLDDETL)
	obj = io_KeyboardDevice;
#else
	obj = io_KeyboardDevice;
#endif
	if (obj == 0) {
		return 0;
	}
	if (enable != 0) {
		if (obj->vtbl->Acquire(obj) < 0) {
			return 0;
		}
	}
	else {
		obj->vtbl->Unacquire(obj);
	}
	return 1;
}
