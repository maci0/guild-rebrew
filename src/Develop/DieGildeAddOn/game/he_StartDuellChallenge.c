#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include "Develop/client_types.h"
#pragma pack(push, 1)

/* SIZE 0xe */
#pragma pack(pop)

extern pos14_7f4c00 gm_GameTime;
extern char str_NACHRICHTEN_NEU_04[];
extern char str_NACHRICHTEN_HS_21[];

ENTITY_SLOT* gm_LookupEntityRecordById(int id);
void gm_AddTime(pos14_7f4c00* s, int hours_to_add, int minutes_to_add, int seconds_to_add);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, char*);
void gm_TryRecordCrime(int a, int b, int c, int d, int e);
void cm_RequestCopyEntityData(int targetId, int sourceId, int value, int mode);
void gm_GenerateShuffledIndices(int n, int* out);
void cm_RequestClearEvidenceLink(int key, int owner, int reserved_value);
int gm_IncrementMissionActionCount(char* entity_id, int kind);
void cm_RequestChangeBits(int entityId, int offset, int size, int setMask, int clearMask);
void cm_RequestModifyHealth(int entityId, int delta);
int cm_SendSetHE(int mode, char* e);

/* ADDRESS: GOLD 0x00546e90 */
/* ADDRESS: GOLDTL 0x0054ee10 */
/* ADDRESS: GOLDDETL 0x005352b0 */
/* ADDRESS: GOLDDE 0x00546c40 */
void he_StartDuellChallenge(char* t)
{
	int impactValue;
	int pick[16];
	int ids[32];
	char buf[0x100];
	ENTITY_SLOT* firstEntity;
	ENTITY_SLOT* secondEntity;
	int id;
	int n;
	int i;

	*(pos14_7f4c00*) (t + 0x52) = (*&gm_GameTime);
	((HE_ACTION_RECORD*) t)->action_state = 2;
	if ((t[0x78] & 2) == 0) {
		return;
	}
	firstEntity = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) t)->f_ac.s32);
	secondEntity = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) t)->f_b0);
	if (firstEntity == 0 || (firstEntity->f_1c8.s32 & 0x100) || secondEntity == 0 ||
		(secondEntity->f_1c8.s32 & 0x200)) {
		*(pos14_7f4c00*) (t + 0x52) = (*&gm_GameTime);
		gm_AddTime((pos14_7f4c00*) (t + 0x52), 0, 2, 0);
		((HE_ACTION_RECORD*) t)->pending_command_id = cm_SendSetHE(-1, t);
		return;
	}
	if (((HE_ACTION_RECORD*) t)->f_b4.s32 != 0) {
		gm_AddTime((pos14_7f4c00*) (t + 0x52), 0x18, 0, 0);
		((HE_ACTION_RECORD*) t)->f_58 = 0;
		if (secondEntity->entity_state.c == 6 || secondEntity->entity_state.c == 7) {
			io_FormatTextBuffer(buf, 0x1e18, firstEntity->entity_index.u16);
			he_PostEntityMessage(secondEntity->entity_id.s32, -1, buf, 0, 0x5fb, str_NACHRICHTEN_NEU_04);
		}
		impactValue = -4;
	}
	else {
		gm_AddTime((pos14_7f4c00*) (t + 0x52), 0x60, 0, 0);
		((HE_ACTION_RECORD*) t)->f_58 = 0;
		impactValue = -2;
		if (secondEntity->entity_state.c == 6 || secondEntity->entity_state.c == 7) {
			io_FormatTextBuffer(buf, 0x1d5b, firstEntity->entity_index.u16, firstEntity->entity_index.u16);
			he_PostEntityMessage(secondEntity->entity_id.s32, -1, buf, 0, 0x5fb, str_NACHRICHTEN_HS_21);
		}
		id = -1;
		if (firstEntity->current_building.p != 0) {
			id = *(int*) (firstEntity->current_building.p + 1);
		}
		else if (secondEntity->current_building.p != 0) {
			id = *(int*) (secondEntity->current_building.p + 1);
		}
		gm_TryRecordCrime(0x16, 1, firstEntity->entity_id.s32, secondEntity->entity_id.s32, id);
		cm_RequestCopyEntityData(firstEntity->entity_id.s32, secondEntity->entity_id.s32, 0x34, 1);
		n = gs_CollectEvidenceForTarget(secondEntity->entity_id.s32, ids, firstEntity->entity_index.u16);
		gm_GenerateShuffledIndices(n < 0x10 ? n : 0x10, pick);
		for (i = 0; i < 3; i++, n--) {
			if (n == 0) {
				break;
			}
			cm_RequestClearEvidenceLink(ids[pick[i]], firstEntity->entity_id.s32, 0);
		}
		if (firstEntity->entity_state.c == 6) {
			gm_IncrementMissionActionCount((char*) firstEntity, 0xb);
		}
	}
	cm_RequestChangeBits(firstEntity->entity_id.s32, 0x1c8, 4, 0x100, 0);
	cm_RequestChangeBits(secondEntity->entity_id.s32, 0x1c8, 4, 0x200, 0);
	cm_RequestModifyHealth(firstEntity->entity_id.s32, impactValue);
}
