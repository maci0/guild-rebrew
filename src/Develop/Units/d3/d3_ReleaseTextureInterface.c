#include "Develop/Units/d3/d3_texture_tl.h"

typedef int(__stdcall* D3_TEX_RELEASE_FN)(void*);

extern unsigned long d3_LastReleaseRefCount;
/* ADDRESS: GOLDDETL 0x00451030 */
void d3_ReleaseTextureInterface(char* texture_record)
{
	D3_TEXTURE_TL* texture = (D3_TEXTURE_TL*) texture_record;
	void* texture_interface;

	if (texture->name_first_char == '*') {
		texture_interface = texture->texture_handle.vp;
		if (texture_interface != 0) {
			*(int*) &d3_LastReleaseRefCount =
				((D3_TEX_RELEASE_FN) ((int*) *(int*) texture_interface)[2])(texture_interface);
			texture->texture_handle.s32 = 0;
		}
		return;
	}
	texture_interface = texture->texture_handle.vp;
	if (texture_interface != 0) {
		*(int*) &d3_LastReleaseRefCount =
			((D3_TEX_RELEASE_FN) ((int*) *(int*) texture_interface)[2])(texture_interface);
		texture->texture_handle.s32 = 0;
	}
}
