typedef struct D3_TERRAIN_HEIGHT_GRID {
	float worldOriginX;
	float worldOriginY;
	float worldOriginZ;
	int pad0c;
	float xStep;
	float heightScale;
	float zStep;
	int pad1c;
	int gridWidth;
	int pad24;
	unsigned char* heightSamples;
} D3_TERRAIN_HEIGHT_GRID;
/* SIZE 0x2c */

/* ADDRESS: GOLDDETL 0x004509e0 */
/* ADDRESS: GOLDDE 0x0045f100 */
char d3_GridPointToWorld(D3_TERRAIN_HEIGHT_GRID* g, int x, int z, float* out)
{
	if (g != 0 && x >= 0 && x < g->gridWidth && z >= 0 && z < g->gridWidth) {
		out[0] = x * g->xStep + g->worldOriginX;
		out[1] = g->heightSamples[g->gridWidth * z + x] * g->heightScale + g->worldOriginY;
		out[2] = z * g->zStep + g->worldOriginZ;
		return 1;
	}
	return 0;
}
