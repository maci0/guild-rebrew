#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/cutscene_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern char gm_GameTime[];
#include "Develop/DieGildeAddOn/game/entity_record.h"
extern char str_bewegung_zu_boden_sinken[];
extern char str_empty[];
extern int gm_CityEntity;

char* gm_LookupEntityRecordById(int);
void gm_AddTime(int*, int, int, int);
int evt_FindScriptById(int);
void evt_RequestScriptExit(int);
#include "Develop/DieGildeAddOn/game/he_action.h"
void io_FormatTextBuffer(int*, unsigned int, ...);
void he_MessageBoxQuickjump(unsigned int, int, char*, int, int, int, int, char*, char*);
#include "Develop/DieGildeAddOn/game/ch_queue.h"
char* ch_CreateAction(int, int, int);
void gm_TransferEntityBuildings(void* fromEntity, void* toEntity);
void cm_BeginPacketFieldDelta(int, int);
void cm_AppendPacketFieldDelta(int, int, int, int*);
void cm_RequestChangeAttribute(void);
int gm_CanDeleteEntity(char*);
int* cm_GetCommandResult(int);
int cm_EnqueueStagedPacket(int);
CUTSCENE_RECORD* cut_FindCutsceneById(int);
void he_FreeAction(char*);

/* ADDRESS: GOLDTL 0x0056e3c0 */
/* ADDRESS: GOLDDE 0x00565db0 */
/* ADDRESS: GOLD 0x00566050 */
/* ADDRESS: GOLDDETL 0x005543c0 */
void he_RunCharacterDeath(char* eventState)
{
	char* s;
	char* obj;
	char* p;
	char c;
	int v;
	int i;
	char buf[0x514];

	if (((HE_ACTION_RECORD*) eventState)->action_state != -1) {
	}
	else {
		goto tail;
	}
	s = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) eventState)->f_ac.s32);
	if (s == 0) {
		goto tail;
	}
	if (*(int*) (s + 0x20c) != -1 && ((HE_ACTION_RECORD*) eventState)->action_state != 6) {
		*(pos14_7f4c00*) (eventState + 0x52) = *(pos14_7f4c00*) gm_GameTime;
		gm_AddTime((int*) (eventState + 0x52), 0, 5, 0);
		return;
	}
	switch (((HE_ACTION_RECORD*) eventState)->action_state) {
	case -2:
	case -1:
		goto tail;
	case 0:
		obj = *(char**) (s + 0x184);
		if (obj == 0) {
			if ((((HE_ACTION_RECORD*) eventState)->flags.u8 & 2) == 0) {
				goto tail;
			}
			((HE_ACTION_RECORD*) eventState)->action_state = 3;
			return;
		}
		if (*(int*) (obj + 0x28) != -1) {
			evt_RequestScriptExit(evt_FindScriptById(*(int*) (obj + 0x28)));
		}
		((void (*)(int, int, int, int)) he_AssignActionSlot)(0, 0, *(unsigned short*) s, 0);
		if ((((HE_ACTION_RECORD*) eventState)->flags.u8 & 2) != 0) {
			if (*(char**) (s + 0x16c) != 0) {
				c = *(char*) &((ENTITY_RECORD*) gm_EntitySlotTable)[*(unsigned short*) (*(char**) (s + 0x16c) + 0x27)]
						 .entity_state;
				if (c == 6 || c == 7) {
					io_FormatTextBuffer(
						(int*) (buf + 0x114),
						0x42f4,
						*(unsigned short*) s,
						(int) *(char**) (s + 0x16c)
					);
					v = *(int*) (*(char**) (s + 0x16c) + 1);
					he_MessageBoxQuickjump(
						*(unsigned int*) &(
							 (ENTITY_RECORD*) gm_EntitySlotTable
						)[*(unsigned short*) (*(char**) (s + 0x16c) + 0x27)]
							 .entity_id,
						v,
						buf + 0x114,
						0,
						0x60a,
						v,
						-1,
						str_empty,
						str_empty
					);
				}
			}
		}
		*(int*) (s + 0x16c) = 0;
		((HE_ACTION_RECORD*) eventState)->action_state = ((HE_ACTION_RECORD*) eventState)->action_state + 1;
		return;
	case 1:
		obj = *(char**) (s + 0x184);
		if (obj != 0 && *(int*) (obj + 0x28) != -1) {
			return;
		}
		((HE_ACTION_RECORD*) eventState)->action_state = ((HE_ACTION_RECORD*) eventState)->action_state + 1;
		return;
	case 2:
		obj = *(char**) (s + 0x184);
		if (obj != 0) {
			ch_CancelActionQueue(obj);
			p = ch_CreateAction((int) *(char**) (s + 0x184), 0x36, 1);
			if (p != 0) {
				memcpy(p + 0xf0, str_bewegung_zu_boden_sinken, 0x19);
			}
		}
		*(pos14_7f4c00*) (eventState + 0x52) = *(pos14_7f4c00*) gm_GameTime;
		gm_AddTime((int*) (eventState + 0x52), 0, 0x1e, 0);
		((HE_ACTION_RECORD*) eventState)->action_state = ((HE_ACTION_RECORD*) eventState)->action_state + 1;
		if ((((HE_ACTION_RECORD*) eventState)->flags.u8 & 4) != 0) {
			goto tail;
		}
		return;
	case 3:
		c = s[2];
		if (c != 6 && c != 7) {
			gm_AddTime((int*) (eventState + 0x52), 0, 2, 0);
			((HE_ACTION_RECORD*) eventState)->action_state = 4;
			return;
		}
		for (i = 0; i < 0x45; i++) {
			*(int*) (buf + i * 4) = 0;
		}
		buf[0x08] = 8;
		buf[0x26] = 0xa0;
		*(pos14_7f4c00*) (buf + 0x18) = *(pos14_7f4c00*) gm_GameTime;
		gm_AddTime((int*) (buf + 0x18), 0, 0x1e, 0);
		s = *(char**) (s + 4);
		*(int*) (buf + 0x14) = -1;
		buf[0x30] = 1;
		*(int*) (buf + 0x0c) = (int) s;
		*(int*) (buf + 0x34) = (int) s;
		((HE_ACTION_RECORD*) eventState)->f_b4.s32 = cm_EnqueueStagedPacket((int) buf);
		gm_AddTime((int*) (eventState + 0x52), 0, 1, 0);
		((HE_ACTION_RECORD*) eventState)->action_state = 6;
		return;
	case 4:
		p = gm_SelectEntityHeir(s);
		if (p == 0) {
			((HE_ACTION_RECORD*) eventState)->action_state = 5;
			return;
		}
		gm_TransferEntityBuildings(s, p);
		c = s[2];
		if ((c == 6 || c == 7 || c == 5) && *(unsigned char*) (s + 0xd) > *(unsigned char*) (p + 0xd)) {
			cm_BeginPacketFieldDelta((int) p, *(int*) (p + 4));
			cm_AppendPacketFieldDelta(1, 1, 0xd, (int*) (s + 0xd));
			cm_RequestChangeAttribute();
		}
		cm_RequestKillSpieler(*(int*) (s + 4), gm_CanDeleteEntity(s));
		he_FreeAction(eventState);
		return;
	case 5:
		gm_TransferEntityBuildings(s, (char*) gm_CityEntity);
		cm_RequestKillSpieler(*(int*) (s + 4), gm_CanDeleteEntity(s));
		he_FreeAction(eventState);
		return;
	case 6:
		v = cm_GetCommandStatus(((HE_ACTION_RECORD*) eventState)->f_b4.s32);
		if (v == 0) {
			return;
		}
		if (v == 2) {
			*(pos14_7f4c00*) (eventState + 0x52) = *(pos14_7f4c00*) gm_GameTime;
			((HE_ACTION_RECORD*) eventState)->action_state = 4;
		}
		else {
			*(pos14_7f4c00*) (eventState + 0x52) = *(pos14_7f4c00*) gm_GameTime;
			((HE_ACTION_RECORD*) eventState)->f_b0 = *cm_GetCommandResult(((HE_ACTION_RECORD*) eventState)->f_b4.s32);
			gm_AddTime((int*) (eventState + 0x52), 2, 0, 0);
			((HE_ACTION_RECORD*) eventState)->action_state = 7;
		}
		return;
	case 7:
		if (*(unsigned char*) (s + 8) > 0) {
			goto tail;
		}
		if (cut_FindCutsceneById(((HE_ACTION_RECORD*) eventState)->f_b0) == 0) {
			((HE_ACTION_RECORD*) eventState)->f_b4.s32 = -1;
			((HE_ACTION_RECORD*) eventState)->f_b0 = -1;
			*(pos14_7f4c00*) (eventState + 0x52) = *(pos14_7f4c00*) gm_GameTime;
			((HE_ACTION_RECORD*) eventState)->action_state = 4;
			return;
		}
		*(pos14_7f4c00*) (eventState + 0x52) = *(pos14_7f4c00*) gm_GameTime;
		gm_AddTime((int*) (eventState + 0x52), 2, 0, 0);
		return;
	default:
		return;
	}
tail:
	he_FreeAction(eventState);
}
