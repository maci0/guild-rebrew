#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_texture_tl.h"
extern char* d3_TextureBank;

/* ADDRESS: GOLDTL 0x0045a170 */
int d3_GetAllTexturesMemorySize(void)
{
	int texture_bytes;
	unsigned int texture_index;
	D3_TEXTURE_TL* texture;

	texture_bytes = 0;
	d3_ResetMemoryCountFlags(0x14);
	texture = (D3_TEXTURE_TL*) d3_TextureBank;
	for (texture_index = 0; texture_index < d3_TextureBankCount; texture_index++, texture++) {
		if (texture->reference_count > 0) {
			texture_bytes += d3_GetTextureMemorySize((char*) texture, 0);
		}
	}
	return texture_bytes;
}
