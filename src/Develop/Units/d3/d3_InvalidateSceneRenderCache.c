#include "Develop/DieGildeAddOn/game/game_data.h"
#ifdef REBREW_GOLD
char __cdecl d3_VisitSceneObjectsUntilStopped(char*, char*, unsigned int, char (__cdecl*)(char*, void*), void*);
char __cdecl fcn_0043b670(char*, void*);
void __cdecl d3_ResetSkyDomeVertices(void*, int);
/* ADDRESS: GOLD 0x0043b6e0 */
void __cdecl d3_InvalidateSceneRenderCache(unsigned char a)
{
    d3_VisitSceneObjectsUntilStopped(*(char**) &d3_ActiveScene, 0, 0x1ff,
        fcn_0043b670, (void*)(unsigned int)a);
    if (*(void**)0x633dd4 != 0) {
        d3_ResetSkyDomeVertices(*(void**)0x633dd4, 0);
    }
    if (*(char**) &d3_CurrentFloor != 0) {
        (*(char**) &d3_CurrentFloor)[0x1c70] |= 1;
    }
    if (*(char**)0x633448 != 0 && *(char**)(*(char**)0x633448 + 0x1ec) != 0) {
        *(int*)(*(char**)(*(char**)0x633448 + 0x1ec) + 0x100) = 0;
        *(int*)(*(char**)(*(char**)0x633448 + 0x1ec) + 0xfc) = 0;
        (*(unsigned char**)0x633448)[0x210] |= 4;
        (*(unsigned char**)0x633448)[0x213] &= 0xfe;
        *(int*)0xfb925c = 0;
        *(int*)0xfb9220 = 0;
    }
}
#else
extern int d3_ActiveScene;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d3_CurrentFloor;

char __cdecl d3_InvalidateNodeRenderCacheCallback(void* p, int arg);
void __cdecl d3_VisitSceneObjects(int list, int a, int mask, char(__cdecl* fn)(void*, int), int arg);
void __cdecl d3_ResetSkyDomeNormals(int a, int b);

/* ADDRESS: GOLDTL 0x00438af0 */
/* ADDRESS: GOLDDE 0x00431cd0 */
void __cdecl d3_InvalidateSceneRenderCache(unsigned char a)
{
	d3_VisitSceneObjects(d3_ActiveScene, 0, 0x1ff, d3_InvalidateNodeRenderCacheCallback, a);
	if (d3_ActiveSky != 0) {
		d3_ResetSkyDomeNormals(d3_ActiveSky, 0);
	}
	if (((char*)d3_CurrentFloor) != 0) {
		((char*)d3_CurrentFloor)[0x8036] |= 1;
	}
}

#endif
