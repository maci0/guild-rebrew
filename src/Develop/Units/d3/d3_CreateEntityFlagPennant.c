#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* SIZE 0x21c */
struct s_7f4ca0 {
	char pad[2];
	char kind;
	char pad2[0x219];
};

void d3_VisitSceneObjects(int scene, char* node, int flags, void* callback, char* context);

/* Offsets of the link to the next object and of the list flags */
#ifdef REBREW_GOLD
#define OBJECT_NEXT 0x1f0
#define OBJECT_LIST_FLAGS 0x210
#else
#define OBJECT_NEXT 0x1f4
#define OBJECT_LIST_FLAGS 0x214
#endif

/* ADDRESS: GOLDDETL 0x00516360 */
/* ADDRESS: GOLD 0x00528330 */
/* ADDRESS: GOLDDE 0x005282f0 */
void d3_CreateEntityFlagPennant(char* e)
{
	char* o;
	int saved;
	char k;

	o = *(char**) (e + 0x61);
	if (o == 0) {
		return;
	}
	if (*(unsigned short*) (e + 0x27) == 0xffff) {
		return;
	}
	k = ((struct s_7f4ca0*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (e + 0x27)])->kind;
	if (k == 6 || k == 7 || k == 5) {
		if ((o[OBJECT_LIST_FLAGS] & 1) == 0) {
			saved = *(int*) (o + OBJECT_NEXT);
			*(int*) (o + OBJECT_NEXT) = 0;
			d3_VisitSceneObjects(d3_ActiveScene, *(char**) (e + 0x61), 0x100, (void*) d3_CreatePennantAtFlagDummy, e);
			*(int*) (*(char**) (e + 0x61) + OBJECT_NEXT) = saved;
		}
		else {
			d3_VisitSceneObjects(d3_ActiveScene, o, 0x100, (void*) d3_CreatePennantAtFlagDummy, e);
		}
	}
}
