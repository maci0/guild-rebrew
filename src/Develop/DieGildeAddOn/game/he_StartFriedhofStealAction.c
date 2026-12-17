#include "Develop/client_types.h"

/* ADDRESS: GOLDTL 0x0057b770 */
/* ADDRESS: GOLDDETL 0x005615d0 */
void he_StartFriedhofStealAction(char* object)
{
	*(pos14_7f4c00*) (object + 0x52) = *(pos14_7f4c00*) (object + 0x44);
}
