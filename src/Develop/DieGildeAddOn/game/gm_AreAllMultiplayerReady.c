/* clang-format off */
#include "Develop/DieGildeAddOn/command/lb_lobby_player_id_table.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */

extern int g_9baadc;
extern unsigned char g_9baa96;
extern LB_LOBBY_PLAYER_ID_TABLE lb_LobbyPlayerIdTable;
extern int g_9baa24[8];

/* ADDRESS: GOLDDETL 0x004bb870 */
/* ADDRESS: GOLDDE 0x004cd510 */
int gm_AreAllMultiplayerReady(void)
{
	unsigned int need;
	unsigned int cnt;
	int i;
	char* r;

	/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
	if (g_9baadc == 0x3f) {
		need = g_9baa96;
	}
	else {
		need = g_9baa96;
	}
	if (lb_LobbyPlayerIdTable.count < need) {
		return 0;
	}
	cnt = 0;
	for (i = 0; i < 8; i++) {
		if (g_9baa24[i] != 0) {
			r = d3_GetSceneEntry(g_9baa24[i]);
			if (r == 0) {
				return 0;
			}
			if (*(int*) (r + 4) == 1) {
				cnt++;
			}
		}
	}
	return cnt == need;
}
