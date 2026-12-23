#include "Develop/Units/d3/d3_object.h"

#include <math.h>
#include <string.h>

extern int* rd_SupermapSceneSource;
extern int g_1043698;
extern char g_fd7f78;
extern char str_dummy_TUER[];
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char s_681664[];
extern char s_681658[];
extern char s_68149c[];

char* d3sm_CreateMap(int* floor, int n, int mode);
void d3sm_Destroy(char* p);
int lc_GetBauplatzPrefix(int key, char* out);
int d3_TransformPoint(char* object, char* pos, float* result);
char d3_VisitSceneObjects(char* scene, char* node, unsigned int flags, char (*cb)(char*, char*), char* ctx);
char* d3_FindSceneObject(char* rootObj, int flags, char* ptr, char* name);
char d3sm_3D2SuperMap(char* map, float* pos, int* x, int* y, int* z);
void d3_BuildFloorGeometry(char* scene);

/* One map cell (stride 0x1c). */
typedef struct SupermapCell {
	int kind;
	int unknown_04[6];
} SupermapCell;

/* The path-search context that starts at rd_SupermapScenePtr. */
typedef struct SupermapContext {
	int* scene;
	char* map;
	int nodeKindB;
	int nodeKindA;
	unsigned char subpath[0x800];
	int pathLength;
	unsigned char path[0x800];
	int subpathLength;
} SupermapContext;

#define SUPERMAP ((SupermapContext*) &rd_SupermapScenePtr)
/* ADDRESS: GOLDTL 0x004bd4e0 */
/* ADDRESS: GOLDDETL 0x004ab060 */
/* ADDRESS: GOLDDE 0x004bcc20 */
/* ADDRESS: GOLD 0x004bcc20 */
int rd_ConnectBuildingToSupermap(int sceneObjectArg, int typeIdArg)
{
	char name[0x40];
	char ctx[0x54];

	int j;
	int i;
	float step;
	float px;
	float pz;
	float t;
	float pos[4];
	float ox2;
	float oy2;
	float oy1;
	float dx;
	float dy;
	float ox1;
	int count;
	int k;
	char* box;
	char* map;
	char* dst;
	char* p;
	char c;
	int n;
	int d;

	SUPERMAP->scene = rd_SupermapSceneSource;
	if (rd_SupermapSceneSource == 0) {
		return 0;
	}
	SUPERMAP->map = d3sm_CreateMap(rd_SupermapSceneSource, *rd_SupermapSceneSource, 2);
	if (SUPERMAP->map == 0) {
		return 0;
	}
	SUPERMAP->nodeKindA = -1;
	SUPERMAP->nodeKindB = -1;
	for (k = 0; k < 8; k++) {
#if defined(REBREW_GOLD)
		strcpy(name, (char*) SUPERMAP->scene + 0x1a64 + k * 0x40);
#else
		strcpy(name, (char*) SUPERMAP->scene + 0x7e24 + k * 0x40);
#endif
		_strupr(name);
		if (strstr(name, s_681664) != 0) {
			SUPERMAP->nodeKindB = k;
		}
		if (strstr(name, s_681658) != 0) {
			SUPERMAP->nodeKindA = k;
		}
	}
	if (SUPERMAP->nodeKindA == -1) {
		SUPERMAP->nodeKindA = 1;
	}
	if (SUPERMAP->nodeKindB == -1) {
		SUPERMAP->nodeKindB = 2;
	}
	rd_AddUnusedBauplatzToSupermap((int) &rd_SupermapScenePtr);
	if (lc_GetBauplatzPrefix(typeIdArg, ctx) == 0) {
		d3sm_Destroy(SUPERMAP->map);
		return 0;
	}
	pos[0] = 0.0f;
	pos[1] = 0.0f;
	pos[2] = 0.0f;
	d3_TransformToObjectSpace((char*) sceneObjectArg, pos, (float*) (ctx + 0x40));
	*(int*) (ctx + 0x50) = 0;
	d3_VisitSceneObjects((char*) d3_ActiveScene, 0, 0x180, d3_MatchObjectByNameAndPos, ctx);
	if (*(int*) (ctx + 0x50) == 0) {
		d3sm_Destroy(SUPERMAP->map);
		return 0;
	}
	box = rd_GetBKSize(*(char**) (ctx + 0x50));
	if (box == 0) {
		d3sm_Destroy(SUPERMAP->map);
		return 0;
	}
#if defined(REBREW_GOLD)
	t = *(float*) (SUPERMAP->scene + 0x28) + *(float*) (box + 0x40);
#else
	t = *(float*) (SUPERMAP->scene + 0x18) + *(float*) (box + 0x40);
#endif
	pos[0] = t;
	t = *(float*) (box + 0x44);
	pos[1] = t;
#if defined(REBREW_GOLD)
	t = *(float*) (SUPERMAP->scene + 0x2e) + *(float*) (box + 0x48);
#else
	t = *(float*) (SUPERMAP->scene + 0x1e) + *(float*) (box + 0x48);
#endif
	pos[2] = t;
	rd_ProjectWorldToSupermap(&oy1, &ox1, pos, *(char**) (ctx + 0x50), (char**) &rd_SupermapScenePtr);
#if defined(REBREW_GOLD)
	t = *(float*) (box + 0x50) - *(float*) (SUPERMAP->scene + 0x28);
#else
	t = *(float*) (box + 0x50) - *(float*) (SUPERMAP->scene + 0x18);
#endif
	pos[0] = t;
	t = *(float*) (box + 0x44);
	pos[1] = t;
#if defined(REBREW_GOLD)
	t = *(float*) (SUPERMAP->scene + 0x2e) + *(float*) (box + 0x48);
#else
	t = *(float*) (SUPERMAP->scene + 0x1e) + *(float*) (box + 0x48);
#endif
	pos[2] = t;
	rd_ProjectWorldToSupermap(&oy2, &ox2, pos, *(char**) (ctx + 0x50), (char**) &rd_SupermapScenePtr);
	if (ai_FindPathFromNearestWalkable((int) &rd_SupermapScenePtr, oy1, ox1, -1, -1) == 0) {
		d3sm_Destroy(SUPERMAP->map);
		return 0;
	}
	memcpy(SUPERMAP->path, SUPERMAP->subpath, 0x800);
	SUPERMAP->pathLength = SUPERMAP->subpathLength;
	if (ai_FindPathFromNearestWalkable((int) &rd_SupermapScenePtr, oy2, ox2, -1, -1) == 0) {
		d3sm_Destroy(SUPERMAP->map);
		return 0;
	}
	if (SUPERMAP->pathLength > SUPERMAP->subpathLength) {
		if (SUPERMAP->pathLength >= 5) {
			memcpy(SUPERMAP->path, SUPERMAP->subpath, 0x800);
			SUPERMAP->pathLength = SUPERMAP->subpathLength;
		}
		else {
			memcpy(&SUPERMAP->path[SUPERMAP->pathLength * 2], SUPERMAP->subpath, 0x800);
			SUPERMAP->pathLength += SUPERMAP->subpathLength;
		}
	}
	else if (SUPERMAP->pathLength < 5) {
		memcpy(&SUPERMAP->path[SUPERMAP->pathLength * 2], SUPERMAP->subpath, 0x800);
		SUPERMAP->pathLength += SUPERMAP->subpathLength;
	}
	dy = oy2 - oy1;
	dx = ox2 - ox1;
	if (fabs(dy) > fabs(dx)) {
		dx = dx / fabs(dy);
		step = (dy > 0.0f) ? 1.0f : -1.0f;
		px = oy1;
		pz = ox1;
		while ((int) px != (int) oy2) {
			SUPERMAP->path[SUPERMAP->pathLength * 2] = (unsigned char) px;
			SUPERMAP->path[SUPERMAP->pathLength * 2 + 1] = (unsigned char) pz;
			SUPERMAP->pathLength++;
			(*(SupermapCell**) (SUPERMAP->map + 0x24))[(int) pz * *SUPERMAP->scene + (int) px].kind = 6;
			px += step;
			pz += dx;
		}
	}
	else {
		dy = dy / fabs(dx);
		step = (dx > 0.0f) ? 1.0f : -1.0f;
		px = oy1;
		pz = ox1;
		while ((int) pz != (int) ox2) {
			SUPERMAP->path[SUPERMAP->pathLength * 2] = (unsigned char) px;
			SUPERMAP->path[SUPERMAP->pathLength * 2 + 1] = (unsigned char) pz;
			SUPERMAP->pathLength++;
			(*(SupermapCell**) (SUPERMAP->map + 0x24))[(int) pz * *SUPERMAP->scene + (int) px].kind = 6;
			px += dy;
			pz += step;
		}
	}
#if defined(REBREW_GOLD)
	dst = d3_FindSceneObject((char*) sceneObjectArg, 0x100, 0, str_dummy_TUER);
#else
	dst = d3_FindSceneObject((char*) sceneObjectArg, 0x100, 0, s_68149c);
#endif
	if (dst == 0) {
		dst = (char*) sceneObjectArg;
	}
	d3_TransformPoint(dst, dst + 0x4c, pos);
	if (d3sm_3D2SuperMap(SUPERMAP->map, pos, &i, &j, 0) == 0) {
		d3sm_Destroy(SUPERMAP->map);
		return 0;
	}
	if (ai_FindPathFromNearestWalkable((int) &rd_SupermapScenePtr, i, j, -1, -1) == 0) {
		d3sm_Destroy(SUPERMAP->map);
		return 0;
	}
	{
		d3sm_Destroy(SUPERMAP->map);
		if (d2_CityMapWidth >= 0x780) {
			for (n = 0; n < SUPERMAP->pathLength; n++) {
				*(*(char**) (SUPERMAP->scene + 5) + (unsigned int) SUPERMAP->path[n * 2 + 1] * *SUPERMAP->scene +
				  (unsigned int) SUPERMAP->path[n * 2]) = (unsigned char) SUPERMAP->nodeKindB;
			}
			for (n = 0; n < SUPERMAP->subpathLength; n++) {
				*(*(char**) (SUPERMAP->scene + 5) + (unsigned int) SUPERMAP->subpath[n * 2 + 1] * *SUPERMAP->scene +
				  (unsigned int) SUPERMAP->subpath[n * 2]) = (unsigned char) SUPERMAP->nodeKindB;
			}
		}
		else {
			n = 0;
			if (SUPERMAP->pathLength > 0) {
				p = (char*) SUPERMAP->path;
				do {
					for (d = -1; d < 2; d++) {
						for (count = -1; count < 2; count++) {
							map = *(char**) (SUPERMAP->scene + 5);
							*(map + ((unsigned int) (unsigned char) p[1] + d) * *SUPERMAP->scene +
							  (unsigned int) (unsigned char) p[0] + count) = (unsigned char) SUPERMAP->nodeKindB;
						}
					}
					n++;
					p += 2;
				} while (n < SUPERMAP->pathLength);
			}
			n = 0;
			if (SUPERMAP->subpathLength > 0) {
				p = (char*) SUPERMAP->subpath;
				do {
					for (d = -1; d < 2; d++) {
						for (count = -1; count < 2; count++) {
							map = *(char**) (SUPERMAP->scene + 5);
							*(map + ((unsigned int) (unsigned char) p[1] + d) * *SUPERMAP->scene +
							  (unsigned int) (unsigned char) p[0] + count) = (unsigned char) SUPERMAP->nodeKindB;
						}
					}
					n++;
					p += 2;
				} while (n < SUPERMAP->subpathLength);
			}
		}
#if defined(REBREW_GOLD)
		if ((g_fd7f78 & 2) == 0) {
			d3_BuildFloorGeometry((char*) SUPERMAP->scene);
		}
#else
		if ((g_1043698 & 2) == 0) {
			d3_FloorGeometryDirty = 1;
		}
#endif
		return 1;
	}
}
