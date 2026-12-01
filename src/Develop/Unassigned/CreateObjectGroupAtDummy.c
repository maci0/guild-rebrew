

void __cdecl d3_TransformPoint(char* src, char* pos, float* out);
int __cdecl d3_LoadObjectFile(char* name, int a, int b);
void __cdecl d3_SetNodePosition(char* h, float* pos);
#include "Develop/Units/d3/d3_camera.h"
#if defined(REBREW_GOLD)
void __cdecl fcn_00458900(void* obj, int rotation);
#define d3_GetObjectEulerRotation fcn_00458900
void __cdecl d3_UpdateObjectHierarchyLighting(char* obj);
#endif
void __cdecl d3_SetObjectRotation(char* h, float* v);

/* ADDRESS: GOLDDE 0x0040d6b0 */
/* ADDRESS: GOLD 0x0040d9a0 */
int __cdecl CreateObjectGroupAtDummy(char** name, char** a)
{
	float rot[3];
	float pos[4];
	int h;

	if (*a == 0) {
		return 0;
	}
	d3_TransformPoint(*a, *a + 0x4c, pos);
	h = d3_LoadObjectFile(*name, 0, 0);
	d3_SetNodePosition((char*)h, pos);
	d3_GetObjectEulerRotation(*a, rot);
	d3_SetObjectRotation((char*)h, rot);
#if defined(REBREW_GOLD)
	if (h != 0) {
		d3_UpdateObjectHierarchyLighting((char*)h);
	}
#endif
	return h;
}
#if defined(REBREW_GOLD)
#undef d3_GetObjectEulerRotation
#endif
