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

/* ADDRESS: GOLDDE 0x004325a0 */
void d3_ConfigureSceneRenderQuality(unsigned char a1, int a2, unsigned char a3, unsigned int a4, SCENE_PROGRESS progress)
{
	int save;
	unsigned int i;
	unsigned int t;

	save = d3_CurrentContextIndex;
	d3_ResetSceneAuxSlots();
	for (i = 0; i < 64; i++) {
		if (i != (unsigned int)save && ((Player*)d3_SceneContextSlots)[i].active != 0) {
			d3_SelectSceneContext(i, 1);
			d3_ResetSceneAuxSlots();
		}
	}
	d3_SelectSceneContext(save, 1);
	t = d3_ShadowMaxTextureSize;
	d3_ReleaseAllShadowTextures();
	d3_RenderQualityFlags.on = a4 > 0;
	d3_ShadowTextureSize = t < a4 ? t : a4;
	d3_AllocShadowTextures();
	d3_SetFloorMipmapping(a1);
	if (d3_TextureMipSkip != a3) {
		d3_TextureMipSkip = a3;
		d3_ReloadSceneTextureSurfaces(progress);
	}
}
