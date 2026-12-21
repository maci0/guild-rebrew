#include "Develop/DieGildeAddOn/game/entity_slot.h"
ENTITY_SLOT* gm_LookupEntityRecordById(int);

/* ADDRESS: GOLDDETL 0x004f4650 */
/* ADDRESS: GOLDDE 0x00506480 */
int gm_CountChildren(char* e, int* out_count)
{
	int flag;
	int count;
	int i;
	ENTITY_SLOT* o;

	flag = 0;
	count = 0;
	for (i = 0; i < 5; i++) {
		o = gm_LookupEntityRecordById(*(int*) (e + 0x68 + i * 4));
		if (o != 0 && o->health.u8 > 0) {
			count++;
			if (o->profession_type > 0xb) {
				flag = 1;
			}
		}
	}
	if (out_count != 0) {
		*out_count = count;
	}
	return flag;
}
