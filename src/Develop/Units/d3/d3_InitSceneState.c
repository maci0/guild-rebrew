#include <string.h>

#include "Develop/Units/d3/g_9baa20.h"
#include "Develop/Units/d3/d3_object.h"

extern int g_9baa00;
extern int g_9baa08;
extern Rec9baa20 g_9baa20;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int g_9badd4;

/* ADDRESS: GOLDDE 0x004bb8e0 */
void __cdecl d3_InitSceneState(int clientId, int sessionParam)
{
	memset(&g_9baa20, 0, 0x24);
	memset(d3_SceneEntries, 0, 0x2b8);
	g_9baa00 = 1;
	lb_LocalClientId = clientId;
	g_9badd4 = sessionParam;
	g_9baa08 = 0;
}
