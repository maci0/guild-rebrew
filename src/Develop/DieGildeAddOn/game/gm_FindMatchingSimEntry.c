#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

/* SIZE 0xc */
struct SIM_ENTITY_ENTRY {
	char* e;
	int a;
	int b;
};

/* ADDRESS: GOLDTL 0x00555490 */
/* ADDRESS: GOLDDETL 0x0053b840 */
/* ADDRESS: GOLDDE 0x0054d1e0 */
int gm_FindMatchingSimEntry(ENTITY_SLOT* o, struct SIM_ENTITY_ENTRY* tab, int* out)
{
	int i;

	if (o->entity_index.u16 != 0xffff && o->health.c != 0 && o->entity_state.c == 0 && o->character_instance.p != 0 &&
		gm_IsLocalSimEntity((char*) o) != 0) {
		for (i = 0; i < 16; i++) {
			if (tab[i].e == 0) {
				return 0;
			}
			if (*(int*) (tab[i].e + 1) == *(int*) (o->character_instance.p + 0x2c) &&
				*(unsigned short*) (tab[i].e + 0x27) != 0xffff) {
				*out = i;
				return 1;
			}
		}
	}
	return 0;
}
