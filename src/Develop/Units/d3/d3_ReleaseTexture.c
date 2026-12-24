#ifdef REBREW_GOLD
#include "Develop/Units/d3/client_scene_resources.h"
extern unsigned int d3_TextureCount;
void d3_ReleaseSceneResourceData(SCENE_RESOURCE*);

/* ADDRESS: GOLD 0x0045fbb0 */
/* ADDRESS: GOLDDE 0x0045fbc0 */
void d3_ReleaseTexture(SCENE_RESOURCE* resource)
{
	SCENE_RESOURCE* candidate;
	unsigned int candidate_index, alias_index;
	int source_index, replacement_index;
	if (!resource || resource->level <= 0) {
		return;
	}
	if (*(int*) &resource->animation_frame_count > 0 && resource->animation_frame_index == 0) {
		candidate = d3_TextureBank;
		for (candidate_index = 0; candidate_index < d3_TextureBankCount; ++candidate_index, ++candidate) {
			if (candidate->level > 0 && candidate->id == resource->id && candidate->animation_frame_index > 0) {
				d3_ReleaseTexture(candidate);
			}
		}
	}
	--resource->level;
	if (resource->level > 0) {
		return;
	}
	if (resource->flags & 2) {
		resource->com60 = 0;
		resource->com64 = 0;
		resource->tracked = 0;
	}
	else {
		source_index = resource - d3_TextureBank;
		candidate = d3_TextureBank;
		for (candidate_index = 0; candidate_index < d3_TextureBankCount; ++candidate_index, ++candidate) {
			if (candidate->level > 0 && (candidate->flags & 2) && candidate->alias == source_index) {
				candidate->flags &= ~2;
				candidate->alias = resource->alias;
				replacement_index = candidate - d3_TextureBank;
				for (alias_index = candidate_index + 1, ++candidate; alias_index < d3_TextureBankCount;
					 ++alias_index, ++candidate) {
					if (candidate->level > 0 && (candidate->flags & 2) && candidate->alias == source_index) {
						candidate->alias = replacement_index;
					}
				}
				break;
			}
		}
		if (candidate_index == d3_TextureBankCount) {
			d3_ReleaseSceneResourceData(resource);
		}
	}
	resource->level = 0;
	--d3_TextureCount;
}
#else
#include "Develop/Units/d3/d3_object.h"
extern char* d3_TextureBank;
#include "Develop/DieGildeAddOn/game/game_data.h"

/* Native TL texture stride: 0x70 bytes. */
typedef struct {
	char name[0x40];
	int reference_count;
	int alias_texture_index;
	int animation_group_id;
	char unknown_4c[4];
	int texture_handle;
	char texture_flags;
	char unknown_55[7];
	unsigned char animation_frame_count;
	char animation_frame_index;
	char unknown_5e[0x12];
} D3_TEXTURE_RELEASE_RECORD;

enum {
	D3_TEXTURE_IS_ALIAS = 2
};

/* ADDRESS: GOLDTL 0x0045bfb0 */
/* ADDRESS: GOLDDETL 0x00451070 */
void d3_ReleaseTexture(int texture_address)
{
	D3_TEXTURE_RELEASE_RECORD* texture;
	D3_TEXTURE_RELEASE_RECORD* candidate;
	unsigned int candidate_index;
	unsigned int remaining_index;
	int source_index;
	int replacement_index;

	texture = (D3_TEXTURE_RELEASE_RECORD*) texture_address;
	if (texture == 0 || texture->reference_count <= 0) {
		return;
	}
	if (*(int*) &texture->animation_frame_count > 0 && texture->animation_frame_index == 0) {
		candidate = (D3_TEXTURE_RELEASE_RECORD*) d3_TextureBank;
		for (candidate_index = 0; candidate_index < d3_TextureBankCount; candidate_index++, candidate++) {
			if (candidate->reference_count > 0 && candidate->animation_group_id == texture->animation_group_id &&
				(unsigned char) candidate->animation_frame_index > 0) {
				d3_ReleaseTexture((int) candidate);
			}
		}
	}
	texture->reference_count = texture->reference_count - 1;
	if (texture->reference_count > 0) {
		return;
	}
	if (texture->texture_flags & D3_TEXTURE_IS_ALIAS) {
		texture->texture_handle = 0;
	}
	else {
		source_index = ((char*) texture - d3_TextureBank) / (int) sizeof(*texture);
		candidate = (D3_TEXTURE_RELEASE_RECORD*) d3_TextureBank;
		for (candidate_index = 0; candidate_index < d3_TextureBankCount; candidate_index++, candidate++) {
			if (candidate->reference_count > 0 && (candidate->texture_flags & D3_TEXTURE_IS_ALIAS) &&
				candidate->alias_texture_index == source_index) {
				candidate->texture_flags = candidate->texture_flags & (0xff ^ D3_TEXTURE_IS_ALIAS);
				candidate->alias_texture_index = texture->alias_texture_index;
				replacement_index = ((char*) candidate - d3_TextureBank) / (int) sizeof(*candidate);
				for (remaining_index = candidate_index + 1, candidate++; remaining_index < d3_TextureBankCount;
					 remaining_index++, candidate++) {
					if (candidate->reference_count > 0 && (candidate->texture_flags & D3_TEXTURE_IS_ALIAS) &&
						candidate->alias_texture_index == source_index) {
						candidate->alias_texture_index = replacement_index;
					}
				}
				break;
			}
		}
		if (candidate_index == d3_TextureBankCount) {
			d3_ReleaseTextureInterface((char*) texture);
		}
	}
	texture->reference_count = 0;
	d3_TextureCount = d3_TextureCount - 1;
}
#endif
