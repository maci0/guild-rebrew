/* Calls d3_ShutdownFloorTileCache, then zeroes g_00633748. */
#include "Develop/Units/d3/d3_object.h"
extern int d3_FloorTileTexResolution; /* 0x00633748 */

void __cdecl d3_ShutdownFloorTiles(void)
{
    d3_ShutdownFloorTileCache();
    d3_FloorTileTexResolution = 0;
}
