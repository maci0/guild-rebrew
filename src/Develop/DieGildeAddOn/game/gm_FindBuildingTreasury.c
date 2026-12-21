#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
char* gm_GetGuildHall(int k);
void* gm_QueryEntities(int list, int arg_count, int filter_kind, int filter_word_2, int filter_word_3);

/* ADDRESS: GOLDDETL 0x004f2bb0 */
/* ADDRESS: GOLDDE 0x005049e0 */
void* gm_FindBuildingTreasury(unsigned char* e)
{
	void* r;
	int t;
	unsigned char c;
	char* o;

	r = 0;
	t = gm_GetBuildingTypeCategory(e[0]);
	if (t == 5) {
		c = ((unsigned char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot])[0x169];
		if (c == 0x1e) {
			o = gm_GetGuildHall(2);
		}
		else if (c == 0x1f) {
			o = gm_GetGuildHall(3);
		}
		else if (c == 0x20) {
			o = gm_GetGuildHall(4);
		}
		else if (c == 0x21) {
			o = gm_GetGuildHall(5);
		}
		else {
			o = 0;
		}
		if (o != 0) {
			r = gm_QueryEntities(((BUILDING_RECORD*) o)->object_list_head.s32, 2, 6, 0, 0x142);
		}
	}
	else if (t == 3) {
		o = gm_GetGuildHall(1);
		r = gm_QueryEntities(((BUILDING_RECORD*) o)->object_list_head.s32, 2, 6, 0, 0x115);
	}
	return r;
}
