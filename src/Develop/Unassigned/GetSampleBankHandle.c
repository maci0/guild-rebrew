#include "Develop/Units/Msx/msx.h"




/* ADDRESS: GOLDDE 0x0040fe60 */
int GetSampleBankHandle(int* a)
{
	return sb_FindBankByName(*a);
}
