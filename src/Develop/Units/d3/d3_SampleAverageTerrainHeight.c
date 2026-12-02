char __cdecl d3sm_3D2SuperMap(char* map, float* pos, int* col, int* row, float* height);
#include "Develop/DieGildeAddOn/game/game_data.h"
#if defined(REBREW_GOLD)
extern float flt_0_0;
char __cdecl d3_SampleHeightmap(float*, float*, int*, int*, float*);
#define d3sm_3D2SuperMap(m, p, c, r, h) d3_SampleHeightmap((float*) (m), p, c, r, h)
#define D3_AVERAGE_HEIGHT_FACTOR 0x5eb918
#define D3_EMPTY_HEIGHT (&flt_0_0)
#elif defined(REBREW_GOLDDE)
/* German twin GOLDDE 0x4122c0 reads 0x615958 and 0x6157c8 where the English twin reads 0x662a38 and 0x6628a8 (D18) */
#define D3_AVERAGE_HEIGHT_FACTOR 0x615958
#define D3_EMPTY_HEIGHT 0x6157c8
#else
#define D3_AVERAGE_HEIGHT_FACTOR 0x662a38
#define D3_EMPTY_HEIGHT 0x6628a8
#endif

/* ADDRESS: GOLDTL 0x00413d10 */
/* ADDRESS: GOLDDE 0x004122c0 */
/* ADDRESS: GOLD 0x00412550 */
float __cdecl d3_SampleAverageTerrainHeight(float* pos)
{
	char* world;
	char* map;
	int col;
	float height;
	int row;
	float acc;
	int width;
	int k;
	int dx;
	int off;

	acc = 0.0f;
	world = (char*) d3_ActiveScene;
	if (world != 0) {
		map = *(char**) (world + 0xb0);
		if (map != 0) {
			if (d3sm_3D2SuperMap(map, pos, &col, &row, &height) != 0) {
				k = -4;
				width = *(int*) (map + 0x20);
				off = (row - 4) * width;
				do {
					for (dx = -4; dx < 4; dx = dx + 1) {
						if (row + k < width - 1 && dx + col < width - 1 && row + k > 0 && dx + col > 0) {
							acc = acc + ((float) *(unsigned char*) (*(char**) (map + 0x28) + col + off + dx) * *(float*) (map + 0x14) + *(float*) (map + 4));
						} else {
							acc = acc + height;
						}
					}
					k = k + 1;
					off = off + width;
				} while (k < 4);
				acc = acc * *(float*) D3_AVERAGE_HEIGHT_FACTOR;
			}
			return acc;
		}
	}
	return *(float*) D3_EMPTY_HEIGHT;
}
