#include "Develop/DieGildeAddOn/command/command.h"

char* gm_StartFilteredEntitySearch(int, ...);
char* gm_FindNextFilteredEntity(void);
int gm_CheckEntityType(char*);
int gm_IsWarehouse(char*);
unsigned short gm_RandomMod(unsigned short);
#if !defined(REBREW_GOLD)
char* d3_FindSceneObject(int rootObj, int flags, int matchPtr, char* matchName);
#endif
#include "Develop/Units/d3/d3_gold_scene_lookup.h"
void d3_TransformPoint(char*, char*, float*);

/* ADDRESS: GOLDDETL 0x004aa740 */
/* ADDRESS: GOLDDE 0x004bc2e0 */
int gm_PickRandomBuildingPoint(float* out)
{
	char* list[0x100];
	unsigned short n;
	char* e;
	char* r;

	n = 0;
	for (e = gm_StartFilteredEntitySearch(1, 6); e != 0; e = gm_FindNextFilteredEntity()) {
		if (gm_CheckEntityType(e) == 0 && gm_IsWarehouse(e) == 0 && *(int*) (e + 0x61) != 0) {
			list[n++] = e;
		}
	}
	e = list[gm_RandomMod(n)];
	r = d3_FindSceneObject(*(int*) (e + 0x61), 0x300, 0, str_dummy_TUER);
	if (r != 0) {
		d3_TransformPoint(r, r + 0x4c, out);
	}
	else {
		e = *(char**) (e + 0x61);
		d3_TransformPoint(e, e + 0x4c, out);
	}
	return 1;
}
