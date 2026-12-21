#include "Develop/DieGildeAddOn/command/lb_lobby_player_id_table.h"

LB_LOBBY_PLAYER_ID_TABLE lb_LobbyPlayerIdTable;

/* ADDRESS: GOLDTL 0x004ce180 */
/* ADDRESS: GOLDDETL 0x004bb930 */
LB_LOBBY_PLAYER_ID_TABLE* lb_GetPlayerList(void)
{
	return &lb_LobbyPlayerIdTable;
}
