#include "Develop/DieGildeAddOn/auxillary/plant.h"
#include "Develop/DieGildeAddOn/game/he_message_envelope.h"
#include "Develop/client_types.h"

#include <string.h>
extern pos14_7f4c00 gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern char gm_EntityIdField[];

char* he_StartHandlungSearch(int, int, int, int, int);
char* he_fn_Handlung(void);
char* gm_FindBuildingPrimarySlot(unsigned char*);
char* gm_QueryEntities(int, int, int, ...);
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
void cm_SendCopyEntityData(char*);

/* Message layout (0xf8 bytes).  The type byte at +4 selects the payload:
   +8/+0xc entity ids, +0x10 selection counter, +0x28..+0x36 stamp, +0x38
   entity id list, +0x58 count/length, +0x5a..+0x6c per-type fields. */

/* ADDRESS: GOLDTL 0x00487f90 */
/* ADDRESS: GOLDDETL 0x00476e60 */
/* ADDRESS: GOLDDE 0x004889f0 */
void ai_DispatchMeisterAction(int* actionCtx)
{
	char m[0xf8];
	char* rec;
	char* free_rec;
	int n;
	int base;
	int k;
	int v;
	int w;
	unsigned short id;

	if (0x28 == actionCtx[0]) {
		base = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 0x71);
		if (actionCtx[5] > 1 && actionCtx[7] == 0) {
			n = actionCtx[8] + actionCtx[6] % actionCtx[5];
			n += actionCtx[6] / actionCtx[5];
		}
		else {
			n = actionCtx[6] / actionCtx[5] + actionCtx[8];
		}
		for (rec = he_StartHandlungSearch(2, 0, 0x28, 3, *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1)); rec != 0;
			 rec = he_fn_Handlung()) {
			v = (int) plt_FindRecordById((char*) base, *(int*) (rec + 0xb8));
			if (v != 0 && *(unsigned short*) (v + 0xa) == *(int*) actionCtx[2]) {
				n = n - 1;
			}
		}
		for (w = 0; actionCtx[8] < n && w < 0x300; w++) {
			if (((ENTITY_RECORD*) gm_EntitySlotTable)[w].entity_index == 0xffff ||
				(int) ((ENTITY_RECORD*) gm_EntitySlotTable)[w].home_building_ptr != *(int*) (actionCtx[1] + 0x16c) ||
				((ENTITY_RECORD*) gm_EntitySlotTable)[w].role_flags[0] == 0 ||
				*(int*) ((ENTITY_RECORD*) gm_EntitySlotTable)[w].unk_17c != 0 ||
				*(int*) (((ENTITY_RECORD*) gm_EntitySlotTable)[w].unk_17c + 8) == 0 ||
				*(int*) (*(int*) (((ENTITY_RECORD*) gm_EntitySlotTable)[w].unk_17c + 8) + 0x2c) !=
					*(int*) ((int) ((ENTITY_RECORD*) gm_EntitySlotTable)[w].home_building_ptr + 1)) {
				continue;
			}
			free_rec = 0;
			for (k = 0; free_rec == 0 && k < 0x40; k++) {
				if (*((char*) base + k * 0x18 + 0xd) > 1 && *(int*) ((char*) base + k * 0x18 + 0x10) == -1) {
					free_rec = (char*) base + k * 0x18;
				}
			}
			if (free_rec == 0) {
				return;
			}
			memset(m, 0, sizeof(m));
			m[4] = actionCtx[0];
			((HE_MESSAGE_ENVELOPE*) m)->f_8 =
				*(int*) (gm_EntityIdField + *(unsigned short*) (*(int*) (actionCtx[1] + 0x16c) + 0x27) * 0x21c);
			((HE_MESSAGE_ENVELOPE*) m)->f_c = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
			((HE_MESSAGE_ENVELOPE*) m)->game_time = *(int*) &gm_GameTime;
			((HE_MESSAGE_ENVELOPE*) m)->game_time_hour = gm_GameTimeHour;
			((HE_MESSAGE_ENVELOPE*) m)->target_count = 1;
			((HE_MESSAGE_ENVELOPE*) m)->f_14 = 0;
			((HE_MESSAGE_ENVELOPE*) m)->game_time_slice = gm_GameTimeSliceDword;
			((HE_MESSAGE_ENVELOPE*) m)->game_time_tail = gm_GameTimeTailWord;
			m[0x36] = 1;
			*(int*) (m + 0x64) = *(int*) free_rec;
			*(int*) (m + 0x58) = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
			*(int*) (m + 0x5c) = ((ENTITY_RECORD*) gm_EntitySlotTable)[w].entity_id;
			cm_SendCopyEntityData(m);
			actionCtx[8] = actionCtx[8] + 1;
		}
		actionCtx[7] = actionCtx[7] + 1;
		return;
	}
	if (actionCtx[0] == 0x14) {
		if (actionCtx[5] > 1 && actionCtx[7] == 0) {
			n = actionCtx[8] + actionCtx[6] / actionCtx[5];
			n = n + actionCtx[6] % actionCtx[5];
		}
		else {
			n = actionCtx[6] / actionCtx[5] + actionCtx[8];
		}
		memset(m, 0, sizeof(m));
		m[4] = actionCtx[0];
		((HE_MESSAGE_ENVELOPE*) m)->f_8 =
			*(int*) (gm_EntityIdField + *(unsigned short*) (*(int*) (actionCtx[1] + 0x16c) + 0x27) * 0x21c);
		((HE_MESSAGE_ENVELOPE*) m)->f_c = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
		((HE_MESSAGE_ENVELOPE*) m)->target_count = 0;
		((HE_MESSAGE_ENVELOPE*) m)->f_14 = 0;
		((HE_MESSAGE_ENVELOPE*) m)->game_time = *(int*) &gm_GameTime;
		((HE_MESSAGE_ENVELOPE*) m)->game_time_hour = gm_GameTimeHour;
		((HE_MESSAGE_ENVELOPE*) m)->game_time_slice = gm_GameTimeSliceDword;
		((HE_MESSAGE_ENVELOPE*) m)->game_time_tail = gm_GameTimeTailWord;
		m[0x36] = 1;
		*(short*) (m + 0x5a) = *(short*) actionCtx[2];
		*(int*) (m + 0x5c) = *(int*) (gm_FindBuildingPrimarySlot((unsigned char*) *(int*) (actionCtx[1] + 0x16c)) + 2);
		for (w = 0; actionCtx[8] < n && w < 0x300; w++) {
			if (((ENTITY_RECORD*) gm_EntitySlotTable)[w].entity_index != 0xffff &&
				(int) ((ENTITY_RECORD*) gm_EntitySlotTable)[w].home_building_ptr == *(int*) (actionCtx[1] + 0x16c) &&
				((ENTITY_RECORD*) gm_EntitySlotTable)[w].role_flags[0] != 0 &&
				*(int*) ((ENTITY_RECORD*) gm_EntitySlotTable)[w].unk_17c == 0 &&
				*(int*) (((ENTITY_RECORD*) gm_EntitySlotTable)[w].unk_17c + 8) != 0 &&
				*(int*) (*(int*) (((ENTITY_RECORD*) gm_EntitySlotTable)[w].unk_17c + 8) + 0x2c) ==
					*(int*) ((int) ((ENTITY_RECORD*) gm_EntitySlotTable)[w].home_building_ptr + 1)) {
				*(int*) (m + 0x38 + ((HE_MESSAGE_ENVELOPE*) m)->target_count * 4) =
					((ENTITY_RECORD*) gm_EntitySlotTable)[w].entity_id;
				((HE_MESSAGE_ENVELOPE*) m)->target_count = ((HE_MESSAGE_ENVELOPE*) m)->target_count + 1;
				actionCtx[8] = actionCtx[8] + 1;
			}
		}
		m[0x58] = ((HE_MESSAGE_ENVELOPE*) m)->target_count;
		if (((HE_MESSAGE_ENVELOPE*) m)->target_count == 0) {
			actionCtx[7] = actionCtx[7] + 1;
			return;
		}
		if (*(short*) (m + 0x5a) == 0) {
			actionCtx[7] = actionCtx[7] + 1;
			return;
		}
		cm_SendCopyEntityData(m);
		actionCtx[7] = actionCtx[7] + 1;
		return;
	}
	if (actionCtx[0] == 0x15) {
		if (actionCtx[5] > 1 && actionCtx[7] == 0) {
			n = actionCtx[8] + actionCtx[6] % actionCtx[5];
			n = n + actionCtx[6] / actionCtx[5];
		}
		else {
			n = actionCtx[6] / actionCtx[5] + actionCtx[8];
		}
		rec = gm_QueryEntities(*(int*) (*(int*) (actionCtx[1] + 0x16c) + 0x5d), 2, 6, 0, 0xdd);
		memset(m, 0, sizeof(m));
		m[4] = actionCtx[0];
		((HE_MESSAGE_ENVELOPE*) m)->f_8 =
			*(int*) (gm_EntityIdField + *(unsigned short*) (*(int*) (actionCtx[1] + 0x16c) + 0x27) * 0x21c);
		((HE_MESSAGE_ENVELOPE*) m)->f_c = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
		((HE_MESSAGE_ENVELOPE*) m)->target_count = 0;
		((HE_MESSAGE_ENVELOPE*) m)->f_14 = 0;
		((HE_MESSAGE_ENVELOPE*) m)->game_time = *(int*) &gm_GameTime;
		((HE_MESSAGE_ENVELOPE*) m)->game_time_hour = gm_GameTimeHour;
		((HE_MESSAGE_ENVELOPE*) m)->game_time_slice = gm_GameTimeSliceDword;
		((HE_MESSAGE_ENVELOPE*) m)->game_time_tail = gm_GameTimeTailWord;
		m[0x36] = 1;
		*(short*) (m + 0x5a) = *(short*) actionCtx[2];
		if (rec != 0) {
			*(int*) (m + 0x60) = *(int*) (rec + 2);
		}
		else {
			rec = gm_FindBuildingPrimarySlot((unsigned char*) *(int*) (actionCtx[1] + 0x16c));
			if (rec != 0) {
				*(int*) (m + 0x60) = *(int*) (rec + 2);
			}
			else {
				*(int*) (m + 0x60) = -1;
			}
		}
		for (w = 0; actionCtx[8] < n && w < 0x300; w++) {
			if (((ENTITY_RECORD*) gm_EntitySlotTable)[w].entity_index != 0xffff &&
				(int) ((ENTITY_RECORD*) gm_EntitySlotTable)[w].home_building_ptr == *(int*) (actionCtx[1] + 0x16c) &&
				((ENTITY_RECORD*) gm_EntitySlotTable)[w].role_flags[0] != 0 &&
				*(int*) ((ENTITY_RECORD*) gm_EntitySlotTable)[w].unk_17c == 0 &&
				0 != *(int*) (((ENTITY_RECORD*) gm_EntitySlotTable)[w].unk_17c + 8) &&
				*(int*) (*(int*) (((ENTITY_RECORD*) gm_EntitySlotTable)[w].unk_17c + 8) + 0x2c) ==
					*(int*) ((int) ((ENTITY_RECORD*) gm_EntitySlotTable)[w].home_building_ptr + 1)) {
				*(int*) (m + 0x38 + ((HE_MESSAGE_ENVELOPE*) m)->target_count * 4) =
					((ENTITY_RECORD*) gm_EntitySlotTable)[w].entity_id;
				((HE_MESSAGE_ENVELOPE*) m)->target_count = ((HE_MESSAGE_ENVELOPE*) m)->target_count + 1;
				actionCtx[8] = actionCtx[8] + 1;
			}
		}
		m[0x58] = ((HE_MESSAGE_ENVELOPE*) m)->target_count;
		if (((HE_MESSAGE_ENVELOPE*) m)->target_count == 0) {
			actionCtx[7] = actionCtx[7] + 1;
			return;
		}
		if (*(short*) (m + 0x5a) == 0) {
			actionCtx[7] = actionCtx[7] + 1;
			return;
		}
		cm_SendCopyEntityData(m);
		actionCtx[7] = actionCtx[7] + 1;
		return;
	}
	if (actionCtx[0] == 0x8c) {
		gm_QueryEntities(*(int*) (*(int*) (actionCtx[1] + 0x16c) + 0x5d), 1, 0, 0xfd);
		if (actionCtx[5] > 1 && actionCtx[7] == 0) {
			n = actionCtx[8] + actionCtx[6] % actionCtx[5];
			n = n + actionCtx[6] / actionCtx[5];
		}
		else {
			n = actionCtx[6] / actionCtx[5] + actionCtx[8];
		}
		memset(m, 0, sizeof(m));
		m[4] = actionCtx[0];
		((HE_MESSAGE_ENVELOPE*) m)->f_8 =
			*(int*) (gm_EntityIdField + *(unsigned short*) (*(int*) (actionCtx[1] + 0x16c) + 0x27) * 0x21c);
		((HE_MESSAGE_ENVELOPE*) m)->f_c = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
		((HE_MESSAGE_ENVELOPE*) m)->target_count = 0;
		((HE_MESSAGE_ENVELOPE*) m)->f_14 = 0;
		((HE_MESSAGE_ENVELOPE*) m)->game_time = *(int*) &gm_GameTime;
		((HE_MESSAGE_ENVELOPE*) m)->game_time_hour = gm_GameTimeHour;
		((HE_MESSAGE_ENVELOPE*) m)->game_time_slice = gm_GameTimeSliceDword;
		((HE_MESSAGE_ENVELOPE*) m)->game_time_tail = gm_GameTimeTailWord;
		m[0x36] = 1;
		*(short*) (m + 0x58) = *(short*) actionCtx[2];
		for (w = 0; actionCtx[8] < n && w < 0x300; w++) {
			if (((ENTITY_RECORD*) gm_EntitySlotTable)[w].entity_index != 0xffff &&
				(int) ((ENTITY_RECORD*) gm_EntitySlotTable)[w].home_building_ptr == *(int*) (actionCtx[1] + 0x16c) &&
				((ENTITY_RECORD*) gm_EntitySlotTable)[w].role_flags[0] != 0 &&
				*(int*) ((ENTITY_RECORD*) gm_EntitySlotTable)[w].unk_17c == 0 &&
				*(int*) (((ENTITY_RECORD*) gm_EntitySlotTable)[w].unk_17c + 8) != 0 &&
				*(int*) (*(int*) (((ENTITY_RECORD*) gm_EntitySlotTable)[w].unk_17c + 8) + 0x2c) ==
					*(int*) ((int) ((ENTITY_RECORD*) gm_EntitySlotTable)[w].home_building_ptr + 1)) {
				*(int*) (m + 0x38 + ((HE_MESSAGE_ENVELOPE*) m)->target_count * 4) =
					((ENTITY_RECORD*) gm_EntitySlotTable)[w].entity_id;
				((HE_MESSAGE_ENVELOPE*) m)->target_count = ((HE_MESSAGE_ENVELOPE*) m)->target_count + 1;
				actionCtx[8] = actionCtx[8] + 1;
			}
		}
		if (((HE_MESSAGE_ENVELOPE*) m)->target_count == 0) {
			actionCtx[7] = actionCtx[7] + 1;
			return;
		}
		if (*(short*) (m + 0x58) == 0) {
			actionCtx[7] = actionCtx[7] + 1;
			return;
		}
		cm_SendCopyEntityData(m);
		actionCtx[7] = actionCtx[7] + 1;
		return;
	}
	rec = he_StartHandlungSearch(2, 0, actionCtx[0], 3, *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1));
	while (rec != 0) {
		if (actionCtx[0] == 4 && *(unsigned short*) (rec + 0xac) == *(int*) actionCtx[2]) {
			break;
		}
		if (actionCtx[0] == 8 && *(unsigned short*) (rec + 0xac) == *(int*) actionCtx[2]) {
			break;
		}
		if (actionCtx[0] == 3 && *(unsigned short*) (rec + 0xac) == *(int*) actionCtx[2]) {
			break;
		}
		rec = he_fn_Handlung();
	}
	if (rec == 0) {
		memset(m, 0, sizeof(m));
		m[4] = actionCtx[0];
		((HE_MESSAGE_ENVELOPE*) m)->f_8 =
			*(int*) (gm_EntityIdField + *(unsigned short*) (*(int*) (actionCtx[1] + 0x16c) + 0x27) * 0x21c);
		((HE_MESSAGE_ENVELOPE*) m)->f_c = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
		((HE_MESSAGE_ENVELOPE*) m)->game_time = *(int*) &gm_GameTime;
		((HE_MESSAGE_ENVELOPE*) m)->game_time_hour = gm_GameTimeHour;
		((HE_MESSAGE_ENVELOPE*) m)->game_time_slice = gm_GameTimeSliceDword;
		((HE_MESSAGE_ENVELOPE*) m)->target_count = 0;
		((HE_MESSAGE_ENVELOPE*) m)->f_14 = 0;
		((HE_MESSAGE_ENVELOPE*) m)->game_time_tail = gm_GameTimeTailWord;
		m[0x36] = 1;
		if (actionCtx[0] == 4) {
			*(short*) (m + 0x58) = *(short*) actionCtx[2];
			*(int*) (m + 0x5c) = -1;
			*(int*) (m + 0x68) = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
			*(int*) (m + 0x6c) = *(int*) (actionCtx[3] + 2);
		}
		if (actionCtx[0] == 8) {
			*(short*) (m + 0x58) = *(short*) actionCtx[2];
			*(int*) (m + 0x5c) = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
			*(int*) (m + 0x60) = *(int*) (actionCtx[4] + 2);
		}
		if (actionCtx[0] == 3) {
			*(short*) (m + 0x58) = *(short*) actionCtx[2];
			*(int*) (m + 0x64) = *(int*) (*(int*) (actionCtx[1] + 0x16c) + 1);
			*(int*) (m + 0x6c) = *(int*) (actionCtx[3] + 2);
			*(int*) (m + 0x68) = *(int*) (actionCtx[4] + 2);
		}
		cm_SendCopyEntityData(m);
		actionCtx[7] = actionCtx[7] + 1;
		return;
	}
	if (actionCtx[5] > 1 && actionCtx[7] == 0) {
		n = actionCtx[8] + actionCtx[6] / actionCtx[5];
		n = n + actionCtx[6] % actionCtx[5];
	}
	else {
		n = actionCtx[6] / actionCtx[5] + actionCtx[8];
	}
	v = 0;
	if (actionCtx[0] == 8 || actionCtx[0] == 3) {
		v = (int) gm_QueryEntities(*(int*) (*(int*) (actionCtx[1] + 0x16c) + 0x5d), 1, 0, 0x37);
	}
	else if (actionCtx[0] == 4) {
		v = (int) gm_FindBuildingPrimarySlot((unsigned char*) *(int*) (actionCtx[1] + 0x16c));
	}
	for (w = 0; actionCtx[8] < n && w < 0x300; w++) {
		if ((id = ((ENTITY_RECORD*) gm_EntitySlotTable)[w].entity_index) != 0xffff &&
			(int) ((ENTITY_RECORD*) gm_EntitySlotTable)[w].home_building_ptr == *(int*) (actionCtx[1] + 0x16c) &&
			((ENTITY_RECORD*) gm_EntitySlotTable)[w].role_flags[0] != 0 &&
			*(int*) ((ENTITY_RECORD*) gm_EntitySlotTable)[w].unk_17c == 0) {
			((void (*)(int, int, unsigned int, int))
				 he_AssignActionSlot)(*(int*) (actionCtx[1] + 0x16c), v, id, (int) rec);
			actionCtx[8] = actionCtx[8] + 1;
		}
	}
	actionCtx[7] = actionCtx[7] + 1;
	return;
}
