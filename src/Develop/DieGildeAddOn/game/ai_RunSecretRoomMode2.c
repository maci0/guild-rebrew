#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"

#include <string.h>
#if defined(REBREW_GOLD)
extern unsigned short gm_GameTimeHour;
#endif
#include "Develop/DieGildeAddOn/game/he_message_99.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
extern pos14_7f4c00 gm_GameTime;

ENTITY_SLOT* gm_LookupEntityRecordById(int id);
void cm_RequestTransferCurrencyNoKill(int, int, char, int);
void gm_ModifyHealth(int, int);
void cm_SendCopyEntityData(char* msg);
typedef struct F8 {
	int mask;
	int b;
} F8;
/* SIZE 0x8 */

int ai_FindEntityInFavorRange(
	unsigned short* entity,
	int kind,
	int filterLo,
	int filterHi,
	float minimum,
	float maximum,
	int* resultId
);

/* ADDRESS: GOLD 0x0048edb0 */
/* ADDRESS: GOLDTL 0x0048e360 */
/* ADDRESS: GOLDDETL 0x0047d230 */
/* ADDRESS: GOLDDE 0x0048edc0 */
int ai_RunSecretRoomMode2(char* entity, char* request, char* params)
{
	int found;
	char msg[0xf8];
	ENTITY_SLOT* p;
	F8 f;

	p = gm_LookupEntityRecordById(*(int*) (request + 0xc));
	if (p == 0) {
		return 0;
	}
	cm_RequestTransferCurrencyNoKill(-1, *(int*) (entity + 4), (*(char*) &gm_ActiveTownIndex), *(int*) (params + 8));
	gm_ModifyHealth(*(int*) (entity + 4), -*(int*) (request + 8));
	memset(msg, 0, sizeof(msg));
	msg[4] = 0x99;
	((HE_MESSAGE_HEADER*) msg)->f_8.s32 = *(int*) (entity + 4);
	((HE_MESSAGE_HEADER*) msg)->f_c.s32 = *(int*) (request + 0xc);
	((HE_MESSAGE_HEADER*) msg)->game_time = (*(int*) &gm_GameTime);
	((HE_MESSAGE_HEADER*) msg)->game_time_hour.s32 = (*(int*) &gm_GameTimeHour);
	((HE_MESSAGE_HEADER*) msg)->game_time_slice = gm_GameTimeSliceDword;
	((HE_MESSAGE_HEADER*) msg)->game_time_tail.s16 = gm_GameTimeTailWord;
	msg[0x36] = 2;
	((HE_MESSAGE_99*) msg)->f_60 = p->entity_id.s32;
	((HE_MESSAGE_99*) msg)->f_5c = *(int*) (request + 0xc);
	((HE_MESSAGE_99*) msg)->f_64 = -1;
	((HE_MESSAGE_99*) msg)->f_68 = 2;
	((HE_MESSAGE_99*) msg)->f_6c = *(int*) (params + 0x10);
	if (p->current_building.p != 0) {
		((HE_MESSAGE_99*) msg)->f_58 = *(int*) (p->current_building.p + 1);
	}
	else if (p->home_building.p != 0) {
		((HE_MESSAGE_99*) msg)->f_58 = *(int*) (p->home_building.p + 1);
	}
	else {
		found = -1;
		f.mask = 0x7b4c4a0;
		f.b = 0;
		((int (*)(char* p, int kind, F8 f, int c, float r, int* out))
			 ai_FindEntityInFavorRange)((char*) p, 0, f, 0, 100.0f, &found);
		((HE_MESSAGE_99*) msg)->f_58 = found;
	}
	cm_SendCopyEntityData(msg);
	return 1;
}
