#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

/* Second copy of the server cm_GetBuildingStatCount body (server
 * 0x100104a0); the client keeps its own cm_GetBuildingStatCount at 0x4f1320
 * with different constants. */

/* ADDRESS: GOLDDETL 0x004dd640 */
/* ADDRESS: GOLDDE 0x004ef470 */
int cm_GetBuildingSlotCount(unsigned char* cmd)
{
	int upgrade_data;
	int stat_count;
	unsigned char entity_type;
	char* type_entry;

	entity_type = *cmd;
	type_entry = (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[(unsigned int) entity_type];
	upgrade_data = *(int*) (cmd + 0x65);
	/* Reading the tier byte in each test rather than into a local makes the
	 * record address a common subexpression, so msvc6 materialises it with
	 * `lea eax,[esi+eax*4]` and reads `[eax+0x247]` instead of folding the
	 * displacement into the scaled load, and it still hoists `mov dl,1`
	 * ahead of the leas.  A volatile load also splits the address but fences
	 * the constant behind it (121/135). */
	if (((char) (((BUILDING_PROTOTYPE*) type_entry)->level)) == '\x01') {
		stat_count = 8;
		if (*(unsigned char*) (upgrade_data + 0x19) == (unsigned char) 1) {
			return 0xc;
		}
	}
	else if (((char) (((BUILDING_PROTOTYPE*) type_entry)->level)) == '\x02') {
		stat_count = 0xc;
		if (*(unsigned char*) (upgrade_data + 0x19) == (unsigned char) 1) {
			stat_count = 0x12;
		}
		if (*(unsigned char*) (upgrade_data + 0x1a) == (unsigned char) 1) {
			return stat_count + 2;
		}
	}
	else {
		stat_count = 0x10;
		if (*(unsigned char*) (upgrade_data + 0x19) == (unsigned char) 1) {
			stat_count = 0x18;
		}
		if (*(unsigned char*) (upgrade_data + 0x1a) == (unsigned char) 1) {
			stat_count = stat_count + 4;
		}
		if (*(unsigned char*) (upgrade_data + 0x1b) == (unsigned char) 1) {
			stat_count = stat_count + 2;
		}
	}
	return stat_count;
}
