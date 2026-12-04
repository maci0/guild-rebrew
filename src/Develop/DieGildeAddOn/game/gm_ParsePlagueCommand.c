#include <string.h>
#include "Develop/DieGildeAddOn/game/client_actions.h"
#include "Develop/DieGildeAddOn/game/client_data.h"

#include "Develop/DieGildeAddOn/game/he_message_header.h"
int __cdecl atoi(const char*);
void __cdecl cm_SendCopyEntityData(void*);

/* ADDRESS: GOLDTL 0x004b1d10 */
/* ADDRESS: GOLDDE 0x004a0030 */
int __cdecl gm_ParsePlagueCommand(int a1, int a2, char* s)
{
	char buf[0xf8];
	HE_MESSAGE_HEADER* buf_record = (HE_MESSAGE_HEADER*) buf;
	int v;
	int w;

	if (*s != '-') {
		return 0;
	}
	v = atoi(s + 1);
	if (v <= 10) {
		if (v <= 1) {
			v = 1;
		}
	} else {
		v = 10;
	}
	memset(buf, 0, 0xf8);
	w = *(int*) (gm_CityEntity + 4);
	buf[4] = 0x59;
	*(int*) (buf + 0x58) = v;
	buf_record->f_2c.s32 = gm_GameTimeHour;
	buf_record->f_8.s32 = w;
	buf_record->f_28 = gm_GameTime.a;
	buf_record->f_c = -1;
	buf_record->f_36.u8 = 2;
	buf_record->f_30 = gm_GameTimeSliceDword;
	buf_record->f_34.u16 = gm_GameTimeTailWord;
	buf_record->f_2c.u16 = 0xb;
	cm_SendCopyEntityData(buf);
	return 1;
}
