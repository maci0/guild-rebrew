#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_floor_gold.h"
#include "Develop/Units/d3/d3_floor_tl.h"
#ifdef REBREW_GOLD
char d3_VisitSceneObjectsUntilStopped(
	char* scene,
	char* node,
	unsigned int flags,
	char (*callback)(char*, void*),
	void* context
);
char d3_InvalidateObjectState(char* a, char b);
void d3_ResetSkyDomeVertices(char*, char);
/* ADDRESS: GOLD 0x0043b6e0 */
/* ADDRESS: GOLDDE 0x0043b6e0 */
void d3_InvalidateSceneRenderCache(unsigned char a)
{
	d3_VisitSceneObjectsUntilStopped(
		*(char**) &d3_ActiveScene,
		0,
		0x1ff,
		(char (*)(char*, void*)) d3_InvalidateObjectState,
		(void*) (unsigned int) a
	);
	if (*(void**) &d3_ActiveSky != 0) {
		d3_ResetSkyDomeVertices(*(void**) &d3_ActiveSky, 0);
	}
	if (*(char**) &d3_CurrentFloor != 0) {
		(*(D3_FLOOR_GOLD**) &d3_CurrentFloor)->renderFlags.c |= 1;
	}
	if (*(char**) 0x633448 != 0 && *(char**) (*(char**) 0x633448 + 0x1ec) != 0) {
		*(int*) (*(char**) (*(char**) 0x633448 + 0x1ec) + 0x100) = 0;
		*(int*) (*(char**) (*(char**) 0x633448 + 0x1ec) + 0xfc) = 0;
		(*(unsigned char**) 0x633448)[0x210] |= 4;
		(*(unsigned char**) 0x633448)[0x213] &= 0xfe;
		*(int*) 0xfb925c = 0;
		*(int*) 0xfb9220 = 0;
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
