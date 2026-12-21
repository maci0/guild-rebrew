#include "Develop/DieGildeAddOn/game/building_prototype.h"

#include <math.h>

/* SIZE 0x10 */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
typedef struct {
	float x;
	float y;
	float z;
	float w;
} Vec4;

BUILDING_RECORD* gm_StartFilteredEntitySearch(int mode, int kind);
unsigned char* gm_AddObjekt(void);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
int gm_CheckEntityType(unsigned char* e);
int gm_IsWarehouse(unsigned char* e);
void d3_TransformPoint(char* view, char* pos, Vec4* out);

/* ADDRESS: GOLDDETL 0x004f0010 */
/* ADDRESS: GOLDDE 0x00501e40 */
unsigned char* gm_FindNearestBuildingByKind(BUILDING_RECORD* me, int kind)
{
	float best_d;
	Vec4 a;
	Vec4 b;
	unsigned char* best;
	BUILDING_RECORD* e;
	unsigned char* rec;
	float dx;
	float dy;
	float dz;
	float d;

	best = 0;
	best_d = 1.0e8f;
	if (me == 0 || me->scene_object.p == 0) {
		return 0;
	}
	for (e = gm_StartFilteredEntitySearch(1, 6); e != 0; e = gm_FindNextFilteredEntity()) {
		rec = (unsigned char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[e->type.u8];
		if (!gm_CheckEntityType((unsigned char*) e) && !gm_IsWarehouse((unsigned char*) e) && e->scene_object.p != 0 &&
			e != me && (((BUILDING_PROTOTYPE*) rec)->category) == kind) {
			d3_TransformPoint(e->scene_object.p, e->scene_object.p + 0x4c, &a);
			d3_TransformPoint(me->scene_object.p, me->scene_object.p + 0x4c, &b);
			dx = a.x - b.x;
			dy = a.y - b.y;
			dz = a.z - b.z;
			d = sqrt(dx * dx + dy * dy + dz * dz);
			if (d < best_d) {
				best_d = d;
				best = e;
			}
		}
	}
	return best;
}
