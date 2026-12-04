#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
int __cdecl cut_RunTurnRound(int a, int b);

/* ADDRESS: GOLDTL 0x004e1920 */
/* ADDRESS: GOLDDE 0x004ce340 */
void __cdecl cut_RunTobyCutscene(int cutscene)
{
	cut_StartSceneCutscene("cutscene_toby.ed3");
	cut_RunTurnRound(cutscene, 0);
	cut_RunTurnRound(cutscene, 0);
	cut_WaitTicks(5);
	cut_CleanupCutscene();
}
