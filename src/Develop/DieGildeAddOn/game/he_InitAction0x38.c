#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

void gm_AddTime(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLDDETL 0x0054cbd0 */
/* ADDRESS: GOLDDE 0x0055e5c0 */
void he_InitAction0x38(char* action)
{
	*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (action + 0x52), 4, 0, 0);
}
