#include <string.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern unsigned char gm_ActiveTownIndex;

void __cdecl cm_RequestChangeBits(int, int, int, int, int);
void __cdecl cm_RequestTransferCurrencyNoKill(int, int, char, int);
void __cdecl cm_SendCopyEntityData(char* msg);

/* ADDRESS: GOLDTL 0x004abb10 */
/* ADDRESS: GOLDDE 0x00499e50 */
int __cdecl ai_RunVerfluchen(char* actor, char* action)
{
	char msg[0xf8];
	HE_MESSAGE_HEADER* msg_record = (HE_MESSAGE_HEADER*) msg;

	cm_RequestChangeBits(*(int*) (actor + 4), 0x1cc, 4, 0x10, 0);
	cm_RequestTransferCurrencyNoKill(-1, *(int*) (actor + 4), (*(char*)&gm_ActiveTownIndex), -*(int*) (action + 0x10));
	memset(msg, 0, sizeof(msg));
	msg[4] = 0x9d;
	msg_record->f_8.s32 = *(int*) (actor + 4);
	msg_record->f_c = -1;
	msg_record->f_28 = (*(int*)&gm_GameTime);
	msg_record->f_2c.s32 = (*(int*)&gm_GameTimeHour);
	msg_record->f_30 = gm_GameTimeSliceDword;
	msg_record->f_34.s16 = gm_GameTimeTailWord;
	msg[0x36] = 2;
	*(int*) (msg + 0x58) = *(int*) (action + 0xc);
	*(int*) (msg + 0x5c) = *(int*) (action + 4);
	cm_SendCopyEntityData(msg);
	return 0x45;
}
