


#include "Develop/DieGildeAddOn/command/cm_reduce_lifespan_cmd.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
ENTITY_SLOT* __cdecl gm_LookupEntityRecordIn32SlotTable(int);
void __cdecl d3_ScheduleActionTimer(char*, int, int);

/* ADDRESS: GOLDDE 0x004ba690 */
int __cdecl cm_ExReduceLifespan(CM_REDUCE_LIFESPAN_CMD* request, char* output)
{
	char* target;

	target = gm_LookupEntityRecordIn32SlotTable(request->f_10);
	if (target != 0) {
		d3_ScheduleActionTimer(target, request->f_14, 0);
		((ENTITY_SLOT*) target)->f_24 -= request->f_14;
		target[8] = request->f_18;
	}
	if (output != 0) {
		output[0] = 1;
		output[1] = 8;
		*(int*) (output + 6) = 0;
	}
	return 0;
}
