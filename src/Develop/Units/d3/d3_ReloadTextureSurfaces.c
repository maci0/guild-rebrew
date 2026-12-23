/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
extern unsigned char g_633450;
/* clang-format on */
typedef struct SCENE_RESOURCE SCENE_RESOURCE;
void d3_LoadTextureSurface(SCENE_RESOURCE* resource, int selector);
typedef int(__stdcall* ReleaseFn)(void*);
/* ADDRESS: GOLD 0x00461130 */
/* ADDRESS: GOLDDE 0x00461140 */
unsigned char d3_ReloadTextureSurfaces(char* p)
{
	void* object;
	if (p && g_633450 && !(p[0x68] & 2)) {
		object = *(void**) (p + 0x60);
		if (object) {
			dd_ComResult = (*(ReleaseFn**) object)[2](object);
			*(void**) (p + 0x60) = 0;
		}
		object = *(void**) (p + 0x64);
		if (object) {
			dd_ComResult = (*(ReleaseFn**) object)[2](object);
			*(void**) (p + 0x64) = 0;
		}
		if (*(int*) (p + 0x4c) && *p != '*') {
			d3_LoadTextureSurface((SCENE_RESOURCE*) p, 0);
		}
	}
	return 0;
}
