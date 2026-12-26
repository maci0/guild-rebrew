#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/d3/d3_object.h"

#include <math.h>

#if !defined(REBREW_GOLD)
void d3_VisitSceneObjects(char* scene, int node, int flags, void* callback, void* context);
#endif
#include "Develop/Units/d3/d3_gold_scene_visit.h"
void d3_TransformPoint(char*, char*, float*);
int strcmpi(char*, char*);
int strncmp(char*, char*, int);

/* Entity of a scene object. */
#ifdef REBREW_GOLD
#define OBJECT_ENTITY_OFF 0x200
#else
#define OBJECT_ENTITY_OFF 0x204
#endif

/* --- d3_CollectEscapePointsCallback.c --- */
/* ADDRESS: GOLDDETL 0x004c07a0 */
/* ADDRESS: GOLDDE 0x004d2450 */
char d3_CollectEscapePointsCallback(char* name, char** arr)
{
	if (strcmpi(name, "sp_ESCAPE") == 0) {
		arr[d3_CollectedNodeCount] = name;
		d3_CollectedNodeCount++;
	}
	return 1;
}

/* --- d3_FindNearestEscapeNode.c --- */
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

/* --- d3_CollectEnemyWareNode.c --- */
/* ADDRESS: GOLD 0x004d2550 */
/* ADDRESS: GOLDDETL 0x004c08a0 */
/* ADDRESS: GOLDDE 0x004d2550 */
char d3_CollectEnemyWareNode(char* node, char* entity)
{
	unsigned short* w;

	w = *(unsigned short**) (entity + 0x16c);
	if (strncmp(node, "WARE_", 5) == 0 && *(int*) (*(char**) (node + OBJECT_ENTITY_OFF) + 0xa) != *w) {
		d3_CollectedNodes[d3_CollectedNodeCount] = node;
		d3_CollectedNodeCount++;
	}
	return 1;
}

/* --- d3_FindNearestEnemyWare.c --- */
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

/* --- d3_CollectConquerNode.c --- */
/* d3_CollectConquerNode: register the game in the pending table unless it exists. */
/* ADDRESS: GOLD 0x004d2650 */
/* ADDRESS: GOLDTL 0x004d36b0 */
/* ADDRESS: GOLDDETL 0x004c09a0 */
/* ADDRESS: GOLDDE 0x004d2650 */
char d3_CollectConquerNode(int node)
{
	int index;

	if (strncmp((char*) node, "sp_CONQUER", 0xa) == 0) {
		index = *&d3_CollectedNodeCount;
		*(int*) ((int) &d3_CollectedNodes + index * 4) = node;
		*&d3_CollectedNodeCount = index + 1;
	}
	return 1;
}
