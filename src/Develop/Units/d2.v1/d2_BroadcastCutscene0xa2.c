

#include <string.h>
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/command/cm_cutscene_packet_03.h"
#pragma intrinsic(memset)

// SIZE 0x21c
#include "Develop/DieGildeAddOn/game/entity_record.h"








#define HOUSES 768


#include "Develop/DieGildeAddOn/game/game_player.h"
extern char* gm_CityEntity;
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;

BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, ...);
void* __cdecl gm_FindNextFilteredEntity(void);
char* __cdecl gm_ResolveParentEntity(char*);
void __cdecl gm_EquipDuelist(char*, char);
void __cdecl gm_AddTime(char*, int, int, int);
int __cdecl cm_EnqueueStagedPacket(void* data);

void __cdecl d2_BroadcastCutscene0xa2(char* p)
{
	char msg[0x114];
	BUILDING_RECORD* e;
	char* par;
	int i;
	int n;

	e = gm_StartFilteredEntitySearch(1, 5, 0x10);
	if (e == 0) {
		return;
	}
	do {
		if (e->slot_index.s16 != *(short*) gm_CityEntity) {
			break;
		}
		gm_FindNextFilteredEntity();
	} while (1);
	par = gm_ResolveParentEntity(p);
	memset(msg, 0, sizeof(msg));
	msg[8] = 3;
	msg[0x26] = 0xa2;
	((CM_CUTSCENE_PACKET_03*) msg)->f_14 = -1;
	msg[0x30] = 2;
	((CM_CUTSCENE_PACKET_03*) msg)->f_c = ((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
	((CM_CUTSCENE_PACKET_03*) msg)->f_34 = ((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[e->slot_index.u16].entity_id;
	((CM_CUTSCENE_PACKET_03*) msg)->f_38 = ((ENTITY_SLOT*) par)->entity_id.s32;
	msg[0x7c] = 9;
	for (i = 0; i < 16; i++) {
		((int*) (msg + 0xc0))[i] = -1;
		((int*) (msg + 0x80))[i] = -1;
	}
	for (i = 0; i < 3; i++) {
		if (p != 0 && i == 0) {
			((int*) (msg + 0x100))[i] = *(int*) (p + 2);
		}
		else {
			((int*) (msg + 0x100))[i] = -1;
		}
	}
	if (p[0x28] == 2) {
		gm_EquipDuelist(msg, 2);
		gm_EquipDuelist(msg, 1);
	}
	else {
		gm_EquipDuelist(msg, p[0x28]);
	}
	((CM_CUTSCENE_PACKET_03*) msg)->f_10c = e->entity_id.s32;
	n = 0;
	for (i = 0; i < HOUSES; i++) {
		if (n >= 4) {
			break;
		}
		if (((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[i].entity_index != 0xffff && (*(char**)&((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[i].ptr_16c) == ((char *) e)) {
			((int*) (msg + 0xc0))[n] = ((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[i].entity_id;
			n++;
		}
	}
	((CM_CUTSCENE_PACKET_03*) msg)->f_18 = (*(int*)&gm_GameTime);
	((CM_CUTSCENE_PACKET_03*) msg)->f_1c = (*(int*)&gm_GameTimeHour);
	((CM_CUTSCENE_PACKET_03*) msg)->f_20 = gm_GameTimeSliceDword;
	((CM_CUTSCENE_PACKET_03*) msg)->f_24 = gm_GameTimeTailWord;
	gm_AddTime(msg + 0x18, 0, 0xf, 0);
	cm_EnqueueStagedPacket(msg);
}
