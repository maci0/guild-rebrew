#include <string.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/he_message_89.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;

void __cdecl cm_SendCopyEntityData(char* msg);

/* ADDRESS: GOLD 0x004904b0 */
/* ADDRESS: GOLDTL 0x0048fa60 */
/* ADDRESS: GOLDDE 0x0047e930 */
int __cdecl ai_SendHauchDesVerfalls(char* a1, char* a2, int a3, char* p)
{
	char msg[0xf8];
	HE_MESSAGE_HEADER* msg_record = (HE_MESSAGE_HEADER*) msg;

	memset(msg, 0, sizeof(msg));
	msg[4] = 0x89;
	msg[0x36] = 1;
	msg_record->f_8.s32 = *(int*) (a1 + 4);
	msg_record->f_c = ((BUILDING_RECORD*) a2)->entity_id.s32;
	msg_record->f_28 = (*(int*)&gm_GameTime);
	msg_record->f_2c.s32 = (*(int*)&gm_GameTimeHour);
	msg_record->f_30 = gm_GameTimeSliceDword;
	msg_record->f_34.s16 = gm_GameTimeTailWord;
	((HE_MESSAGE_89*) msg)->f_5c = *(int*) (p + 0xc);
	((HE_MESSAGE_89*) msg)->f_60 = *(int*) (p + 4);
	((HE_MESSAGE_89*) msg)->f_64 = *(int*) (p + 0x10);
	((HE_MESSAGE_89*) msg)->f_58 = *(int*) (p + 8);
	msg_record->f_38 = *(int*) (p + 4);
	cm_SendCopyEntityData(msg);
	return 0x3d;
}
