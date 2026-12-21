#include "Develop/DieGildeAddOn/command/cm_modify_entity_level_cmd.h"
#include "Develop/DieGildeAddOn/command/command_internal.h"
#define MINF(a, b) ((a) < (b) ? (a) : (b))
#define MAXF(a, b) ((a) > (b) ? (a) : (b))

/* ADDRESS: GOLD 0x004ccc20 */
/* ADDRESS: GOLDTL 0x004cd7a0 */
/* ADDRESS: GOLDDETL 0x004baf80 */
/* ADDRESS: GOLDDE 0x004ccc20 */
int cm_ExModifyEntityLevel(CM_MODIFY_ENTITY_LEVEL_CMD* command, char* result)
{
	unsigned char* entity_bytes;
	int stat_index;
	int updated_stat;
	char* entity_record;

	if (result != 0) {
		result[0] = 2;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	entity_record = (char*) gm_LookupEntityRecordById(command->entity_id);
	entity_bytes = (unsigned char*) entity_record;
	if (entity_bytes == 0) {
		return 1;
	}
	stat_index = command->stat_index;
	if (stat_index < 0 || stat_index > 4) {
		return 1;
	}
	updated_stat = (entity_bytes[0x80 + stat_index] + command->stat_delta);
	entity_bytes[0x80 + stat_index] = (unsigned char) (int) MAXF(MINF(updated_stat, 252.0f), 0.0f);
	if (result != 0) {
		result[0] = 1;
	}
	return 0;
}
