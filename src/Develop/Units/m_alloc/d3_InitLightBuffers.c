#include "Develop/Units/d3/d3_object.h"
#include <math.h>

extern float d3_FloorLightFalloffTable[0x400];
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int d3_LightBufferResetSlot;
extern void* d3_ActiveLights;
extern int d3_MaxLightListCount;
extern int d3_LightSortCount;
extern void* d3_LightSortList;
extern char str_d3l_ActiveLights[];
extern char str_d3l_LightList[];

void* m_alloc(int, void*);

/* ADDRESS: GOLDDE 0x00446650 */
void d3_InitLightBuffers(int nlist, int nactive)
{
	int i;

	d3_SceneRenderLock = 0;
	for (i = 0; i < 0x400; i++) {
		d3_FloorLightFalloffTable[i] = 1.0f - (float) acos(i * 0.0009765625f) * 0.63661975f;
	}
	d3_MaxActiveLights = nactive;
	d3_LightBufferResetSlot = 0;
	d3_ActiveLights = m_alloc(nactive * 12, str_d3l_ActiveLights);
	d3_MaxLightListCount = nlist;
	d3_LightSortCount = 0;
	d3_LightSortList = m_alloc(nlist * 12, str_d3l_LightList);
}
