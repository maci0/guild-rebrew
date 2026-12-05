#include "Develop/Units/d3/lb_lobby_player_id_table.h"

extern LB_LOBBY_PLAYER_ID_TABLE lb_LobbyPlayerIdTable;

/* ADDRESS: GOLDTL 0x004ce180 */
/* ADDRESS: GOLDDE 0x004bb930 */
LB_LOBBY_PLAYER_ID_TABLE* lb_GetPlayerList(void)
{
	return &lb_LobbyPlayerIdTable;
}
