/* SIZE 0x3dc */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
typedef struct Player {
	int active;
	char rest[0x3d8];
} Player;

/* SIZE 0x1 */
typedef struct Flags {
	unsigned char lo : 2;
	unsigned char on : 3;
	unsigned char hi : 3;
} Flags;

#include "Develop/client_types.h"
extern D3_SCENE_CONTEXT_SLOT d3_SceneContextSlots[64];
extern unsigned int d3_ShadowMaxTextureSize;
extern Flags d3_RenderQualityFlags;
extern unsigned char d3_TextureMipSkip;

void d3_SelectSceneContext(int, int);
#include "Develop/Units/d3/client_scene_loader.h"

/* ADDRESS: GOLDDETL 0x004325a0 */
void d3_ConfigureSceneRenderQuality(
	unsigned char floor_mipmapping,
	int unused,
	unsigned char texture_mip_skip,
	unsigned int requested_shadow_texture_size,
	SCENE_PROGRESS progress
)
{
	int previous_context;
	unsigned int context_index;
	unsigned int max_shadow_texture_size;

	previous_context = d3_CurrentContextIndex;
	d3_ResetSceneAuxSlots();
	for (context_index = 0; context_index < 64; context_index++) {
		if (context_index != (unsigned int) previous_context &&
			((Player*) d3_SceneContextSlots)[context_index].active != 0) {
			d3_SelectSceneContext(context_index, 1);
			d3_ResetSceneAuxSlots();
		}
	}
	d3_SelectSceneContext(previous_context, 1);
	max_shadow_texture_size = d3_ShadowMaxTextureSize;
	d3_ReleaseAllShadowTextures();
	d3_RenderQualityFlags.on = requested_shadow_texture_size > 0;
	d3_ShadowTextureSize = max_shadow_texture_size < requested_shadow_texture_size ? max_shadow_texture_size
																				   : requested_shadow_texture_size;
	d3_AllocShadowTextures();
	d3_SetFloorMipmapping(floor_mipmapping);
	if (d3_TextureMipSkip != texture_mip_skip) {
		d3_TextureMipSkip = texture_mip_skip;
		d3_ReloadSceneTextureSurfaces(progress);
	}
}
