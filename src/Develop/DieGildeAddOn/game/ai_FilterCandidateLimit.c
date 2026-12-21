/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
/* clang-format on */

/* SIZE 0xe */

typedef struct {
	int f0;
	int f4;
	GAME_TIMESTAMP st;
} holder;
/* SIZE 0x18 */

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */

void sim_SetSyncParams(GAME_TIMESTAMP*, unsigned char, unsigned char, unsigned char);
int gm_GetElapsedMinutes(GAME_TIMESTAMP*, GAME_TIMESTAMP*);

/* ADDRESS: GOLDDETL 0x004a35c0 */
/* ADDRESS: GOLDDE 0x004b5160 */
int ai_FilterCandidateLimit(holder* p, int flag, int limit)
{
	if (flag != 0) {
		if (p->st.unit_0 == 0 && p->st.hour == 0 && p->st.minute == 0 && p->st.second == 0) {
			p->st.unit_0 = (*(GAME_TIMESTAMP*) &gm_GameTime).unit_0;
			sim_SetSyncParams(
				&p->st,
				(*(GAME_TIMESTAMP*) &gm_GameTime).hour,
				(*(GAME_TIMESTAMP*) &gm_GameTime).minute,
				(*(GAME_TIMESTAMP*) &gm_GameTime).second
			);
		}
		return gm_GetElapsedMinutes(&p->st, &(*(GAME_TIMESTAMP*) &gm_GameTime)) >= limit;
	}
	p->st.unit_0 = 0;
	sim_SetSyncParams(&p->st, 0, 0, 0);
	return 0;
}
