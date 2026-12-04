#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char gm_ActiveTownIndex;

char* __cdecl gm_LookupEntityRecordById(int a1);
int __cdecl gm_GetSeasonTreasury(char* entity, char season);
void __cdecl cm_RequestMoveCredits(int a1, int a2, char a3, int a4);
void __cdecl he_FreeAction(void* u);
float __cdecl gm_ApplyEntityHealthDelta(unsigned short id, int delta);

/* Releases every played sound of the behaviour when its counter ran out. */
/* ADDRESS: GOLDTL 0x0057a180 */
/* ADDRESS: GOLDDE 0x0055ffe0 */
void __cdecl he_RunDeathPactCollection(char* action)
{
	char* entity;
	char* sound;
	int* p;
	int i;
	int found;
	int count;

	if (((HE_ACTION_RECORD*) action)->f_70 < -2) {
		return;
	}
	if (((HE_ACTION_RECORD*) action)->f_70 > 0) {
		return;
	}
	entity = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->owner);
	if (entity != 0) {
		count = gm_GetSeasonTreasury(entity, gm_ActiveTownIndex);
		if (count > ((HE_ACTION_RECORD*) action)->f_ac.s32) {
			cm_RequestMoveCredits(-1, ((ENTITY_SLOT*) entity)->entity_id.s32, gm_ActiveTownIndex, ((HE_ACTION_RECORD*) action)->f_ac.s32);
			he_FreeAction(action);
			return;
		}
		found = 0;
		p = (int*) (entity + 0x68);
		for (i = 0; i < 5; i++) {
			if (*p != -1) {
				sound = gm_LookupEntityRecordById(*p);
				if (sound != 0) {
					gm_ApplyEntityHealthDelta(((ENTITY_SLOT*) sound)->entity_index.u16, -1001);
					found = 1;
				}
			}
			p++;
		}
		if (found == 0) {
			gm_ApplyEntityHealthDelta(((ENTITY_SLOT*) entity)->entity_index.u16, -1001);
		}
		he_FreeAction(action);
	}
	he_FreeAction(action);
}
