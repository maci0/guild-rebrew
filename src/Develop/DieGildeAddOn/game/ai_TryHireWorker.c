/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_prototype.h"


#include "Develop/DieGildeAddOn/game/entity_record.h"


#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif

unsigned short gm_RandomMod(int n);
void gv_AssignGraveyardField(char* o);

/* ADDRESS: GOLDDETL 0x00476310 */
/* ADDRESS: GOLDDE 0x00487ea0 */
void ai_TryHireWorker(ENTITY_SLOT* e)
{
	short k;
	BUILDING_RECORD* o;
	unsigned char kind;
	int n;
	int i;

	k = (*(short*) &gm_GameTimeHour);
	if (k != 7 && k != 12 && k != 18) {
		e->f_1b4.s32 &= ~0x40;
		return;
	}
	if (e->f_1b4.s32 & 0x40) {
		return;
	}
	o = (BUILDING_RECORD*) e->home_building.p;
	e->f_1b4.s32 |= 0x40;
	kind = ((ENTITY_RECORD*) gm_EntitySlotTable)[o->slot_index.u16].entity_state;
	if ((kind == 6 || kind == 7) && !(e->f_1b4.s32 & 2)) {
		return;
	}
	n = 0;
	for (i = 0; i < 768; i++) {
		if (((ENTITY_RECORD*) gm_EntitySlotTable)[i].entity_index != 0xffff &&
			((ENTITY_RECORD*) gm_EntitySlotTable)[i].home_building_ptr == ((char*) o) &&
			((ENTITY_RECORD*) gm_EntitySlotTable)[i].role_flags[0] != 0) {
			n++;
		}
	}
	if (n >= ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[o->type.u8].capacity_232 +
				 ((BUILDING_PROTOTYPE*) lpGebaeudePROT)[o->type.u8].capacity_231) {
		return;
	}
	if (n != 0) {
		if (e->f_1c8.c & 8) {
			return;
		}
		if (gm_RandomMod(0x48) < (0x12 - n) * 2) {
			return;
		}
	}
	gv_AssignGraveyardField(e->home_building.p);
}
