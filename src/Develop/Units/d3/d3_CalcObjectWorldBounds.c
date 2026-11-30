#include <stdlib.h>
#include "Develop/Units/d3/d3_camera.h"

void __cdecl d3_UpdateObjectCameraTransform(char* obj, char* cam, char force);

/* ADDRESS: GOLDTL 0x00414ab0 */
/* ADDRESS: GOLDDE 0x00413060 */
void __cdecl d3_CalcObjectWorldBounds(float* minBounds, float* maxBounds, char* obj)
{
	float* corner;
	int i;

	if (*(int*) (obj + 0x1cc) == 0) {
		return;
	}
	if ((*(unsigned char*) (obj + 0x216) & 0x20) == 0) {
		d3_UpdateObjectCameraTransform(obj, d3_ActiveCamera, 0);
	}
	corner = (float*) (*(int (__cdecl**) (char*, int, int)) (*(int*) (*(int*) (obj + 0x1cc) + 0x318) + 0x1f0)) (obj, *(int*) (obj + 0x1cc), *(int*) (obj + 0x1ec) + 8);
	if (corner == 0) {
		return;
	}
	minBounds[0] = corner[0];
	minBounds[1] = corner[1];
	minBounds[2] = corner[2];
	maxBounds[0] = corner[0];
	maxBounds[1] = corner[1];
	maxBounds[2] = corner[2];
	corner += 0x14;
	for (i = 7; i != 0; i--) {
		minBounds[0] = __min(minBounds[0], corner[0]);
		minBounds[1] = __min(minBounds[1], corner[1]);
		minBounds[2] = __min(minBounds[2], corner[2]);
		maxBounds[0] = __max(maxBounds[0], corner[0]);
		maxBounds[1] = __max(maxBounds[1], corner[1]);
		maxBounds[2] = __max(maxBounds[2], corner[2]);
		corner += 0x14;
	}
}
