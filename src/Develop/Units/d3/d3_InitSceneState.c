#include <string.h>

#include "Develop/Units/d3/g_9baa20.h"
#include "Develop/Units/d3/d3_object.h"

extern int d3_LobbySceneState;
extern int g_9baa08;
extern Rec9baa20 lb_LobbyPlayerIdTable;
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int lb_LobbySessionParam;

/* ADDRESS: GOLDDE 0x004bb8e0 */
void __cdecl d3_InitSceneState(int clientId, int sessionParam)
{
	memset(&lb_LobbyPlayerIdTable, 0, 0x24);
	memset(d3_SceneEntries, 0, 0x2b8);
	d3_LobbySceneState = 1;
	lb_LocalClientId = clientId;
	lb_LobbySessionParam = sessionParam;
	g_9baa08 = 0;
}
