#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLD 0x004e50e0 */
/* ADDRESS: GOLDTL 0x004e6a70 */
/* ADDRESS: GOLDDETL 0x004d32c0 */
/* ADDRESS: GOLDDE 0x004e50e0 */
int gm_FindPlayerById(int id)
{
	int i;
	int a;

	i = 0;
	for (a = (int) cut_ParticipantSlots + 0x10; a < (int) cut_ParticipantSlots + 0x35d0; a += 0x35c, i++) {
		if (*(int*) a == id) {
			return ((int) cut_ParticipantSlots + i * 860);
		}
	}
	return 0;
}
