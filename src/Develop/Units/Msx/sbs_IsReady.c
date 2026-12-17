#include "Develop/Units/Msx/msx.h"

/* ADDRESS: GOLDDETL 0x004206b0 */
/* ADDRESS: GOLD 0x004273c0 */
/* ADDRESS: GOLDTL 0x00425970 */
int sbs_IsReady(void)
{
	return sb_WaveDriver != 0;
}
