#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
char* gm_LookupEntityRecordById(int);
char* gm_StartFilteredEntitySearch(int, int, int);
int gm_QueryEntities(int, int, int, int, int);
#include "Develop/DieGildeAddOn/game/he_action.h"
int gm_AddTime(char*, int, int, int);
int he_FreeAction(char*);

#include "Develop/client_types.h"

extern pos14_7f4c00 gm_GameTime;

/* ADDRESS: GOLDTL 0x0057a260 */
/* ADDRESS: GOLD 0x00571dc0 */
/* ADDRESS: GOLDDETL 0x005600c0 */
/* ADDRESS: GOLDDE 0x00571ac0 */
int he_StartUpgraden(char* p)
{
	int v;
	ENTITY_SLOT* s;
	char* e;

	v = 0;
	s = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) p)->f_ac.s32);
	if (s != 0 && (s->f_17c.p == 0 || *(unsigned char*) s->f_17c.p != 0x8f) &&
		(e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) p)->f_10)) != 0) {
		if (((HE_ACTION_RECORD*) p)->f_b4.s32 != -1) {
			v = gm_QueryEntities(
				((BUILDING_RECORD*) e)->object_list_head.s32,
				2,
				6,
				1,
				((HE_ACTION_RECORD*) p)->f_b4.s32
			);
		}
		*(pos14_7f4c00*) (p + 0x52) = gm_GameTime;
		*(pos14_7f4c00*) (p + 0x44) = gm_GameTime;
		if (v) {
			((int (*)(char*, int, int, char*)) he_AssignActionSlot)(e, v, s->entity_index.u16, p);
		}
		else {
			((int (*)(char*, int, int, char*)) he_AssignActionSlot)(e, 0, s->entity_index.u16, p);
		}
		*(pos14_7f4c00*) (p + 0x60) = gm_GameTime;
		gm_AddTime(p + 0x52, 0, 0x1e, 0);
		*(pos14_7f4c00*) (p + 0xb8) = *(pos14_7f4c00*) (p + 0x52);
		return gm_AddTime(p + 0xb8, 3, 0, 0);
	}
	return he_FreeAction(p);
}
