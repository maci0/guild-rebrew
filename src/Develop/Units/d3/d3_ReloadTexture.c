#include "Develop/Units/d3/d3_texture_tl.h"
typedef int(__stdcall* Fn1)(void* self);

extern unsigned long d3_LastReleaseRefCount;

void __cdecl d3_LoadTextureSurfaceTl(char* a);

/* ADDRESS: GOLDTL 0x0045d040 */
/* ADDRESS: GOLDDE 0x00451ff0 */
char __cdecl d3_ReloadTexture(D3_TEXTURE_TL* a)
{
	void** t;

	if (a != 0 && (a->f_54 & 2) == 0) {
		t = a->f_50.vpp;
		if (t != 0) {
			(*(int*)&d3_LastReleaseRefCount) = ((Fn1) ((void**) *t)[2])(t);
			a->f_50.vp = 0;
		}
		if (a->f_44 != 0 && a->f_0 != '*') {
			d3_LoadTextureSurfaceTl((char *) a);
		}
	}
	return 0;
}
