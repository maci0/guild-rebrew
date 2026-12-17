#include "Develop/Units/d3/d3_texture_tl.h"
typedef int(__stdcall* Fn1)(void* self);

extern unsigned long d3_LastReleaseRefCount;

void d3_LoadTextureSurfaceTl(char* a);

/* ADDRESS: GOLDTL 0x0045d040 */
/* ADDRESS: GOLDDETL 0x00451ff0 */
char d3_ReloadTexture(char* a)
{
	void** t;

	if (a != 0 && (((D3_TEXTURE_TL*) a)->texture_flags & 2) == 0) {
		t = ((D3_TEXTURE_TL*) a)->texture_handle.vpp;
		if (t != 0) {
			(*(int*) &d3_LastReleaseRefCount) = ((Fn1) ((void**) *t)[2])(t);
			((D3_TEXTURE_TL*) a)->texture_handle.vp = 0;
		}
		if (((D3_TEXTURE_TL*) a)->alias_texture_index != 0 && ((D3_TEXTURE_TL*) a)->name_first_char != '*') {
			d3_LoadTextureSurfaceTl(a);
		}
	}
	return 0;
}
