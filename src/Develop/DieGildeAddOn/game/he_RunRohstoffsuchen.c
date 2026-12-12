#include "client_game_tables.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/building_prototype.h"


#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern float flt_0_01667;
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

extern int gm_GetSeason(int* p);
extern void gm_AddTime(void* clock, int a, int b, int c);
extern void he_FreeAction(char* record);
extern void* gm_LookupEntityRecordById(int id);
extern void* gm_StartFilteredEntitySearch(int a, int b, int c);
extern void* gm_QueryEntities(int list, int a, int b, int c, int d);
extern int gm_GetElapsedMinutes(void* p, int v);
extern int gm_GetBuildingTechEffect(void* p, int a, int b);
extern int he_CountActionActors(char* record);
extern int gm_FindBuildingOwner(void* p);
extern int gm_eval_SlotVoll(int a, int b, int c);
extern void cm_SendSellObjekt(int a, int b, int c, int d, char e, int f);
extern void io_FormatTextBuffer(char* buf, int id, ...);
extern void he_MessageBoxQuickjump(int a, int b, char* c, int d, int e,
	int f, int g, int h, char* i);
#include "Develop/DieGildeAddOn/game/he_action.h"
extern char gm_EntityIdField[];
extern int gm_SlotTableKindView[768];

#if defined(REBREW_GOLDDE) /* German twins GOLDDE 0x55f600: paired native operands (D18) */
#define ADDR_7F4C00 0x79cca0
#else
#define ADDR_7F4C00 0x7f4c00
#endif
/* ADDRESS: GOLDTL 0x005797a0 */
/* ADDRESS: GOLDDE 0x0055f600 */
void he_RunRohstoffsuchen(char* event)
{
	char text[1024];
	char name[152];
	char line[512];
	unsigned int* p8c;
	ENTITY_SLOT* entity;
	BUILDING_RECORD* search;
	char* row;
	OBJECT_INSTANCE* param;
	int count;
	int valid;
	int value;
	int handle;
	int mode;
	int i;
	int len;
	int amount;
	int result;
	float fvalue;
	float increment;
	float v23;

	handle = gm_GetSeason(&gm_GameTime);
	search = 0;
	row = 0;
	param = 0;
	mode = 0;
	valid = 0;
	count = 0;
	value = (gm_GameTimeHour & 0xffff);
	if ((*(float*) (handle * 4 + (int) gm_BuildingCloseHours) <= (float) value ||
		 (float) value < *(float*) (handle * 4 + (int) gm_BuildingOpenHours)) &&
		((HE_ACTION_RECORD*) event)->f_70 != -1 && ((HE_ACTION_RECORD*) event)->f_70 != -2) {
		gm_AddTime(event + 0x52, 0, 5, 0);
		return;
	}
	if (((HE_ACTION_RECORD*) event)->house == 0xffff || ((HE_ACTION_RECORD*) event)->owner == -1) {
		he_FreeAction(event);
		return;
	}
	p8c = (unsigned int*) (event + 0x8c);
	i = 4;
	for (;;) {
		entity = gm_LookupEntityRecordById(*p8c);
		if (entity != 0) {
			count++;
			valid++;
			if ((entity->active.c == 0x1b || entity->active.c == 0x1c) && (entity->f_1b4.u8 & 1) != 0) {
				valid--;
			}
		}
		p8c++;
		i--;
		if (i == 0) {
			break;
		}
	}
	if (count == 0) {
		*(unsigned int*) (event + 0x70) = 0xffffffff;
	}
	search = gm_StartFilteredEntitySearch(1, 1, *(unsigned int*) (event + 0x10));
	if (search != 0) {
		row = (char*) &((BUILDING_PROTOTYPE*) lpGebaeudePROT)[search->type.u8];
		param = gm_QueryEntities(search->f_5d.u32, 2, 6, 0, 0x2a);
		if (param == 0) {
			*(unsigned int*) (event + 0x70) = 0xffffffff;
		}
	}
	else {
		*(unsigned int*) (event + 0x70) = 0xffffffff;
	}
	if (((HE_ACTION_RECORD*) event)->f_70 == 0) {
		value = gm_GetElapsedMinutes(event + 0xb8, ADDR_7F4C00);
		if (((char) ((BUILDING_PROTOTYPE*) row)->category) == 0x1d) {
			fvalue = (float) gm_GetBuildingTechEffect(search, 0x12, 1) * 0.01f;
		}
		else {
			fvalue = (float) gm_GetBuildingTechEffect(search, 0x1e, 1) * 0.01f;
			if (handle == 3 && (search->f_5a.u8[1] & 0x20) == 0) {
				fvalue = fvalue - 0.5f;
			}
		}
		increment = (fvalue + 1.0f) * (float) value * flt_0_01667;
		if (valid >= 1) {
			v23 = *(float*) (event + 0xb0);
			for (i = valid; i != 0; i--) {
				v23 = v23 + increment;
			}
			*(float*) (event + 0xb0) = v23;
		}
		((HE_ACTION_RECORD*) event)->f_b4.s32 = ((HE_ACTION_RECORD*) event)->f_b4.s32 - value;
		((HE_ACTION_RECORD*) event)->f_b8 = gm_GameTime;
		((HE_ACTION_RECORD*) event)->f_bc = gm_GameTimeHour;
		((HE_ACTION_RECORD*) event)->f_c0 = gm_GameTimeSliceDword;
		((HE_ACTION_RECORD*) event)->f_c4.s16 = gm_GameTimeTailWord;
		((HE_ACTION_RECORD*) event)->f_52 = gm_GameTime;
		*(int*) (event + 0x56) = gm_GameTimeHour;
		*(int*) (event + 0x5a) = gm_GameTimeSliceDword;
		((HE_ACTION_RECORD*) event)->f_5e.s16 = gm_GameTimeTailWord;
		gm_AddTime(event + 0x52, 0, 5, 0);
		if (((HE_ACTION_RECORD*) event)->f_b4.s32 <= -1) {
			*(unsigned int*) (event + 0x70) = 0xffffffff;
		}
	}
	count = ((HE_ACTION_RECORD*) event)->f_70;
	if (count != -2 && count != -1) {
		return;
	}
	amount = *(float*) (event + 0xb0);
	if (amount <= 1) {
		amount = 1;
	}
	if (count == -1 && he_CountActionActors(event) <= 0) {
		amount = -1;
	}
	if (search != 0 && param != 0 && amount >= 1) {
		gm_FindBuildingOwner(search);
		result = gm_eval_SlotVoll((int) param, ((HE_ACTION_RECORD*) event)->f_ac.u16, amount);
		if (result != 0) {
			cm_SendSellObjekt(
				param->entity_id.s32,
				-1,
				((HE_ACTION_RECORD*) event)->f_ac.u16,
				result,
				gm_ActiveTownIndex,
				0
			);
			if (((char) ((BUILDING_PROTOTYPE*) row)->category) != 0x1f) {
				io_FormatTextBuffer(text, 0x412c, 0x4128, 0x228, (void*) search);
				strcpy(name, "_NACHRICHTEN_FRIEDHOF_01");
				len = ((HE_ACTION_RECORD*) event)->f_ac.u16 * 2 + 0x9a8;
				if (result != 1) {
					io_FormatTextBuffer(line, 0x412e, result, len);
				}
				else {
					io_FormatTextBuffer(line, 0x412d, len);
				}
			}
			else {
				io_FormatTextBuffer(text, 0x4222, 0x421e, 0x22c, (void*) search);
				strcpy(name, "_NACHRICHTEN_ZIGEUNER_03");
				len = ((HE_ACTION_RECORD*) event)->f_ac.u16 * 2 + 0x9a8;
				if (result != 1) {
					io_FormatTextBuffer(line, 0x4224, result, len);
				}
				else {
					io_FormatTextBuffer(line, 0x4223, len);
				}
			}
			strcat(text, line);
		}
		else {
			if (((char) ((BUILDING_PROTOTYPE*) row)->category) == 0x1f) {
				io_FormatTextBuffer(text, 0x4225, 0x421e, 0x22c, (void*) search);
				strcpy(name, "_NACHRICHTEN_ZIGEUNER_03");
			}
			else {
				io_FormatTextBuffer(text, 0x412f, 0x4128, 0x228, (void*) search);
				strcpy(name, "_NACHRICHTEN_FRIEDHOF_01");
			}
		}
		i = ((HE_ACTION_RECORD*) event)->house * 0x21c;
		if (((char*) gm_SlotTableKindView)[i + 2] == 6 || ((char*) gm_SlotTableKindView)[i + 2] == 7) {
			if (valid == 0 || (*(unsigned char*) ((char*) valid + 0x1b4) & 1) == 0) {
				he_MessageBoxQuickjump(
					*(int*) ((char*) gm_SlotTableKindView + i + 4),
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
	i = 4;
	for (;;) {
		entity = gm_LookupEntityRecordById(*p8c);
		if (entity != 0) {
			((void (*)(int a, int b, int c, int d)) he_AssignActionSlot)(0, 0, entity->entity_index.u16, 0);
		}
		p8c++;
		i--;
		if (i == 0) {
			break;
		}
	}
	he_FreeAction(event);
}
