#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
extern char str_Getier[];
extern char gm_ActiveTownIndex[];
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern double dbl_1_0_alt;
int gm_LookupEntityRecordById(int);
void ch_StartMovement(int, int, int, int, int, char*);
int gm_AddTime(unsigned int*, int, int, int);
int gm_CompareGameTime(int first_time, int second_time);
unsigned short gm_RandomMod(int);
int gm_StartFilteredEntitySearch(int, int, int);
int gm_QueryEntities(int, int, int, ...);
int gm_FindBuildingPrimarySlot(int);
int gm_FindBuildingOwner(int);
int gm_GetBuildingTechEffect(int, int, int);
float gm_CalcEntityFavor(unsigned int entityId, unsigned int targetId, unsigned int flags);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
int io_FormatTextBuffer(char*, int, int, int);
int he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, int);
#include "Develop/DieGildeAddOn/game/he_action.h"
void he_FreeAction(int);
char* strcat(char*, const char*);
unsigned int strlen(const char*);

/* ADDRESS: GOLDTL 0x005609c0 */
/* ADDRESS: GOLDDE 0x00558550 */
/* ADDRESS: GOLD 0x005587a0 */
/* ADDRESS: GOLDDETL 0x00546b90 */
void he_RunGetier(char* jobState)
{
	char text[256];
	char name[256];
	int i;
	int slot;
	double f;
	int rec;
	int ent;
	int tmp;
	int jump_target_object;
	int len;

	switch (((HE_ACTION_RECORD*) jobState)->action_state) {
	case 0:
		i = 0;
		if (((HE_ACTION_RECORD*) jobState)->f_ac.u8[0] != 0) {
			while (i < ((HE_ACTION_RECORD*) jobState)->f_ac.u8[0]) {
				ent = gm_LookupEntityRecordById(*(int*) (jobState + 0x8c + i * 4));
				if (ent != 0 && *(int*) (ent + 0x16c) != 0) {
					cm_SendCancelCharacterActions(*(int*) (jobState + 0x8c + i * 4));
					ch_StartMovement(
						*(int*) (jobState + 0x8c + i * 4),
						*(int*) (*(int*) (ent + 0x16c) + 1),
						((HE_ACTION_RECORD*) jobState)->f_b4.s32,
						0,
						0,
						(char*) &str_Getier
					);
				}
				i += 1;
			}
		}
		*(pos14_7f4c00*) (jobState + 0x52) = gm_GameTime;
		gm_AddTime((unsigned int*) (jobState + 0x52), 2, gm_RandomMod(0x1e), 0);
		((HE_ACTION_RECORD*) jobState)->action_state = ((HE_ACTION_RECORD*) jobState)->action_state + 1;
		return;
	case 1:
		break;
	case -2:
	case -1:
		i = 0;
		if (((HE_ACTION_RECORD*) jobState)->f_ac.u8[0] != 0) {
			while (i < ((HE_ACTION_RECORD*) jobState)->f_ac.u8[0]) {
				ent = gm_LookupEntityRecordById(*(int*) (jobState + 0x8c + i * 4));
				if (ent != 0) {
					((void (*)(int, int, int, int))
						 he_AssignActionSlot)(*(int*) ((unsigned short*) ent + 0xb6), 0, *(unsigned short*) ent, 0);
				}
				i += 1;
			}
		}
		he_FreeAction((int) jobState);
		return;
	default:
		return;
	}
	/* state 1: wait for the delay, then spawn the object */
	if (gm_CompareGameTime((int) (jobState + 0x52), (int) &gm_GameTime) >= 0) {
		return;
	}
	rec = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) jobState)->f_10);
	if (rec == 0) {
		((HE_ACTION_RECORD*) jobState)->action_state = -1;
		return;
	}
	jump_target_object = gm_QueryEntities(((BUILDING_RECORD*) rec)->object_list_head.s32, 1, 0, 0xdd);
	if (jump_target_object == 0) {
		jump_target_object = gm_FindBuildingPrimarySlot(rec);
	}
	ent = gm_QueryEntities(((BUILDING_RECORD*) rec)->object_list_head.s32, 2, 6, 0, 0x2a);
	if (ent != 0) {
		tmp = gm_FindBuildingOwner(rec);
		f = (double) gm_GetBuildingTechEffect(rec, 0xb, 1) * 0.01 + dbl_1_0_alt;
		len = ((gm_RandomMod(5) + 5) * f);
		cm_SendSellObjekt(
			*(int*) (ent + 2),
			-1,
			*(unsigned short*) (jobState + 0xae),
			len,
			*(unsigned char*) &gm_ActiveTownIndex,
			0
		);
		io_FormatTextBuffer(text, 0x1809, 0x1805, rec);
		io_FormatTextBuffer(name, 0x180a, len, *(unsigned short*) (jobState + 0xae) * 2 + 0x9a8);
		strcat(text, name);
		slot = ((HE_ACTION_RECORD*) jobState)->house * 0x21c;
		if ((*(unsigned char*) (slot + ((int) &gm_GameTime + 0xa2)) == 6 ||
			 *(unsigned char*) (slot + ((int) &gm_GameTime + 0xa2)) == 7) &&
			(tmp == 0 || (((ENTITY_SLOT*) tmp)->f_1b4.u8 & 1) == 0)) {
			if (jump_target_object != 0) {
				he_MessageBoxQuickjump(
					*(int*) (slot + ((int) &gm_GameTime + 0xa4)),
					-1,
					text,
					0,
					0x5ec,
					((BUILDING_RECORD*) rec)->entity_id.s32,
					-1,
					0,
					0
				);
				((HE_ACTION_RECORD*) jobState)->action_state = -1;
				return;
			}
			/* native reads *(int*) (jump_target_object + 2) with jump_target_object == 0 here (0x560c80) */
			he_MessageBoxQuickjump(
				*(int*) (slot + ((int) &gm_GameTime + 0xa4)),
				-1,
				text,
				0,
				0x5ec,
				((BUILDING_RECORD*) rec)->entity_id.s32,
				((OBJECT_INSTANCE*) jump_target_object)->entity_id.s32,
				0,
				0
			);
		}
	}
	((HE_ACTION_RECORD*) jobState)->action_state = -1;
}
