#include <string.h>

#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/he_message_99.h"
typedef struct F8 {
	int mask;
	int b;
} F8;
// SIZE 0x8

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern unsigned char gm_ActiveTownIndex;

void __cdecl cm_RequestTransferCurrencyNoKill(int, int, char, int);
void __cdecl cm_SendCopyEntityData(char* msg);
int __cdecl ai_FindEntityInFavorRange(char* p, int kind, F8 f, int c, float r, int* out);

/* ADDRESS: GOLD 0x0048ef00 */
/* ADDRESS: GOLDTL 0x0048e4b0 */
/* ADDRESS: GOLDDE 0x0047d380 */
int __cdecl ai_RunSecretRoomSpyKiller(char* entity, char* request, char* params)
{
	int found;
	char msg[0xf8];
	HE_MESSAGE_HEADER* msg_record = (HE_MESSAGE_HEADER*) msg;
	F8 filter;

	cm_RequestTransferCurrencyNoKill(-1, *(int*) (entity + 4), (*(char*)&gm_ActiveTownIndex), *(int*) (params + 8));
	memset(msg, 0, sizeof(msg));
	msg[4] = 0x99;
	msg_record->f_8.s32 = *(int*) (entity + 4);
	msg_record->f_c = *(int*) (request + 0xc);
	msg_record->f_28 = (*(int*)&gm_GameTime);
	msg_record->f_2c.s32 = (*(int*)&gm_GameTimeHour);
	msg_record->f_30 = gm_GameTimeSliceDword;
	msg_record->f_34.s16 = gm_GameTimeTailWord;
	msg[0x36] = 2;
	((HE_MESSAGE_99*) msg)->f_5c = *(int*) (request + 0xc);
	((HE_MESSAGE_99*) msg)->f_60 = -1;
	((HE_MESSAGE_99*) msg)->f_64 = -1;
	((HE_MESSAGE_99*) msg)->f_68 = 3;
	((HE_MESSAGE_99*) msg)->f_6c = *(int*) (params + 0x10);
	found = -1;
	filter.mask = 0x7b4c4a0;
	filter.b = 0;
	ai_FindEntityInFavorRange(entity, 0, filter, 0, 100.0f, &found);
	((HE_MESSAGE_99*) msg)->f_58 = found;
	cm_SendCopyEntityData(msg);
	return 1;
}
