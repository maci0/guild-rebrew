/* Guarded tail-call to the shared sound control (Gold 0x4c2480). */
#include "Develop/Units/Msx/msx.h"
extern int cut_SkipMode; /* 0x006f0d8c */

/* ADDRESS: GOLDDETL 0x004d1830 */
/* ADDRESS: GOLD 0x004e3640 */
/* ADDRESS: GOLDTL 0x004e4eb0 */
/* ADDRESS: GOLDDE 0x004e3640 */
void msx_RestoreMusicIfAllowed(void)
{
	if (cut_SkipMode == 0) {
		msx_RestoreMusicVolume();
	}
}
