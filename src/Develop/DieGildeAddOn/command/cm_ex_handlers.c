#include "Develop/DieGildeAddOn/command/cm_set_entity_level_cmd.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/Units/d2.v1/d2_gui.h"

#include <string.h>

extern char lb_QuickChatBuffer[];
extern char str_dollar_A[3];

unsigned short* gm_LookupEntityRecordById(int);
void ch_AssignHeadIcon(unsigned short*);

#if defined(REBREW_GOLD)
extern volatile int gm_GameTicks;
#endif

/* ADDRESS: GOLD 0x004cb9b0 */
/* ADDRESS: GOLDTL 0x004cc530 */
/* ADDRESS: GOLDDETL 0x004b9d10 */
int cm_ExSetEntityLevel(CM_SET_ENTITY_LEVEL_CMD* command, char* result)
{
	unsigned short* p;

	p = gm_LookupEntityRecordById(command->entity_id);
	if (p == 0) {
		return 1;
	}
	gm_SetEntityLevel(*p, command->level);
	ch_AssignHeadIcon(p);
	if (result != 0) {
		result[0] = 1;
		result[1] = 0;
		*(int*) (result + 6) = 0;
	}
	return 0;
}

/* ADDRESS: GOLD 0x004cbbd0 */
/* ADDRESS: GOLDTL 0x004cc750 */
/* ADDRESS: GOLDDETL 0x004b9f30 */
int cm_ExBroadcastChatMessage(char* cmd, char* result)
{
	char* p;
	int n;
	int found;
	int i;

	n = 0;
	found = 0;
	p = strstr(lb_QuickChatBuffer, str_dollar_A);
	if (p != 0) {
		while (p != 0) {
			n++;
			p = strstr(p + 2, str_dollar_A);
		}
		if (n > 5) {
			lb_QuickChatBuffer[0] = 0;
		}
	}
	for (i = 0; i < 8; i++) {
		if (*(int*) (cmd + 0x10 + i * 4) == *(int*) (gm_EntityIdField + gm_LocalPlayerSlot * 0x21c)) {
			found = 1;
			break;
		}
	}
	if (result != 0 || found != 0) {
		strcat(lb_QuickChatBuffer, cmd + 0x30);
		d2_QuickChatLastTick = gm_GameTicks;
		if (result != 0) {
			result[0] = 1;
			result[1] = 0;
			*(int*) (result + 6) = 0;
		}
	}
	return 0;
}
