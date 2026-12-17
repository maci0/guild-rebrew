/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
/* clang-format on */

#pragma pack(2)
/* SIZE 0xe */
struct pos14 {
	int a;
	int b;
	int c;
	short d;
};
#pragma pack()

/* SIZE 0xf8 */
struct msg {
	int f0;
	char b4;
	char pad[3];
	int f8;
	int fc;
	char pad2[0x18];
	struct pos14 pos;
	char b36;
	char pad3[0x21];
	char b58;
	char pad4[3];
	char b5c;
	char pad5[0x9b];
};

/* SIZE 0x21c */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* clang-format on */

BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int, ...);
HE_ACTION_RECORD* he_fn_Handlung(void);
void cm_SendCopyEntityData(struct msg*);

void he_TriggerCathedralEvent(void)
{
	struct msg m;
	BUILDING_RECORD* e;
	HE_ACTION_RECORD* p;

	e = gm_StartFilteredEntitySearch(1, 5, 0xf);
	if (e != 0 && e->slot_index.u16 != 0xffff) {
		for (p = he_StartHandlungSearch(1, 0, 0x22); p != 0; p = he_fn_Handlung()) {
			if (p->f_10 == e->entity_id.s32) {
				return;
			}
		}
		m.b4 = 0x22;
		m.f8 = (&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[e->slot_index.u16])->entity_id;
		m.fc = e->entity_id.s32;
		m.b36 = 2;
		m.b58 = 1;
		cm_SendCopyEntityData(&m);
	}
}
