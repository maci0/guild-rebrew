#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

// SIZE 0x8038
struct D3_FLOOR_HEADER {
	int kind;
	char pad[0x8032];
	unsigned char lo : 2;
	unsigned char mode : 3;
};

extern int d3_CurrentFloor;
extern char tp_ch_PathGrid[];
extern char g_699b08;
extern int d3_ActiveScene;



void __cdecl d3_SelectSceneContext(int, int);
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
int __cdecl d3sm_CreateMap(struct D3_FLOOR_HEADER*, int, int);
void __cdecl d3_TraverseSceneObjects(int, int, int, void*);

#if defined(REBREW_GOLD)
struct D3SM;
struct D3_FLOOR_HEADER_GOLD {
	int kind;
	char pad[0x1c6c];
	unsigned char lo : 2;
	unsigned char mode : 3;
};
struct D3SM* __cdecl d3sm_Create(int, int, int);
char __cdecl d3_VisitSceneNodes(char*, char*, unsigned int, void (__cdecl*)(char*));
void __cdecl d3_SetFloorTextureResolution(unsigned int);
void __cdecl d3_ApplyMatchingSceneBindings(char*);

/* Gold has a smaller floor layout and explicitly refreshes texture resolution. */
/* ADDRESS: GOLD 0x0051d300 */
int __cdecl d3_LoadSceneAndTerrain(void* stream)
{
	int save;

	d3_SelectSceneContext(1, 0);
	d3_DisposeSceneContext(0);
	d3_SelectSceneContext(0, 0);
	d3_LoadSceneStream(0, stream, (SCENE_PROGRESS) d2_UpdateSceneLoadProgress);
	d3_SelectSceneContext(1, 0);
	d3_SelectSceneContext(0, 0);
	if (((struct D3_FLOOR_HEADER_GOLD*) d3_CurrentFloor)->kind == 0x80) {
		*(struct D3SM**) tp_ch_PathGrid = d3sm_Create(d3_CurrentFloor, 0x100, 2);
	} else if (((struct D3_FLOOR_HEADER_GOLD*) d3_CurrentFloor)->kind == 0x40) {
		*(struct D3SM**) tp_ch_PathGrid = d3sm_Create(d3_CurrentFloor, 0x80, 2);
	} else {
		*(struct D3SM**) tp_ch_PathGrid = d3sm_Create(d3_CurrentFloor, 0x100, 2);
	}
	save = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 0);
	if (((struct D3_FLOOR_HEADER_GOLD*) d3_CurrentFloor) != 0) {
		((struct D3_FLOOR_HEADER_GOLD*) d3_CurrentFloor)->mode = *(unsigned char*) 0x61add8;
		d3_SetFloorTextureResolution(0x80);
	}
	d3_VisitSceneNodes(*(char**) &d3_ActiveScene, 0, 0x1c0, d3_ApplyMatchingSceneBindings);
	d3_VisitSceneNodes(*(char**) &d3_ActiveScene, 0, 0xc0, (void (__cdecl*)(char*)) 0x51d560);
	d3_SelectSceneContext(save, 0);
	return 1;
}
#else
/* ADDRESS: GOLDDE 0x0050b570 */
int __cdecl d3_LoadSceneAndTerrain(void* stream)
{
	int save;

	d3_SelectSceneContext(1, 0);
	d3_DisposeSceneContext(0);
	d3_SelectSceneContext(0, 0);
	d3_LoadScene(0, stream, d2_UpdateSceneLoadProgress);
	d3_SelectSceneContext(1, 0);
	d3_SelectSceneContext(0, 0);
	if (((struct D3_FLOOR_HEADER*)d3_CurrentFloor)->kind == 0x80) {
		(*(int*)tp_ch_PathGrid) = d3sm_CreateMap(((struct D3_FLOOR_HEADER*)d3_CurrentFloor), 0x100, 2);
	} else if (((struct D3_FLOOR_HEADER*)d3_CurrentFloor)->kind == 0x40) {
		(*(int*)tp_ch_PathGrid) = d3sm_CreateMap(((struct D3_FLOOR_HEADER*)d3_CurrentFloor), 0x80, 2);
	} else {
		(*(int*)tp_ch_PathGrid) = d3sm_CreateMap(((struct D3_FLOOR_HEADER*)d3_CurrentFloor), 0x100, 2);
	}
	save = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 0);
	if (((struct D3_FLOOR_HEADER*)d3_CurrentFloor) != 0) {
		((struct D3_FLOOR_HEADER*)d3_CurrentFloor)->mode = g_699b08;
	}
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x1c0, (void*) d3_BindBuildingSceneObjects);
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0xc0, (void*) d3_ClearSceneObjectActiveFlag);
	d3_SelectSceneContext(save, 0);
	return 1;
}
#endif
