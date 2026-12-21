#include "Develop/DieGildeAddOn/command/cm_reduce_lifespan_cmd.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/d3/d3_object.h"
char* gm_LookupEntityRecordIn32SlotTable(int);

/* Command reply: status bytes at +0/+1, result word at +6 (zeroed here). */
#pragma pack(push, 1)
typedef struct {
	char code;
	char subcode;
	char pad_2[4];
	int result;
} CM_COMMAND_REPLY;
#pragma pack(pop)

/* ADDRESS: GOLD 0x004cc330 */
/* ADDRESS: GOLDTL 0x004cceb0 */
/* ADDRESS: GOLDDETL 0x004ba690 */
/* ADDRESS: GOLDDE 0x004cc330 */
int cm_ExReduceLifespan(CM_REDUCE_LIFESPAN_CMD* request, char* output)
{
	char* target_entity;

	target_entity = gm_LookupEntityRecordIn32SlotTable(request->entity_id);
	if (target_entity != 0) {
		d3_ScheduleActionTimer(target_entity, request->amount, 0);
		((ENTITY_SLOT*) target_entity)->f_24 -= request->amount;
		target_entity[8] = request->flag;
	}
	if (output != 0) {
		((CM_COMMAND_REPLY*) output)->code = 1;
		((CM_COMMAND_REPLY*) output)->subcode = 8;
		((CM_COMMAND_REPLY*) output)->result = 0;
	}
	return 0;
}
