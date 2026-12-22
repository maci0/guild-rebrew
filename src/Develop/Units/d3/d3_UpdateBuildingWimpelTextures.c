#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

/* SIZE 0x21c */
struct s_7f4ca0 {
	char pad[2];
	char kind;
	char pad2[0x51];
	int res;
	char pad3[0x1c4];
};

#include "Develop/DieGildeAddOn/game/entity_record.h"

void d3_SelectSceneContext(int, int);
char* gm_StartFilteredEntitySearch(int, int, int);
char* gm_AddObjekt(void);
char* gm_FindNextFilteredEntity(void);
char* gm_QueryEntities(int, int, int, int, int, int, int);
char* gm_NextEntityQueryMatch(void);
#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(int scene, char* node, int flags, void* callback, char* context);
#endif
#include "Develop/Units/d3/d3_gold_scene_visit.h"
int d3_GetContextIndex(int);
void SelectTextureSet(char*, int, int, int);

/* ADDRESS: GOLDDETL 0x00516400 */
/* ADDRESS: GOLDDE 0x00528390 */
void d3_UpdateBuildingWimpelTextures(int idx)
{
	int save;
	struct s_7f4ca0* r;
	char* e;
	char* d;
	int n;

	save = d3_CurrentContextIndex;
	r = ((struct s_7f4ca0*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[idx]);
	d3_SelectSceneContext(0, 1);
	for (e = gm_StartFilteredEntitySearch(1, 4, idx); e != 0; e = gm_FindNextFilteredEntity()) {
		if (*(char**) (e + 0x61) != 0) {
			d3_VisitSceneObjects(d3_ActiveScene, *(char**) (e + 0x61), 0x340, (void*) d3_ApplyWimpelTextureCallback, e);
		}
	}
	for (e = gm_QueryEntities(0, 3, 7, 3, idx, 4, 0x1d); e != 0; e = gm_NextEntityQueryMatch()) {
		d = *(char**) (e + 0x3b);
		if (d != 0) {
			d3_SelectSceneContext(d3_GetContextIndex(*(int*) (d + 0x88)), 1);
			if (r != 0 && r->res != 0 && (r->kind == 5 || r->kind == 6 || r->kind == 7)) {
				n = r->res - 0x599;
				if (n != 0) {
					SelectTextureSet(**(char***) (d + 0x124), *(int*) (**(char***) (d + 0x124) + 0x1cc), n, 1);
				}
			}
		}
	}
	d3_SelectSceneContext(save, 1);
}
