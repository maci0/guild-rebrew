/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
typedef struct Ent {
	unsigned short id;
	unsigned char kind;
	char pad3[5];
	unsigned char age;
	char pad9[0x16c - 9];
	int owner;
	char pad170[0x180 - 0x170];
	unsigned char task;
	char pad181[0x21c - 0x181];
} Ent;
/* SIZE 0x21c */

unsigned short gm_RandomMod(int n);

/* ADDRESS: GOLDTL 0x0048f450 */
/* ADDRESS: GOLDDETL 0x0047e320 */
/* ADDRESS: GOLDDE 0x0048feb0 */
Ent* ai_PickIdleGraveyardWorker(int owner)
{
	unsigned short list[8];
	int n;
	int i;

	n = 0;
	for (i = 0; i < 768; i++) {
		if (n >= 8) {
			break;
		}
		if (((Ent*) gm_EntitySlotTable)[i].id != 0xffff && ((Ent*) gm_EntitySlotTable)[i].kind == 0x14 &&
			((Ent*) gm_EntitySlotTable)[i].owner == owner && ((Ent*) gm_EntitySlotTable)[i].age > 0 &&
			((Ent*) gm_EntitySlotTable)[i].task != 0x88 && ((Ent*) gm_EntitySlotTable)[i].task != 0x90 &&
			((Ent*) gm_EntitySlotTable)[i].task != 0x89 && ((Ent*) gm_EntitySlotTable)[i].task != 0x8a) {
			list[n++] = i;
		}
	}
	if (n < 2) {
		return 0;
	}
	return &((Ent*) gm_EntitySlotTable)[list[gm_RandomMod(n)]];
}
