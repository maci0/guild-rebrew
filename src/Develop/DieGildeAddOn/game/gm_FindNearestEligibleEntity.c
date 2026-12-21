#include "Develop/DieGildeAddOn/game/building_record.h"

#include <math.h>
unsigned char* gm_StartFilteredEntitySearch(int, ...);
unsigned char* gm_AddObjekt(void);
unsigned char* gm_FindNextFilteredEntity(void);
int gm_CheckEntityType(unsigned char* geb);
int gm_IsWarehouse(unsigned char* geb);

/* ADDRESS: GOLDTL 0x00504db0 */
/* ADDRESS: GOLDDETL 0x004f0130 */
/* ADDRESS: GOLDDE 0x00501f60 */
unsigned char* gm_FindNearestEligibleEntity(unsigned char* self, int kind)
{
	float best;
	unsigned char* r;
	unsigned char* e;
	float* a;
	float* b;
	float dx;
	float dy;
	float dz;
	float d;

	best = 1e8f;
	r = 0;
	for (e = gm_StartFilteredEntitySearch(1, 6); e != 0; e = gm_FindNextFilteredEntity()) {
		if (gm_CheckEntityType(e) != 0) {
			continue;
		}
		if (gm_IsWarehouse(e) != 0) {
			continue;
		}
		a = ((BUILDING_RECORD*) e)->scene_object.fp;
		if (a == 0 || e == self || *e != kind || ((BUILDING_RECORD*) e)->slot_index.u16 != 0xffff) {
			continue;
		}
		b = *(float**) (self + 0x61);
		dx = a[0x13] - b[0x13];
		dy = a[0x14] - b[0x14];
		dz = a[0x15] - b[0x15];
		d = sqrt(dz * dz + dy * dy + dx * dx);
		if (d < best) {
			best = d;
			r = e;
		}
	}
	return r;
}
