#include "Develop/DieGildeAddOn/command/cm_set_entity_level_cmd.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
unsigned short* gm_LookupEntityRecordById(int);
void ch_AssignHeadIcon(unsigned short*);

/* ADDRESS: GOLD 0x004cb9b0 */
/* ADDRESS: GOLDTL 0x004cc530 */
/* ADDRESS: GOLDDE 0x004b9d10 */
int cm_ExSetEntityLevel(CM_SET_ENTITY_LEVEL_CMD* command, char* result)
{
	unsigned short* p;

	p = gm_LookupEntityRecordById(command->f_10);
	if (p == 0) {
		return 1;
	}
	gm_SetEntityLevel(*p, command->f_14);
	ch_AssignHeadIcon(p);
	if (result != 0) {
		result[0] = 1;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	return 0;
}
