

#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d3_ActiveScene;
extern int d3_CurrentFloor;
extern char g_67a42c[];

int __cdecl fcn_0064d41a(char*, char*, ...);
#ifdef REBREW_GOLD
void __cdecl fcn_00441db0(int);
char __cdecl d3_VisitSceneNodes(char*, char*, unsigned int, void*);
void __cdecl fcn_0043da00(void);
#else
void __cdecl d3_UniverseCleanupNoop(int);
void __cdecl d3_ReleaseTerrainSurfaces(int);
#endif

/* ADDRESS: GOLDDE 0x00433780 */
char __cdecl d3_DeinitUniverse(int flags)
{
	char buf[0x100];

	fcn_0064d41a(buf, g_67a42c, g_6b8008, d3_ActiveScene, d3_CurrentContextIndex, g_6b8058, flags);
#ifdef REBREW_GOLD
	if ((flags & 2) != 0 && d3_CurrentFloor != 0) {
		fcn_00441db0(d3_CurrentFloor);
	}
	if ((flags & 1) != 0) {
		d3_VisitSceneNodes((char*) d3_ActiveScene, 0, 0x1ff, (void*) fcn_0043da00);
	}
#else
	if (d3_CurrentFloor != 0) {
		if ((flags & 2) != 0) {
			d3_UniverseCleanupNoop(d3_CurrentFloor);
		}
		d3_ReleaseTerrainSurfaces(d3_CurrentFloor);
	}
#endif
	g_6b8058 = flags;
	return 1;
}
