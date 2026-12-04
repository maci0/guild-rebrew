#include "Develop/Units/d3/d3_object.h"
extern char* d3_CulledObjectListHead;
extern char* d3_VisibleObjectListHead;
extern char* d3_ShadowLightListHead;
extern char* d3_DirectionalLightList;
extern char* d3_SceneLightListHead;
extern int d3_ShadowLightCount;
extern int d3_DirLightCount;
extern int d3_PointLightCount;
extern float d3_UnitAxisVectors[3];

void __cdecl d3_TransformDirectionToRef(char* o, char* a, float* v, char* m);
void __cdecl d3_TransformPointToRef(char* o, char* a, char* v, char* m);

/* ADDRESS: GOLDTL 0x00450d40 */
/* ADDRESS: GOLDDE 0x00446920 */
char __cdecl d3_ClassifySceneLightNode(char* node, char* cam)
{
	if (*(int*) (node + 0x218) == 4) {
		if (!(d3_UpdateSceneObjectLodAndBounds(node) & 0x40)) {
			*(char**) (node + 0x1f0) = d3_VisibleObjectListHead;
			d3_VisibleObjectListHead = node;
			return 1;
		}
		*(char**) (node + 0x1f0) = d3_CulledObjectListHead;
		d3_CulledObjectListHead = node;
		return 1;
	}
	if (*(int*) (node + 0x218) == 8) {
		if ((node[0x215] & 1) && *(float*) (node + 0x94) > 0.0f && d3_ShadowLightCount < 4) {
			*(char**) (node + 0x1f0) = d3_ShadowLightListHead;
			d3_ShadowLightListHead = node;
			d3_ShadowLightCount++;
		}
		return 1;
	}
	if (*(int*) (node + 0x218) == 7) {
		if (*(float*) (node + 0x94) > 0.0f && !(node[0x215] & 4)) {
			d3_TransformDirectionToRef(node, cam, d3_UnitAxisVectors, node + 0x1d8);
			*(char**) (node + 0x1f0) = d3_DirectionalLightList;
			d3_DirectionalLightList = node;
			d3_DirLightCount++;
		}
		return 1;
	}
	if (*(float*) (node + 0x94) > 0.0f) {
		d3_TransformPointToRef(node, cam, node + 0x4c, node + 0x1d8);
		*(char**) (node + 0x1f0) = d3_SceneLightListHead;
		d3_SceneLightListHead = node;
		d3_PointLightCount++;
	}
	return 1;
}
