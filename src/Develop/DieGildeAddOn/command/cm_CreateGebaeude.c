#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/net/nt_connection.h"
/* SIZE 0x30 */
typedef struct {
	int d[12];
} CM_GEB_BUILDING_INIT;

char* gm_AllocGebaeude(unsigned char, int);

/* ADDRESS: GOLD 0x004c6b20 */
/* ADDRESS: GOLDTL 0x004c76c0 */
/* ADDRESS: GOLDDETL 0x004b4ea0 */
/* ADDRESS: GOLDDE 0x004c6b20 */
int cm_CreateGebaeude(int cmd, char* result)
{
	char* building;
	int resolved_entity_id;
	int i;

	if (nt_ClientSocket != -1) {
		gm_NextEntityId = *(int*) (cmd + 0x10);
	}
	if (*(int*) (cmd + 0x16) == -1) {
		i = 0xffff;
	}
	else {
		resolved_entity_id = cm_ResolveSpecialEntityId(cmd, *(int*) (cmd + 0x16));
		*(int*) (cmd + 0x16) = resolved_entity_id;
		i = 0;
		while ((unsigned short) i < 0x300) {
			if (*(unsigned short*) ((unsigned char*) &(
					(ENTITY_RECORD*) gm_EntitySlotTable
				)[(unsigned int) (unsigned short) i]) != (unsigned short) 0xffff &&
				*(int*) ((unsigned char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[(unsigned int) (unsigned short) i] +
						 4) == resolved_entity_id) {
				break;
			}
			i = i + 1;
		}
		if ((unsigned short) i >= 0x300) {
			return 1;
		}
	}
	building = gm_AllocGebaeude(*(unsigned char*) (cmd + 0x14), i);
	if (building == (char*) 0) {
		return 1;
	}
	*(int*) cm_LastBuildingId = ((BUILDING_RECORD*) building)->entity_id.s32;
	((BUILDING_RECORD*) building)->state_flags.u16 = *(unsigned short*) (cmd + 0x1a);
	if (*(int*) (cmd + 0x1c) != 0) {
		*(CM_GEB_BUILDING_INIT*) (building + 0x65) = *(CM_GEB_BUILDING_INIT*) (cmd + 0x20);
	}
	if (result != (char*) 0) {
		*result = '\x01';
		result[1] = '\x02';
		*(char**) (result + 6) = building;
	}
	return 0;
}
