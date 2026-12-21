/* clang-format off */
#include <math.h>

#include "Develop/DieGildeAddOn/game/object_instance.h"
/* clang-format on */
OBJECT_INSTANCE* gm_QueryEntities(int, int, ...);
int gm_GetBuildingTechEffect(char*, int, int);

/* ADDRESS: GOLDDETL 0x0054d450 */
/* ADDRESS: GOLDDE 0x0055ee40 */
int he_PickNearestWirtshaus(char* h, int n, char** list, int* out1, int* out2)
{
	float dist[0x20];
	float hi;
	float best;
	float inv;
	float dx;
	float dy;
	float dz;
	char* a;
	char* b;
	OBJECT_INSTANCE* q;
	int i;
	int bi;
	int r;

	bi = 0;
	hi = 0.01f;
	best = -1.0f;
	for (i = 0; i < n; i++) {
		if ((list[i][0x5a] & 1) == 0 && (a = *(char**) (list[i] + 0x61)) != 0 && *(char**) (h + 0x170) != 0 &&
			(b = *(char**) (*(char**) (h + 0x170) + 0x61)) != 0) {
			dx = *(float*) (a + 0x4c) - *(float*) (b + 0x4c);
			dy = *(float*) (a + 0x50) - *(float*) (b + 0x50);
			dz = *(float*) (a + 0x54) - *(float*) (b + 0x54);
			dist[i] = sqrt(dz * dz + dy * dy + dx * dx);
			if (dist[i] > hi) {
				hi = dist[i];
			}
		}
	}
	for (i = 0; i < n; i++) {
		inv = 1.0f / hi;
		r = gm_GetBuildingTechEffect(list[i], 9, 1);
		dist[i] = (r * 0.0125 + (1.0f - inv * dist[i]));
		if (best < dist[i]) {
			best = dist[i];
			bi = i;
		}
	}
	q = gm_QueryEntities(*(int*) (list[bi] + 0x5d), 1, 0, 0x120);
	*out1 = *(int*) (list[bi] + 1);
	*out2 = q->entity_id.s32;
	return *(int*) (list[bi] + 0x61) != 0;
}
