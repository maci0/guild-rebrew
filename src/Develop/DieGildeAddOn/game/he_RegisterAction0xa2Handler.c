int he_RegisterHandler(int, void*, void*);
#include "Develop/DieGildeAddOn/game/he_action.h"

/* ADDRESS: GOLDDETL 0x00561890 */
/* ADDRESS: GOLDDE 0x00573260 */
int he_RegisterAction0xa2Handler(void)
{
	return he_RegisterHandler(0xa2, (void*) he_InitSpecialOffices, (void*) he_RunSpecialOffices) != 0;
}
