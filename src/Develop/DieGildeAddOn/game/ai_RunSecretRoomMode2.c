
#include <string.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
#include "Develop/DieGildeAddOn/game/he_message_99.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern unsigned char gm_ActiveTownIndex;

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int id);
void __cdecl cm_RequestTransferCurrencyNoKill(int, int, char, int);
void __cdecl gm_ModifyHealth(int, int);
void __cdecl cm_SendCopyEntityData(char* msg);
typedef struct F8 {
	int mask;
	int b;
} F8;
// SIZE 0x8

int __cdecl ai_FindEntityInFavorRange(char* p, int kind, F8 f, int c, float r, int* out);

/* ADDRESS: GOLD 0x0048edb0 */
/* ADDRESS: GOLDTL 0x0048e360 */
/* ADDRESS: GOLDDE 0x0047d230 */
int __cdecl ai_RunSecretRoomMode2(char* entity, char* request, char* params)
{
	int found;
	char msg[0xf8];
	HE_MESSAGE_HEADER* msg_record = (HE_MESSAGE_HEADER*) msg;
	ENTITY_SLOT* p;
	F8 f;

	p = gm_LookupEntityRecordById(*(int*) (request + 0xc));
	if (p == 0) {
		return 0;
	}
	cm_RequestTransferCurrencyNoKill(-1, *(int*) (entity + 4), (*(char*)&gm_ActiveTownIndex), *(int*) (params + 8));
	gm_ModifyHealth(*(int*) (entity + 4), -*(int*) (request + 8));
	memset(msg, 0, sizeof(msg));
	msg[4] = 0x99;
	msg_record->f_8.s32 = *(int*) (entity + 4);
	msg_record->f_c = *(int*) (request + 0xc);
	msg_record->f_28 = (*(int*)&gm_GameTime);
	msg_record->f_2c.s32 = (*(int*)&gm_GameTimeHour);
	msg_record->f_30 = gm_GameTimeSliceDword;
	msg_record->f_34.s16 = gm_GameTimeTailWord;
	msg[0x36] = 2;
	((HE_MESSAGE_99*) msg)->f_60 = p->entity_id.s32;
	((HE_MESSAGE_99*) msg)->f_5c = *(int*) (request + 0xc);
	((HE_MESSAGE_99*) msg)->f_64 = -1;
	((HE_MESSAGE_99*) msg)->f_68 = 2;
	((HE_MESSAGE_99*) msg)->f_6c = *(int*) (params + 0x10);
	if (p->current_building.p != 0) {
		((HE_MESSAGE_99*) msg)->f_58 = *(int*) (p->current_building.p + 1);
	} else if (p->home_building.p != 0) {
		((HE_MESSAGE_99*) msg)->f_58 = *(int*) (p->home_building.p + 1);
	} else {
		found = -1;
		f.mask = 0x7b4c4a0;
		f.b = 0;
		ai_FindEntityInFavorRange((char *) p, 0, f, 0, 100.0f, &found);
		((HE_MESSAGE_99*) msg)->f_58 = found;
	}
	cm_SendCopyEntityData(msg);
	return 1;
}
