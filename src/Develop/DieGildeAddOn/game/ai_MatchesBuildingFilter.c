#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern short* gm_CityEntity;
#include "Develop/DieGildeAddOn/game/building_prototype.h"
/* ADDRESS: GOLDTL 0x005cfb00 */
/* ADDRESS: GOLDDETL 0x005b1520 */
/* ADDRESS: GOLDDE 0x005c37a0 */
unsigned int ai_MatchesBuildingFilter(short* requester, int* filterSpec, unsigned char* gebaeude)
{
	unsigned int category_bit_low;
	unsigned int category_bit_high;
	int match;
	int inlist;
	int i;
	int category_filter_high;
	int accept;
	unsigned char type;

	short other;
	short* q;
	BUILDING_PROTOTYPE* proto;

	category_bit_high = 0;
	if (!filterSpec) {
		return 1;
	}
	if (!gebaeude) {
		return 0;
	}
	if (!requester) {
		return 0;
	}
	if (!filterSpec[2] && !filterSpec[3] && !filterSpec[4]) {
		return 1;
	}
	accept = 0;
	category_bit_low = 0;
	inlist = 1;
	type = gebaeude[0];
	match = 0;
	category_bit_high = 0;
	proto = ((BUILDING_PROTOTYPE*) lpGebaeudePROT) + type;
	type = proto->category;
	if (type > 0x1f) {
		category_bit_high = 1u << (type - 0x20);
	}
	else {
		category_bit_low = 1u << type;
	}
	category_filter_high = filterSpec[3];
	if (category_filter_high & 0x80000000) {
		if (gebaeude[0x5a] & 1) {
			return 0;
		}
		if (!((BUILDING_RECORD*) gebaeude)->scene_object.s32) {
			return 0;
		}
	}
	if ((category_bit_low & filterSpec[2]) || (category_bit_high & category_filter_high)) {
		match = 1;
	}

	if (!filterSpec[4]) {
		accept = 1;
	}
	else {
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
			accept = (((BUILDING_RECORD*) gebaeude)->slot_index.s16 == *requester ||
					  ((BUILDING_RECORD*) gebaeude)->slot_index.u16 == 0xffff)
						 ? 1
						 : 0;
			break;
		case 4:
			accept = ((BUILDING_RECORD*) gebaeude)->slot_index.s16 == *requester;
			break;
		case 5:
			accept = ((BUILDING_RECORD*) gebaeude)->slot_index.s16 != *requester;
			break;
		case 6:
			other = (((BUILDING_RECORD*) gebaeude)->slot_index.s16);
			goto compare;
		case 7:
			other = (((BUILDING_RECORD*) gebaeude)->slot_index.s16);
			if (other == *requester) {
				goto zero;
			}
			requester = gm_CityEntity;
		compare:
			if (other != *requester && other != -1) {
				accept = 1;
				break;
			}
		zero:
			accept = 0;
			break;
		default:
			break;
		}
	}
	if ((filterSpec[0x14 / 4] & 1) && ((BUILDING_RECORD*) gebaeude)->slot_index.u16 != 0xffff) {
		other = ((BUILDING_RECORD*) gebaeude)->slot_index.s16;
		i = 0;
		q = (short*) (filterSpec + 7);
		for (; i < 4; ++i, q++) {
			if (other == *q && *q != -1) {
				inlist = 0;
				break;
			}
		}
	}
	return match && accept && inlist;
}
