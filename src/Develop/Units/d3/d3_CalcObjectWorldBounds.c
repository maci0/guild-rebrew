/* clang-format off */
#include <stdlib.h>
#include "Develop/Units/d3/d3_camera.h"
/* clang-format on */

void d3_UpdateObjectCameraTransform(char* obj, char* cam, char force);

#if defined(REBREW_GOLD)
void d3_UpdateObjectLodMesh(void*);
void d3_InvalidateSubTreeFlags(int, int);
void d3_SetNodePositionXYZ(int, int, int, int);
void d3_SetObjectEulerRotation(char*, int, int, int);
void d3_SetNodePosition(char*, int*);
void d3_SetObjectRotation(char*, int*);

extern char* g_fc2dec;
/* ADDRESS: GOLD 0x00413310 */
/* ADDRESS: GOLDDE 0x00413310 */
void d3_CalcObjectWorldBounds(float* minBounds, float* maxBounds, char* obj)
{
	float* p;
	char* mesh;
	int i;
	int savedCameraRotation[3];
	int savedCameraPosition[4];

	if (*(int*) (obj + 0x1cc) == 0) {
		return;
	}
	savedCameraPosition[0] = *(int*) (g_fc2dec + 0x4c);
	savedCameraPosition[1] = *(int*) (g_fc2dec + 0x50);
	savedCameraPosition[2] = *(int*) (g_fc2dec + 0x54);
	savedCameraRotation[0] = *(int*) (g_fc2dec + 0x84);
	savedCameraRotation[1] = *(int*) (g_fc2dec + 0x88);
	savedCameraRotation[2] = *(int*) (g_fc2dec + 0x8c);
	d3_SetNodePositionXYZ(g_fc2dec, 0, 0, 0);
	d3_SetObjectEulerRotation(g_fc2dec, 0, 0, 0);
	d3_UpdateObjectLodMesh(obj);
	d3_InvalidateSubTreeFlags(obj, 1);
	mesh = *(char**) (obj + 0x1cc);
	p = (float*) (*(char**) mesh + *(int*) (mesh + 8) * 0x50);
	minBounds[0] = p[0];
	minBounds[1] = p[1];
	minBounds[2] = p[2];
	maxBounds[0] = p[0];
	maxBounds[1] = p[1];
	maxBounds[2] = p[2];
	p += 0x14;
	for (i = 7; i != 0; i--) {
		minBounds[0] = __min(minBounds[0], p[0]);
		minBounds[1] = __min(minBounds[1], p[1]);
		minBounds[2] = __min(minBounds[2], p[2]);
		maxBounds[0] = __max(maxBounds[0], p[0]);
		maxBounds[1] = __max(maxBounds[1], p[1]);
		maxBounds[2] = __max(maxBounds[2], p[2]);
		p += 0x14;
	}
	d3_SetNodePosition(g_fc2dec, savedCameraPosition);
	d3_SetObjectRotation(g_fc2dec, savedCameraRotation);
}
#else
/* ADDRESS: GOLDTL 0x00414ab0 */
/* ADDRESS: GOLDDETL 0x00413060 */
void d3_CalcObjectWorldBounds(float* minBounds, float* maxBounds, char* obj)
{
	float* corner;
	int i;

	if (*(int*) (obj + 0x1cc) == 0) {
		return;
	}
	if ((*(unsigned char*) (obj + 0x216) & 0x20) == 0) {
		d3_UpdateObjectCameraTransform(obj, d3_ActiveCamera, 0);
	}
	corner = (float*) (*(int (**)(char*, int, int))(*(int*) (*(int*) (obj + 0x1cc) + 0x318) + 0x1f0))(
		obj,
		*(int*) (obj + 0x1cc),
		*(int*) (obj + 0x1ec) + 8
	);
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

#endif
