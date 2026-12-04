#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/building_record.h"
extern short* gm_CityEntity;
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* ADDRESS: GOLDTL 0x005cfb00 */
/* ADDRESS: GOLDDE 0x005b1520 */
unsigned int __cdecl ai_MatchesBuildingFilter(short* requester, int* filterSpec, unsigned char* gebaeude)
{
	unsigned int hi;
	unsigned int lo;
	int i;
	unsigned char type;
	int match;
	int accept;
	int inlist;

	short other;
	short* q;

	hi = 0;
	if (!filterSpec)
		return 1;
	if (!gebaeude)
		return 0;
	if (!requester)
		return 0;
	if (!filterSpec[2] && !filterSpec[3] && !filterSpec[4])
		return 1;
	type = ((BUILDING_PROTOTYPE*)lpGebaeudePROT)[gebaeude[0]].category;
	lo = 0;
	if (type > 0x1f)
		hi = 1u << ((type - 0x20) & 0x1f);
	else
		lo = 1u << (type & 0x1f);
	if (filterSpec[3] < 0) {
		if (gebaeude[0x5a] & 1)
			return 0;
		if (!((BUILDING_RECORD*) gebaeude)->f_61.s32)
			return 0;
	}
	if ((filterSpec[2] & lo) || (filterSpec[3] & hi))
		match = 1;
	else
		match = 0;
	accept = 0;
	inlist = 1;

	if (filterSpec[4] == 0) {
		accept = 1;
	} else {
		switch (filterSpec[4]) {
		case 0:
			accept = 1;
			break;
		case 1:
			accept = ((BUILDING_RECORD*) gebaeude)->slot_index.u16 == 0xffff;
			break;
		case 2:
			accept = ((BUILDING_RECORD*) gebaeude)->slot_index.u16 != 0xffff;
			break;
		case 3:
			if ((((BUILDING_RECORD*) gebaeude)->slot_index.s16) == *requester || ((BUILDING_RECORD*) gebaeude)->slot_index.u16 == 0xffff) {
				accept = 1;
				break;
			}
			goto zero;
		case 4:
			other = ((BUILDING_RECORD*) gebaeude)->slot_index.s16;
			accept = other == *requester;
			break;
		case 5:
			accept = (((BUILDING_RECORD*) gebaeude)->slot_index.s16) != *requester;
			break;
		case 6:
			other = (((BUILDING_RECORD*) gebaeude)->slot_index.s16);
			goto compare;
		case 7:
			other = (((BUILDING_RECORD*) gebaeude)->slot_index.s16);
			if (other == *requester)
				goto zero;
			requester = gm_CityEntity;
		compare:
			if (other != *requester && other != -1) {
				accept = 1;
				break;
			}
		zero:
			accept = 0;
			break;
		}
	}
	if ((filterSpec[0x14 / 4] & 1) && ((BUILDING_RECORD*) gebaeude)->slot_index.u16 != 0xffff) {
		q = (short*) (filterSpec + 7);
		for (i = 0; i < 4; i++, q++) {
			if ((((BUILDING_RECORD*) gebaeude)->slot_index.s16) == *q && *q != -1) {
				inlist = 0;
				break;
			}
		}
	}
	if (match && accept && inlist)
		return 1;
	return 0;
}
