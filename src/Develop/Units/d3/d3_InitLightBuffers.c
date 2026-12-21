#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"

#include <math.h>

extern char str_d3l_ActiveLights[];
extern char str_d3l_LightList[];

/* ADDRESS: GOLDTL 0x00450a30 */
/* ADDRESS: GOLDDETL 0x00446650 */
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
