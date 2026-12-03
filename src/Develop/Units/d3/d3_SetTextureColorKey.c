#include "Develop/Units/d3/client_scene_resources.h"

typedef struct D3_TEX_CK_FLAGS {
	unsigned char bit0 : 1;
	unsigned char bit1 : 1;
	unsigned char colorkey : 1;
} D3_TEX_CK_FLAGS;

unsigned char __cdecl d3_ReloadTextureSurfaces(SCENE_RESOURCE* resource);

/* ADDRESS: GOLD 0x004611a0 */
unsigned char __cdecl d3_SetTextureColorKey(SCENE_RESOURCE* resource, unsigned char selector)
{
	char* tex;
	D3_TEX_CK_FLAGS* flags;

	tex = (char*) resource;
	if (tex == 0 || *(unsigned char*) 0x00633450 == 0) {
		return 0;
	}
	if (*(unsigned char*) (tex + 0x68) & 2) {
		tex = *(char**) &d3_TextureBank + (*(int*) (tex + 0x4c) << 7);
	}
	if (*(int*) 0x00fe79d8 == *(int*) 0x00fe79fc &&
	    *(int*) 0x00fe79dc == *(int*) 0x00fe7a00 &&
	    *(int*) 0x00fe79e0 == *(int*) 0x00fe7a04) {
		return 0;
	}
	flags = (D3_TEX_CK_FLAGS*) (tex + 0x68);
	if (flags->colorkey == selector) {
		return 0;
	}
	flags->colorkey = selector;
	return d3_ReloadTextureSurfaces((SCENE_RESOURCE*) tex);
}
