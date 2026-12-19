#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/client_types.h"

unsigned short* gm_LookupEntityRecordById(int);
float gm_CalcSkillDuelScore(char* attacker, char* defender, int skill_index);
float gm_RandomFloat01(void);
void he_FreeAction(char*);
void d2_CreateActionPopupSlot(char*, int, int, char*, int);
void d2_CloseActionPopup(char*);
int he_PostEntityMessage(int, int, char*, unsigned char, int, char*);
void io_FormatTextBuffer(char*, int, ...);
int io_AppendText(char*, ...);
int d2_SetForm(int, int);
int d3snd_PlaySoundEffect(int, int, char*, int);
void cm_RequestCopyEntityData(int, int, int, int);
int gm_CompareGameTime(void*, void*);
void gm_AddTime(void*, int, int, int);

extern pos14_7f4c00 gm_GameTime;
/* ADDRESS: GOLD 0x00543530 */
void he_RunSkillDuelEvent(char* action_record)
{
	float duel_score;
	char message[0x100];
	ENTITY_SLOT* defender_entity;
	unsigned short* attacker_entity;
	int attacker_entity_id;
	ENTITY_SLOT* affected_entity;
	char* duel_action;

	duel_action = action_record;
	defender_entity = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) duel_action)->f_ac.s32);
	attacker_entity = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) duel_action)->f_b0);
	affected_entity = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) duel_action)->f_b4.s32);
	if (((HE_ACTION_RECORD*) duel_action)->action_state == -2 || defender_entity == 0 || attacker_entity == 0 ||
		affected_entity == 0) {
		he_FreeAction(duel_action);
		if (*(int*) (duel_action + 0x74) != 0) {
			d2_CloseActionPopup(duel_action);
		}
		return;
	}
	if (((HE_ACTION_RECORD*) duel_action)->action_state == -1 ||
		(affected_entity->entity_state.c != 6 && affected_entity->entity_state.c != 7)) {
		((HE_ACTION_RECORD*) duel_action)->action_state = 2;
	}
	switch (((HE_ACTION_RECORD*) duel_action)->action_state) {
	case 0:
		d2_CreateActionPopupSlot(duel_action, 0, 0, "Berufe\\Messagebox_Meisterpruefung", 0x5ec);
		if (*(int*) (duel_action + 0x74) == 0) {
			he_FreeAction(duel_action);
			return;
		}
		d2_SetForm(*(int*) (*(int*) (duel_action + 0x74) + 8), 0);
		io_AppendText((char*) 0x1763, *attacker_entity, defender_entity->entity_index.u16);
		*(pos14_7f4c00*) (duel_action + 0x44) = gm_GameTime;
		*(pos14_7f4c00*) (duel_action + 0x52) = gm_GameTime;
		gm_AddTime(duel_action + 0x52, 0x18, 0, 0);
		d3snd_PlaySoundEffect(-7, 0, "_NACHRICHTEN_HS_20", 0);
		(((HE_ACTION_RECORD*) duel_action)->action_state)++;
		return;
	case 1:
		if (gm_CompareGameTime(&gm_GameTime, action_record + 0x52) > 0) {
			d2_CloseActionPopup(duel_action);
			((HE_ACTION_RECORD*) duel_action)->action_state = 2;
			return;
		}
		if (he_ActivePromptActorId == *(int*) (*(int*) (duel_action + 0x74) + 8) &&
			d2_DialogButtonAction != -1) {
			if (d2_DialogButtonAction == 0) {
				io_FormatTextBuffer(
					message,
					0x1764,
					affected_entity->entity_index.u16,
					defender_entity->entity_index.u16
				);
				he_PostEntityMessage(
					*(int*) (attacker_entity + 2),
					*(int*) (attacker_entity + 2),
					message,
					0,
					0x5fa,
					0
				);
				cm_RequestCopyEntityData(
					defender_entity->entity_id.s32,
					affected_entity->entity_id.s32,
					-0x14,
					1
				);
			}
			else if (d2_DialogButtonAction == 1) {
				io_FormatTextBuffer(
					message,
					0x1765,
					affected_entity->entity_index.u16,
					defender_entity->entity_index.u16
				);
				he_PostEntityMessage(
					*(int*) (attacker_entity + 2),
					*(int*) (attacker_entity + 2),
					message,
					0,
					0x5fa,
					0
				);
				cm_RequestCopyEntityData(
					*(int*) (attacker_entity + 2),
					affected_entity->entity_id.s32,
					-0xf,
					1
				);
				cm_RequestCopyEntityData(
					affected_entity->entity_id.s32,
					*(int*) (attacker_entity + 2),
					-0xf,
					1
				);
			}
			d2_CloseActionPopup(duel_action);
			he_FreeAction(duel_action);
			return;
		}
		return;
	case 2:
		duel_score = gm_CalcSkillDuelScore((char*) attacker_entity, (char*) defender_entity, 4);
		if (1.0f <= gm_RandomFloat01() + duel_score) {
			io_FormatTextBuffer(
				message,
				0x1764,
				affected_entity->entity_index.u16,
				defender_entity->entity_index.u16
			);
			attacker_entity_id = *(int*) (attacker_entity + 2);
			he_PostEntityMessage(attacker_entity_id, attacker_entity_id, message, 0, 0x5fa, 0);
			cm_RequestCopyEntityData(
				defender_entity->entity_id.s32,
				affected_entity->entity_id.s32,
				-0x14,
				1
			);
		}
		else {
			io_FormatTextBuffer(
				message,
				0x1765,
				affected_entity->entity_index.u16,
				defender_entity->entity_index.u16
			);
			he_PostEntityMessage(
				*(int*) (attacker_entity + 2),
				*(int*) (attacker_entity + 2),
				message,
				0,
				0x5fa,
				0
			);
			cm_RequestCopyEntityData(
				*(int*) (attacker_entity + 2),
				affected_entity->entity_id.s32,
				-0xf,
				1
			);
			cm_RequestCopyEntityData(
				affected_entity->entity_id.s32,
				*(int*) (attacker_entity + 2),
				-0xf,
				1
			);
		}
		he_FreeAction(duel_action);
	}
}
#else
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/Units/d2.v1/d2_gui.h"
extern char str_NACHRICHTEN_HS_20[];
#include "Develop/client_types.h"

unsigned short* gm_LookupEntityRecordById(int);
float gm_RandomFloat01(void);
void he_FreeAction(char*);
int d2_CreateActionPopupSlot(char*, int, int, char*, int);
void he_PostEntityMessage(int, int, void*, int, int, void*);
void io_FormatTextBuffer(int, int, ...);
int io_AppendText(char*, ...);
int d2_SetForm(int, int);
int d3snd_PlaySoundEffect(int, int, char*, int);
void cm_RequestCopyEntityData(int, int, int, int);
int gm_CompareGameTime(void* first_time, void* second_time);
void gm_AddTime(void*, int, int, int);

extern pos14_7f4c00 gm_GameTime;
/* ADDRESS: GOLDTL 0x0054b450 */
/* ADDRESS: GOLDDETL 0x00531910 */
void he_RunSkillDuelEvent(char* action_record)
{
	float duel_score;
	char message[0x100];
	ENTITY_SLOT* defender_entity;
	unsigned short* attacker_entity;
	int attacker_entity_id;
	ENTITY_SLOT* affected_entity;
	char* duel_action;

	duel_action = action_record;
	defender_entity = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) duel_action)->f_ac.s32);
	attacker_entity = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) duel_action)->f_b0);
	affected_entity = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) duel_action)->f_b4.s32);
	if (((HE_ACTION_RECORD*) duel_action)->action_state == -2 || defender_entity == 0 || attacker_entity == 0 ||
		affected_entity == 0) {
		he_FreeAction(duel_action);
		if (*(int*) (duel_action + 0x74) != 0) {
			d2_CloseActionPopup(duel_action);
		}
		return;
	}
	if (((HE_ACTION_RECORD*) duel_action)->action_state == -1 ||
		(affected_entity->entity_state.c != 6 && affected_entity->entity_state.c != 7)) {
		((HE_ACTION_RECORD*) duel_action)->action_state = 2;
	}
	switch (((HE_ACTION_RECORD*) duel_action)->action_state) {
	case 0:
		d2_CreateActionPopupSlot(duel_action, 0, 0, (char*) ((int) &str_NACHRICHTEN_HS_20 + 0x14), 0x5ec);
		if (*(int*) (duel_action + 0x74) == 0) {
			he_FreeAction(duel_action);
			return;
		}
		d2_SetForm(*(int*) (*(int*) (duel_action + 0x74) + 8), 0);
		io_AppendText((char*) (0x1763), *attacker_entity, defender_entity->entity_index.u16);
		*(pos14_7f4c00*) (duel_action + 0x44) = gm_GameTime;
		*(pos14_7f4c00*) (duel_action + 0x52) = gm_GameTime;
		gm_AddTime(duel_action + 0x52, 0x18, 0, 0);
		d3snd_PlaySoundEffect(-7, 0, (char*) &str_NACHRICHTEN_HS_20, 0);
		(((HE_ACTION_RECORD*) duel_action)->action_state)++;
		return;
	case 1:
		if (gm_CompareGameTime((void*) &gm_GameTime, action_record + 0x52) > 0) {
			d2_CloseActionPopup(duel_action);
			((HE_ACTION_RECORD*) duel_action)->action_state = 2;
			return;
		}
		if (he_ActivePromptActorId == *(int*) (*(int*) (duel_action + 0x74) + 8) && *&d2_DialogButtonAction != -1) {
			if (*&d2_DialogButtonAction == 2) {
				io_FormatTextBuffer(
					(int) message,
					0x1764,
					affected_entity->entity_index.u16,
					defender_entity->entity_index.u16
				);
				he_PostEntityMessage(
					*(int*) (attacker_entity + 2),
					*(int*) (attacker_entity + 2),
					message,
					0,
					0x5fa,
					0
				);
				cm_RequestCopyEntityData(defender_entity->entity_id.s32, affected_entity->entity_id.s32, -0x14, 1);
			}
			else if (*&d2_DialogButtonAction == 1) {
				io_FormatTextBuffer(
					(int) message,
					0x1765,
					affected_entity->entity_index.u16,
					defender_entity->entity_index.u16
				);
				he_PostEntityMessage(
					*(int*) (attacker_entity + 2),
					*(int*) (attacker_entity + 2),
					message,
					0,
					0x5fa,
					0
				);
				cm_RequestCopyEntityData(*(int*) (attacker_entity + 2), affected_entity->entity_id.s32, -0xf, 1);
				cm_RequestCopyEntityData(affected_entity->entity_id.s32, *(int*) (attacker_entity + 2), -0xf, 1);
			}
			d2_CloseActionPopup(duel_action);
			he_FreeAction(duel_action);
			return;
		}
		return;
	case 2:
		duel_score = gm_CalcSkillDuelScore((char*) attacker_entity, (char*) defender_entity, 4);
		if (1.0f <= gm_RandomFloat01() + duel_score) {
			io_FormatTextBuffer(
				(int) message,
				0x1764,
				affected_entity->entity_index.u16,
				defender_entity->entity_index.u16
			);
			attacker_entity_id = *(int*) (attacker_entity + 2);
			he_PostEntityMessage(attacker_entity_id, attacker_entity_id, message, 0, 0x5fa, 0);
			cm_RequestCopyEntityData(defender_entity->entity_id.s32, affected_entity->entity_id.s32, -0x14, 1);
		}
		else {
			io_FormatTextBuffer(
				(int) message,
				0x1765,
				affected_entity->entity_index.u16,
				defender_entity->entity_index.u16
			);
			he_PostEntityMessage(*(int*) (attacker_entity + 2), *(int*) (attacker_entity + 2), message, 0, 0x5fa, 0);
			cm_RequestCopyEntityData(*(int*) (attacker_entity + 2), affected_entity->entity_id.s32, -0xf, 1);
			cm_RequestCopyEntityData(affected_entity->entity_id.s32, *(int*) (attacker_entity + 2), -0xf, 1);
		}
		he_FreeAction(duel_action);
	}
}
#endif
