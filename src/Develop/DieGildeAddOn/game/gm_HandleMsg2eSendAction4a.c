#include "Develop/DieGildeAddOn/game/spiel.h"
#include <string.h>




// SIZE 0xe

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/he_message_header.h"
typedef struct Kind {
	char pad0[0x231];
	unsigned char slots_a;
	unsigned char slots_b;
	char pad233[0x24d - 0x233];
} Kind;
// SIZE 0x24d

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned char* lpGebaeudePROT;
#include "Develop/DieGildeAddOn/game/game_player.h"
extern char gm_EntitySlotTable[];

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
unsigned char* __cdecl gm_StartFilteredEntitySearch(int, int, int);
unsigned char* __cdecl gm_AddObjekt(void);

unsigned short __cdecl gm_RandomMod(unsigned short);
float __cdecl gm_CalcEntityFavor(unsigned int a0, unsigned int a1, unsigned int a2);
OBJECT_INSTANCE* __cdecl gm_FindBuildingPrimarySlot(unsigned char*);
void __cdecl cm_SendCopyEntityData(void*);


/* ADDRESS: GOLD 0x004ba0b0 */
/* ADDRESS: GOLDTL 0x004ba480 */
/* ADDRESS: GOLDDE 0x004a8520 */
int __cdecl gm_HandleMsg2eSendAction4a(int* request)
{
	unsigned short* e;
	Kind* kind;
	int lim;
	unsigned char* ents[8];
	char message[0xf8];
	unsigned char* it;
	unsigned char* chosen;
	char* rec;
	char* p;
	int n;
	int k;
	int i;
	int cnt;
	int v;

	n = 0;
	e = gm_LookupEntityRecordById(request[0]);
	if (e == 0)
		return 1;
	for (it = gm_StartFilteredEntitySearch(1, 3, *e); it != 0 && n < 8; it = gm_FindNextFilteredEntity()) {
		k = gm_GetBuildingTypeCategory(it[0]);
		if (k == 1 || k == 2)
			ents[n++] = it;
	}
	if (n == 0)
		goto fail;
	cnt = 0;
	lim = gm_RandomMod(0x14) + 0x19;
	chosen = ents[gm_RandomMod(n)];
	kind = &((Kind*)lpGebaeudePROT)[chosen[0]];
	for (i = 0; i < 768; i++) {
		rec = gm_EntitySlotTable + i * 540;
		if (rec[2] == 0 && ((ENTITY_SLOT*) rec)->home_building.up == chosen) {
			if (gm_CalcEntityFavor(*e, i, 1) < lim)
				goto fail;
			cnt++;
			if (cnt >= kind->slots_b + kind->slots_a)
				goto fail;
		}
	}
	if (cnt >= 2) {
		p = gm_FindBuildingPrimarySlot(chosen);
		memset(message, 0, sizeof(message));
		v = *(int*) (chosen + 1);
		message[4] = 0x4a;
		((HE_MESSAGE_HEADER*) message)->f_c = v;
		message[0x36] = 1;
		*(int*) (message + 0x5c) = v;
		((HE_MESSAGE_HEADER*) message)->f_8.s32 = *(int*) (gm_EntitySlotTable + gm_LocalPlayerSlot * 540 + 4);
		*(pos14_7f4c00*) (message + 0x28) = (*&gm_GameTime);
		*(short*) (message + 0x64) = *(unsigned short*) (request + 1) + 0x12e7;
		*(int*) (message + 0x58) = ((ENTITY_SLOT*) e)->entity_id.s32;
		*(int*) (message + 0x60) = ((OBJECT_INSTANCE*) p)->entity_id.s32;
		cm_SendCopyEntityData(message);
		return 0;
	}
fail:
	return 0x400;
}
