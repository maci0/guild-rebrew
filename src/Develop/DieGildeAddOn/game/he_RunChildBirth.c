#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/command/cm_cutscene_packet_07.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern int gm_GameTime;
#include "Develop/DieGildeAddOn/game/client_actions.h"



ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
int __cdecl gm_RandomMod(int);
float __cdecl gm_RandomFloat01(void);
void __cdecl gm_AddTime(char*, int, int, int);
int __cdecl cm_EnqueueStagedPacket(void*);
int __cdecl cm_RequestAllocSpieler(int, int, int, int, int, int, int, int);
void __cdecl he_FreeAction(char*);

/* ADDRESS: GOLDTL 0x005513d0 */
/* ADDRESS: GOLDDE 0x00537780 */
void __cdecl he_RunChildBirth(char* action)
{
	char msg[0x114];
	ENTITY_SLOT* entry;
	ENTITY_SLOT* rec;
	int* ids;
	int v20;
	int count;
	int i;
	int state;
	float f; double factor;
	float threshold; int rec_id;

	v20 = -1;
	entry = ((ENTITY_SLOT*) &((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[((HE_ACTION_RECORD*) action)->house]);
	rec = gm_LookupEntityRecordById(entry->f_5c);
	if (rec == 0 || rec->health.c == 0 || entry->health.c == 0)
		goto tail;
	state = ((HE_ACTION_RECORD*) action)->f_70;
	if (state == -2)
		goto tail;
	if (state != 0) {
		if (state != 1)
			return;
		if (*(float*) (action + 0xac) >= 3.0) {
			if (entry->entity_state.c == 6) {
				rec_id = rec->entity_id.s32; memset(msg, 0, sizeof(msg));
				((CM_CUTSCENE_PACKET_07*) msg)->f_c = entry->entity_id.s32;
				((CM_CUTSCENE_PACKET_07*) msg)->f_34 = entry->entity_id.s32;
				((CM_CUTSCENE_PACKET_07*) msg)->f_18 = gm_GameTime;
				((CM_CUTSCENE_PACKET_07*) msg)->f_1c = gm_GameTimeHour;
				((CM_CUTSCENE_PACKET_07*) msg)->f_38 = rec_id;
				msg[8] = 7;
				msg[0x26] = 0x20;
				((CM_CUTSCENE_PACKET_07*) msg)->f_14 = -1;
				msg[0x30] = 2;
				((CM_CUTSCENE_PACKET_07*) msg)->f_20 = gm_GameTimeSliceDword;
				((CM_CUTSCENE_PACKET_07*) msg)->f_24.s16 = gm_GameTimeTailWord;
				gm_AddTime(msg + 0x18, 0, 0x1e, 0);
				cm_EnqueueStagedPacket(msg);
			}
			*(float*) (action + 0xac) = 0;
			if (entry->current_building.s32 != 0)
				v20 = *(int*) (entry->current_building.s32 + 1);
			if (entry->gender.c == 0) {
				cm_RequestAllocSpieler(8, entry->entity_id.s32, rec->entity_id.s32, 0, v20, 0, 0, 2);
			} else {
				cm_RequestAllocSpieler(8, rec->entity_id.s32, entry->entity_id.s32, 0, v20, 0, 0, 2);
			}
			((HE_ACTION_RECORD*) action)->f_70 = 0;
			((HE_ACTION_RECORD*) action)->f_52 += (gm_RandomMod(8) & 0xffff) + 1;
			return;
		}
		((HE_ACTION_RECORD*) action)->f_52 += 1;
		*(float*) (action + 0xac) = *(float*) (action + 0xac) + 1.0;
		return;
	}
	count = 0;
	ids = (int*) (((char *) entry) + 0x68);
	for (i = 5; i > 0; i--, ids++) {
		if (*ids != -1 && gm_LookupEntityRecordById(*ids) != 0)
			count++;
	}
	if (count != 5) {
		factor = (5.0f - (float) count) * 0.2f;
		f = (factor * factor);
		threshold = (f * *(float*) (action + 0xac));
		if ((1.0f - f) + gm_RandomFloat01() < threshold) {
			((HE_ACTION_RECORD*) action)->f_70 = 1;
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
