#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
int gm_StartFilteredEntitySearch(int arg_count, int filter_kind, int filter_argument);
void* gm_QueryEntities(int container_id, int arg_count, int filter_kind, int filter_word_2, int filter_word_3);
void* gm_LookupEntityRecordById(int id);
#include "Develop/DieGildeAddOn/game/he_action.h"
void he_FreeAction(void* p);
void gm_AddTime(void* p, int a, int b, int c);

extern pos14_7f4c00 gm_GameTime;

/* ADDRESS: GOLDTL 0x00579690 */
/* ADDRESS: GOLDDETL 0x0055f4f0 */
/* ADDRESS: GOLDDE 0x00570ef0 */
/* ADDRESS: GOLD 0x005711f0 */
void he_StartRohstoffsuchen(char* event)
{
	void* h;
	ENTITY_SLOT* q;
	int obj;
	int found;
	int i;
	int* p;

	found = 0;
	obj = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) event)->f_10);
	h = gm_QueryEntities(((BUILDING_RECORD*) obj)->object_list_head.s32, 2, found, 0xfd, 6);
	p = (int*) (event + 0x8c);
	for (i = 4; i != 0; i--) {
		q = gm_LookupEntityRecordById(*p);
		if (q != 0) {
			found++;
			((void (*)(int a, int b, int c, void* d)) he_AssignActionSlot)(obj, (int) h, q->entity_index.u16, event);
		}
		p++;
	}
	if (found == 0) {
		he_FreeAction(event);
		return;
	}
	((HE_ACTION_RECORD*) event)->f_b0 = 0;
	*(pos14_7f4c00*) (event + 0xb8) = gm_GameTime;
	((HE_ACTION_RECORD*) event)->f_b4.s32 = 0x168;
	*(pos14_7f4c00*) (event + 0x52) = gm_GameTime;
	((HE_ACTION_RECORD*) event)->action_state = 0;
	gm_AddTime(event + 0x52, 0, 5, 0);
}
