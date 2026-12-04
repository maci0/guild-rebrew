#include "Develop/Units/d3/d3_object.h"

/* ADDRESS: GOLDDE 0x0046be20 */
void __cdecl d3_SafeReleaseSceneResource(int resource)
{
	if (resource == 0) {
		return;
	}
	d3_ReleaseTexture(resource);
}
