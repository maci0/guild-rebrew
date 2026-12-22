#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
char* gm_StartFilteredEntitySearch(int, int);
char* gm_AddObjekt(void);
char* gm_FindNextFilteredEntity(void);
void gm_UpdateBuildingSmokeEffect(char*);
#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(char* scene, int node, int flags, void* callback, void* context);
#endif
#include "Develop/Units/d3/d3_gold_scene_visit.h"
void d3sm_Rebuild(int, int);

#if defined(REBREW_GOLD)
#define WORLD_OBJ_FLAGS_OFF 0x212
#define WORLD_OBJ_FLAGS_MASK 0xf7
#define WORLD_OBJ_FLAGS_OR 4
#else
#define WORLD_OBJ_FLAGS_OFF 0x216
#define WORLD_OBJ_FLAGS_MASK 0xfd
#define WORLD_OBJ_FLAGS_OR 1
#endif

/* ADDRESS: GOLDDETL 0x004ff980 */
/* ADDRESS: GOLDDE 0x00511790 */
void d3_RebuildWorldScene(void)
{
	char* e;
	char* o;

	for (e = gm_StartFilteredEntitySearch(1, 6); e != 0; e = gm_FindNextFilteredEntity()) {
		o = ((BUILDING_RECORD*) e)->scene_object.p;
		if (o != 0) {
			o[WORLD_OBJ_FLAGS_OFF] = (o[WORLD_OBJ_FLAGS_OFF] & WORLD_OBJ_FLAGS_MASK) | WORLD_OBJ_FLAGS_OR;
			gm_UpdateBuildingSmokeEffect(e);
		}
	}
	d3_VisitSceneObjects(((char*) d3_ActiveScene), 0, 0x40, (void*) d3_ClassifyBuildingSceneObject, 0);
	d3_RebuildSceneQuadtreeAndLighting();
	d3_ReleaseUnusedSceneObjects();
	d3sm_Rebuild(*(int*) (((char*) d3_ActiveScene) + 0xb0), d3_CurrentFloor);
}
