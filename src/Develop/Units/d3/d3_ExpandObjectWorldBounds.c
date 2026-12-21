/* clang-format off */
#include <stdlib.h>
#include "Develop/Units/d3/d3_camera.h"
/* clang-format on */

void d3_UpdateObjectCameraTransform(char* obj, char* cam, int force);

#if defined(REBREW_GOLD)
void d3_UpdateObjectLodMesh(void*);
void d3_InvalidateSubTreeFlags(int, int);

/* ADDRESS: GOLD 0x00413040 */
/* ADDRESS: GOLDDE 0x00413040 */
void d3_ExpandObjectWorldBounds(float* minBounds, float* maxBounds, char* entity)
{
	float* corner;
	char* child;
	char* mesh;
	int i;

	if (*(int*) (entity + 0x1cc) == 0) {
		return;
	}
	d3_UpdateObjectLodMesh(entity);
	d3_InvalidateSubTreeFlags((int) entity, 1);
	mesh = *(char**) (entity + 0x1cc);
	corner = (float*) (*(char**) mesh + *(int*) (mesh + 8) * 0x50);
	for (i = 8; i != 0; i--) {
		minBounds[0] = __min(minBounds[0], corner[0]);
		minBounds[1] = __min(minBounds[1], corner[1]);
		minBounds[2] = __min(minBounds[2], corner[2]);
		maxBounds[0] = __max(maxBounds[0], corner[0]);
		maxBounds[1] = __max(maxBounds[1], corner[1]);
		maxBounds[2] = __max(maxBounds[2], corner[2]);
		corner += 0x14;
	}
	for (child = *(char**) (entity + 0x1fc); child != 0; child = *(char**) (child + 0x1f0)) {
		d3_ExpandObjectWorldBounds(minBounds, maxBounds, child);
	}
}
#else
/* ADDRESS: GOLDTL 0x00414830 */
/* ADDRESS: GOLDDETL 0x00412de0 */
void d3_ExpandObjectWorldBounds(float* minBounds, float* maxBounds, char* entity)
{
	float* corner;
	char* child;
	int i;

	if (*(int*) (entity + 0x1cc) == 0) {
		return;
	}
	if ((*(unsigned char*) (entity + 0x216) & 0x20) == 0) {
		d3_UpdateObjectCameraTransform(entity, d3_ActiveCamera, 0);
	}
	corner = (float*) (*(int (**)(char*, int, int))(*(int*) (*(int*) (entity + 0x1cc) + 0x318) + 0x1f0))(
		entity,
		*(int*) (entity + 0x1cc),
		*(int*) (entity + 0x1ec) + 8
	);
	if (corner != 0) {
		for (i = 8; i != 0; i--) {
			minBounds[0] = __min(minBounds[0], corner[0]);
			minBounds[1] = __min(minBounds[1], corner[1]);
			minBounds[2] = __min(minBounds[2], corner[2]);
			maxBounds[0] = __max(maxBounds[0], corner[0]);
			maxBounds[1] = __max(maxBounds[1], corner[1]);
			maxBounds[2] = __max(maxBounds[2], corner[2]);
			corner += 0x14;
		}
	}
	for (child = *(char**) (entity + 0x200); child != 0; child = *(char**) (child + 0x1f4)) {
		d3_ExpandObjectWorldBounds(minBounds, maxBounds, child);
	}
}

#endif
