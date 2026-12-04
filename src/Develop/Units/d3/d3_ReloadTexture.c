#include "Develop/Units/d3/d3_texture_tl.h"
typedef int(__stdcall* Fn1)(void* self);

extern unsigned long d3_LastReleaseRefCount;

void __cdecl d3_LoadTextureSurfaceTl(char* a);

/* ADDRESS: GOLDTL 0x0045d040 */
/* ADDRESS: GOLDDE 0x00451ff0 */
char __cdecl d3_ReloadTexture(char* a)
{
	void** t;

	if (a != 0 && (a[0x54] & 2) == 0) {
		t = ((D3_TEXTURE_TL*) a)->f_50.vpp;
		if (t != 0) {
			(*(int*)&d3_LastReleaseRefCount) = ((Fn1) ((void**) *t)[2])(t);
			((D3_TEXTURE_TL*) a)->f_50.vp = 0;
		}
		if (((D3_TEXTURE_TL*) a)->f_44 != 0 && *a != '*') {
			d3_LoadTextureSurfaceTl(a);
		}
	}
	return 0;
}
