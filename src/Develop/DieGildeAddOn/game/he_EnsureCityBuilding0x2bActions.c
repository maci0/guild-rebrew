/* clang-format off */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
/* clang-format on */
extern char* gm_CityEntity;

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

/* SIZE 0xf8 */
struct msg {
	int f0;
	char b4;
	char pad[3];
	int f8;
	int fc;
	char pad2[0x18];
	pos14_7f4c00 pos;
	char b36;
	char pad3[0x21];
	char b58;
	char pad4[3];
	char b5c;
	char pad5[0x9b];
};

/* clang-format off */
#include <string.h>
/* clang-format on */

BUILDING_RECORD* gm_StartFilteredEntitySearch(int, int, int);
char* gm_AddObjekt(void);
BUILDING_RECORD* gm_FindNextFilteredEntity(void);
HE_ACTION_RECORD* he_StartHandlungSearch(int, int, int, ...);
HE_ACTION_RECORD* he_fn_Handlung(void);
void cm_SendCopyEntityData(struct msg*);

/* ADDRESS: GOLDDETL 0x0052d7b0 */
/* ADDRESS: GOLDDE 0x0053f190 */
void he_EnsureCityBuilding0x2bActions(void)
{
	struct msg m;
	BUILDING_RECORD* e;
	HE_ACTION_RECORD* p;
	int found;

	found = 0;
	memset(&m, 0, sizeof(m));
	for (e = gm_StartFilteredEntitySearch(1, 5, 7); e != 0; e = gm_FindNextFilteredEntity()) {
		for (p = he_StartHandlungSearch(1, 0, 0x2b); p != 0; p = he_fn_Handlung()) {
			if (p->f_10 == e->entity_id.s32) {
				found = 1;
				break;
			}
		}
		if (found == 0) {
			m.b4 = 0x2b;
			m.pos = gm_GameTime;
			m.b36 = 2;
			m.f8 = *(int*) (gm_CityEntity + 4);
			m.fc = e->entity_id.s32;
			m.b5c = 0;
			cm_SendCopyEntityData(&m);
		}
	}
}
