#include "Develop/DieGildeAddOn/game/he_message_99.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"

#include <string.h>
typedef struct F8 {
	int mask;
	int b;
} F8;
/* SIZE 0x8 */

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
extern pos14_7f4c00 gm_GameTime;

void cm_RequestTransferCurrencyNoKill(int, int, char, int);
void cm_SendCopyEntityData(char* msg);
int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);

/* ADDRESS: GOLD 0x0048ef00 */
/* ADDRESS: GOLDTL 0x0048e4b0 */
/* ADDRESS: GOLDDETL 0x0047d380 */
/* ADDRESS: GOLDDE 0x0048ef10 */
int ai_RunSecretRoomSpyKiller(char* entity, char* request, char* params)
{
	int found;
	char msg[0xf8];
	F8 filter;

	cm_RequestTransferCurrencyNoKill(-1, *(int*) (entity + 4), (*(char*) &gm_ActiveTownIndex), *(int*) (params + 8));
	memset(msg, 0, sizeof(msg));
	msg[4] = 0x99;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (entity + 4);
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (request + 0xc);
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_GameTime);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTimeTailWord;
	msg[0x36] = 2;
	((HE_MESSAGE_99*) msg)->f_5c = *(int*) (request + 0xc);
	((HE_MESSAGE_99*) msg)->f_60 = -1;
	((HE_MESSAGE_99*) msg)->f_64 = -1;
	((HE_MESSAGE_99*) msg)->f_68 = 3;
	((HE_MESSAGE_99*) msg)->f_6c = *(int*) (params + 0x10);
	found = -1;
	filter.mask = 0x7b4c4a0;
	filter.b = 0;
	((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
		 ai_FindEntityInFavorRange)(entity, 0, filter, 0, 100.0f, &found);
	((HE_MESSAGE_99*) msg)->f_58 = found;
	cm_SendCopyEntityData(msg);
	return 1;
}
