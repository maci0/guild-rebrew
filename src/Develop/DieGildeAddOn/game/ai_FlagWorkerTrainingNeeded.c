/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
typedef struct Ent {
	unsigned short id;
	char pad2[0x7f];
	unsigned char b81;
	unsigned char b82;
	unsigned char b83;
	unsigned char b84;
	char pad85[0x165 - 0x85];
	unsigned char alive;
	char pad166[6];
	int owner;
	char pad170[0xc];
	unsigned char* job;
	char pad180[0x34];
	int flags;
	char pad1b8[0x10];
	int state;
	char pad1cc[0x21c - 0x1cc];
} Ent;
/* SIZE 0x21c */

unsigned short gm_RandomMod(int n);

/* ADDRESS: GOLDTL 0x00488a20 */
/* ADDRESS: GOLDDETL 0x004778f0 */
/* ADDRESS: GOLDDE 0x00489480 */
int ai_FlagWorkerTrainingNeeded(Ent* e)
{
	int found;
	int i;

	if (e->state & 4) {
		return 0;
	}
	e->state |= 4;
	found = 0;
	for (i = 0; !found && i < 768; i++) {
		if (((Ent*) gm_EntitySlotTable)[i].id != 0xffff && ((Ent*) gm_EntitySlotTable)[i].owner == e->owner &&
			((Ent*) gm_EntitySlotTable)[i].alive != 0 &&
			(((Ent*) gm_EntitySlotTable)[i].job == 0 || *((Ent*) gm_EntitySlotTable)[i].job == 4 ||
			 *((Ent*) gm_EntitySlotTable)[i].job == 0x8c) &&
			(((Ent*) gm_EntitySlotTable)[i].state & 4) == 0) {
			if (((Ent*) gm_EntitySlotTable)[i].b81 < 168.0f || ((Ent*) gm_EntitySlotTable)[i].b82 < 168.0f ||
				((Ent*) gm_EntitySlotTable)[i].b84 < 168.0f) {
				found = 1;
			}
		}
	}
	if (found && gm_RandomMod(0x80) < 0x60) {
		return 0;
	}
	if (!found &&
		(((Ent*) gm_EntitySlotTable)[i].b81 < 252.0f || ((Ent*) gm_EntitySlotTable)[i].b82 < 252.0f ||
		 ((Ent*) gm_EntitySlotTable)[i].b84 < 252.0f) &&
		gm_RandomMod(0x80) > 0x20) {
		return 0;
	}
	for (i = 0; i < 768; i++) {
		if (((Ent*) gm_EntitySlotTable)[i].id != 0xffff && ((Ent*) gm_EntitySlotTable)[i].owner == e->owner &&
			((Ent*) gm_EntitySlotTable)[i].alive != 0 &&
			(((Ent*) gm_EntitySlotTable)[i].job == 0 || *((Ent*) gm_EntitySlotTable)[i].job == 4 ||
			 *((Ent*) gm_EntitySlotTable)[i].job == 0x8c) &&
			(((Ent*) gm_EntitySlotTable)[i].state & 4) == 0) {
			((Ent*) gm_EntitySlotTable)[i].flags |= 0x10;
		}
	}
	return 1;
}
