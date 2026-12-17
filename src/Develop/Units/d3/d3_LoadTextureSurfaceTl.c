#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/m_alloc/m_alloc.h"
enum {
	D3_TEXTURE_IS_ALIAS = 2,
	D3_TEXTURE_DISABLE_MIP_SKIP = 0x20
};

/* SIZE 0x70 */
typedef struct D3_TEXTURE_LOAD_RECORD {
	char name[0x40];
	int reference_count;
	int alias_texture_index;
	int animation_group_id;
	int pad4c;
	int texture_handle;
	unsigned char texture_flags;
	char pad55[0x5c - 0x55];
	unsigned char animation_frame_count;
	unsigned char animation_frame_index;
	char pad5e[2];
	int format;
	int width;
	int source_width;
	int pad6c;
} D3_TEXTURE_LOAD_RECORD;

extern unsigned char d3_TextureMipSkip;
extern char* d3_TextureBank;
extern int d3_DefaultMipLevels;

int d3_ResolveTexturePath(char* name);
void d3_SyncClonedTextureHandles(D3_TEXTURE_LOAD_RECORD* texture);

/* ADDRESS: GOLDTL 0x0045ce90 */
/* ADDRESS: GOLDDETL 0x00451e40 */
void d3_LoadTextureSurfaceTl(D3_TEXTURE_LOAD_RECORD* texture)
{
	D3_TEXTURE_LOAD_RECORD* candidate;
	int resolved_path;
	unsigned int texture_index;
	unsigned char saved_mip_skip;

	if (texture != 0 && texture->reference_count > 0) {
		if (texture->texture_flags & D3_TEXTURE_IS_ALIAS) {
			texture = (D3_TEXTURE_LOAD_RECORD*) d3_TextureBank + texture->alias_texture_index;
		}
		saved_mip_skip = d3_TextureMipSkip;
		if (texture->texture_handle == 0 && texture->alias_texture_index != 0 && texture->name[0] != '*') {
			resolved_path = d3_ResolveTexturePath(texture->name);
			if (resolved_path != 0) {
				int mip_levels = d3_DefaultMipLevels;
				d3_TextureMipSkip = (texture->texture_flags & D3_TEXTURE_DISABLE_MIP_SKIP) ? 0 : saved_mip_skip;
				d3_LoadTextureFromFile(
					(char*) resolved_path,
					texture->format,
					(struct D3DTexture8Com**) &texture->texture_handle,
					mip_levels,
					texture->source_width,
					texture->source_width
				);
				texture->width = (unsigned int) texture->source_width >> d3_TextureMipSkip;
			}
		}
		d3_SyncClonedTextureHandles(texture);
		d3_TextureMipSkip = saved_mip_skip;
		if (texture->animation_frame_count > 1 && texture->animation_frame_index == 0) {
			candidate = (D3_TEXTURE_LOAD_RECORD*) d3_TextureBank;
			for (texture_index = 0; texture_index < d3_TextureBankCount; texture_index++, candidate++) {
				if (candidate->reference_count > 0 && candidate->animation_group_id == texture->animation_group_id &&
					candidate->animation_frame_index > 0) {
					d3_LoadTextureSurfaceTl(candidate);
				}
			}
		}
	}
}
