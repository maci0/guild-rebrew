#include "Develop/DieGildeAddOn/game/building_record.h"
extern int d3_ActiveScene;
extern int d3_CurrentFloor;



BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, int);
char* __cdecl gm_AddObjekt(void);
BUILDING_RECORD* __cdecl gm_FindNextFilteredEntity(void);
void __cdecl gm_UpdateBuildingSmokeEffect(char*);
void __cdecl d3_VisitSceneObjects(char*, int, int, void*, void*);
char __cdecl d3_ClassifyBuildingSceneObject(char*);
void __cdecl d3_RebuildSceneQuadtreeAndLighting(void);
void __cdecl d3_ReleaseUnusedSceneObjects(void);
void __cdecl d3sm_Rebuild(int, int);

#if defined(REBREW_GOLD)
#define WORLD_OBJ_FLAGS_OFF 0x212
#define WORLD_OBJ_FLAGS_MASK 0xf7
#define WORLD_OBJ_FLAGS_OR 4
#else
#define WORLD_OBJ_FLAGS_OFF 0x216
#define WORLD_OBJ_FLAGS_MASK 0xfd
#define WORLD_OBJ_FLAGS_OR 1
#endif

/* ADDRESS: GOLDDE 0x004ff980 */
void __cdecl d3_RebuildWorldScene(void)
{
	char* e;
	char* o;

	for (e = gm_StartFilteredEntitySearch(1, 6); e != 0; e = gm_FindNextFilteredEntity()) {
		o = ((BUILDING_RECORD*) e)->f_61.p;
		if (o != 0) {
			o[WORLD_OBJ_FLAGS_OFF] = (o[WORLD_OBJ_FLAGS_OFF] & WORLD_OBJ_FLAGS_MASK) | WORLD_OBJ_FLAGS_OR;
			gm_UpdateBuildingSmokeEffect(e);
		}
	}
	d3_VisitSceneObjects(((char*)d3_ActiveScene), 0, 0x40, (void*) d3_ClassifyBuildingSceneObject, 0);
	d3_RebuildSceneQuadtreeAndLighting();
	d3_ReleaseUnusedSceneObjects();
	d3sm_Rebuild(*(int*) (((char*)d3_ActiveScene) + 0xb0), d3_CurrentFloor);
}
