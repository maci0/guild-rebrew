/* SIZE 0xe */

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

void cm_SendSetHE(int, char*);

/* ADDRESS: GOLDDETL 0x0052f820 */
/* ADDRESS: GOLDDE 0x00541200 */
void he_AbortActionIfFlag2(char* e)
{
	*(pos14_7f4c00*) (e + 0x52) = (*&gm_GameTime);
	if (e[0x78] & 2) {
		cm_SendSetHE(-1, e);
	}
}
