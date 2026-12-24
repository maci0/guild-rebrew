#include "Develop/DieGildeAddOn/game/building_prototype.h"
#include "Develop/DieGildeAddOn/game/building_record.h"

extern char* g_entity_type_table;
extern char* gm_CityEntity;
/* ADDRESS: GOLDTL 0x005cfb00 */
/* ADDRESS: GOLDDETL 0x005b1520 */
/* ADDRESS: GOLDDE 0x005c37a0 */
/* ADDRESS: GOLD 0x005c38f0 */
unsigned int ai_MatchesBuildingFilter(short* requester, int* filterSpec, unsigned char* gebaeude)
{
	BUILDING_PROTOTYPE* row;
	int lo;
	int hi;
	int other;
	int match;
	int accept;
	int inlist;
	int category_filter_low;
	int i;
	unsigned short ent_id;

	if (filterSpec == 0) {
		return 1;
	}
	if (gebaeude == 0) {
		return 0;
	}
	if (requester == 0) {
		return 0;
	}
	if (filterSpec[2] == 0 && filterSpec[3] == 0 && filterSpec[4] == 0) {
		return 1;
	}

	accept = 0;
	match = 0;
	inlist = 1;
	row = &((BUILDING_PROTOTYPE*) g_entity_type_table)[gebaeude[0]];
	category_filter_low = filterSpec[2];
	other = filterSpec[3];
	lo = 0;
	hi = 0;
	if (row->category > 0x1f) {
		hi = 1 << (row->category - 0x20);
	}
	else {
		lo = 1 << row->category;
	}
	if (other & 0x80000000) {
		if (gebaeude[0x5a] & 1) {
			return 0;
		}
		if (!((BUILDING_RECORD*) gebaeude)->scene_object.s32) {
			return 0;
		}
	}
	if ((category_filter_low & lo) || (hi & other)) {
		match = 1;
	}
	if (filterSpec[4] == 0) {
		accept = 1;
	}
	else {
		switch (filterSpec[4]) {
		case 0:
			accept = 1;
			break;
		case 1:
			accept = (*(unsigned short*) (gebaeude + 0x27) == 0xffff);
			break;
		case 2:
			accept = (*(unsigned short*) (gebaeude + 0x27) != 0xffff);
			break;
		case 3:
			accept =
				(*(unsigned short*) (gebaeude + 0x27) == *(unsigned short*) requester ||
				 *(unsigned short*) (gebaeude + 0x27) == 0xffff);
			break;
		case 4:
			accept = (*(unsigned short*) (gebaeude + 0x27) == *(unsigned short*) requester);
			break;
		case 5:
			accept = (*(unsigned short*) (gebaeude + 0x27) != *(unsigned short*) requester);
			break;
		case 6:
			accept =
				(*(unsigned short*) (gebaeude + 0x27) != *(unsigned short*) requester &&
				 *(unsigned short*) (gebaeude + 0x27) != 0xffff);
			break;
		case 7:
			accept =
				(*(unsigned short*) (gebaeude + 0x27) != *(unsigned short*) requester &&
				 *(unsigned short*) (gebaeude + 0x27) != *(unsigned short*) gm_CityEntity &&
				 *(unsigned short*) (gebaeude + 0x27) != 0xffff);
			break;
		default:
			break;
		}
	}
	if ((filterSpec[5] & 1) && (*(unsigned short*) (gebaeude + 0x27) != 0xffff)) {
		ent_id = *(unsigned short*) (gebaeude + 0x27);
		for (i = 0; i < 4; i++) {
			if (ent_id == *(unsigned short*) ((char*) filterSpec + 0x1c + i * 2)) {
				if (*(unsigned short*) ((char*) filterSpec + 0x1c + i * 2) != 0xffff) {
					inlist = 0;
					break;
				}
			}
		}
	}
	return (match && accept && inlist) ? 1 : 0;
}
