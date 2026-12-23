#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/client_placement.h"
#include "Develop/client_types.h"

#include <string.h>

/* Message object handed to cm_SendCopyEntityData: 0xf8 bytes, same field layout the
 * other packet builders in this unit store into. */
#include "Develop/DieGildeAddOn/game/building_record.h"
typedef struct GOLDTL_Msg5c30 {
	int f0;           /* 0x00 */
	unsigned char f4; /* 0x04 */
	char pad5[3];
	int owner_entity_id;    /* 0x08 */
	int building_entity_id; /* 0x0c */
	char pad10[0x18];
	int game_time;                      /* 0x28 */
	int game_time_hour;                 /* 0x2c */
	int game_time_slice_dword;          /* 0x30 */
	unsigned short game_time_tail_word; /* 0x34 */
	unsigned char f36;                  /* 0x36 */
	char pad37[0x21];
	int building_entity_id_copy; /* 0x58 */
	char pad5c[0x9c];
} GOLDTL_Msg5c30; /* SIZE 0xf8 */

/* Entity type record, stride 0x24d. */
typedef struct GOLDTL_EntType5c30 {
	char pad[0x247];
	unsigned char f247;
	unsigned char f248;
	char pad249[4];
} GOLDTL_EntType5c30;

/* One player/house slot, stride 0x21c. */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#if defined(REBREW_GOLD)
extern int gm_AllEntitiesControllable;
#endif
#ifdef REBREW_GOLD
#endif
extern pos14_7f4c00 gm_GameTime;

extern double dbl_0_3;

int gm_GetBuildingTypeCategory(int);
int gm_CanBuildBuildingType(int, int);
void io_FormatTextBuffer(char*, int, ...);
int d2_ShowModalMessageBox(void*, int);
int gm_CheckEntityStock(void*, int, char);
int gm_SearchTable67(int);
int gm_QueryEntities(int, int, int, int, int);
void* gm_GetGuildHall(int);
int gm_FindBuildingTreasury(unsigned char*);
int d2_CheckFundsAndNotify(int, int, int, char);
void cm_SendLogAction(char*);
void cm_RequestMoveCredits(int, int, char, int);
void cm_SendCopyEntityData(char*);
void cm_SendTraceEnd(char*);

/* ADDRESS: GOLDTL 0x005c30e0 */
/* ADDRESS: GOLD 0x005b77e0 */
/* ADDRESS: GOLDDETL 0x005a5520 */
/* ADDRESS: GOLDDE 0x005b7690 */
void d2_RunBuildingUpgradeDialog(BUILDING_RECORD* buildingEntry)
{
	int quotedCost;
	GOLDTL_Msg5c30 msg;
	LC_GEBAEUDE_BAUPLATZ bp;
	char buf[0x200];
	char text[0x400];
	BUILDING_PROTOTYPE* rec;
	int kind;
	int m;
	int id;
	int guildHallId;

	rec = &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[buildingEntry->type.u8];
	id = buildingEntry->entity_id.s32;
	if (rec->level >= rec->level_limit) {
		io_FormatTextBuffer(buf, 0x17d7);
		d2_ShowModalMessageBox(buf, 0);
		return;
	}
	kind = gm_GetBuildingTypeCategory(buildingEntry->type.u8);
	if (gm_AllEntitiesControllable == 0) {
		if (kind == 1 || kind == 4 || kind == 8) {
			if (gm_CanBuildBuildingType(buildingEntry->type.u8 + 1, gm_LocalPlayerSlot) != 1) {
				io_FormatTextBuffer(buf, 0x17d6);
				d2_ShowModalMessageBox(buf, 0);
				return;
			}
		}
		else {
			if (gm_CanBuildBuildingType(buildingEntry->type.u8 + 1, gm_LocalPlayerSlot) != 1) {
				io_FormatTextBuffer(buf, 0x17d9);
				d2_ShowModalMessageBox(buf, 0);
				return;
			}
		}
	}
	lc_GetGebaeudeBauplatz(&bp, (unsigned char*) buildingEntry);
	if (bp.node != 0) {
		lc_GetBauplatzPrefix(buildingEntry->type.u8 + 1, (char*) &msg);
		if (strstr((char*) &msg, bp.node) == 0) {
			io_FormatTextBuffer(buf, 0x17d8, buildingEntry->type.u8 * 14 + 0x49c);
			d2_ShowModalMessageBox(buf, 0);
			return;
		}
	}
	else {
		lc_GetBauplatzPrefix(buildingEntry->type.u8 + 1, (char*) &msg);
		if (strcmpi((char*) &msg, bp.name) != 0) {
			io_FormatTextBuffer(buf, 0x17d8, buildingEntry->type.u8 * 14 + 0x49c);
			d2_ShowModalMessageBox(buf, 0);
			return;
		}
	}
	quotedCost = (gm_GetTypeProductValue(buildingEntry->type.u8 + 1) * dbl_0_3);
	io_FormatTextBuffer(buf, 0x17d5, quotedCost, buildingEntry, buildingEntry->type.u8 * 14 + 0x49c);
	if (kind != 3 && kind != 5) {
		if (d2_ShowModalMessageBox(buf, 0x11) == 0) {
			return;
		}
		if (gm_CheckEntityStock(
				&((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot],
				quotedCost,
				gm_ActiveTownIndex
			) == 0) {
			return;
		}
		m = gm_SearchTable67(id);
		if (buildingEntry->state_flags.u16 & 0x400) {
			return;
		}
		if (!m) {
			return;
		}
		memset(&msg, 0, sizeof msg);
		msg.f4 = 0x1e;
		msg.owner_entity_id = ((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
		msg.building_entity_id = buildingEntry->entity_id.s32;
		msg.f36 = 1;
		msg.game_time = gm_GameTime.a;
		msg.game_time_hour = gm_GameTime.b;
		msg.game_time_slice_dword = gm_GameTime.c;
		msg.game_time_tail_word = gm_GameTime.d;
		msg.building_entity_id_copy = msg.building_entity_id;
		cm_SendLogAction(str_building_upgrade);
		cm_RequestMoveCredits(
			-1,
			((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id,
			gm_ActiveTownIndex,
			quotedCost
		);
		cm_SendCopyEntityData((char*) &msg);
		cm_SendTraceEnd(str_building_upgrade);
		io_FormatTextBuffer(text, 0x17da, buildingEntry->type.u8 * 14 + 0x49c);
		d2_ShowModalMessageBox(text, 4);
		return;
	}
	if (kind == 3) {
		m = (int) gm_GetGuildHall(1);
		m = gm_QueryEntities(*(int*) (m + 0x5d), 2, 6, 0, 0x115);
		if (d2_ShowModalMessageBox(buf, 0x11) == 0) {
			return;
		}
		if (d2_CheckFundsAndNotify(m, *(int*) (m + 0x14), quotedCost, gm_ActiveTownIndex) == 0) {
			return;
		}
		memset(&msg, 0, sizeof msg);
		msg.f4 = 0x1e;
		msg.owner_entity_id = ((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
		msg.building_entity_id_copy = buildingEntry->entity_id.s32;
		msg.game_time = gm_GameTime.a;
		msg.game_time_hour = gm_GameTime.b;
		msg.game_time_slice_dword = gm_GameTime.c;
		msg.game_time_tail_word = gm_GameTime.d;
		msg.f36 = 1;
		msg.building_entity_id = msg.building_entity_id_copy;
		cm_SendLogAction(str_building_upgrade);
		cm_RequestMoveCredits(-1, *(int*) (m + 2), gm_ActiveTownIndex, quotedCost);
		cm_SendCopyEntityData((char*) &msg);
		cm_SendTraceEnd(str_building_upgrade);
		return;
	}
	else {
		m = gm_FindBuildingTreasury((unsigned char*) buildingEntry);
		if (d2_ShowModalMessageBox(buf, 0x11) == 0) {
			return;
		}
		if (m == 0) {
			return;
		}
	}
	if (d2_CheckFundsAndNotify(m, *(int*) (m + 0x14), quotedCost, gm_ActiveTownIndex) == 0) {
		return;
	}
	memset(&msg, 0, sizeof msg);
	msg.f4 = 0x1e;
	msg.owner_entity_id = ((ENTITY_RECORD*) gm_EntitySlotTable)[gm_LocalPlayerSlot].entity_id;
	msg.building_entity_id = buildingEntry->entity_id.s32;
	msg.game_time = gm_GameTime.a;
	msg.game_time_hour = gm_GameTime.b;
	msg.game_time_slice_dword = gm_GameTime.c;
	msg.f36 = 1;
	msg.game_time_tail_word = gm_GameTime.d;
	msg.building_entity_id_copy = msg.building_entity_id;
	cm_SendLogAction(str_building_upgrade);
	cm_RequestMoveCredits(-1, *(int*) (m + 2), gm_ActiveTownIndex, quotedCost);
	cm_SendCopyEntityData((char*) &msg);
	cm_SendTraceEnd(str_building_upgrade);
}
