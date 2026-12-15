#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"

#include <string.h>
extern char str_Taschendieb[12];
extern char str_NACHRICHTEN_HS_19[19];
extern char str_empty[];

extern int gm_GameTime;

typedef struct BuildingRow552 {
	unsigned char kind;
	char fields[0x24c];
} BuildingRow552;

int gm_GetElapsedMinutes(void*, void*);
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int gm_StartFilteredEntitySearch(int, int, int);
int gm_FindNextFilteredEntity(void);
int gm_AddTime(void*, int, int, int);
int gm_SetupEntityQuery(int);
int gm_RandomMod(unsigned short);
int ch_StartMovement(int, int, int, int, int, char*);
#include "Develop/DieGildeAddOn/game/he_action.h"
int gm_ConvertUnitsToAmount(int, unsigned char);
int gm_GetBuildingTechEffect(int, int, int);
int cm_RequestTransferCurrencyNoKill(int, int, unsigned char, int);
int gm_GetEntityTableEntry(int);
int gm_FindBuildingOwner(int);
int io_FormatTextBuffer(char*, ...);
int he_PostEntityMessage(int, int, char*, int, int, char*);
int gm_AccumulateTyped2(int);
int cm_SendCancelCharacterActions(int);
int he_FreeAction(int);

#define ADDR_7F4C00 ((int) &gm_GameTime)
#define ADDR_7F4CA0 ((int) gm_EntitySlotTable)
#define ADDR_7F4CA2 ((int) (gm_EntitySlotTable + 2))
#define ADDR_7F4CA4 ((int) (gm_EntitySlotTable + 4))
#define ADDR_7F4CA8 ((int) (gm_EntitySlotTable + 8))
#define ADDR_7F4E05 ((int) (gm_EntitySlotTable + 0x165))
/* ADDRESS: GOLDTL 0x00552a60 */
/* ADDRESS: GOLDDE 0x00538e10 */
void he_RunTaschendieb(int event)
{
	volatile int _t_9;
	int acting_entity;
	int elapsed_minutes_or_credit_amount;
	short slot_offset_or_attempts_or_tech_bonus;
	unsigned char* target_building_or_prototype;
	int building_type_or_search_result;
	int skill_gap_or_type_or_query;
	char message_buffer[1024];
	int building_types_or_candidates[5];
	ENTITY_SLOT* thief_entity_or_converted_amount;
	int victim_entity_or_total_yield;
	int* target_id_cursor;
	int thief_index_or_remaining_count;
	int building_or_skill_or_search_budget;
	int source_entity;
	int* action_time_fields;
	int i;

	elapsed_minutes_or_credit_amount = gm_GetElapsedMinutes((char*) event + 0xc4, (char*) ADDR_7F4C00);
	victim_entity_or_total_yield = 0;
	thief_index_or_remaining_count = 0;
	thief_entity_or_converted_amount = 0;
	acting_entity = (int) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) event)->f_d4);
	building_or_skill_or_search_budget = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) event)->f_10);
	source_entity = acting_entity;
	if (building_or_skill_or_search_budget != 0 &&
		*(unsigned short*) (building_or_skill_or_search_budget + 0x27) != 0xffff) {
		acting_entity = *(unsigned short*) (building_or_skill_or_search_budget + 0x27) * 0x21c + ADDR_7F4CA0;
		source_entity = acting_entity;
	}
	if (((HE_ACTION_RECORD*) event)->action_state != -2 && acting_entity != 0) {
		thief_entity_or_converted_amount = 0;
		while (thief_entity_or_converted_amount == 0) {
			if (6 <= ((HE_ACTION_RECORD*) event)->f_d0.u8[2]) {
				if (thief_entity_or_converted_amount == 0) {
					((HE_ACTION_RECORD*) event)->f_d0.c[2] = 0;
					return;
				}
				break;
			}
			thief_entity_or_converted_amount =
				gm_LookupEntityRecordById(*(int*) (event + 0x8c + ((HE_ACTION_RECORD*) event)->f_d0.u8[2] * 4));
			thief_index_or_remaining_count = ((HE_ACTION_RECORD*) event)->f_d0.u8[2];
			((HE_ACTION_RECORD*) event)->f_d0.u8[2] = ((HE_ACTION_RECORD*) event)->f_d0.u8[2] + 1;
		}
		((HE_ACTION_RECORD*) event)->action_state = 0x1e0 < elapsed_minutes_or_credit_amount;
		action_time_fields = (int*) (event + 0x52);
		*action_time_fields = *(int*) ADDR_7F4C00;
		action_time_fields[1] = *(int*) &gm_GameTimeHour;
		action_time_fields[2] = gm_GameTimeSliceDword;
		*(unsigned short*) (action_time_fields + 3) = gm_GameTimeTailWord;
		gm_AddTime((void*) (event + 0x52), 0, 6, 0);
		((HE_ACTION_RECORD*) event)->f_d0.u8[2] = (((HE_ACTION_RECORD*) event)->f_d0.u8[2] % 6);
	}
	else {
		((HE_ACTION_RECORD*) event)->action_state = 1;
	}
	switch (((HE_ACTION_RECORD*) event)->action_state) {
	case 0:
		if (thief_entity_or_converted_amount != 0 &&
			*(int*) (*(int*) ((char*) thief_entity_or_converted_amount + 0x184) + 0x128) == 0) {
			{
				int targetId = *(int*) (event + 0xac + thief_index_or_remaining_count * 4);
				target_building_or_prototype = (unsigned char*) gm_StartFilteredEntitySearch(1, 1, targetId);
			}
			i = 0;
			building_types_or_candidates[0] = 10;
			building_types_or_candidates[1] = 5;
			building_types_or_candidates[2] = 7;
			building_types_or_candidates[3] = 0x16;
			building_types_or_candidates[4] = 0xf;
			building_type_or_search_result = building_types_or_candidates[gm_RandomMod(5) & 0xffff];
			if (target_building_or_prototype != 0) {
				building_or_skill_or_search_budget =
					(thief_entity_or_converted_amount->slot_name.u8[2] * 0.023809524f + 1.0f);
				building_type_or_search_result =
					(gm_RandomMod(((building_or_skill_or_search_budget + 1) * building_or_skill_or_search_budget)) &
					 0xffff) +
					building_or_skill_or_search_budget * 2;
				building_type_or_search_result *= 2;
				elapsed_minutes_or_credit_amount =
					gm_ConvertUnitsToAmount(building_type_or_search_result, gm_ActiveTownIndex);
				if (*(char*) (event + 0xd8) != 0) {
					victim_entity_or_total_yield = 0;
					building_or_skill_or_search_budget = 0x20;
					do {
						slot_offset_or_attempts_or_tech_bonus = gm_RandomMod(0x300) & 0xffff;
						slot_offset_or_attempts_or_tech_bonus *= 0x21c;
						building_or_skill_or_search_budget -= 1;
						if (*(unsigned short*) (slot_offset_or_attempts_or_tech_bonus + ADDR_7F4CA0) != 0xffff &&
							*(unsigned char*) (slot_offset_or_attempts_or_tech_bonus + ADDR_7F4CA8) > 0 &&
							*(unsigned char*) (slot_offset_or_attempts_or_tech_bonus + ADDR_7F4CA2) < 10 &&
							*(char*) (slot_offset_or_attempts_or_tech_bonus + ADDR_7F4E05) != 2 &&
							*(char*) (slot_offset_or_attempts_or_tech_bonus + ADDR_7F4E05) != 1 &&
							*(int*) (slot_offset_or_attempts_or_tech_bonus + ADDR_7F4CA4) !=
								*(int*) (source_entity + 4) &&
							(victim_entity_or_total_yield = slot_offset_or_attempts_or_tech_bonus + ADDR_7F4CA0,
							 gm_AccumulateTyped2(victim_entity_or_total_yield) < elapsed_minutes_or_credit_amount)) {
							victim_entity_or_total_yield = 0;
						}
						else if (victim_entity_or_total_yield != 0) {
							break;
						}
					} while (building_or_skill_or_search_budget);
					*(char*) (event + 0xd8) = *(char*) (event + 0xd8) - 1;
					if (victim_entity_or_total_yield != 0) {
						_t_9 = *(unsigned char*) (victim_entity_or_total_yield + 0x82) -
							   thief_entity_or_converted_amount->slot_name.u8[2];
						skill_gap_or_type_or_query = _t_9;
						if (skill_gap_or_type_or_query > (gm_RandomMod(0x7e) & 0xffff)) {
							if (*(char*) (victim_entity_or_total_yield + 2) == 6 ||
								*(char*) (victim_entity_or_total_yield + 2) == 7) {
								io_FormatTextBuffer(message_buffer, 0x19f3);
								he_PostEntityMessage(
									*(int*) (victim_entity_or_total_yield + 4),
									*(int*) (victim_entity_or_total_yield + 4),
									message_buffer,
									0,
									0x5f0,
									0
								);
							}
						}
						else {
							cm_RequestTransferCurrencyNoKill(
								-1,
								*(int*) (victim_entity_or_total_yield + 4),
								gm_ActiveTownIndex,
								elapsed_minutes_or_credit_amount
							);
							if (*(char*) (victim_entity_or_total_yield + 2) == 6 ||
								*(char*) (victim_entity_or_total_yield + 2) == 7) {
								io_FormatTextBuffer(message_buffer, 0x19f2, elapsed_minutes_or_credit_amount);
								he_PostEntityMessage(
									*(int*) (victim_entity_or_total_yield + 4),
									*(int*) (victim_entity_or_total_yield + 4),
									message_buffer,
									0,
									0x5f0,
									str_NACHRICHTEN_HS_19
								);
							}
						}
					}
				}
				skill_gap_or_type_or_query = *target_building_or_prototype;
				target_building_or_prototype =
					(unsigned char*) lpGebaeudePROT + skill_gap_or_type_or_query + skill_gap_or_type_or_query * 588;
				do {
					building_type_or_search_result = building_types_or_candidates[gm_RandomMod(5) & 0xffff];
				} while (*target_building_or_prototype == building_type_or_search_result);
			}
			building_type_or_search_result = gm_StartFilteredEntitySearch(1, 5, building_type_or_search_result);
			if (building_type_or_search_result == 0) {
				building_type_or_search_result = gm_StartFilteredEntitySearch(1, 5, 10);
			}
			else {
				do {
					if (4 <= i) {
						break;
					}
					building_types_or_candidates[i] = building_type_or_search_result;
					i += 1;
					building_type_or_search_result = gm_FindNextFilteredEntity();
				} while (building_type_or_search_result != 0);
				building_type_or_search_result = building_types_or_candidates[gm_RandomMod(i) & 0xffff];
			}
			((int (*)(int, int, int, int)) he_AssignActionSlot)(
				building_type_or_search_result,
				0,
				thief_entity_or_converted_amount->entity_index.u16,
				event
			);
			cm_SendCancelCharacterActions(thief_entity_or_converted_amount->entity_id.s32);
			ch_StartMovement(
				thief_entity_or_converted_amount->entity_id.s32,
				*(int*) ((char*) building_type_or_search_result + 1),
				-1,
				0,
				1,
				str_Taschendieb
			);
			*(int*) (event + 0xac + thief_index_or_remaining_count * 4) =
				*(int*) ((char*) building_type_or_search_result + 1);
		}
		break;
	case 1:
		building_type_or_search_result = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) event)->f_10);
		thief_entity_or_converted_amount = 0;
		victim_entity_or_total_yield = 0;
		if (building_type_or_search_result != 0 && acting_entity != 0) {
			skill_gap_or_type_or_query = gm_SetupEntityQuery(building_type_or_search_result);
			target_id_cursor = (int*) (event + 0x8c);
			thief_index_or_remaining_count = 6;
			do {
				thief_entity_or_converted_amount = gm_LookupEntityRecordById(*target_id_cursor);
				if (thief_entity_or_converted_amount != 0) {
					building_or_skill_or_search_budget =
						(thief_entity_or_converted_amount->slot_name.u8[2] * 0.023809524f + 1.0f);
					slot_offset_or_attempts_or_tech_bonus = (gm_RandomMod(4) & 0xffff) + 3;
					for (i = 0; i < slot_offset_or_attempts_or_tech_bonus; i++) {
						victim_entity_or_total_yield =
							victim_entity_or_total_yield +
							((gm_RandomMod(
								  ((building_or_skill_or_search_budget + 1) * building_or_skill_or_search_budget)
							  ) &
							  0xffff) +
							 building_or_skill_or_search_budget * 2) *
								2;
					}
					cm_SendCancelCharacterActions(thief_entity_or_converted_amount->entity_id.s32);
					ch_StartMovement(
						thief_entity_or_converted_amount->entity_id.s32,
						*(int*) ((char*) building_type_or_search_result + 1),
						*(int*) ((char*) skill_gap_or_type_or_query + 2),
						0,
						0,
						str_Taschendieb
					);
					((int (*)(int, int, int, int))
						 he_AssignActionSlot)(0, 0, thief_entity_or_converted_amount->entity_index.u16, 0);
				}
				target_id_cursor += 1;
				thief_index_or_remaining_count -= 1;
			} while (thief_index_or_remaining_count);
			thief_entity_or_converted_amount =
				(ENTITY_SLOT*) gm_ConvertUnitsToAmount(victim_entity_or_total_yield, gm_ActiveTownIndex);
			slot_offset_or_attempts_or_tech_bonus = gm_GetBuildingTechEffect(building_type_or_search_result, 1, 1);
			elapsed_minutes_or_credit_amount =
				(((float) slot_offset_or_attempts_or_tech_bonus * 0.01f + 1.0f) *
				 (int) thief_entity_or_converted_amount);
			cm_RequestTransferCurrencyNoKill(
				*(int*) (source_entity + 4),
				-1,
				gm_ActiveTownIndex,
				elapsed_minutes_or_credit_amount
			);
			*(int*) (building_type_or_search_result + 0x4d) =
				*(int*) (building_type_or_search_result + 0x4d) + elapsed_minutes_or_credit_amount;
			if (*(char*) (source_entity + 2) == 6) {
				building_or_skill_or_search_budget = gm_GetEntityTableEntry(source_entity);
				if (building_or_skill_or_search_budget != 0) {
					*(int*) (building_or_skill_or_search_budget + 0x18) =
						*(int*) (building_or_skill_or_search_budget + 0x18) + elapsed_minutes_or_credit_amount;
				}
				building_type_or_search_result = gm_FindBuildingOwner(building_type_or_search_result);
				if (building_type_or_search_result == 0 ||
					(*(unsigned char*) (building_type_or_search_result + 0x1b4) & 1) == 0) {
					io_FormatTextBuffer(message_buffer, 0x19f4, elapsed_minutes_or_credit_amount);
					he_PostEntityMessage(
						*(int*) (source_entity + 4),
						*(int*) (source_entity + 4),
						message_buffer,
						0,
						0x5f0,
						str_empty
					);
				}
			}
		}
		he_FreeAction(event);
		return;
	}
}
