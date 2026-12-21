/* SIZE 0x21c */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;

extern int he_Event0x85Enabled;
extern char gm_InWorldHud;
extern char* gm_MarketEntity;
extern char str_empty[];

char* gm_StartFilteredEntitySearch(int, int, int);
char* gm_AddObjekt(void);
char* gm_FindNextFilteredEntity(void);
unsigned short gm_RandomMod(int);
char* gm_FindBuildingPrimarySlot(char*);
char* gm_SetupEntityQuery(char*);
void d2_EnterBuildingObjekt(char* buildingRecord, int objektId, char* entryText);
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x00556370 */
/* ADDRESS: GOLDDE 0x00567d60 */
void he_RunEvent0x85(char* action)
{
	char* candidates[0x40];
	int candidate_count;
	char* entity;
	char* selected_building;

	candidate_count = 0;
	if (he_Event0x85Enabled == 0) {
		((HE_ACTION_RECORD*) action)->action_state = -1;
	}
	switch (((HE_ACTION_RECORD*) action)->action_state) {
	case 0:
		if (gm_InWorldHud != 0) {
			((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) action)->house].entity_type = 5;
			(((HE_ACTION_RECORD*) action)->action_state)++;
		}
		break;
	case 1:
		if (gm_GameTimeHour >= 0x16) {
			(((HE_ACTION_RECORD*) action)->action_state)++;
			break;
		}
		for (entity = gm_StartFilteredEntitySearch(1, 4, ((HE_ACTION_RECORD*) action)->house);
			 entity != 0 && candidate_count < 0x40;
			 entity = gm_FindNextFilteredEntity()) {
			candidates[candidate_count++] = entity;
		}
		candidates[candidate_count++] = gm_MarketEntity;
		if (candidate_count != 0) {
			selected_building = candidates[gm_RandomMod(candidate_count)];
			if (gm_RandomMod(4) != 0 && selected_building != gm_MarketEntity &&
				((entity = gm_FindBuildingPrimarySlot(selected_building)) != 0 ||
				 (entity = gm_SetupEntityQuery(selected_building)) != 0)) {
				d2_EnterBuildingObjekt(selected_building, *(int*) (entity + 2), str_empty);
			}
			else {
				d2_EnterBuildingObjekt(selected_building, -1, str_empty);
			}
		}
		*(pos14_7f4c00*) (action + 0x52) = gm_GameTime;
		((HE_ACTION_RECORD*) action)->f_56.s16 += gm_RandomMod(2);
		((HE_ACTION_RECORD*) action)->f_58 = gm_RandomMod(0x3c);
		break;
	case 2:
		((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[((HE_ACTION_RECORD*) action)->house].entity_type = 6;
	case -2:
	case -1:
		he_FreeAction(action);
		break;
	}
}
