typedef struct {
	int id;
	char pad[0x28];
} Slot2c;
/* SIZE 0x2c */

typedef struct {
	char head[0x94];
	Slot2c slots[16];
	char tail[8];
} Player35c;
/* SIZE 0x35c */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* ADDRESS: GOLDDETL 0x004bc2e0 */
/* ADDRESS: GOLDDE 0x004cdf80 */
Slot2c* gm_FindEntitySlot(char* entity)
{
	int n;
	int i;
	int j;
	Player35c* p;

	n = *(unsigned char*) ((char*) cut_ActiveBattleContext + 0x30);
	for (i = 0; i < n; i++) {
		p = &((Player35c*) cut_ParticipantSlots)[i];
		for (j = 0; j < 16; j++) {
			if (p->slots[j].id == *(int*) (entity + 4)) {
				return &p->slots[j];
			}
		}
	}
	return 0;
}
