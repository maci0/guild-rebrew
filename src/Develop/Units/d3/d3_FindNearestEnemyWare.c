


#include <math.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern int d3_ActiveScene;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
extern char* d3_CollectedNodes[];

void __cdecl d3_VisitSceneObjects(char*, int, int, int(__cdecl*)(char*, char*), char*);
void __cdecl d3_TransformPoint(char*, char*, float*);

/* ADDRESS: GOLDDE 0x004c08f0 */
char* __cdecl d3_FindNearestEnemyWare(ENTITY_SLOT* e)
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
	d3_VisitSceneObjects(((char*)d3_ActiveScene), 0, 0x40, d3_CollectEnemyWareNode, e);
	c = *(char**) (e->f_184.p + 0x34);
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
