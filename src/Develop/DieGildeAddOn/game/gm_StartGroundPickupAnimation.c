#include "Develop/DieGildeAddOn/game/entity_slot.h"
typedef struct {
	int v[9];
} blk24;
/* SIZE 0x24 */

extern blk24 ch_PickupAnimName;

ENTITY_SLOT* gm_LookupEntityRecordIn32SlotTable(int);
#include "Develop/DieGildeAddOn/game/ch_queue.h"
#if !defined(REBREW_GOLD)
char* d3_FindSceneObject(int rootObj, int flags, int matchPtr, int* matchName);
#endif
#include "Develop/Units/d3/d3_gold_scene_lookup.h"
void d3_ApplyWorldTransformToObject(int, char*, char*);
void d3_SetObjectVisible(int, int);
char* ch_CreateAction(int, int, int);

/* ADDRESS: GOLDDETL 0x004c53f0 */
/* ADDRESS: GOLDDE 0x004d70a0 */
void gm_StartGroundPickupAnimation(int* a)
{
	ENTITY_SLOT* e;
	char* q;
	char* o;
	int h;

	if (a[1] == 0 || a[0] == -1) {
		return;
	}
	e = gm_LookupEntityRecordIn32SlotTable(a[0]);
	ch_CancelActionQueue((char*) e->character_instance.s32);
	d3_FindSceneObject(0, 0x40, 0, a + 4);
	h = e->f_1ac;
	if (h != 0) {
		q = *(char**) (e->character_instance.p + 0x34);
		d3_ApplyWorldTransformToObject(h, q + 0x4c, q + 0x18c);
		d3_SetObjectVisible(h, 1);
		e->f_1ac = 0;
	}
	o = ch_CreateAction(e->character_instance.s32, 0x2e, 1);
	*(blk24*) (o + 0xf0) = ch_PickupAnimName;
}
