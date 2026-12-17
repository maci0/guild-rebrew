/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
int gm_CheckEntityAgeLimit(unsigned short id);
ENTITY_SLOT* gm_LookupEntityRecordById(int a1);

/* ADDRESS: GOLDTL 0x00509480 */
int gm_IsEligibleHeir(char* a, char* b)
{
	ENTITY_SLOT* other;
	int* refs;
	int* p;
	int age_diff;
	int i;
	int first;

	age_diff = (unsigned char) b[0x58] - (unsigned char) a[0x58];
	if (b[8] == 0) {
		return 0;
	}
	i = 0;
	refs = (int*) (a + 0x5c);
	for (p = refs; i < 8; i++, p++) {
		if (*p == *(int*) (b + 4)) {
			break;
		}
	}
	if (i < 8) {
		if (i == 1 || i == 2) {
			return 0;
		}
		if (i == 0) {
			first = 2;
		}
		else {
			if (gm_CheckEntityAgeLimit(*(unsigned short*) b) == 0) {
				goto allow;
			}
			return 0;
		}
	}
	else {
		if (age_diff != 0 || *(unsigned short*) (a + 0x50) != *(unsigned short*) (b + 0x50)) {
			return 0;
		}
		first = 3;
	}
	for (i = 3, p = (int*) (a + 0x5c) + 3; i < 8; i++, p++) {
		if (*p == -1) {
			continue;
		}
		other = gm_LookupEntityRecordById(*p);
		if (other != 0 && gm_CheckEntityAgeLimit(other->entity_index.u16) == 0 && (unsigned char) other->health.c > 0) {
			break;
		}
	}
	if (i < 8) {
		return 0;
	}
	if (first > 2) {
		other = gm_LookupEntityRecordById(*refs);
		if (other != 0 && (unsigned char) other->health.c > 0) {
			return 0;
		}
	}
allow:
	return 1;
}
