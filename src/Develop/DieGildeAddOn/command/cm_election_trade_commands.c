#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/client_actions.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/client_types.h"

unsigned short* gm_ff_Objekt(int, int, int, ...);
#include "Develop/DieGildeAddOn/command/command_internal.h"
void he_NotifyPlotSlotPurchase(ENTITY_SLOT*, ENTITY_SLOT*, int, int);
typedef struct {
	char pad[0x10];
	int action;
	int character_id;
	int building_id;
} CM_JOIN_LEAVE_ELECTION_CMD;

typedef struct {
	char pad[0x10];
	int action;
	int buyer_id;
	int building_id;
	int good_id;
	int amount;
} CM_ELECTION_TRADE_CMD;

void* gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2, ...);
void gm_HandleAllianceCommand(
	int a,
	int b,
	int c,
	int d
); /* definition takes unused 5th param; native caller pushes 4 */

/* ADDRESS: GOLD 0x004cc390 */
/* ADDRESS: GOLDTL 0x004ccf10 */
/* ADDRESS: GOLDDETL 0x004ba6f0 */
/* ADDRESS: GOLDDE 0x004cc390 */
int cm_ClientExElectionOrTrade(CM_ELECTION_TRADE_CMD* cmd, char* result)
{
	void* entity;
	BUILDING_RECORD* site;
	char* rec;
	int target;
	int i;

	if (result != (char*) 0x0) {
		*result = '\x02';
		result[1] = '\0';
		*(int*) (result + 6) = 0;
	}

	if (cmd->action == 0x636c6572) {
		entity = (void*) gm_StartFilteredEntitySearch(1, 1, cmd->building_id);
		if (entity == (void*) 0x0) {
			return 1;
		}
		entity = gm_ff_Objekt(*(int*) ((char*) entity + 0x5d), 2, 6, 0, 0x12c);
		if (entity == (void*) 0x0) {
			return 1;
		}
		if ((*(int*) &gm_GameTime) - *(int*) ((char*) entity + 0x28) > 1) {
			*(int*) ((char*) entity + 0x1c) = -1;
			*(int*) ((char*) entity + 0x20) = -1;
			*(int*) ((char*) entity + 0x24) = -1;
			*(int*) ((char*) entity + 0x28) = (*(int*) &gm_GameTime) - 1;
		}
		else {
			return 1;
		}
	}
	else if (cmd->action == 0x62757920) {
		rec = (char*) gm_LookupEntityRecordById(cmd->buyer_id);
		if (rec == 0) {
			return 1;
		}

		site = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, cmd->building_id);
		if (site == 0) {
			return 1;
		}
		entity = gm_ff_Objekt(site->object_list_head.s32, 2, 6, 0, 0x12c);
		if (entity == (void*) 0x0) {
			return 1;
		}

		target = cmd->good_id;
		for (i = 0; i < 3; i++) {
			if (*(int*) ((char*) entity + 0x1c + i * 4) == target) {
				break;
			}
		}
		if (i >= 3) {
			return 1;
		}
		*(int*) ((char*) entity + 0x1c + i * 4) = -1;
		if (gm_LocalPlayerSlot == site->slot_index.u16) {
			he_NotifyPlotSlotPurchase(
				(ENTITY_SLOT*) rec,
				(ENTITY_SLOT*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[gm_LocalPlayerSlot],
				(int) site,
				cmd->amount
			);
		}
	}

	if (result != (char*) 0x0) {
		*result = '\x01';
	}
	return 0;
}

/* ADDRESS: GOLD 0x004cc510 */
/* ADDRESS: GOLDTL 0x004cd090 */
/* ADDRESS: GOLDDETL 0x004ba870 */
/* ADDRESS: GOLDDE 0x004cc510 */
int cm_ClientExJoinLeaveElection(CM_JOIN_LEAVE_ELECTION_CMD* s, char* out)
{
	int h;
	int p;
	int i;
	int* q;

	if (out != 0) {
		out[0] = 2;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	if (s->action == 0x6a6f696e) {
		h = (int) gm_StartFilteredEntitySearch(1, 1, s->building_id);
		if (h == 0) {
			return 1;
		}
		p = (int) gm_QueryEntities(((BUILDING_RECORD*) h)->object_list_head.s32, 2, 6, 0, 0x12d);
		if (p == 0) {
			return 1;
		}
		for (i = 0; i < 4; i++) {
			if (*(int*) (p + 0x1c + i * 4) == s->character_id) {
				return 1;
			}
		}
		for (i = 0; i < 4; i++) {
			if (*(int*) (p + 0x1c + i * 4) == -1) {
				break;
			}
		}
		if (i >= 4) {
			return 1;
		}
		if (out != 0) {
			out[0] = 1;
			gm_HandleAllianceCommand(s->action, h, p, s->character_id);
		}
		*(int*) (p + 0x1c + i * 4) = s->character_id;
		return 0;
	}
	if (s->action == 0x6c656176) {
		h = (int) gm_StartFilteredEntitySearch(1, 1, s->building_id);
		if (h == 0) {
			return 1;
		}
		p = (int) gm_QueryEntities(((BUILDING_RECORD*) h)->object_list_head.s32, 2, 6, 0, 0x12d);
		if (p == 0) {
			return 1;
		}
		for (i = 0, q = (int*) (p + 0x1c); i < 4; i++, q++) {
			if (*q == s->character_id) {
				break;
			}
		}
		if (i >= 4) {
			return 1;
		}
		if (out != 0) {
			out[0] = 1;
			gm_HandleAllianceCommand(s->action, h, p, s->character_id);
		}
		*(int*) (p + 0x1c + i * 4) = -1;
		return 0;
	}
	if (s->action == 0x636c6572) {
		char* e;

		h = (int) gm_StartFilteredEntitySearch(1, 1, s->building_id);
		if (h == 0) {
			return 1;
		}
		if (((BUILDING_RECORD*) h)->slot_index.u16 != 0xffff) {
			e = ((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((BUILDING_RECORD*) h)->slot_index.u16]);
			if (e != 0 && e != gm_CityEntity && e[8] != 0 && ((ENTITY_SLOT*) e)->entity_state.u8 != 0xf) {
				return 1;
			}
		}
		p = (int) gm_QueryEntities(((BUILDING_RECORD*) h)->object_list_head.s32, 2, 6, 0, 0x12d);
		if (p == 0) {
			return 1;
		}
		if (out != 0) {
			out[0] = 1;
			gm_HandleAllianceCommand(s->action, h, p, s->character_id);
		}
		q = (int*) (p + 0x1c);
		for (i = 4; i != 0; i--) {
			if (*q == s->character_id) {
				*q = -1;
			}
			q++;
		}
		return 0;
	}
	return 1;
}
