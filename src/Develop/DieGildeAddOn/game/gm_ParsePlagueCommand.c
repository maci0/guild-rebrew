#include "Develop/DieGildeAddOn/game/client_actions.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"

#include <string.h>
int atoi(const char*);
void cm_SendCopyEntityData(void*);

/* ADDRESS: GOLDDETL 0x004a0030 */
/* ADDRESS: GOLDDE 0x004b1bd0 */
/* ADDRESS: GOLD 0x004b1bd0 */
/* ADDRESS: GOLDTL 0x004b1d10 */
int gm_ParsePlagueCommand(int a1, int a2, char* s)
{
	char buf[0xf8];
	int v;

	if (*s != '-') {
		return 0;
	}
	v = atoi(s + 1);
	v = (v <= 10 ? v : 10) > 1 ? (v <= 10 ? v : 10) : 1;
	memset(buf, 0, sizeof(buf));
	buf[4] = 0x59;
	((HE_MESSAGE_HEADER*) buf)->f_8.s32 = *(int*) (gm_CityEntity + 4);
	((HE_MESSAGE_HEADER*) buf)->f_c.s32 = -1;
	buf[0x36] = 2;
	*(int*) (buf + 0x58) = v;
	*(pos14_7f4c00*) (buf + 0x28) = gm_GameTime;
	((HE_MESSAGE_HEADER*) buf)->game_time_hour.s16 = 0xb;
	cm_SendCopyEntityData(buf);
	return 1;
}
