#include "Develop/DieGildeAddOn/command/lb_lobby_player_id_table.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"

#include <string.h>
extern LB_LOBBY_PLAYER_ID_TABLE lb_LobbyPlayerIdTable;
extern int lb_LobbySessionParam;

#pragma intrinsic(memcpy, memset)

#if defined(REBREW_GOLD)
typedef struct ResetState {
	unsigned char padding[0xfc];
	unsigned int field_fc;
	unsigned int field_100;
} ResetState;

typedef struct ResetOwner {
	unsigned char padding[0x1ec];
	ResetState* state;
} ResetOwner;

extern void* g_633448;
extern unsigned char g_633b14;
extern unsigned int g_fb925c;
extern unsigned int g_fb9220;

/* ADDRESS: GOLD 0x0043e1b0 */
/* ADDRESS: GOLDDE 0x0043e1b0 */
void d3_ResetSceneState(char increment)
{
	if (increment != 0) {
		++d3_CurrentTick;
	}
	g_633b14 = 0;
	((ResetOwner*) g_633448)->state->field_100 = 0;
	((ResetOwner*) g_633448)->state->field_fc = 0;
	g_fb925c = 0;
	g_fb9220 = 0;
}
#else
/* ADDRESS: GOLDTL 0x004ce150 */
void d3_ResetSceneState(void)
{
	memset((void*) &lb_LobbyPlayerIdTable, 0, 36);
	memset(d3_SceneEntries, 0, 0x2b8);
	d3_LobbySceneState = 0;
	lb_LocalClientId = 0;
	lb_LobbySessionParam = 0;
}
#endif
