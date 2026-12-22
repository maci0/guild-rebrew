#include "Develop/DieGildeAddOn/game/ch_action_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
typedef struct {
	int v[9];
} blk24;
/* SIZE 0x24 */

extern blk24 ch_PickupAnimName;

ENTITY_SLOT* gm_LookupEntityRecordIn32SlotTable(int);
#include "Develop/DieGildeAddOn/game/ch_queue.h"
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
#if !defined(REBREW_GOLD)
char* d3_FindSceneObject(int rootObj, int flags, int matchPtr, int* matchName);
#endif
#include "Develop/Units/d3/d3_gold_scene_lookup.h"
char* ch_CreateQueuedAction(int, void*, int, int, int);

/* ADDRESS: GOLD 0x004d7000 */
/* ADDRESS: GOLDDETL 0x004c5350 */
/* ADDRESS: GOLDDE 0x004d7000 */
void gm_StartGroundCollectAction(int* args)
{
	ENTITY_SLOT* e;
	unsigned short* s;
	char* p;
	char* o;

	if (args[1] == 0 || args[0] == -1) {
		return;
	}
	e = gm_LookupEntityRecordIn32SlotTable(args[0]);
	s = e->home_building.u16p;
	ch_CancelActionQueue((char*) e->character_instance.s32);
	p = d3_FindSceneObject(0, 0x40, 0, args + 4);
	if (p == 0) {
		return;
	}
#ifdef REBREW_GOLD
	*(int*) (*(char**) (p + 0x200) + 0xa) = *s;
#else
	*(int*) (*(char**) (p + 0x204) + 0xa) = *s;
#endif
	o = ch_CreateQueuedAction(e->character_instance.s32, cut_CollectGroundItem, 5, 0x2e, 1);
	((CH_ACTION_RECORD*) o)->f_17c.p = (char*) e;
	((CH_ACTION_RECORD*) o)->f_180.p = p;
	*(blk24*) (o + 0xf0) = ch_PickupAnimName;
}
