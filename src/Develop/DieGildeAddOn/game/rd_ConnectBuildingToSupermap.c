#include "Develop/Units/d3/d3_object.h"

#include <math.h>
#include <string.h>

extern int* rd_SupermapSceneSource;
extern int* rd_SupermapScenePtr;
extern char* rd_SupermapPathMap;
extern int rd_SupermapNodeKindB;
extern int rd_SupermapNodeKindA;
extern int rd_SupermapPathLength;
extern int rd_SupermapSubpathLength;
extern unsigned char rd_SupermapScratchBuf[];
extern unsigned char rd_SupermapPathOutputBuf[];
extern int g_1043698;
extern int d3_FloorGeometryDirty;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char s_681664[];
extern char s_681658[];
extern char s_68149c[];

char* d3sm_CreateMap(int* floor, int n, int mode);
void gv_Free3Fields(char* p);
int lc_GetBauplatzPrefix(int key, char* out);
int d3_TransformPoint(char* object, char* pos, float* result);
char d3_VisitSceneObjects(char* scene, char* node, unsigned int flags, char (*cb)(char*, char*), char* ctx);
char* d3_FindSceneObject(char* rootObj, int flags, char* ptr, char* name);
char d3sm_3D2SuperMap(char* map, float* pos, int* x, int* y, int* z);
/* ADDRESS: GOLDTL 0x004bd4e0 */
/* ADDRESS: GOLDDETL 0x004ab060 */
int rd_ConnectBuildingToSupermap(int sceneObjectArg, int typeIdArg)
{
	char name[0x40];
	char ctx[0x54];

	int j;
	int i;
	float step;
	float rate;
	float pos[3];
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

	step = 0.0f;
	rd_SupermapScenePtr = rd_SupermapSceneSource;
	if (rd_SupermapSceneSource == 0) {
		return 0;
	}
	rd_SupermapPathMap = d3sm_CreateMap(rd_SupermapSceneSource, *rd_SupermapSceneSource, 2);
	if (rd_SupermapPathMap == 0) {
		return 0;
	}
	rd_SupermapNodeKindA = -1;
	rd_SupermapNodeKindB = -1;
	k = 0;
	n = 0;
	do {
		p = (char*) ((int) rd_SupermapScenePtr + n + 0x7e24);
		d = name - p;
		do {
			c = *p;
			p[d] = c;
			p++;
		} while (c);
		_strupr(name);
		if (strstr(name, s_681664) != 0) {
			rd_SupermapNodeKindB = k;
		}
		if (strstr(name, s_681658) != 0) {
			rd_SupermapNodeKindA = k;
		}
		n += 0x40;
		k++;
	} while (n < 0x200);
	if (rd_SupermapNodeKindA == -1) {
		rd_SupermapNodeKindA = 1;
	}
	if (rd_SupermapNodeKindB == -1) {
		rd_SupermapNodeKindB = 2;
	}
	rd_AddUnusedBauplatzToSupermap((int) &rd_SupermapScenePtr);
	if (lc_GetBauplatzPrefix(typeIdArg, ctx) == 0) {
		gv_Free3Fields(rd_SupermapPathMap);
		return 0;
	}
	pos[0] = 0.0f;
	pos[1] = 0.0f;
	pos[2] = 0.0f;
	d3_TransformToObjectSpace((char*) sceneObjectArg, pos, (float*) (ctx + 0x40));
	*(int*) (ctx + 0x50) = 0;
	d3_VisitSceneObjects((char*) d3_ActiveScene, 0, 0x180, d3_MatchObjectByNameAndPos, ctx);
	if (*(int*) (ctx + 0x50) == 0) {
		goto fail;
	}
	box = rd_GetBKSize(*(char**) (ctx + 0x50));
	if (box == 0) {
		gv_Free3Fields(rd_SupermapPathMap);
		return 0;
	}
	pos[0] = *(float*) (rd_SupermapScenePtr + 0x18) + *(float*) (box + 0x40);
	pos[1] = *(volatile float*) (box + 0x44);
	pos[2] = *(float*) (rd_SupermapScenePtr + 0x1e) + *(float*) (box + 0x48);
	rd_ProjectWorldToSupermap(&oy1, &ox1, pos, *(char**) (ctx + 0x50), (char**) &rd_SupermapScenePtr);
	pos[0] = *(float*) (box + 0x50) - *(float*) (rd_SupermapScenePtr + 0x18);
	pos[1] = *(volatile float*) (box + 0x44);
	pos[2] = *(float*) (rd_SupermapScenePtr + 0x1e) + *(float*) (box + 0x48);
	rd_ProjectWorldToSupermap(&oy2, &ox2, pos, *(char**) (ctx + 0x50), (char**) &rd_SupermapScenePtr);
	if (ai_FindPathFromNearestWalkable((int) &rd_SupermapScenePtr, oy1, ox1, -1, -1) == 0) {
		gv_Free3Fields(rd_SupermapPathMap);
		return 0;
	}
	memcpy((char*) rd_SupermapPathOutputBuf, (char*) rd_SupermapScratchBuf, 0x800);

	rd_SupermapPathLength = rd_SupermapSubpathLength;
	if (ai_FindPathFromNearestWalkable((int) &rd_SupermapScenePtr, oy2, ox2, -1, -1) == 0) {
		goto fail;
	}
	if (rd_SupermapPathLength > rd_SupermapSubpathLength) {
		if (rd_SupermapPathLength >= 5) {
			memcpy((char*) rd_SupermapPathOutputBuf, (char*) rd_SupermapScratchBuf, 0x800);
			rd_SupermapPathLength = rd_SupermapSubpathLength;
		}
		else {
			memcpy(rd_SupermapPathOutputBuf + rd_SupermapPathLength * 2, (char*) rd_SupermapScratchBuf, 0x800);
			rd_SupermapPathLength += rd_SupermapSubpathLength;
		}
	}
	else if (rd_SupermapPathLength < 5) {
		memcpy(rd_SupermapPathOutputBuf + rd_SupermapPathLength * 2, (char*) rd_SupermapScratchBuf, 0x800);
		rd_SupermapPathLength += rd_SupermapSubpathLength;
	}
	dy = oy2 - oy1;
	dx = ox2 - ox1;
	if (fabs(dy) > fabs(dx)) {
		rate = (dx / fabs(dy));
		step = ((oy2 - oy1) > 0.0f) ? 1.0f : -1.0f;
		dy = oy1;
		dx = ox1;
		k = rd_SupermapPathLength;
		if ((int) dy != (int) oy2) {
			do {
				rd_SupermapPathOutputBuf[k * 2] = (int) dy;
				(rd_SupermapPathOutputBuf + 1)[*(volatile int*) &rd_SupermapPathLength * 2] = (int) dx;
				rd_SupermapPathLength = ++k;
				map = *(char**) (rd_SupermapPathMap + 0x24);
				*(int*) (map + ((int) dx * *rd_SupermapScenePtr + (int) dy) * 0x1c) = 6;
				dy += step;
				dx += rate;
				k = rd_SupermapPathLength;
			} while ((int) dy != (int) oy2);
		}
	}
	else {
		rate = (dy / fabs(dx));
		step = (0.0f < (ox2 - ox1)) ? 1.0f : -1.0f;
		dy = oy1;
		dx = ox1;
		k = rd_SupermapPathLength;
		if ((int) dx != (int) ox2) {
			do {
				rd_SupermapPathOutputBuf[k * 2] = (int) dy;
				(rd_SupermapPathOutputBuf + 1)[*(volatile int*) &rd_SupermapPathLength * 2] = (int) dx;
				rd_SupermapPathLength = ++k;
				map = *(char**) (rd_SupermapPathMap + 0x24);
				*(int*) (map + ((int) dx * *rd_SupermapScenePtr + (int) dy) * 0x1c) = 6;
				dx += step;
				dy += rate;
				k = rd_SupermapPathLength;
			} while ((int) dx != (int) ox2);
		}
	}
	dst = d3_FindSceneObject((char*) sceneObjectArg, 0x100, 0, s_68149c);
	if (dst == 0) {
		dst = (char*) sceneObjectArg;
	}
	d3_TransformPoint(dst, dst + 0x4c, pos);
	if (d3sm_3D2SuperMap(rd_SupermapPathMap, pos, &i, &j, 0) == 0) {
		goto fail;
	}
	if (ai_FindPathFromNearestWalkable((int) &rd_SupermapScenePtr, i, j, -1, -1) == 0) {
		goto fail;
	}
	{
		gv_Free3Fields(rd_SupermapPathMap);
		if (d2_CityMapWidth >= 0x780) {
			for (n = 0; n < rd_SupermapPathLength; n++) {
				*(*(char**) (rd_SupermapScenePtr + 5) +
				  (unsigned int) rd_SupermapPathOutputBuf[n * 2 + 1] * *rd_SupermapScenePtr +
				  (unsigned int) rd_SupermapPathOutputBuf[n * 2]) = (unsigned char) rd_SupermapNodeKindB;
			}
			for (n = 0; n < rd_SupermapSubpathLength; n++) {
				*(*(char**) (rd_SupermapScenePtr + 5) +
				  (unsigned int) rd_SupermapScratchBuf[n * 2 + 1] * *rd_SupermapScenePtr +
				  (unsigned int) rd_SupermapScratchBuf[n * 2]) = (unsigned char) rd_SupermapNodeKindB;
			}
		}
		else {
			n = 0;
			if (rd_SupermapPathLength > 0) {
				p = (char*) rd_SupermapPathOutputBuf;
				do {
					for (d = -1; d < 2; d++) {
						for (count = -1; count < 2; count++) {
							map = *(char**) (rd_SupermapScenePtr + 5);
							*(map + ((unsigned int) (unsigned char) p[1] + d) * *rd_SupermapScenePtr +
							  (unsigned int) (unsigned char) p[0] + count) = (unsigned char) rd_SupermapNodeKindB;
						}
					}
					n++;
					p += 2;
				} while (n < rd_SupermapPathLength);
			}
			n = 0;
			if (rd_SupermapSubpathLength > 0) {
				p = (char*) rd_SupermapScratchBuf;
				do {
					for (d = -1; d < 2; d++) {
						for (count = -1; count < 2; count++) {
							map = *(char**) (rd_SupermapScenePtr + 5);
							*(map + ((unsigned int) (unsigned char) p[1] + d) * *rd_SupermapScenePtr +
							  (unsigned int) (unsigned char) p[0] + count) = (unsigned char) rd_SupermapNodeKindB;
						}
					}
					n++;
					p += 2;
				} while (n < rd_SupermapSubpathLength);
			}
		}
		if ((g_1043698 & 2) == 0) {
			d3_FloorGeometryDirty = 1;
		}
		return 1;
	}
fail:
	gv_Free3Fields(rd_SupermapPathMap);
	return 0;
}
