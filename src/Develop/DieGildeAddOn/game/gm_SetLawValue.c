#include "Develop/DieGildeAddOn/command/cm_set_law_body.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"

int gm_GetLawEntry(unsigned char k, GM_LAW_ENTRY* info);
int cm_RequestSetLaw(CM_SET_LAW_BODY* body);

/* ADDRESS: GOLDDETL 0x004e0920 */
/* ADDRESS: GOLDDE 0x004f2750 */
int gm_SetLawValue(unsigned short* entity, int lawId, int value)
{
	CM_SET_LAW_REQUEST request;
	GM_LAW_ENTRY info;
	int id;

	if (!gm_GetLawEntry(lawId, &info)) {
		return -1;
	}
	if (entity == 0) {
		id = -1;
	}
	else {
		if (*entity == 0xffff) {
			return -1;
		}
		id = *(int*) (entity + 2);
	}
	if (value < info.minimum) {
		value = info.minimum;
	}
	else if (value > info.maximum) {
		value = info.maximum;
	}
	request.body.entity_id = id;
	request.body.law_id = lawId;
	request.body.law_value = value;
	return cm_RequestSetLaw(&request.body);
}
