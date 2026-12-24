/* clang-format off */
#include <windows.h>
#include "Develop/Units/m_alloc/m_alloc.h"
extern int d3_TerrainLayerSurfaceTypes[8];
/* clang-format on */

/* ADDRESS: GOLDTL 0x0045b790 */
/* ADDRESS: GOLDDETL 0x00450850 */
/* ADDRESS: GOLD 0x0045ef50 */
/* ADDRESS: GOLDDE 0x0045ef60 */
void d3sm_Destroy(char* object)
{
	if (!object) {
		return;
	}
#ifdef REBREW_GOLD
	if (object == *(char**) ((char*) d3_TerrainLayerSurfaceTypes + 0x20)) {
		OutputDebugStringA("d3sm_Destroy(shadow)\n");
	}
	else {
		OutputDebugStringA("d3sm_Destroy\n");
	}
#endif
	if (*(void**) (object + 0x24)) {
		m_FreeTracked(*(void**) (object + 0x24));
		*(void**) (object + 0x24) = 0;
	}
	if (*(void**) (object + 0x28)) {
		m_FreeTracked(*(void**) (object + 0x28));
		*(void**) (object + 0x28) = 0;
	}
	m_FreeTracked(object);
}
