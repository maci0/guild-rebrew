#include "Develop/Units/d3/client_scene_resources.h"
extern int d3d_UsedTexFormat[20];
extern unsigned char g_633450;

typedef struct D3_TEX_CK_FLAGS {
	unsigned char bit0 : 1;
	unsigned char bit1 : 1;
	unsigned char color_key_enabled : 1;
} D3_TEX_CK_FLAGS;

unsigned char d3_ReloadTextureSurfaces(SCENE_RESOURCE* resource);

/* ADDRESS: GOLD 0x004611a0 */
/* ADDRESS: GOLDDE 0x004611b0 */
unsigned char d3_SetTextureColorKey(SCENE_RESOURCE* resource, unsigned char selector)
{
	SCENE_RESOURCE* texture;
	D3_TEX_CK_FLAGS* flags;

	texture = resource;
	if (texture == 0 || g_633450 == 0) {
		return 0;
	}
	if (texture->flags & 2) {
		texture = (SCENE_RESOURCE*) (*(char**) &d3_TextureBank + (texture->alias << 7));
	}
	if (*(int*) ((int) &d3d_UsedTexFormat + 0x18) == *(int*) ((int) &d3d_UsedTexFormat + 0x3c) &&
		*(int*) ((int) &d3d_UsedTexFormat + 0x1c) == *(int*) 0x00fe7a00 &&
		*(int*) ((int) &d3d_UsedTexFormat + 0x20) == *(int*) ((int) &d3d_UsedTexFormat + 0x44)) {
		return 0;
	}
	flags = (D3_TEX_CK_FLAGS*) &texture->flags;
	if (flags->color_key_enabled == selector) {
		return 0;
	}
	flags->color_key_enabled = selector;
	return d3_ReloadTextureSurfaces(texture);
}
