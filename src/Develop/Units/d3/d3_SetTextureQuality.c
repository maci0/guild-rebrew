/* clang-format off */
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/Units/d3/d3_d3d_device.h"
/* clang-format on */

char d3_TraverseSceneObjects(char*, char*, unsigned int, void (*)(char*));

/* Inferred name; sets floor texture options, shadows and texture detail. */
/* ADDRESS: GOLD 0x0043c4e0 */
/* ADDRESS: GOLDDE 0x0043c4e0 */
void d3_SetTextureQuality(
	int floorMode,
	unsigned int resolution,
	unsigned char detail,
	unsigned char shadows,
	SCENE_PROGRESS progress
)
{
	if (d3d_AppliedOptions.shadows != shadows || d3_TextureMipSkip != detail) {
		d3d_AppliedOptions.shadows = shadows;
		d3_TraverseSceneObjects(*(char**) &d3_ActiveScene, 0, 0xc0, (void (*)(char*)) d3_ClearAuxSlotState);
	}
	d3_SetFloorTextureMode(floorMode);
	d3_SetFloorTextureResolution(resolution & 255);
	if (d3_TextureMipSkip != detail) {
		d3_ResetFloorTileCache();
		d3_TextureMipSkip = detail;
		d3_ReloadAllTextures(1, progress);
	}
}
