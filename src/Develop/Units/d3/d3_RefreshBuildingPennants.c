/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
/* SIZE 0x21c */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_record.h"
/* clang-format on */
struct s_7f4ca0 {
	char pad[2];
	char kind;
	char pad2[0x219];
};

extern char* gm_CityEntity;

void d3_SelectSceneContext(int, int);
char* gm_StartFilteredEntitySearch(int, int);
char* gm_AddObjekt(void);
char* gm_FindNextFilteredEntity(void);
void d3_CreateEntityFlagPennant(char*);

/* ADDRESS: GOLDDETL 0x005167e0 */
/* ADDRESS: GOLDDE 0x00528770 */
void d3_RefreshBuildingPennants(void)
{
	int save;
	struct s_7f4ca0* r;
	char* e;

	save = d3_CurrentContextIndex;
	r = 0;
	d3_SelectSceneContext(0, 1);
	for (e = gm_StartFilteredEntitySearch(1, 6); e != 0; e = gm_FindNextFilteredEntity()) {
		if (((BUILDING_RECORD*) e)->slot_index.u16 != 0xffff) {
			r = ((struct s_7f4ca0*) &(
				(ENTITY_RECORD_VIEW*) gm_EntitySlotTable
			)[((BUILDING_RECORD*) e)->slot_index.u16]);
		}
		if (r != 0 && r != ((struct s_7f4ca0*) gm_CityEntity) && (r->kind == 6 || r->kind == 7 || r->kind == 5) &&
			(e[0x5a] & 1) == 0) {
			d3_DestroyEntityWimpelNodes(e);
			d3_CreateEntityFlagPennant(e);
		}
	}
	d3_SelectSceneContext(save, 1);
}
