
#include <string.h>

#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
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
	ENTITY_SLOT* p;
	F8 f;

	p = gm_LookupEntityRecordById(*(int*) (request + 0xc));
	if (p == 0) {
		return 0;
	}
	cm_RequestTransferCurrencyNoKill(-1, *(int*) (entity + 4), (*(char*)&gm_ActiveTownIndex), *(int*) (params + 8));
	gm_ModifyHealth(*(int*) (entity + 4), -*(int*) (request + 8));
	memset(msg, 0, sizeof(msg));
	msg[4] = (char) 0x99;
	*(int*) (msg + 8) = *(int*) (entity + 4);
	*(int*) (msg + 0xc) = *(int*) (request + 0xc);
	*(int*) (msg + 0x28) = (*(int*)&gm_GameTime);
	*(int*) (msg + 0x2c) = (*(int*)&gm_GameTimeHour);
	*(int*) (msg + 0x30) = gm_GameTimeSliceDword;
	*(short*) (msg + 0x34) = gm_GameTimeTailWord;
	msg[0x36] = 2;
	*(int*) (msg + 0x60) = p->entity_id.s32;
	*(int*) (msg + 0x5c) = *(int*) (request + 0xc);
	*(int*) (msg + 0x64) = -1;
	*(int*) (msg + 0x68) = 2;
	*(int*) (msg + 0x6c) = *(int*) (params + 0x10);
	if (p->current_building.p != 0) {
		*(int*) (msg + 0x58) = *(int*) (p->current_building.p + 1);
	} else if (p->home_building.p != 0) {
		*(int*) (msg + 0x58) = *(int*) (p->home_building.p + 1);
	} else {
		found = -1;
		f.mask = 0x7b4c4a0;
		f.b = 0;
		ai_FindEntityInFavorRange((char *) p, 0, f, 0, 100.0f, &found);
		*(int*) (msg + 0x58) = found;
	}
	cm_SendCopyEntityData(msg);
	return 1;
}
