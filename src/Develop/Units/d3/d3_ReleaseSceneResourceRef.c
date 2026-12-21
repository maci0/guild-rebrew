#include "Develop/Units/d3/client_scene_resources.h"
extern unsigned int d3_TextureCount;
void d3_ReleaseSceneResourceData(SCENE_RESOURCE*);

/* ADDRESS: GOLD 0x0045fbb0 */
/* ADDRESS: GOLDDE 0x0045fbc0 */
void d3_ReleaseSceneResourceRef(SCENE_RESOURCE* resource)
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
				d3_ReleaseSceneResourceRef(candidate);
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
