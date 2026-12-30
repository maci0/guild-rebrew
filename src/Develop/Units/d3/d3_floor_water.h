#ifndef D3_FLOOR_WATER_H
#define D3_FLOOR_WATER_H

#include "Develop/Units/d3/d3_floor.h"

#if defined(REBREW_GOLD)
void PrepareFloorWater(D3_FLOOR_GOLD* floor);
#else
void PrepareFloorWater(D3_FLOOR_TL* floor);
void d3_BuildTerrainTileMeshes(D3_FLOOR_TL* floor);
#endif

#endif
