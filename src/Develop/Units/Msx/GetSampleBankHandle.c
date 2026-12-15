#include "Develop/Units/Msx/msx.h"

/* ADDRESS: GOLDDE 0x0040fe60 */
/* ADDRESS: GOLD 0x00410150 */
/* ADDRESS: GOLDTL 0x00411060 */
int GetSampleBankHandle(int* a)
{
	return sb_FindBankByName(*a);
}
