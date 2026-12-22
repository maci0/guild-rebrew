#include "Develop/Units/d3/d3_floor_gold.h"

#include <math.h>

float* d3_BuildFloorChunkBounds(char* floor, char* chunk, int gridX, int gridY);
unsigned char d3_TestBoxAgainstFrustum(float* box, float* pmin, float* pmax);
unsigned char d3_SelectFloorChunkLod(char* floor, char* cell, float meanRadius, int count);

/* ADDRESS: GOLD 0x004437f0 */
/* ADDRESS: GOLDDE 0x004437f0 */
unsigned char d3_UpdateFloorChunkLods(char* floor)
{
	char* cell;
	float* box;
	unsigned int y;
	unsigned int x;
	int count;
	unsigned char changed;
	float sum;
	float cx;
	float cy;
	float cz;
	int k;
	int minLod;

	cell = floor + 0x130;
	changed = 0;
	count = 0;
	sum = 0.0f;
	for (y = 0; y < 8; y++) {
		for (x = 0; x < 8; x++) {
			box = d3_BuildFloorChunkBounds(floor, cell - 0x50, x, y);
			cell[0x12] = d3_TestBoxAgainstFrustum(box, (float*) cell, (float*) (cell + 4));
			if (cell[0x12] & 0x40) {
				cell[0x0e] = 0;
			}
			else {
				*(float*) cell += 16.0f;
				cell[0x0e] = 1;
				*(float*) (cell + 4) += 16.0f;
				cx = box[0];
				cy = box[1];
				cz = box[2];
				for (k = 1; k < 8; k++) {
					cx += box[k * 20 + 0];
					cy += box[k * 20 + 1];
					cz += box[k * 20 + 2];
				}
				cx *= 0.125f;
				count++;
				cy *= 0.125f;
				cz *= 0.125f;
				*(float*) (cell - 0x50) = cx;
				*(float*) (cell - 0x4c) = cy;
				*(float*) (cell - 0x48) = cz;
				*(float*) (cell - 4) = (float) sqrt(cz * cz + cy * cy + cx * cx);
				sum += *(float*) (cell - 4);
			}
			cell += 0x64;
		}
	}
	cell = floor + 0x13e;
	for (y = 0; y < 8; y++) {
		for (x = 0; x < 8;) {
			if ((unsigned char) cell[0] > 0) {
				cell[0] = d3_SelectFloorChunkLod(floor, cell - 0x5e, sum, count);
				if ((unsigned char) cell[0] > 0) {
					if (x > 0) {
						if ((cell[0] == 4 && cell[-0x64] == 1) || (cell[0] == 1 && cell[-0x64] == 4)) {
							cell[0] = 2;
						}
					}
					if (y > 0) {
						if ((cell[0] == 4 && cell[-0x320] == 1) || (cell[0] == 1 && cell[-0x320] == 4)) {
							cell[0] = 2;
						}
					}
					minLod = 1 << (((D3_FLOOR_GOLD*) floor)->chunkRenderModeFlags & 0xf);
					if (minLod <= (unsigned char) cell[0]) {
						minLod = (unsigned char) cell[0];
					}
					cell[0] = (char) minLod;
				}
			}
			if (cell[0] != cell[1]) {
				changed = 1;
			}
			x++;
			cell += 0x64;
		}
	}
	return changed;
}
