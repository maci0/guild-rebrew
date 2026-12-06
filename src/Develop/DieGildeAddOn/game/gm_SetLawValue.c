


#pragma pack(push, 1)
typedef struct
{
	int id;
	unsigned char k;
	int v;
	char pad[3];
} Msg0c;
/* SIZE 0xc */
#pragma pack(pop)

#include "Develop/DieGildeAddOn/game/game_law_record.h"

int gm_GetLawEntry(unsigned char k, GM_LAW_ENTRY* info);
int cm_RequestSetLaw(Msg0c* m);

/* ADDRESS: GOLDDE 0x004e0920 */
int gm_SetLawValue(unsigned short* entity, unsigned char lawId, int value)
{
	Msg0c m;
	GM_LAW_ENTRY info;
	int id;

	if (!gm_GetLawEntry(lawId, &info)) {
		return -1;
	}
	if (entity == 0) {
		id = -1;
	} else {
		if (*entity == 0xffff) {
			return -1;
		}
		id = *(int*) (entity + 2);
	}
	if (value < info.minimum) {
		value = info.minimum;
	} else if (value > info.maximum) {
		value = info.maximum;
	}
	m.id = id;
	m.k = lawId;
	m.v = value;
	return cm_RequestSetLaw(&m);
}
