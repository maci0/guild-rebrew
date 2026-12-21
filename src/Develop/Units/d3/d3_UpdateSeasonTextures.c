/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

void gm_GetSeason(char*);
void d3_TraverseSceneObjects(int, int, int, void*);
void d3_ApplyVegetationTextureSet(void);
void d3_ApplySeasonTextureSet(void);

/* ADDRESS: GOLDDETL 0x004d1840 */
/* ADDRESS: GOLDDE 0x004e3650 */
void d3_UpdateSeasonTextures(void)
{
	gm_GetSeason(((char*) &gm_GameTime));
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0xc0, d3_ApplyVegetationTextureSet);
	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0xc0, d3_ApplySeasonTextureSet);
	d3_UpdateTerrainSeasonTextures();
}
