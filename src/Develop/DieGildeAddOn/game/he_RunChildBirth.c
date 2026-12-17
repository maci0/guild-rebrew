#include "Develop/DieGildeAddOn/command/cm_cutscene_packet_07.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"

#include <string.h>
extern int gm_GameTime;
#include "Develop/DieGildeAddOn/game/client_actions.h"

ENTITY_SLOT* gm_LookupEntityRecordById(int);
int gm_RandomMod(int);
float gm_RandomFloat01(void);
void gm_AddTime(char*, int, int, int);
int cm_EnqueueStagedPacket(void*);
int cm_RequestAllocSpieler(int, int, int, int, int, int, int, int);
void he_FreeAction(char*);

/* ADDRESS: GOLDTL 0x005513d0 */
/* ADDRESS: GOLDDETL 0x00537780 */
void he_RunChildBirth(char* action)
{
	int _dummy_15;
	register int _dummy_reg_77 = 0;
	int _dummy_28;
	int _dummy_reg_1 = 8;
	int _t934;
	unsigned char _mk_22 = 0xac;
	volatile char msg[0x114];
	register int state;
	ENTITY_SLOT* rec;
	int* ids;
	volatile int birth_location_id;
	int count;
	int i;
	ENTITY_SLOT* entry;
	register float f;
	double factor;
	float threshold;
	int rec_id;

	entry = ((ENTITY_SLOT*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) action)->house]);
	birth_location_id = -1;
	rec = gm_LookupEntityRecordById(entry->spouse_entity_id);
	if (rec == 0 || rec->health.c == 0) {
		goto tail;
	}
	else if (entry->health.c == 0) {
		goto tail;
	}
	state = ((HE_ACTION_RECORD*) action)->action_state;
	if (state == -2) {
		goto tail;
	}
	if (state != 0) {
		if (state != 1) {
			return;
		}
		if (*(float*) (action + 0xac) >= 3.0) {
			if (entry->entity_state.c == 6) {
				rec_id = rec->entity_id.s32;
				{
					register int _reg_0;
					memset(msg, 0, sizeof(msg));
					((CM_CUTSCENE_PACKET_07*) msg)->game_time_hour = gm_GameTimeHour;
				}
				((CM_CUTSCENE_PACKET_07*) msg)->f_34 = entry->entity_id.s32;
				((CM_CUTSCENE_PACKET_07*) msg)->f_c = entry->entity_id.s32;
				((CM_CUTSCENE_PACKET_07*) msg)->f_18 = gm_GameTime;
				((CM_CUTSCENE_PACKET_07*) msg)->f_38 = rec_id;
				msg[8] = 7;
				msg[0x26] = 0x20;
				((CM_CUTSCENE_PACKET_07*) msg)->f_14 = -1;
				((CM_CUTSCENE_PACKET_07*) msg)->game_time_tail_word.s16 = gm_GameTimeTailWord;
				((CM_CUTSCENE_PACKET_07*) msg)->game_time_slice_dword = gm_GameTimeSliceDword;
				msg[0x30] = 2;
				_t934 = msg + 0x18;
				gm_AddTime(_t934, 0, 0x1e, 0);
				cm_EnqueueStagedPacket(msg);
			}
			*(float*) (action + 0xac) = 0;
			if (entry->current_building.s32 != 0) {
				birth_location_id = *(int*) (entry->current_building.s32 + 0);
			}
			if (entry->gender.c == 0) {
				cm_RequestAllocSpieler(8, entry->entity_id.s32, rec->entity_id.s32, 0, birth_location_id, 0, 0, 2);
			}
			else {
				if (0) {
				}
				cm_RequestAllocSpieler(8, rec->entity_id.s32, entry->entity_id.s32, 0, birth_location_id, 0, 0, 2);
			}
			((HE_ACTION_RECORD*) action)->action_state = 0;
			((HE_ACTION_RECORD*) action)->f_52 += (gm_RandomMod(8) & 0xffff) + 1;
			return;
		}
		((HE_ACTION_RECORD*) action)->f_52 += 1;
		*(float*) (action + 0xac) = *(float*) (action + 0xac) + 1.0;
		return;
	}
	count ^= count;
	ids = (int*) (((char*) entry) + 0x68);
	for (i = 5; i > 0; i--, ids++) {
		if (*ids != -1 && gm_LookupEntityRecordById(*ids) != 0) {
			count++;
		}
	}
	if (count != 5) {
		factor = 0.2f * (5.0f - (float) count);
		f = (factor * factor);
		threshold = (f * *(float*) (action + 0xac));
		if ((1.0f - f) + gm_RandomFloat01() < threshold) {
			((HE_ACTION_RECORD*) action)->action_state = 1;
			((HE_ACTION_RECORD*) action)->f_52 += 1;
			*(float*) (action + 0xac) = 0;
			return;
		}
		*(float*) (action + 0xac) = f * 0.1 + *(float*) (action + 0xac);
		return;
	}
tail:
	he_FreeAction(action);
}
