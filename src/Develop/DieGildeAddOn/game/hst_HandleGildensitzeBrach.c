#include <string.h>

/* SIZE 0xe */

#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern char* gm_CityEntity;

int amt_FindOfficeSlotByType(int, void*);
#include "Develop/DieGildeAddOn/game/aemter.h"
int atoi(char*);
void cm_SendCopyEntityData(void*);

struct slot_4b11a0 {
	int kind;
	int id;
	int pad[4];
};
/* SIZE 0x18 */

/* ADDRESS: GOLD 0x004b1060 */
/* ADDRESS: GOLDTL 0x004b11a0 */
/* ADDRESS: GOLDDETL 0x0049f4c0 */
/* ADDRESS: GOLDDE 0x004b1060 */
int hst_HandleGildensitzeBrach(int unused1, int unused2, char* arg)
{
	struct slot_4b11a0 s;
	char m[0xf8];

	if (*arg != '-') {
		return 0;
	}
	if (amt_FindOfficeSlotByType(0x1e, &s) != 0 && s.id != -1) {
		amt_SendOfficeCommand(s.kind, 0, 0, 4, 0xff);
	}
	if (amt_FindOfficeSlotByType(0x1f, &s) != 0 && s.id != -1) {
		amt_SendOfficeCommand(s.kind, 0, 0, 4, 0xff);
	}
	if (amt_FindOfficeSlotByType(0x20, &s) != 0 && s.id != -1) {
		amt_SendOfficeCommand(s.kind, 0, 0, 4, 0xff);
	}
	if (amt_FindOfficeSlotByType(0x21, &s) != 0 && s.id != -1) {
		amt_SendOfficeCommand(s.kind, 0, 0, 4, 0xff);
	}
	atoi(arg + 1);
	memset(m, 0, sizeof(m));
	m[4] = 0x80;
	((HE_MESSAGE_HEADER*) m)->f_8.s32 = *(int*) (gm_CityEntity + 4);
	((HE_MESSAGE_HEADER*) m)->f_c.s32 = -1;
	m[0x36] = 2;
	*(int*) (m + 0x58) = 4;
	*(pos14_7f4c00*) (m + 0x28) = (*&gm_GameTime);
	((HE_MESSAGE_HEADER*) m)->game_time_hour.s16 = 8;
	*(int*) (m + 0x2e) = 0;
	cm_SendCopyEntityData(m);
	return 1;
}
