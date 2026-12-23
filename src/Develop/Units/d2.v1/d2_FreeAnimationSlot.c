#include <string.h>
extern char shp_ActivePalette[];

/* ADDRESS: GOLD 0x0047ce20 */
/* ADDRESS: GOLDDE 0x0047ce30 */
void d2_ClearAnimationSlot(int index)
{
	/* 0x11-byte records at 0xf8a520 (DATA TODO: no Gold name yet). */
	memset((char*) ((char*) shp_ActivePalette + 0x400) + index * 0x11, 0, 0x11);
}
