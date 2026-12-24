#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "client_game_tables.h"

#include <string.h>
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;
extern short gm_GameTimeTailWord;
extern char* lpGebaeudePROT;
typedef struct BuildingRow5797 {
	unsigned char kind;
	char fields[0x24c];
} BuildingRow5797;
extern unsigned char gm_ActiveTownIndex;
typedef struct { short w[7]; } Time5797;

extern int gm_GetSeason(int* p);
extern void gm_AddTime(void* clock, int a, int b, int c);
extern void he_FreeAction(char* record);
extern void* gm_LookupEntityRecordById(int id);
extern void* gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int filter_argument);
extern void* gm_QueryEntities(int list, int arg_count, int filter_kind, int filter_word_2, int filter_word_3);
extern int gm_GetElapsedMinutes(void* p, int v);
extern int gm_GetBuildingTechEffect(void* p, int a, int b);
extern int he_CountActionActors(char* record);
extern int gm_FindBuildingOwner(void* p);
extern int gm_eval_SlotVoll(int a, int b, int c);
extern void cm_SendSellObjekt(int targetId, int buildingId, int itemId, int amount, char marketId, int flags);
extern void io_FormatTextBuffer(char* buf, int id, ...);
extern void he_MessageBoxQuickjump(int a, int b, char* c, int d, int e, int f, int g, int h, char* i);
#include "Develop/DieGildeAddOn/game/he_action.h"
extern char gm_EntityIdField[];
extern int gm_SlotTableKindView[768];

#if defined(REBREW_GOLDDETL) /* German twins GOLDDETL 0x55f600: paired native operands (D18) */
#define ADDR_7F4C00 ((int) &gm_GameTime)
#else
#define ADDR_7F4C00 ((int) &gm_GameTime)
#endif
/* ADDRESS: GOLDTL 0x005797a0 */
/* ADDRESS: GOLDDETL 0x0055f600 */
/* ADDRESS: GOLDDE 0x00571000 */
/* ADDRESS: GOLD 0x00571300 */
void he_RunRohstoffsuchen(char* event)
{
	int has_yield_contributors;
	int no_matching_inventory_item;
	char text[1024];
	char name[152];
	char line[512];
	unsigned int* p8c;
	ENTITY_SLOT* entity;
	OBJECT_INSTANCE* param;
	BUILDING_RECORD* search;
	int yield_contributor_count;
	int count;
	char* row;
	int minutes;
	int handle;
	int mode;
	int i;
	float fvalue;
	float increment;
	float accumulated_search_yield;
	handle = gm_GetSeason(&gm_GameTime);
	search = 0;
	param = 0;
	fvalue = (float) (0xffff & gm_GameTimeHour);
	yield_contributor_count = 0;
	row = 0;
	if ((gm_BuildingCloseHours[handle] <= fvalue || fvalue < gm_BuildingOpenHours[handle]) &&
		((HE_ACTION_RECORD*) event)->action_state != -1 && ((HE_ACTION_RECORD*) event)->action_state != -2) {
		gm_AddTime(event + 0x52, 0, 5, 0);
		return;
	}
	if (((HE_ACTION_RECORD*) event)->house == 0xffff || ((HE_ACTION_RECORD*) event)->owner == -1) {
		he_FreeAction(event);
		return;
	}
	else {
		count = 0;
		p8c = (unsigned int*) (event + 0x8c);
		mode = 4;
		do {
			entity = gm_LookupEntityRecordById(*p8c);
			if (entity != 0) {
				count++;
				++yield_contributor_count;
				if ((entity->role_id.c == 0x1b || entity->role_id.c == 0x1c) && (entity->f_1b4.u8 & 1) != 0) {
					yield_contributor_count--;
				}
			}
			p8c++;
		} while (--mode);
		if (count == 0) {
			*(unsigned int*) (event + 0x70) = 0xffffffff;
		}
		search = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (event + 0x10));
		if (search != 0) {
			row = (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[search->type.u8];
			param = gm_QueryEntities(search->object_list_head.u32, 2, 6, 0, 0x2a);
			no_matching_inventory_item = (param == 0);
			if (no_matching_inventory_item) {
				*(unsigned int*) (event + 0x70) = 0xffffffff;
			}
		}
		else {
			*(unsigned int*) (event + 0x70) = 0xffffffff;
		}
		if (((HE_ACTION_RECORD*) event)->action_state == 0) {
			int elapsed;
			p8c = (unsigned int*) (event + 0xb8);
			elapsed = gm_GetElapsedMinutes((char*) p8c, (int) &gm_GameTime);
			if (((char) ((BUILDING_PROTOTYPE*) row)->category) == 0x1d) {
				fvalue = (float) gm_GetBuildingTechEffect(search, 0x12, 1) * 0.01f;
			}
			else {
				fvalue = (float) gm_GetBuildingTechEffect(search, 0x1e, 1) * 0.01f;
				if (handle == 3 && (0x20 & search->state_flags.u8[1]) == 0) {
					fvalue = fvalue - 0.5f;
				}
			}
			increment = (float) elapsed * (fvalue + 1.0f) * 0.01667f;
			has_yield_contributors = (yield_contributor_count > 0);
			if (has_yield_contributors) {
				accumulated_search_yield = *(float*) (event + 0xb0);
				do {
					accumulated_search_yield = accumulated_search_yield + increment;
				} while (--yield_contributor_count);
				*(float*) (event + 0xb0) = accumulated_search_yield;
			}
			((HE_ACTION_RECORD*) event)->f_b4.s32 = ((HE_ACTION_RECORD*) event)->f_b4.s32 - elapsed;
			p8c[0] = gm_GameTime;
			p8c[1] = gm_GameTimeHour;
			p8c[2] = gm_GameTimeSliceDword;
			*(short*) (p8c + 3) = gm_GameTimeTailWord;
			*(Time5797*) (event + 0x52) = *(Time5797*) &gm_GameTime;
			gm_AddTime(event + 0x52, 0, 5, 0);
			if (((HE_ACTION_RECORD*) event)->f_b4.s32 < 0) {
				*(unsigned int*) (event + 0x70) = 0xffffffff;
			}
		}
		count = ((HE_ACTION_RECORD*) event)->action_state;
		if (count != -2 && count != -1) {
			return;
		}
		if ((int) *(float*) (event + 0xb0) > 1) {
			minutes = (int) *(float*) (event + 0xb0);
		}
		else {
			minutes = 1;
		}
		if (count == -1) {
			if (he_CountActionActors(event) <= 0) {
				minutes = count;
			}
		}
		if (search != 0 && param != 0 && minutes > 0) {
			yield_contributor_count = gm_FindBuildingOwner(search);
			minutes = gm_eval_SlotVoll((int) param, ((HE_ACTION_RECORD*) event)->f_ac.u16, minutes);
			if (minutes != 0) {
				cm_SendSellObjekt(
					param->entity_id.s32,
					-1,
					((HE_ACTION_RECORD*) event)->f_ac.u16,
					minutes,
					gm_ActiveTownIndex,
					0
				);
				if (((char) ((BUILDING_PROTOTYPE*) row)->category) == 0x1f) {
					io_FormatTextBuffer(text, 0x4222, 0x421e, 0x22c, (void*) search);
					strcpy(name, "_NACHRICHTEN_ZIGEUNER_03");
					if (minutes == 1) {
						io_FormatTextBuffer(line, 0x4223, ((HE_ACTION_RECORD*) event)->f_ac.u16 * 2 + 0x9a8);
					}
					else {
						io_FormatTextBuffer(
							line,
							0x4224,
							minutes,
							((HE_ACTION_RECORD*) event)->f_ac.u16 * 2 + 0x9a8
						);
					}
				}
				else {
					io_FormatTextBuffer(text, 0x412c, 0x4128, 0x228, (void*) search);
					strcpy(name, "_NACHRICHTEN_FRIEDHOF_01");
					if (minutes == 1) {
						io_FormatTextBuffer(line, 0x412d, ((HE_ACTION_RECORD*) event)->f_ac.u16 * 2 + 0x9a8);
					}
					else {
						io_FormatTextBuffer(
							line,
							0x412e,
							minutes,
							((HE_ACTION_RECORD*) event)->f_ac.u16 * 2 + 0x9a8
						);
					}
				}
				strcat(text, line);
			i = ((HE_ACTION_RECORD*) event)->house * 0x21c;
			row = (char*) gm_SlotTableKindView + i;
				if ((*row == 6 || *row == 7) && (yield_contributor_count == 0 || (*(unsigned char*) (yield_contributor_count + 0x1b4) & 1) == 0)) {
				he_MessageBoxQuickjump(
					*(int*) ((char*) gm_EntityIdField + i),
					-1,
					text,
					0,
					0x5ec,
					search->entity_id.s32,
					-1,
					0,
					name
				);
			}
		}
			else {
				if (*(char*) row == 0x1f) {
					io_FormatTextBuffer(text, 0x4225, 0x421e, 0x22c, (void*) search);
					strcpy(name, "_NACHRICHTEN_ZIGEUNER_03");
				}
				else {
					io_FormatTextBuffer((unsigned int) text, 0x412f, 0x4128, 0x228, (void*) search);
					strcpy(name, "_NACHRICHTEN_FRIEDHOF_01");
				}
				i = ((HE_ACTION_RECORD*) event)->house * 0x21c;
				row = (char*) gm_SlotTableKindView + i;
				if ((*row == 6 || *row == 7) && (yield_contributor_count == 0 || (*(unsigned char*) (yield_contributor_count + 0x1b4) & 1) == 0)) {
					he_MessageBoxQuickjump(
					*(int*) ((char*) gm_EntityIdField + i),
					-1,
					text,
					0,
					0x5ec,
					search->entity_id.s32,
					-1,
					0,
					name
					);
				}
			}
		}
		p8c = (unsigned int*) (event + 0x8c);
		for (i = 0; i < 4; i++, p8c++) {
				entity = gm_LookupEntityRecordById(*p8c);
				if (entity != 0) {
				he_AssignActionSlot(0, 0, entity->entity_index.u16, 0);
				}
		}
		he_FreeAction(event);
	}
}
