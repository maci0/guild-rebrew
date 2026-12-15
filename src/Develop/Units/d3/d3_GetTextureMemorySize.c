#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/d3/d3_texture_tl.h"
typedef struct D3_TEXTURE_MEMORY_FLAGS {
	unsigned char b0 : 1;
	unsigned char is_alias : 1;
	unsigned char b2 : 1;
	unsigned char b3 : 1;
	unsigned char b4 : 1;
	unsigned char b5 : 1;
	unsigned char memory_counted : 1;
	unsigned char b7 : 1;
} D3_TEXTURE_MEMORY_FLAGS;
/* SIZE 0x1 */

extern char* d3_TextureBank;

/* ADDRESS: GOLDTL 0x00459d00 */
int d3_GetTextureMemorySize(char* texture_record, int unused)
{
	int texture_bytes;

	texture_bytes = 0;
	if (texture_record != 0 &&
		!((D3_TEXTURE_MEMORY_FLAGS*) (&((D3_TEXTURE_TL*) texture_record)->texture_flags))->memory_counted) {
		texture_bytes = sizeof(D3_TEXTURE_TL);
		if (((D3_TEXTURE_MEMORY_FLAGS*) (&((D3_TEXTURE_TL*) texture_record)->texture_flags))->is_alias) {
			((D3_TEXTURE_MEMORY_FLAGS*) (&((D3_TEXTURE_TL*) texture_record)->texture_flags))->memory_counted = 1;
			texture_record =
				d3_TextureBank + ((D3_TEXTURE_TL*) texture_record)->alias_texture_index * sizeof(D3_TEXTURE_TL);
		}
		if (!((D3_TEXTURE_MEMORY_FLAGS*) (&((D3_TEXTURE_TL*) texture_record)->texture_flags))->memory_counted) {
			((D3_TEXTURE_MEMORY_FLAGS*) (&((D3_TEXTURE_TL*) texture_record)->texture_flags))->memory_counted = 1;
		}
	}
	return texture_bytes;
}
