#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

#include <math.h>

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(char* scene, int node, int flags, char (*callback)(char*, char*), ENTITY_SLOT* context);
#endif
#include "Develop/Units/d3/d3_gold_scene_visit.h"
void d3_TransformPoint(char*, char*, float*);

/* ADDRESS: GOLDDETL 0x004c08f0 */
/* ADDRESS: GOLDDE 0x004d25a0 */
char* d3_FindNearestEnemyWare(ENTITY_SLOT* e)
{
	float best;
	float pos[4];
	char* res;
	char* c;
	float dx;
	float dy;
	float dz;
	float d;
	int i;

	res = 0;
	best = 1000000.0f;
	d3_CollectedNodeCount = 0;
	d3_VisitSceneObjects(((char*) d3_ActiveScene), 0, 0x40, d3_CollectEnemyWareNode, e);
	c = *(char**) (e->character_instance.p + 0x34);
	d3_TransformPoint(c, c + 0x4c, pos);
	for (i = 0; i < d3_CollectedNodeCount; i++) {
		c = d3_CollectedNodes[i];
		dx = pos[0] - *(float*) (c + 0x4c);
		dy = pos[1] - *(float*) (c + 0x50);
		dz = pos[2] - *(float*) (c + 0x54);
		d = sqrt(dz * dz + dy * dy + dx * dx);
		if (d < best) {
			best = d;
			res = c;
		}
	}
	return res;
}
