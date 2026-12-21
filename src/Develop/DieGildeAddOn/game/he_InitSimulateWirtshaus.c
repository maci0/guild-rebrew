/* SIZE 0xe */

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

/* ADDRESS: GOLDDETL 0x0053b7f0 */
/* ADDRESS: GOLDDE 0x0054d190 */
void he_InitSimulateWirtshaus(char* e)
{
	*(pos14_7f4c00*) (e + 0x52) = (*&gm_GameTime);
	*(short*) (e + 0x56) = 0x16;
	*(int*) (e + 0x58) = 0x1e;
	*(int*) (e + 0x5c) = 0;
	*(int*) (e + 0xac) = 0;
	*(int*) (e + 0xb0) = 0;
}
