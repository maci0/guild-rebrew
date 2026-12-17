/* SIZE 0xc */
typedef struct D3_LIGHT_SLOT {
	int a;
	int used;
	int b;
} D3_LIGHT_SLOT;

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/m_alloc/m_alloc.h"
extern char* d3_CulledObjectListHead;
extern char* d3_ShadowLightListHead;
extern char* d3_DirectionalLightList;
extern char* d3_SceneLightListHead;
extern char* d3_VisibleObjectListHead;
extern int d3_DirLightCount;
extern int d3_PointLightCount;
extern int d3_ShadowLightCount;

void d3_VisitSceneObjects(int scene, int node, int flags, void* callback, int context);

/* ADDRESS: GOLDDETL 0x00446890 */
void d3_CollectSceneLights(int ctx, unsigned char mask)
{
	int i;

	for (i = 0; i < d3_MaxActiveLights; i++) {
		((D3_LIGHT_SLOT*) d3_ActiveLights)[i].used = 0;
	}
	d3_LightBufferResetSlot = 0;
	(*(int*) &d3_CulledObjectListHead) = 0;
	(*(int*) &d3_VisibleObjectListHead) = 0;
	(*(int*) &d3_SceneLightListHead) = 0;
	(*(int*) &d3_DirectionalLightList) = 0;
	(*(int*) &d3_ShadowLightListHead) = 0;
	d3_ShadowLightCount = 0;
	d3_PointLightCount = 0;
	d3_DirLightCount = 0;
	d3_VisitSceneObjects(d3_ActiveScene, 0, (mask << 4) | 0x4e, d3_ClassifySceneLightNode, ctx);
}
