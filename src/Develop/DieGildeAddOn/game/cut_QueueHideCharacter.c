


typedef struct {
	short v[7];
} stamp14;
// SIZE 0xe

extern stamp14 g_68bf38;

char* gm_LookupEntityRecordIn32SlotTable(int);
char* ch_CreateQueuedAction(int, void*, int, int, int);
#include "Develop/DieGildeAddOn/game/ch_motion.h"

/* ADDRESS: GOLDDE 0x004c52e0 */
void cut_QueueHideCharacter(int* a)
{
	char* e;
	char* o;

	if (a[1] == 0 || a[0] == -1)
		return;
	e = gm_LookupEntityRecordIn32SlotTable(a[0]);
	o = ch_CreateQueuedAction(*(int*) (e + 0x184), ch_HideAttachedCharacter, 5, 0x2e, 1);
	*(char**) (o + 0x17c) = e;
	*(stamp14*) (o + 0xf0) = g_68bf38;
}
