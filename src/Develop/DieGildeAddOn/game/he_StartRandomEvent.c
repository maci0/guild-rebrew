/* SIZE 0xe */

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

int gm_RandomMod(int);

/* ADDRESS: GOLDDETL 0x00533c50 */
/* ADDRESS: GOLDDE 0x005455e0 */
void he_StartRandomEvent(char* e)
{
	*(pos14_7f4c00*) (e + 0x52) = (*&gm_GameTime);
	*(short*) (e + 0x56) = gm_RandomMod(10) + 10;
	*(int*) (e + 0x58) = (unsigned short) gm_RandomMod(0x3b);
	*(int*) (e + 0x5c) = 0;
}
