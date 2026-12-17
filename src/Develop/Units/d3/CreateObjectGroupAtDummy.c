void d3_TransformPoint(char* src, char* pos, float* out);
int d3_LoadObjectFile(char* path, void* stream, char* parent);
void d3_SetNodePosition(char* h, float* pos);
/* clang-format off */
#include "Develop/Units/d3/d3_camera.h"
/* clang-format on */
#if defined(REBREW_GOLD)
void d3_GetObjectEulerRotation(void* obj, int rotation);
void d3_UpdateObjectHierarchyLighting(char* obj);
#endif
void d3_SetObjectRotation(char* h, float* v);

/* ADDRESS: GOLDDETL 0x0040d6b0 */
/* ADDRESS: GOLD 0x0040d9a0 */
int CreateObjectGroupAtDummy(char** name, char** a)
{
	float rot[3];
	float pos[4];
	int h;

	if (*a == 0) {
		return 0;
	}
	d3_TransformPoint(*a, *a + 0x4c, pos);
	h = ((int (*)(char* name, int a, int b)) d3_LoadObjectFile)(*name, 0, 0);
	d3_SetNodePosition((char*) h, pos);
	d3_GetObjectEulerRotation(*a, rot);
	d3_SetObjectRotation((char*) h, rot);
#if defined(REBREW_GOLD)
	if (h != 0) {
		d3_UpdateObjectHierarchyLighting((char*) h);
	}
#endif
	return h;
}
#if defined(REBREW_GOLD)
#undef d3_GetObjectEulerRotation
#endif
