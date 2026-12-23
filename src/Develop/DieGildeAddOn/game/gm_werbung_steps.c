/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
float gm_GetEntityAge(unsigned short);

/* gm_GetEntityAge: float of short [0x7f4caa + (a&0xffff)*540]. */
/* ADDRESS: GOLDTL 0x00508e80 */
/* ADDRESS: GOLDDETL 0x004f4000 */
/* ADDRESS: GOLDDE 0x00505e30 */
float gm_GetEntityAge(unsigned short a)
{
#ifdef REBREW_GOLD
	return *(unsigned short*) (gm_EntityAgeField + a * 540);
#elif defined(REBREW_GOLDDETL)
	return *(unsigned short*) (((int) gm_EntitySlotTable + 0xa) + a * 540);
#else
	return *(unsigned short*) (gm_EntityAgeField + a * 540);
#endif
}
