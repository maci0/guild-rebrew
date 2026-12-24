#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/net/net.h"
typedef struct Ent {
	unsigned short id;
	unsigned char kind;
	char pad3;
	unsigned int seed;
	char pad8[0x21c - 8];
} Ent;
/* SIZE 0x21c */

extern unsigned char gm_PlayerCount;
#include "Develop/DieGildeAddOn/game/game_data.h"

/* ADDRESS: GOLDTL 0x0047dd60 */
/* ADDRESS: GOLDDETL 0x0046cd20 */
/* ADDRESS: GOLDDE 0x0047e8b0 */
int gm_CanEvaluateMaster(ENTITY_SLOT* e)
{
	char* p;
	unsigned short idx;

	if (e->entity_state.c != 1 && e->entity_state.c != 2) {
		return 0;
	}
	if (!e->occupation_code.c) {
		return 0;
	}
	p = e->home_building.p;
	if (!p) {
		return 0;
	}
	idx = ((BUILDING_RECORD*) p)->slot_index.u16;
	if (idx == 0xffff) {
		return 0;
	}
	if (((Ent*) gm_EntitySlotTable)[idx].kind == 7) {
		return 0;
	}
	if (nt_ClientSocket != -1 && ((Ent*) gm_EntitySlotTable)[idx].kind != 6 &&
		((Ent*) gm_EntitySlotTable)[idx].seed % gm_PlayerCount != nt_LocalShardIndex) {
		return 0;
	}
	return 1;
}
