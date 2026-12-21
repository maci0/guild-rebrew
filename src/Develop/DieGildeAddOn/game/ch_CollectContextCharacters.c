#include "Develop/DieGildeAddOn/game/game_data.h"
void ch_SetVisible(char*, int);

/* SIZE 0x21c */
struct s_7f4ca0 {
	char pad[0x184];
	char* d;
	char pad2[0x94];
};

#include <string.h>

/* ADDRESS: GOLDDETL 0x00519380 */
/* ADDRESS: GOLDDE 0x0052b2a0 */
void ch_CollectContextCharacters(char* building)
{
	struct s_7f4ca0** next_slot;
	int slot_index;

	memset(((struct s_7f4ca0**) ch_ContextCharacters), 0, sizeof(struct s_7f4ca0* [32]));
	if (building != 0) {
		next_slot = ((struct s_7f4ca0**) ch_ContextCharacters);
		for (slot_index = 0;
			 slot_index < 768 && (int) next_slot < (int) &((struct s_7f4ca0**) ch_ContextCharacters)[31];
			 slot_index++) {
			if (((struct s_7f4ca0*) gm_EntitySlotTable)[slot_index].d != 0 &&
				*(int*) (((struct s_7f4ca0*) gm_EntitySlotTable)[slot_index].d + 0x2c) == *(int*) (building + 1)) {
				*next_slot++ = &((struct s_7f4ca0*) gm_EntitySlotTable)[slot_index];
				if ((int) next_slot > (int) &((struct s_7f4ca0**) ch_ContextCharacters)[8]) {
					ch_SetVisible(((struct s_7f4ca0*) gm_EntitySlotTable)[slot_index].d, 0);
				}
			}
		}
	}
	else {
		next_slot = ((struct s_7f4ca0**) ch_ContextCharacters);
		for (slot_index = 0;
			 slot_index < 768 && (int) next_slot < (int) &((struct s_7f4ca0**) ch_ContextCharacters)[31];
			 slot_index++) {
			if (((struct s_7f4ca0*) gm_EntitySlotTable)[slot_index].d != 0 &&
				*(int*) (((struct s_7f4ca0*) gm_EntitySlotTable)[slot_index].d + 0x2c) == -1) {
				*next_slot++ = &((struct s_7f4ca0*) gm_EntitySlotTable)[slot_index];
			}
		}
	}
}
