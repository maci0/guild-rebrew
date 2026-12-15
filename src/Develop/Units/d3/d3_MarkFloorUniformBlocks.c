#include "Develop/Units/d3/d3_floor_tl.h"
#include "Develop/Units/d3/d3_object.h"

void d3_MarkFloorUniformBlocks(int* floor)
{
	unsigned char div[3];
	int k;
	int d;
	int m;
	int i;
	int j;

	div[0] = 1;
	div[1] = 2;
	div[2] = 4;
	for (k = 0; k < 3; k++) {
		d = div[k];
		m = floor[0] / d;
		for (j = 0; j < m; j++) {
			for (i = 0; i < m; i++) {
				if (d3_IsFloorBlockUniform(floor, i * d, j * d, d)) {
					((unsigned char*) floor[9 + k])[j * m + i] |= 0x40;
				}
				else {
					((unsigned char*) floor[9 + k])[j * m + i] &= 0xbf;
				}
			}
		}
	}
	((D3_FLOOR_TL*) floor)->renderFlags |= 1;
}
