/* clang-format off */
#include <math.h>
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

#if defined(REBREW_GOLD)
extern int gm_AllEntitiesControllable;
#endif

char d3_GridPointToWorld(int g, int x, int z, float* out);

/* --- gm_GetEntityControlMask.c --- */
/* ADDRESS: GOLD 0x004ce170 */
/* ADDRESS: GOLDTL 0x004cef70 */
/* ADDRESS: GOLDDETL 0x004bc4d0 */
/* ADDRESS: GOLDDE 0x004ce170 */
int gm_GetEntityControlMask(int entityIndex, char* entityRecord)
{
	int r;

	r = 0;
	if (*(int*) (entityRecord + 0x16c) == (int) (((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[entityIndex]))) {
		r = 0x800;
	}
	if (*(int*) ((char*) &gm_AllEntitiesControllable) != 0) {
		r = 0x800;
	}
	return r;
}

/* --- gm_CalcEntityFlatDistance.c --- */
/* Flat distance between a2's position and the position reached from a1. */
/* ADDRESS: GOLDTL 0x004cefb0 */
/* ADDRESS: GOLDDETL 0x004bc510 */
/* ADDRESS: GOLD 0x004ce1b0 */
/* ADDRESS: GOLDDE 0x004ce1b0 */
float gm_CalcEntityFlatDistance(char* source, char* target)
{
	char* p;
	float a[2];
	struct {
		float z, x;
	} b;

	a[0] = *(float*) (target + 0x4c);
	a[1] = *(float*) (target + 0x54);
	p = *(char**) (*(char**) (source + 0x184) + 0x34);
	b.x = *(float*) (p + 0x4c);
	b.z = *(float*) (p + 0x54);
	a[0] -= b.x;
	return sqrt((a[1] - b.z) * (a[1] - b.z) + a[0] * a[0]);
}

/* --- gm_GetEntityGridDistance.c --- */
/* ADDRESS: GOLDTL 0x004cf000 */
/* ADDRESS: GOLDDETL 0x004bc560 */
/* ADDRESS: GOLDDE 0x004ce200 */
float gm_GetEntityGridDistance(void* entity, int gridX, int gridZ)
{
	float world_point[8];
	struct {
		float z, x;
	} entity_xz;
	char* scene_object;

	d3_GridPointToWorld(*(int*) ((char*) d3_ActiveScene + 0xb0), gridX, gridZ, world_point);
	world_point[1] = 0.0f;
	scene_object = (char*) *(int*) ((char*) *(int*) ((char*) entity + 0x184) + 0x34);
	entity_xz.x = *(float*) (scene_object + 0x4c);
	entity_xz.z = *(float*) (scene_object + 0x54);
	world_point[4] = world_point[0] - entity_xz.x;
	return sqrt((world_point[2] - entity_xz.z) * (world_point[2] - entity_xz.z) + world_point[4] * world_point[4]);
}

/* --- d3_CalcGridPointDistance.c --- */
float d3_CalcGridPointDistance(int a, int b, int c, int d)
{
	float pointA[4];
	float pointB[4];
	float dx;
	float dy;
	float dz;
	int h;

	h = *(int*) (((char*) d3_ActiveScene) + 0xb0);
	d3_GridPointToWorld(h, a, b, pointA);
	d3_GridPointToWorld(h, c, d, pointB);
	dx = pointA[0] - pointB[0];
	dy = pointA[1] - pointB[1];
	dz = pointA[2] - pointB[2];
	return sqrt(dz * dz + dy * dy + dx * dx);
}
