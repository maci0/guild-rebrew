#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_scene_loader.h"

#include <math.h>

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(char* scene, int node, int flags, char (*callback)(char*, char**), char** context);
#endif
#ifdef REBREW_GOLD
#include "d3_gold_scene_visit.h"
#endif
void d3_TransformPoint(char*, char*, float*);

/* ADDRESS: GOLDDETL 0x004c07e0 */
/* ADDRESS: GOLDDE 0x004d2490 */
char* d3_FindNearestEscapeNode(ENTITY_SLOT* e)
{
	float best;
	float pos[4];
	char* list[32];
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
	d3_VisitSceneObjects(((char*) d3_ActiveScene), 0, 0xc0, d3_CollectEscapePointsCallback, list);
	c = *(char**) (e->character_instance.p + 0x34);
	d3_TransformPoint(c, c + 0x4c, pos);
	for (i = 0; i < d3_CollectedNodeCount; i++) {
		c = list[i];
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
