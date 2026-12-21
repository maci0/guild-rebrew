#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#pragma pack(2)
/* SIZE 0xe */
struct pos14 {
	int a;
	int b;
	int c;
	short d;
};
#pragma pack()

ENTITY_SLOT* gm_LookupEntityRecordById(int);
void gm_AddTime(struct pos14*, int, int, int);

/* ADDRESS: GOLDDETL 0x00546b10 */
/* ADDRESS: GOLDDE 0x005584d0 */
void he_StartGetier(char* e)
{
	ENTITY_SLOT* p;
	int i;

	for (i = 0; i < *(unsigned char*) (e + 0xac); i++) {
		p = gm_LookupEntityRecordById(((int*) (e + 0x8c))[i]);
		if (p != 0) {
			he_AssignActionSlot(0, 0, p->entity_index.u16, (unsigned char*) e);
		}
	}
	*(struct pos14*) (e + 0x52) = *(struct pos14*) (e + 0x44);
	gm_AddTime((struct pos14*) (e + 0x52), 0, 1, 0);
}
