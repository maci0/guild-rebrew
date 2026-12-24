#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_floor_tl.h"
extern int d3_FrameVertexCount;
extern int d3s_BuildingPointCount;
extern int d3s_BuildingPolyCount;
#ifdef REBREW_GOLD
char d3_VisitSceneObjects(char* scene, char* node, unsigned int flags, char (*callback)(char*, void*), void* context);
char d3_InvalidateNodeRenderCacheCallback(char* a, char b);
void d3_ResetSkyDomeNormals(char*, char);
/* ADDRESS: GOLD 0x0043b6e0 */
/* ADDRESS: GOLDDE 0x0043b6e0 */
void d3_InvalidateSceneRenderCache(unsigned char a)
{
	d3_VisitSceneObjects(
		*(char**) &d3_ActiveScene,
		0,
		0x1ff,
		(char (*)(char*, void*)) d3_InvalidateNodeRenderCacheCallback,
		(void*) (unsigned int) a
	);
	if (*(void**) &d3_ActiveSky != 0) {
		d3_ResetSkyDomeNormals(*(void**) &d3_ActiveSky, 0);
	}
	if (*(char**) &d3_CurrentFloor != 0) {
		(*(D3_FLOOR_GOLD**) &d3_CurrentFloor)->renderFlags.c |= 1;
	}
	if (*(char**) &d3_FrameVertexCount != 0 && *(char**) (*(char**) &d3_FrameVertexCount + 0x1ec) != 0) {
		*(int*) (*(char**) (*(char**) &d3_FrameVertexCount + 0x1ec) + 0x100) = 0;
		*(int*) (*(char**) (*(char**) &d3_FrameVertexCount + 0x1ec) + 0xfc) = 0;
		(*(unsigned char**) &d3_FrameVertexCount)[0x210] |= 4;
		(*(unsigned char**) &d3_FrameVertexCount)[0x213] &= 0xfe;
		d3s_BuildingPolyCount = 0;
		d3s_BuildingPointCount = 0;
	}
}
#else

char d3_InvalidateNodeRenderCacheCallback(void* p, int arg);
void d3_VisitSceneObjects(int scene, int node, int mask, char (*callback)(void*, int), int arg);
void d3_ResetSkyDomeNormals(int a, int b);

/* ADDRESS: GOLDTL 0x00438af0 */
/* ADDRESS: GOLDDETL 0x00431cd0 */
void d3_InvalidateSceneRenderCache(unsigned char a)
{
	d3_VisitSceneObjects(d3_ActiveScene, 0, 0x1ff, d3_InvalidateNodeRenderCacheCallback, a);
	if (d3_ActiveSky != 0) {
		d3_ResetSkyDomeNormals(d3_ActiveSky, 0);
	}
	if (((char*) d3_CurrentFloor) != 0) {
		((D3_FLOOR_TL*) d3_CurrentFloor)->renderFlags |= 1;
	}
}

#endif
