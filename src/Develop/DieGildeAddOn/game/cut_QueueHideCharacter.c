


#include "Develop/DieGildeAddOn/game/ch_action_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
typedef struct {
	short v[7];
} stamp14;
// SIZE 0xe

extern stamp14 cut_DefaultStamp14;

char* __cdecl gm_LookupEntityRecordIn32SlotTable(int);
char* __cdecl ch_CreateQueuedAction(int, void*, int, int, int);
#include "Develop/DieGildeAddOn/game/ch_motion.h"

/* ADDRESS: GOLDDE 0x004c52e0 */
void __cdecl cut_QueueHideCharacter(int* a)
{
	char* e;
	char* o;

	if (a[1] == 0 || a[0] == -1)
		return;
	e = gm_LookupEntityRecordIn32SlotTable(a[0]);
	o = ch_CreateQueuedAction(((ENTITY_SLOT*) e)->f_184.s32, ch_HideAttachedCharacter, 5, 0x2e, 1);
	((CH_ACTION_RECORD*) o)->f_17c.p = e;
	*(stamp14*) (o + 0xf0) = cut_DefaultStamp14;
}
