#include <string.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;

void __cdecl cm_SendCopyEntityData(char* msg);

/* ADDRESS: GOLD 0x004902a0 */
/* ADDRESS: GOLDTL 0x0048f850 */
/* ADDRESS: GOLDDE 0x0047e720 */
int __cdecl ai_SendNecromancerFog(char* actor, char* home, int req, char* plan)
{
	char msg[0xf8];
	HE_MESSAGE_HEADER* msg_record = (HE_MESSAGE_HEADER*) msg;

	memset(msg, 0, sizeof(msg));
	msg[4] = 0x90;
	msg[0x36] = 2;
	msg_record->f_8.s32 = *(int*) (actor + 4);
	msg_record->f_c = ((BUILDING_RECORD*) home)->entity_id.s32;
	msg_record->f_28 = (*(int*)&gm_GameTime);
	msg_record->f_2c.s32 = (*(int*)&gm_GameTimeHour);
	msg_record->f_30 = gm_GameTimeSliceDword;
	msg_record->f_34.s16 = gm_GameTimeTailWord;
	*(int*) (msg + 0x5c) = *(int*) (plan + 4);
	*(int*) (msg + 0x60) = *(int*) (plan + 8);
	*(int*) (msg + 0x58) = *(int*) (plan + 0xc);
	cm_SendCopyEntityData(msg);
	return 0x3d;
}
