#include "Develop/Units/Msx/msx.h"

/* ADDRESS: GOLD 0x00423e70 */
/* ADDRESS: GOLDDE 0x00423e70 */
void msx_SetAudioFadeDuration(int value)
{
	msx_TrackFadeDuration = value;
}
