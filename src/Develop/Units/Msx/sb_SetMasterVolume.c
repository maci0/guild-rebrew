#include "Develop/Units/Msx/msx.h"

/* sb_SetMasterVolume -- if(*0x6b7d7c) msx_SetMasterVolume(*0x6b7d7c, arg). */

int msx_SetMasterVolume(int, int);

/* ADDRESS: GOLDDETL 0x00420660 */
/* ADDRESS: GOLD 0x00427370 */
/* ADDRESS: GOLDTL 0x004238d0 */
/* ADDRESS: GOLDDE 0x00427370 */
void sb_SetMasterVolume(int volume)
{
	int driver_handle;
	driver_handle = *&sb_WaveDriver;
	if (driver_handle != 0) {
		msx_SetMasterVolume(driver_handle, volume);
	}
}
