#ifndef D3_FLOOR_WATER_H
#define D3_FLOOR_WATER_H

#if defined(REBREW_GOLD)
#include "Develop/Units/d3/d3_floor_gold.h"

void PrepareFloorWater(D3_FLOOR_GOLD* floor);
#else
#include "Develop/Units/d3/d3_floor_tl.h"

void PrepareFloorWater(D3_FLOOR_TL* floor);
void d3_BuildTerrainTileMeshes(D3_FLOOR_TL* floor);
#endif

#endif
