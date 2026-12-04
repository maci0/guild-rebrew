#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"

unsigned short* __cdecl gm_ff_Objekt(int, int, int, ...);
unsigned short* __cdecl gm_StartFilteredEntitySearch(int, ...);
char* __cdecl gm_LookupEntityRecordById(int);
void __cdecl he_NotifyPlotSlotPurchase(char*, char*, void*, int);
typedef struct {
	char pad[0x10];
	int tag;
	int value;
	int name;
} CM_JOIN_LEAVE_ELECTION_CMD;

extern char* gm_CityEntity;

int __cdecl gm_QueryEntities(int a, int b, int c, int d, int e);
void __cdecl gm_HandleAllianceCommand(int a, int b, int c, int d);

/* ADDRESS: GOLDTL 0x004ccf10 */
/* ADDRESS: GOLDDE 0x004ba6f0 */
int __cdecl cm_ClientExElectionOrTrade(int cmd, char* result)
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

	if (*(int*) (cmd + 0x10) == 0x636c6572) {
		entity = gm_StartFilteredEntitySearch(1, 1, *(int*) (cmd + 0x18));
		if (entity == (void*) 0x0) {
			return 1;
		}
		entity = gm_ff_Objekt(*(int*) ((char*) entity + 0x5d), 2, 6, 0, 0x12c);
		if (entity == (void*) 0x0) {
			return 1;
		}
		if ((*(int*)&gm_GameTime) - *(int*) ((char*) entity + 0x28) > 1) {
			*(int*) ((char*) entity + 0x1c) = -1;
			*(int*) ((char*) entity + 0x20) = -1;
			*(int*) ((char*) entity + 0x24) = -1;
			*(int*) ((char*) entity + 0x28) = (*(int*)&gm_GameTime) - 1;
		}
		else {
			return 1;
		}
	}
	else if (*(int*) (cmd + 0x10) == 0x62757920) {
		rec = gm_LookupEntityRecordById(*(int*) (cmd + 0x14));
		if (rec == 0) {
			return 1;
		}

		site = (BUILDING_RECORD*) gm_StartFilteredEntitySearch(1, 1, *(int*) (cmd + 0x18));
		if (site == 0) {
			return 1;
		}
		entity = gm_ff_Objekt(site->f_5d.s32, 2, 6, 0, 0x12c);
		if (entity == (void*) 0x0) {
			return 1;
		}

		target = *(int*) (cmd + 0x1c);
		for (i = 0; i < 3; i++) {
			if (*(int*) ((char*) entity + 0x1c + i * 4) == target) {
				break;
			}
		}
		if (i >= 3) {
			return 1;
		}
		*(int*) ((char*) entity + 0x1c + i * 4) = -1;
		if (gm_LocalPlayerSlot == site->slot_index.u16)
			he_NotifyPlotSlotPurchase(rec, ((char*)&((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[gm_LocalPlayerSlot]), site, *(int*) (cmd + 0x20));
	}

	if (result != (char*) 0x0) {
		*result = '\x01';
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x004cd090 */
/* ADDRESS: GOLDDE 0x004ba870 */
int __cdecl cm_ClientExJoinLeaveElection(CM_JOIN_LEAVE_ELECTION_CMD* s, char* out)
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
	if (s->tag == 0x6a6f696e) {
		h = gm_StartFilteredEntitySearch(1, 1, s->name);
		if (h == 0) {
			return 1;
		}
		p = gm_QueryEntities(((BUILDING_RECORD*) h)->f_5d.s32, 2, 6, 0, 0x12d);
		if (p == 0) {
			return 1;
		}
		for (i = 0; i < 4; i++) {
			if (*(int*) (p + 0x1c + i * 4) == s->value) {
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
			gm_HandleAllianceCommand(s->tag, h, p, s->value);
		}
		*(int*) (p + 0x1c + i * 4) = s->value;
		return 0;
	}
	if (s->tag == 0x6c656176) {
		h = gm_StartFilteredEntitySearch(1, 1, s->name);
		if (h == 0) {
			return 1;
		}
		p = gm_QueryEntities(((BUILDING_RECORD*) h)->f_5d.s32, 2, 6, 0, 0x12d);
		if (p == 0) {
			return 1;
		}
		for (i = 0, q = (int*) (p + 0x1c); i < 4; i++, q++) {
			if (*q == s->value) {
				break;
			}
		}
		if (i >= 4) {
			return 1;
		}
		if (out != 0) {
			out[0] = 1;
			gm_HandleAllianceCommand(s->tag, h, p, s->value);
		}
		*(int*) (p + 0x1c + i * 4) = -1;
		return 0;
	}
	if (s->tag == 0x636c6572) {
		char* e;

		h = gm_StartFilteredEntitySearch(1, 1, s->name);
		if (h == 0) {
			return 1;
		}
		if (((BUILDING_RECORD*) h)->slot_index.u16 != 0xffff) {
			e = ((char*)&((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[((BUILDING_RECORD*) h)->slot_index.u16]);
			if (e != 0 && e != gm_CityEntity &&
			    e[8] != 0 &&
			    ((ENTITY_SLOT*) e)->entity_state.u8 != 0xf) {
				return 1;
			}
		}
		p = gm_QueryEntities(((BUILDING_RECORD*) h)->f_5d.s32, 2, 6, 0, 0x12d);
		if (p == 0) {
			return 1;
		}
		if (out != 0) {
			out[0] = 1;
			gm_HandleAllianceCommand(s->tag, h, p, s->value);
		}
		q = (int*) (p + 0x1c);
		for (i = 4; i != 0; i--) {
			if (*q == s->value) {
				*q = -1;
			}
			q++;
		}
		return 0;
	}
	return 1;
}
