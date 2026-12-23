#include "Develop/DieGildeAddOn/game/client_actions.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_timestamp.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"

#include <string.h>

ENTITY_SLOT* gm_LookupEntityRecordById(int);
int gm_RandomMod(int);
float gm_RandomFloat01(void);
void gm_AddTime(char*, int, int, int);
int cm_EnqueueStagedPacket(void*);
int cm_RequestAllocSpieler(int, int, int, int, int, int, int, int);
void he_FreeAction(char*);

#pragma pack(push, 2)
typedef struct {
	char unknown_00[8];
	unsigned char type;
	char unknown_09[3];
	int entity_id;
	char unknown_10[4];
	int building_id;
	pos14_7f4c00 time;
	unsigned char flags;
	char unknown_27[9];
	unsigned char participants;
	char unknown_31[3];
	int participant_ids[2];
	char unknown_3c[0xd8];
} CHILD_BIRTH_PACKET;
#pragma pack(pop)

/* ADDRESS: GOLDTL 0x005513d0 */
/* ADDRESS: GOLDDETL 0x00537780 */
/* ADDRESS: GOLD 0x00549370 */
/* ADDRESS: GOLDDE 0x00549120 */
void he_RunChildBirth(char* action)
{
	CHILD_BIRTH_PACKET msg;
	ENTITY_SLOT* entry;
	ENTITY_SLOT* spouse;
	int birth_location_id;
	int spouse_id;
	int state;
	int count;
	int i;
	double factor;
	float chance;
	float threshold;

	entry = (ENTITY_SLOT*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) action)->house];
	birth_location_id = -1;
	spouse = gm_LookupEntityRecordById(entry->spouse_entity_id);
	if (spouse == 0 || spouse->health.c == 0 || entry->health.c == 0) {
		he_FreeAction(action);
		return;
	}
	state = ((HE_ACTION_RECORD*) action)->action_state;
	if (state == -2) {
		he_FreeAction(action);
		return;
	}
	if (state != 0) {
		if (state != 1) {
			return;
		}
		if (*(float*) (action + 0xac) >= 3.0) {
			if (entry->entity_state.c == 6) {
				spouse_id = spouse->entity_id.s32;
				memset(&msg, 0, sizeof(msg));
				msg.type = 7;
				msg.flags = 0x20;
				msg.building_id = -1;
				msg.participants = 2;
				msg.entity_id = entry->entity_id.s32;
				msg.participant_ids[0] = entry->entity_id.s32;
				msg.time.a = gm_GameTime.a;
				msg.participant_ids[1] = spouse_id;
				msg.time.b = gm_GameTime.b;
				msg.time.c = gm_GameTime.c;
				msg.time.d = gm_GameTime.d;
				gm_AddTime((char*) &msg.time, 0, 0x1e, 0);
				cm_EnqueueStagedPacket(&msg);
			}
			*(float*) (action + 0xac) = 0;
			if (entry->current_building.s32 != 0) {
				birth_location_id = *(int*) (entry->current_building.s32 + 1);
			}
			if (entry->gender.c == 0) {
				cm_RequestAllocSpieler(8, entry->entity_id.s32, spouse->entity_id.s32, 0, birth_location_id, 0, 0, 2);
			}
			else {
				cm_RequestAllocSpieler(8, spouse->entity_id.s32, entry->entity_id.s32, 0, birth_location_id, 0, 0, 2);
			}
			((HE_ACTION_RECORD*) action)->action_state = 0;
			((HE_ACTION_RECORD*) action)->f_52 += (gm_RandomMod(8) & 0xffff) + 1;
			return;
		}
		((HE_ACTION_RECORD*) action)->f_52 += 1;
		*(float*) (action + 0xac) += 1.0;
		return;
	}
	count = 0;
	for (i = 0; i < 5; i++) {
		if (((int*) ((char*) entry + 0x68))[i] != -1 &&
			gm_LookupEntityRecordById(((int*) ((char*) entry + 0x68))[i]) != 0) {
			count++;
		}
	}
	if (count != 5) {
		factor = 0.2f * (5.0f - (float) count);
		chance = factor * factor;
		threshold = chance * *(float*) (action + 0xac);
		if ((1.0f - chance) + gm_RandomFloat01() < threshold) {
			((HE_ACTION_RECORD*) action)->action_state = 1;
			((HE_ACTION_RECORD*) action)->f_52 += 1;
			*(float*) (action + 0xac) = 0;
			return;
		}
		*(float*) (action + 0xac) = chance * 0.1 + *(float*) (action + 0xac);
		return;
	}
	he_FreeAction(action);
}
