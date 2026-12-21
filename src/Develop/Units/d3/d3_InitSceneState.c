/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/command/lb_lobby_player_id_table.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

extern int g_9baa08;
extern LB_LOBBY_PLAYER_ID_TABLE lb_LobbyPlayerIdTable;
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern int lb_LobbySessionParam;

/* ADDRESS: GOLDDETL 0x004bb8e0 */
/* ADDRESS: GOLDDE 0x004cd580 */
void d3_InitSceneState(int clientId, int sessionParam)
{
	memset(&lb_LobbyPlayerIdTable, 0, 0x24);
	memset(d3_SceneEntries, 0, 0x2b8);
	d3_LobbySceneState = 1;
	lb_LocalClientId = clientId;
	lb_LobbySessionParam = sessionParam;
	g_9baa08 = 0;
}
