/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

/* SIZE 0x8038 */
struct D3_FLOOR_HEADER {
	int kind;
	char pad[0x8032];
	unsigned char lo : 2;
	unsigned char mode : 3;
};

extern char tp_ch_PathGrid[];

void d3_SelectSceneContext(int, int);
/* clang-format off */
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/DieGildeAddOn/loadsave/loadsave.h"
/* clang-format on */
#if !defined(REBREW_GOLD)
int d3sm_CreateMap(struct D3_FLOOR_HEADER*, int, int);
#endif
#if !defined(REBREW_GOLD)
void d3_TraverseSceneObjects(int, int, int, void*);
#endif

#if defined(REBREW_GOLD)
struct D3SM;
struct D3_FLOOR_HEADER_GOLD {
	int kind;
	char pad[0x1c6c];
	unsigned char lo : 2;
	unsigned char mode : 3;
};
struct D3SM* d3sm_CreateMap(int, int, int);
char d3_TraverseSceneObjects(char*, char*, unsigned int, void (*)(char*));
void d3_SetFloorTextureResolution(unsigned int);
void d3_ApplyMatchingSceneBindings(char*);

/* Gold has a smaller floor layout and explicitly refreshes texture resolution. */
/* ADDRESS: GOLD 0x0051d300 */
/* ADDRESS: GOLDDE 0x0051d2d0 */
int d3_LoadSceneAndTerrain(void* stream)
{
	int save;

	d3_SelectSceneContext(1, 0);
	d3_DisposeSceneContext(0);
	d3_SelectSceneContext(0, 0);
	d3_LoadScene(0, stream, (SCENE_PROGRESS) d2_UpdateSceneLoadProgress);
	d3_SelectSceneContext(1, 0);
	d3_SelectSceneContext(0, 0);
	/* NOLINTNEXTLINE(bugprone-branch-clone): the native code repeats this branch body; merging the branches changes the jump layout */
	if (((struct D3_FLOOR_HEADER_GOLD*) d3_CurrentFloor)->kind == 0x80) {
		*(struct D3SM**) tp_ch_PathGrid = d3sm_CreateMap(d3_CurrentFloor, 0x100, 2);
	}
	else if (((struct D3_FLOOR_HEADER_GOLD*) d3_CurrentFloor)->kind == 0x40) {
		*(struct D3SM**) tp_ch_PathGrid = d3sm_CreateMap(d3_CurrentFloor, 0x80, 2);
	}
	else {
		*(struct D3SM**) tp_ch_PathGrid = d3sm_CreateMap(d3_CurrentFloor, 0x100, 2);
	}
	save = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 0);
	if (((struct D3_FLOOR_HEADER_GOLD*) d3_CurrentFloor) != 0) {
		((struct D3_FLOOR_HEADER_GOLD*) d3_CurrentFloor)->mode = d3_FloorDetailStep;
		d3_SetFloorTextureResolution(0x80);
	}
	d3_TraverseSceneObjects(*(char**) &d3_ActiveScene, 0, 0x1c0, d3_ApplyMatchingSceneBindings);
	d3_TraverseSceneObjects(*(char**) &d3_ActiveScene, 0, 0xc0, (void (*)(char*)) d3_ClearSceneObjectActiveFlag);
	d3_SelectSceneContext(save, 0);
	return 1;
}
#else
/* ADDRESS: GOLDDETL 0x0050b570 */
int d3_LoadSceneAndTerrain(void* stream)
{
	int save;

	d3_SelectSceneContext(1, 0);
	d3_DisposeSceneContext(0);
	d3_SelectSceneContext(0, 0);
	d3_LoadScene(0, stream, d2_UpdateSceneLoadProgress);
	d3_SelectSceneContext(1, 0);
	d3_SelectSceneContext(0, 0);
	/* NOLINTNEXTLINE(bugprone-branch-clone): the native code repeats this branch body; merging the branches changes the jump layout */
	if (((struct D3_FLOOR_HEADER*) d3_CurrentFloor)->kind == 0x80) {
		(*(int*) tp_ch_PathGrid) = d3sm_CreateMap(((struct D3_FLOOR_HEADER*) d3_CurrentFloor), 0x100, 2);
	}
	else if (((struct D3_FLOOR_HEADER*) d3_CurrentFloor)->kind == 0x40) {
		(*(int*) tp_ch_PathGrid) = d3sm_CreateMap(((struct D3_FLOOR_HEADER*) d3_CurrentFloor), 0x80, 2);
	}
	else {
		(*(int*) tp_ch_PathGrid) = d3sm_CreateMap(((struct D3_FLOOR_HEADER*) d3_CurrentFloor), 0x100, 2);
	}
	save = d3_CurrentContextIndex;
	d3_SelectSceneContext(0, 0);
	if (((struct D3_FLOOR_HEADER*) d3_CurrentFloor) != 0) {
		((struct D3_FLOOR_HEADER*) d3_CurrentFloor)->mode = d3_FloorDetailStep;
	}
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0x1c0, (void*) d3_BindBuildingSceneObjects);
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0xc0, (void*) d3_ClearSceneObjectActiveFlag);
	d3_SelectSceneContext(save, 0);
	return 1;
}
#endif
