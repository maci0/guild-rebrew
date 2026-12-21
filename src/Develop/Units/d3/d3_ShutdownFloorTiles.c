/* Calls d3_ShutdownFloorTileCache, then zeroes g_00633748. */
/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

/* ADDRESS: GOLDDE 0x0043fed0 */
void d3_ShutdownFloorTiles(void)
{
	d3_ShutdownFloorTileCache();
	d3_FloorTileTexResolution = 0;
}
