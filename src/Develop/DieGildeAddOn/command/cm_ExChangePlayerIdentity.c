#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"


int gm_LookupEntityRecordById(int h);
int gv_FindEntityGraveyardSlot(int h, char** obj, int** val);
unsigned char gm_GetEntitySlotIndex(int a, int* b);
void gv_RequestAddCandidateToOfficePool(int h, char* obj, int v, int flag);

/* ADDRESS: GOLDDE 0x004b5190 */
int cm_ExChangePlayerIdentity(char* cmd, char* result)
{
	int idx;
	int h;

	idx = gm_TransferDynastyEstate(*(int*) (cmd + 0x10), *(int*) (cmd + 0x14));
	if (result != 0) {
		result[0] = 1;
		if (idx >= 0) {
			char* obj;
			int* val;

			h = gm_LookupEntityRecordById(*(int*) (cmd + 0x14));
			if (gv_FindEntityGraveyardSlot(h, &obj, &val) != 0) {
				gv_RequestAddCandidateToOfficePool(h, obj, *val, gm_GetEntitySlotIndex(*(int*) (obj + 0x65), val));
			}
			result[1] = 1;
			*(ENTITY_RECORD_VIEW**) (result + 6) = ((ENTITY_RECORD_VIEW *)gm_EntitySlotTable) + idx;
		} else {
			result[1] = 0;
			*(int*) (result + 6) = 0;
		}
	}
	return 0;
}
