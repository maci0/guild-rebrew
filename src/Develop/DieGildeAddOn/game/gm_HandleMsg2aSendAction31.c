#include "Develop/DieGildeAddOn/game/spiel.h"
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
typedef struct Req {
	int id;
	unsigned short x4;
} Req;
// SIZE 0x8

#include "Develop/DieGildeAddOn/game/entity_record.h"










typedef struct Packet {
	int x0;
	unsigned char type;
	char pad5[3];
	int x8;
	int xc;
	char pad10[0x18];
	int x28;
	int x2c;
	int x30;
	short x34;
	unsigned char x36;
	char pad37[0x21];
	int x58;
	char pad5c[0x9c];
} Packet;
// SIZE 0xf8


#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
int __cdecl gm_HasActiveSpecialObject(void*, int);
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, int, int);
char* __cdecl gm_AddObjekt(void);

unsigned short __cdecl gm_RandomMod(int);
float __cdecl gm_CalcEntityFavor(unsigned int firstId, unsigned int secondId, unsigned int flags);
void __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl he_PostEntityMessage(int, int, char*, int, int, int);
void __cdecl cm_SendCopyEntityData(Packet*);

/* ADDRESS: GOLD 0x004b9cc0 */
/* ADDRESS: GOLDTL 0x004ba080 */
/* ADDRESS: GOLDDE 0x004a8130 */
int __cdecl gm_HandleMsg2aSendAction31(Req* r)
{
	ENTITY_SLOT* o;
	float dist;
	char* list[8];
	char buf[0x200];
	int buildingCount;
	int playerCount;
	int i;
	char* e;
	char* building;
	char* player;

	buildingCount = 0;
	player = 0;
	o = (ENTITY_SLOT*) gm_LookupEntityRecordById(r->id);
	if (o == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(o, 0x290) != 0) {
		return 0x400;
	}
	e = gm_StartFilteredEntitySearch(1, 3, o->entity_index.u16);
	if (e == 0) {
		return 0x400;
	}
	do {
		if (buildingCount >= 8) {
			break;
		}
		if (gm_GetBuildingTypeCategory(((BUILDING_RECORD*) e)->type.u8) == 1) {
			list[buildingCount] = e;
			buildingCount++;
		}
		e = gm_FindNextFilteredEntity();
	} while (e != 0);
	if (buildingCount == 0) {
		return 0x400;
	}
	playerCount = 0;
	building = list[gm_RandomMod(buildingCount)];
	for (i = 0; i < 768; i++) {
		if (playerCount >= 6) {
			break;
		}
		if (((ENTITY_RECORD*)gm_EntitySlotTable)[i].entity_state == 0 && ((ENTITY_RECORD*)gm_EntitySlotTable)[i].unk_16c == building && ((ENTITY_RECORD*)gm_EntitySlotTable)[i].unk_165[0] != 0) {
			list[playerCount] = (char*) &((ENTITY_RECORD*)gm_EntitySlotTable)[i];
			playerCount++;
		}
	}
	if (playerCount > 2) {
		player = list[gm_RandomMod(playerCount)];
	}
	if (building == 0 || player == 0) {
		return 0x400;
	}
	dist = gm_CalcEntityFavor(o->entity_index.u16, *(unsigned short*) player, 1);
	if (!((float) gm_RandomMod(50) > dist)) {
		return 0x400;
	}
	io_FormatTextBuffer(buf, r->x4 + 0x12e7, (player[9] ? 0x230 : 0x20d) + *(unsigned char*) (player + 0x165),
		*(unsigned short*) player, building);
	he_PostEntityMessage(o->entity_id.s32, o->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	{
		Packet msg;

		memset(&msg, 0, sizeof(msg));
		msg.x8 = o->entity_id.s32;
		msg.xc = *(int*) (building + 1);
		msg.x28 = (*(int*)&gm_GameTime);
		msg.x2c = (*(int*)&gm_GameTimeHour);
		msg.x30 = gm_GameTimeSliceDword;
		msg.type = 0x31;
		msg.x36 = 1;
		msg.x34 = gm_GameTimeTailWord;
		msg.x58 = *(int*) (player + 4);
		cm_SendCopyEntityData(&msg);
	}
	return 0;
}
