#ifndef D3_FLOOR_H
#define D3_FLOOR_H

void d3_FillWaterRegion(
	unsigned char* regionen,
	int breite,
	int x,
	int y,
	unsigned char alte_region,
	unsigned char neue_region
);

extern float d3_FloorCellAxisZ[3];

#endif
