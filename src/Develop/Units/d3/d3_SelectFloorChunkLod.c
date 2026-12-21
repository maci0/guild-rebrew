#include "Develop/Units/d3/d3_floor_chunk_gold.h"
#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_floor_tl.h"

/* SIZE 0x1 */
typedef struct State {
	unsigned char lo : 2;
	unsigned char st : 3;
	unsigned char hi : 3;
} State;

#if defined(REBREW_GOLD)
/* The b + (a + s) grouping keeps s on the FPU stack across both compares. */

/* ADDRESS: GOLD 0x0043fee0 */
/* ADDRESS: GOLDDE 0x0043fee0 */
char d3_SelectFloorChunkLod(char* a, char* b, int unused, int n)
{
	float t;
	float s;
	char r;
	char prev;

	if (((State*) &((D3_FLOOR_GOLD*) a)->renderFlags)->st != 0) {
		return ((State*) &((D3_FLOOR_GOLD*) a)->renderFlags)->st;
	}
	if (*(int*) (a + 0x24) == 0) {
		return 0;
	}
	t = *(float*) (b + 0x4c) / *(float*) (a + 0xa0);
	s = (40.0f - n) * 0.4f;
	if (t > *(float*) (b + 0x48) + (((D3_FLOOR_GOLD*) a)->coarseLodDistance + s)) {
		r = 4;
	}
	else if (t > *(float*) (b + 0x48) + (((D3_FLOOR_GOLD*) a)->mediumLodDistance + s)) {
		r = 2;
	}
	else {
		r = 1;
	}
	prev = ((D3_FLOOR_CHUNK_GOLD*) b)->previousLodStep;
	if (prev != 0 && prev != -1 && r != prev) {
		((D3_FLOOR_CHUNK_GOLD*) b)->pendingLodStep = r;
		if (++((D3_FLOOR_CHUNK_GOLD*) b)->lodChangeFrames <= 8) {
			return prev;
		}
	}
	((D3_FLOOR_CHUNK_GOLD*) b)->lodChangeFrames = 0;
	return r;
}
#else
/* ADDRESS: GOLDTL 0x0043bc30 */
char d3_SelectFloorChunkLod(char* floor, char* cell, int unused, int n)
{
	float t;
	float s;
	char r;
	char prev;

	if (((State*) &((D3_FLOOR_TL*) floor)->renderFlags)->st != 0) {
		return ((State*) &((D3_FLOOR_TL*) floor)->renderFlags)->st;
	}
	if (*(int*) (floor + 0x24) == 0) {
		return 0;
	}
	t = *(float*) (cell + 0x1dc) / ((D3_FLOOR_TL*) floor)->cellXAxisX.f32;
	s = (40.0f - n) * 0.4f;
	if (t > ((D3_FLOOR_TL*) floor)->coarseLodDistance + *(float*) (cell + 0x1d8) + s) {
		r = 4;
	}
	else if (t > ((D3_FLOOR_TL*) floor)->mediumLodDistance + *(float*) (cell + 0x1d8) + s) {
		r = 2;
	}
	else {
		r = 1;
	}
	prev = cell[0x1ef];
	if (prev != 0 && prev != -1 && r != prev) {
		cell[0x1f0] = r;
		if (++*(int*) (cell + 0x1e8) <= 8) {
			return prev;
		}
	}
	*(int*) (cell + 0x1e8) = 0;
	return r;
}
#endif
