#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/plant_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

void gm_AddTime(char* dst, int a, int b, int c);
BUILDING_RECORD* gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int filter_argument);
PLANT_RECORD* plt_FindRecordById(int a, int b);
ENTITY_SLOT* gm_LookupEntityRecordById(int id);
int gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2);
#include "Develop/DieGildeAddOn/game/he_action.h"
int cm_SendChainRecordLookup(
	int entity_id,
	char grid_x,
	char grid_y,
	int plant_type_id,
	char lookup_mode,
	int action_serial
);
void he_FreeAction(char* obj);

/* ADDRESS: GOLDTL 0x00565980 */
/* ADDRESS: GOLDDE 0x0055d490 */
/* ADDRESS: GOLD 0x0055d710 */
void he_StartErnten(char* obj)
{
	BUILDING_RECORD* e;
	PLANT_RECORD* t;
	ENTITY_SLOT* pal;
	int v;
	int recordKey;

	*(pos14_7f4c00*) (obj + 0x52) = gm_GameTime;
	gm_AddTime(obj + 0x52, 0, 0, 1);
	((HE_ACTION_RECORD*) obj)->action_state = 0;
	e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) obj)->f_ac.s32);
	if (e != 0) {
		recordKey = e->plant_map.s32;
		t = plt_FindRecordById(recordKey, ((HE_ACTION_RECORD*) obj)->f_b8);
		pal = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) obj)->f_b0);
		if (t != 0 && t->f_10 == -1) {
			if (pal != 0) {
				if (pal->task_state != 0x28) {
					v = gm_QueryEntities(e->object_list_head.s32, 1, 0, 0xfd);
					((void (*)(char* obj, int a, int id, int b))
						 he_AssignActionSlot)((char*) e, v, pal->entity_index.u16, (int) obj);
					((HE_ACTION_RECORD*) obj)->f_c0 = cm_SendChainRecordLookup(
						((HE_ACTION_RECORD*) obj)->f_ac.s32,
						t->f_8.c,
						t->f_9.c,
						t->f_a.u16,
						1,
						((HE_ACTION_RECORD*) obj)->serial
					);
					*(unsigned short*) (obj + 0xbc) = t->f_a.u16;
					((HE_ACTION_RECORD*) obj)->f_b4.s32 = -1;
					return;
				}
			}
		}
		else if (pal != 0) {
			((void (*)(char* obj, int a, int id, int b)) he_AssignActionSlot)((char*) e, 0, pal->entity_index.u16, 0);
		}
	}
	he_FreeAction(obj);
}
