#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

/* ADDRESS: GOLDDETL 0x0053f520 */
/* ADDRESS: GOLDDE 0x00550ea0 */
void he_InitAction0x79Report(char* e)
{
	*(int*) (e + 0x70) = 0;
	*(pos14_7f4c00*) (e + 0x52) = gm_GameTime;
	*(short*) (e + 0x56) = 7;
	*(int*) (e + 0x58) = 0;
}
