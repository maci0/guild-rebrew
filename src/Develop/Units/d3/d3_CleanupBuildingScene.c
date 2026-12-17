/* clang-format off */
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern int evt_ShopIntroScriptId;
extern int d3_MaxLightingUpdateVerts;
extern int d3_MaxGeometryUpdateVerts;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void d3_TraverseSceneObjects(int, int, int, void*);
void d3snd_StopSceneObjectSfxVoice(void);
char* evt_FindScriptById(int);
void evt_RequestScriptExit(char*);
/* ADDRESS: GOLD 0x5136e0 */

/* ADDRESS: GOLDDETL 0x00501940 */
/* ADDRESS: GOLD 0x005136e0 */
void d3_CleanupBuildingScene(void)
{
	char* p;

	d3_TraverseSceneObjects(d3_ActiveScene, 0, 0xa0, (void*) d3snd_StopSceneObjectSfxVoice);
	d3snd_StopAllAmbientVoices();
	d3_MaxLightingUpdateVerts = 0x400;
	d3_MaxGeometryUpdateVerts = 0x40;
	if (evt_ShopIntroScriptId != -1) {
		p = evt_FindScriptById(evt_ShopIntroScriptId);
		if (p != 0) {
			evt_RequestScriptExit(p);
			evt_WaitForScriptExit(*(int*) (p + 0x100));
			evt_ShopIntroScriptId = -1;
		}
	}
	ch_ClearSceneActionFinishCallbacks(d3_ActiveScene);
	ch_RenderSceneId = -1;
}
