

/* GOLD twin of GOLDTL d3_RemoveSkyLayer: the list head is owner+0xac0 (GOLDTL 0x24)
 * and the next link n+0x28 (GOLDTL 0x20). */

#include "Develop/Units/d3/client_scene_resources.h"
void __cdecl m_FreeTracked(void*);

void __cdecl d3_UnlinkSkyLayer(char* owner, char* n)
{
	char* p;

	if (owner == 0 || n == 0) {
		return;
	}
	p = *(char**) (owner + 0xac0);
	if (p == n) {
		*(char**) (owner + 0xac0) = *(char**) (n + 0x28);
	} else {
		while (p != 0 && *(char**) (p + 0x28) != n) {
			p = *(char**) (p + 0x28);
		}
		if (p != 0 && *(char**) (p + 0x28) == n) {
			*(char**) (p + 0x28) = *(char**) (n + 0x28);
		}
	}
	d3_ReleaseSceneResourceRef(*(SCENE_RESOURCE**) (n + 0x1c));
	m_FreeTracked(n);
}
