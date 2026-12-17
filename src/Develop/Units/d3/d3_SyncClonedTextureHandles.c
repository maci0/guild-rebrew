/* SIZE 0x70 */
#include "Develop/Units/d3/d3_object.h"
typedef struct D3_TEXTURE_CLONE_RECORD {
	char name[0x40];
	int reference_count;
	int alias_texture_index;
	int id;
	int pad4c;
	int texture_handle;
	unsigned char texture_flags;
	char pad55[0xf];
	int width;
	int source_width;
	int pad6c;
} D3_TEXTURE_CLONE_RECORD;

extern char* d3_TextureBank;

/* ADDRESS: GOLDDETL 0x00451dd0 */
void d3_SyncClonedTextureHandles(D3_TEXTURE_CLONE_RECORD* texture)
{
	D3_TEXTURE_CLONE_RECORD* texture_bank;
	int source_index;
	unsigned int texture_index;

	if ((texture->texture_flags & 2) == 0 && texture->name[0] != '*') {
		source_index = texture - ((D3_TEXTURE_CLONE_RECORD*) d3_TextureBank);
		texture_bank = ((D3_TEXTURE_CLONE_RECORD*) d3_TextureBank);
		for (texture_index = 0; texture_index < d3_TextureBankCount; texture_index++) {
			if (texture_bank[texture_index].reference_count > 0 &&
				(texture_bank[texture_index].texture_flags & 2) != 0 &&
				texture_bank[texture_index].alias_texture_index == source_index) {
				texture_bank[texture_index].texture_handle = texture->texture_handle;
				texture_bank[texture_index].width = texture->width;
				texture_bank[texture_index].source_width = texture->source_width;
			}
		}
	}
}
