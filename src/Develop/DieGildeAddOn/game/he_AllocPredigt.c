#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#pragma pack(1)
/* SIZE 0x7 */
struct target7 {
	char a;
	char b;
	int id;
	char c;
};
#pragma pack()

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

void gm_AddTime(pos14_7f4c00*, int, int, int);

void cm_SendSetHE(int, char*);
OBJECT_INSTANCE* gm_QueryEntities(int, int, int, int);
void cm_RequestAllocThemaPredigt(int, struct target7);

/* ADDRESS: GOLDDETL 0x00530a80 */
/* ADDRESS: GOLDDE 0x00542490 */
void he_AllocPredigt(char* u)
{
	BUILDING_RECORD* found;
	struct target7 t;

	found = 0;
	if (u[0x78] & 4) {
		return;
	}
	*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (u + 0x52), 0x18, 0, 0);
	((HE_ACTION_RECORD*) u)->f_56.s16 = 7;
	((HE_ACTION_RECORD*) u)->f_58 = 0;
	gm_ResolveEntityById((void**) (&found), 0, 0, ((HE_ACTION_RECORD*) u)->f_10);
	if (found == 0) {
		cm_SendSetHE(-1, u);
		return;
	}
	if (gm_QueryEntities(found->object_list_head.s32, 1, 0, 0x1b5) == 0) {
		t.a = -1;
		t.b = -1;
		t.id = -1;
		cm_RequestAllocThemaPredigt(found->entity_id.s32, t);
	}
	((HE_ACTION_RECORD*) u)->pending_command_id = -1;
	cm_SendSetHE(0, u);
}
