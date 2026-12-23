#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

#include <math.h>
extern double dbl_15_0;
extern double dbl_25_0;

void d3_VisitSceneObjects(char* scene, int node, int flags, char (*callback)(int), char* context);
void d3_TransformPoint(char*, char*, float*);

#ifdef REBREW_GOLD
#define CONQUER_NODE_OWNER_OFF 0x200
#else
#define CONQUER_NODE_OWNER_OFF 0x204
#endif
#define CONQUER_NODE_OWNER(node) (*(char**) ((node) + CONQUER_NODE_OWNER_OFF))

/* ADDRESS: GOLDTL 0x004cf0f0 */
/* ADDRESS: GOLDDETL 0x004bc5d0 */
/* ADDRESS: GOLDDE 0x004ce270 */
int gm_EntitiesDifferByOwnerPtr(char* a, char* b)
{
	return *(int*) (a + 0x16c) != *(int*) (b + 0x16c);
}

/* ADDRESS: GOLDTL 0x004d36e0 */
/* ADDRESS: GOLDDETL 0x004c09d0 */
/* ADDRESS: GOLDDE 0x004d2680 */
char* d3_FindNearestConquerNode(char* e)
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

	best = 1000000.0f;
	res = 0;
	i = 0;
	d3_CollectedNodeCount = 0;
	d3_VisitSceneObjects(((char*) d3_ActiveScene), 0, 0x40, d3_CollectConquerNode, e);
	c = *(char**) (((ENTITY_SLOT*) e)->character_instance.p + 0x34);
	d3_TransformPoint(c, c + 0x4c, pos);
	for (; i < d3_CollectedNodeCount; i++) {
		c = d3_CollectedNodes[i];
		dx = pos[0] - *(float*) (c + 0x4c);
		dy = pos[1] - *(float*) (c + 0x50);
		dz = pos[2] - *(float*) (c + 0x54);
		d = sqrt(dz * dz + dy * dy + dx * dx);
		if (CONQUER_NODE_OWNER(c) != 0 && gm_EntitiesDifferByOwnerPtr(e, CONQUER_NODE_OWNER(c))) {
			d = d * 10.0;
		}
		else if (
			CONQUER_NODE_OWNER(c) != 0 && !gm_EntitiesDifferByOwnerPtr(e, CONQUER_NODE_OWNER(c)) &&
			CONQUER_NODE_OWNER(c) != e
		) {
			d = d * dbl_15_0;
		}
		else if (CONQUER_NODE_OWNER(c) != 0) {
			d = d * dbl_25_0;
		}
		if (d < best) {
			best = d;
			res = c;
		}
	}
	if (CONQUER_NODE_OWNER(res) == e) {
		res = 0;
	}
	return res;
}
