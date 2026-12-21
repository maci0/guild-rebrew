#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
void cut_RunTurnRound(unsigned char* cutscene, int id);

/* ADDRESS: GOLD 0x004e0010 */
/* ADDRESS: GOLDTL 0x004e1920 */
/* ADDRESS: GOLDDETL 0x004ce340 */
/* ADDRESS: GOLDDE 0x004e0010 */
void cut_RunTobyCutscene(int cutscene)
{
	cut_StartSceneCutscene("cutscene_toby.ed3");
	cut_RunTurnRound(cutscene, 0);
	cut_RunTurnRound(cutscene, 0);
	cut_WaitTicks(5);
	cut_CleanupCutscene();
}
