#include "Develop/Units/d3/d3_object.h"
#include <string.h>
#include <math.h>

extern int* g_104336c;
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
extern int d3_ActiveScene;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char s_681664[];
extern char s_681658[];
extern char s_68149c[];

char* __cdecl d3sm_CreateMap(int* a1, int n, int a3);
void __cdecl gv_Free3Fields(char* p);
int __cdecl lc_GetBauplatzPrefix(int a1, char* out);
int __cdecl d3_TransformPoint(char* object, char* pos, float* result);
char __cdecl d3_VisitSceneObjects(char* scene, char* node, unsigned int flags, char (__cdecl* cb)(char*, char*), char* ctx);
char* __cdecl d3_FindSceneObject(char* o, int flags, char* ptr, char* name);
char __cdecl d3sm_3D2SuperMap(char* map, float* pos, int* x, int* y, int* z);
/* ADDRESS: GOLDTL 0x004bd4e0 */
/* ADDRESS: GOLDDE 0x004ab060 */
int __cdecl rd_ConnectBuildingToSupermap(int sceneObjectArg, int typeIdArg)
{
	char name[0x40];
	char ctx[0x54];


	float pos[4];
	float ox1;
	float oy1;
	float ox2;
	float oy2;
	float dx;
	float dy;
	float rate;
	float step;
	int count;
	int i;
	int j;
	int k;
	char* box;
	char* map;
	char* dst;
	char* p;
	char c;
	int n;
	int d;

	rd_SupermapScenePtr = g_104336c;
	if (g_104336c == 0) {
		return 0;
	}
	rd_SupermapPathMap = d3sm_CreateMap(g_104336c, *g_104336c, 2);
	if (rd_SupermapPathMap == 0) {
		return 0;
	}
	rd_SupermapNodeKindA = -1;
	rd_SupermapNodeKindB = -1;
	k = 0;
	n = 0;
	do {
		p = (char*) (rd_SupermapScenePtr) + 0x7e24 + n;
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
	i = lc_GetBauplatzPrefix(typeIdArg, ctx);
	if (i == 0) {
		gv_Free3Fields(rd_SupermapPathMap);
		return 0;
	}
	pos[0] = 0.0f;
	pos[1] = 0.0f;
	pos[2] = 0.0f;
	d3_TransformToObjectSpace((char*) sceneObjectArg, pos, (float*)(ctx + 0x40));
	*(int*) (ctx + 0x50) = 0;
	d3_VisitSceneObjects((char*) d3_ActiveScene, 0, 0x180, d3_MatchObjectByNameAndPos, ctx);
	if (*(int*) (ctx + 0x50) == 0) {
		gv_Free3Fields(rd_SupermapPathMap);
		return 0;
	}
	box = rd_GetBKSize(*(char**) (ctx + 0x50));
	if (box == 0) {
		gv_Free3Fields(rd_SupermapPathMap);
		return 0;
	}
	pos[0] = *(float*) (rd_SupermapScenePtr + 0x18) + *(float*) (box + 0x40);
	pos[1] = *(float*) (box + 0x44);
	pos[2] = *(float*) (rd_SupermapScenePtr + 0x1e) + *(float*) (box + 0x48);
	rd_ProjectWorldToSupermap(&oy1, &ox1, pos, *(char**)(ctx + 0x50), (char**) &rd_SupermapScenePtr);
	pos[0] = *(float*) (box + 0x50) - *(float*) (rd_SupermapScenePtr + 0x18);
	pos[1] = *(float*) (box + 0x44);
	pos[2] = *(float*) (rd_SupermapScenePtr + 0x1e) + *(float*) (box + 0x48);
	rd_ProjectWorldToSupermap(&oy2, &ox2, pos, *(char**)(ctx + 0x50), (char**) &rd_SupermapScenePtr);
	if (ai_FindPathFromNearestWalkable((int)&rd_SupermapScenePtr, oy1, ox1, -1, -1) == 0) {
        gv_Free3Fields(rd_SupermapPathMap);
        return 0;
    }
	memcpy((char*) rd_SupermapPathOutputBuf, (char*) rd_SupermapScratchBuf, 0x800);


	rd_SupermapPathLength = rd_SupermapSubpathLength;
	if (ai_FindPathFromNearestWalkable((int) &rd_SupermapScenePtr, oy2, ox2, -1, -1) == 0) {
		gv_Free3Fields(rd_SupermapPathMap);
		return 0;
	}
	if (rd_SupermapPathLength > rd_SupermapSubpathLength) {
		if (rd_SupermapPathLength >= 5) {
			memcpy((char*) rd_SupermapPathOutputBuf, (char*) rd_SupermapScratchBuf, 0x800);
			rd_SupermapPathLength = rd_SupermapSubpathLength;
		} else {
			memcpy((char*) rd_SupermapPathOutputBuf + rd_SupermapPathLength * 2, (char*) rd_SupermapScratchBuf, 0x800);
			rd_SupermapPathLength += rd_SupermapSubpathLength;
		}
	} else if (rd_SupermapPathLength < 5) {
		memcpy((char*) rd_SupermapPathOutputBuf + rd_SupermapPathLength * 2, (char*) rd_SupermapScratchBuf, 0x800);
		rd_SupermapPathLength += rd_SupermapSubpathLength;
	}
	dy = oy2 - oy1;
	dx = ox2 - ox1;
	if (fabs(dy) > fabs(dx)) {
		rate = (dx / fabs(dy));
		step = (dy > 0.0f) ? 1.0f : -1.0f;
		if ((int) oy1 != (int) oy2) {
			do {
				rd_SupermapPathOutputBuf[rd_SupermapPathLength * 2] = (int) oy1;
				rd_SupermapPathOutputBuf[rd_SupermapPathLength * 2 + 1] = (int) ox1;
				rd_SupermapPathLength++;
				map = *(char**) (rd_SupermapPathMap + 0x24);
				*(int*) (map + ((int) ox1 * *rd_SupermapScenePtr + (int) oy1) * 0x1c) = 6;
				oy1 += step;
				ox1 += rate;
			} while ((int) oy1 != (int) oy2);
		}
	} else {
		rate = (dy / fabs(dx));
		step = (dx > 0.0f) ? 1.0f : -1.0f;
		if ((int) ox1 != (int) ox2) {
			do {
				rd_SupermapPathOutputBuf[rd_SupermapPathLength * 2] = (int) oy1;
				rd_SupermapPathOutputBuf[rd_SupermapPathLength * 2 + 1] = (int) ox1;
				rd_SupermapPathLength++;
				map = *(char**) (rd_SupermapPathMap + 0x24);
				*(int*) (map + ((int) ox1 * *rd_SupermapScenePtr + (int) oy1) * 0x1c) = 6;
				ox1 += step;
				oy1 += rate;
			} while ((int) ox1 != (int) ox2);
		}
	}
	dst = d3_FindSceneObject((char*) sceneObjectArg, 0x100, 0, s_68149c);
	if (dst == 0) {
		dst = (char*) sceneObjectArg;
	}
	d3_TransformPoint(dst, dst + 0x4c, pos);
	i = 0;
	j = 0;
	if (d3sm_3D2SuperMap(rd_SupermapPathMap, pos, &i, &j, 0) != 0) {
		if (ai_FindPathFromNearestWalkable((int) &rd_SupermapScenePtr, i, j, -1, -1) != 0) {
			gv_Free3Fields(rd_SupermapPathMap);
			if (d2_CityMapWidth >= 0x780) {
					for (n = 0; n < rd_SupermapPathLength; n++) {
						map = *(char**) (rd_SupermapScenePtr + 5);
						*(map + (unsigned int) rd_SupermapPathOutputBuf[n * 2 + 1] * *rd_SupermapScenePtr + (unsigned int) rd_SupermapPathOutputBuf[n * 2]) = (unsigned char) rd_SupermapNodeKindB;
					}
					for (n = 0; n < rd_SupermapSubpathLength; n++) {
						map = *(char**) (rd_SupermapScenePtr + 5);
						*(map + (unsigned int) rd_SupermapScratchBuf[n * 2 + 1] * *rd_SupermapScenePtr + (unsigned int) rd_SupermapScratchBuf[n * 2]) = (unsigned char) rd_SupermapNodeKindB;
					}
				} else {
					p = (char*) rd_SupermapPathOutputBuf;
					for (n = 0; n < rd_SupermapPathLength; n++, p += 2) {
						for (k = -1; k < 2; k++) {
							for (i = -1; i < 2; i++) {
								map = *(char**) (rd_SupermapScenePtr + 5);
								*(map + ((unsigned int) (unsigned char) p[1] + k) * *rd_SupermapScenePtr + (unsigned int) (unsigned char) p[0] + i) = (unsigned char) rd_SupermapNodeKindB;
							}
						}
					}
					p = (char*) rd_SupermapScratchBuf;
					for (n = 0; n < rd_SupermapSubpathLength; n++, p += 2) {
						for (k = -1; k < 2; k++) {
							for (i = -1; i < 2; i++) {
								map = *(char**) (rd_SupermapScenePtr + 5);
								*(map + ((unsigned int) (unsigned char) p[1] + k) * *rd_SupermapScenePtr + (unsigned int) (unsigned char) p[0] + i) = (unsigned char) rd_SupermapNodeKindB;
							}
						}
					}
				}
			if ((g_1043698 & 2) == 0) {
				d3_FloorGeometryDirty = 1;
			}
			return 1;
		}
	}
	gv_Free3Fields(rd_SupermapPathMap);
	return 0;
}
