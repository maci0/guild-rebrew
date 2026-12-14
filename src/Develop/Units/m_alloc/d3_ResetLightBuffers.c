extern void* d3_LightSortList;
extern int d3_LightSortCount;
extern int d3_MaxLightListCount;
extern void* d3_ActiveLights;
extern int d3_LightBufferResetSlot;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/client_lighting.h"
#include "Develop/Units/m_alloc/m_alloc.h"

/* ADDRESS: GOLDDE 0x004466f0 */
void d3_ResetLightBuffers(void)
{
	d3_LightSortCount = 0;
	d3_MaxLightListCount = 0;
	m_FreeTracked((*(int*)&d3_LightSortList));
	(*(int*)&d3_LightSortList) = 0;
	d3_LightBufferResetSlot = 0;
	d3_MaxActiveLights = 0;
	m_FreeTracked((*(int*)&d3_ActiveLights));
	(*(int*)&d3_ActiveLights) = 0;
	d3_SceneRenderLock = 0;
}
