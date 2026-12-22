/* clang-format off */
#include "Develop/Units/d3/client_scene_loader.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

char d3_TraverseSceneObjects(char*, char*, unsigned int, void (*)(char*));

typedef struct G_FE7671 {
	unsigned char filter : 3;
	unsigned char rest : 5;
} G_FE7671;
extern G_FE7671 g_fe7671;
extern unsigned char g_63342c;

/* Inferred name; sets floor texture options, filtering and texture detail. */
/* ADDRESS: GOLD 0x0043c4e0 */
/* ADDRESS: GOLDDE 0x0043c4e0 */
void d3_SetTextureQuality(
	int floorMode,
	unsigned int resolution,
	unsigned char detail,
	unsigned char filtering,
	SCENE_PROGRESS progress
)
{
	if (g_fe7671.filter != filtering || g_63342c != detail) {
		g_fe7671.filter = filtering;
		d3_TraverseSceneObjects(*(char**) &d3_ActiveScene, 0, 0xc0, (void (*)(char*)) d3_ClearAuxSlotState);
	}
	d3_SetFloorTextureMode(floorMode);
	d3_SetFloorTextureResolution(resolution & 255);
	if (g_63342c != detail) {
		d3_ResetFloorTileCache();
		g_63342c = detail;
		d3_ReloadAllTextures(1, progress);
	}
}
