#include "Develop/Units/Msx/msx.h"

/* ADDRESS: GOLDDETL 0x0040fe60 */
/* ADDRESS: GOLD 0x00410150 */
/* ADDRESS: GOLDTL 0x00411060 */
/* ADDRESS: GOLDDE 0x00410150 */
int GetSampleBankHandle(int* bank_name_address)
{
	return (int) sb_FindBankByName(*bank_name_address);
}
