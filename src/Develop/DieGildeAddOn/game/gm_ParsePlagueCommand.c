#include "Develop/DieGildeAddOn/game/client_actions.h"
#include "Develop/DieGildeAddOn/game/client_data.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"

#include <string.h>
int atoi(const char*);
void cm_SendCopyEntityData(void*);

/* ADDRESS: GOLDTL 0x004b1d10 */
/* ADDRESS: GOLDDETL 0x004a0030 */
int gm_ParsePlagueCommand(int a1, int a2, char* s)
{
	char buf[0xf8];
	int v;
	short tail;

	if (*s != '-') {
		return 0;
	}
	v = atoi(s + 1);
	if (v <= 10) {
		if (v <= 1) {
			v = 1;
		}
	}
	else {
		v = 10;
	}
	memset(buf, 0, 0xf8);
	buf[4] = 0x59;
	((HE_MESSAGE_HEADER*) buf)->f_8.s32 = *(int*) (gm_CityEntity + 4);
	*(int*) (buf + 0x58) = v;
	((HE_MESSAGE_HEADER*) buf)->game_time = gm_GameTime.a;
	((HE_MESSAGE_HEADER*) buf)->game_time_hour.s32 = *(int*) &gm_GameTimeHour;
	tail = gm_GameTimeTailWord;
	((HE_MESSAGE_HEADER*) buf)->f_c.s32 = -1;
	((HE_MESSAGE_HEADER*) buf)->f_36.u8 = 2;
	((HE_MESSAGE_HEADER*) buf)->game_time_slice = gm_GameTimeSliceDword;
	((HE_MESSAGE_HEADER*) buf)->game_time_tail.u16 = tail;
	((HE_MESSAGE_HEADER*) buf)->game_time_hour.u16 = 0xb;
	cm_SendCopyEntityData(buf);
	return 1;
}
