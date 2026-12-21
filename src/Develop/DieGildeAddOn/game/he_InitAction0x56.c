#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

void gm_AddTime(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLDDETL 0x00536fd0 */
/* ADDRESS: GOLDDE 0x005482c0 */
void he_InitAction0x56(char* u)
{
	*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (u + 0x52), 0x18, 0, 0);
}
