#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
void he_FreeAction(char*);

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

unsigned short* gm_LookupEntityRecordById(int);
char* gm_SearchTable67(int);
char* gm_QueryEntities(int, int, int, int);
#include "Develop/DieGildeAddOn/game/he_action.h"
void gm_AddTime(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLDDETL 0x0055fb50 */
/* ADDRESS: GOLDDE 0x00571550 */
void he_StartGrabpflege(char* o)
{
	unsigned short* x;
	char* r;
	char* q;

	x = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) o)->first_actor_entity_id);
	if (x != 0) {
		r = gm_SearchTable67(((HE_ACTION_RECORD*) o)->f_10);
		if (r != 0) {
			q = gm_QueryEntities(((BUILDING_RECORD*) r)->object_list_head.s32, 1, 0, 0xfd);
			((void (*)(char*, char*, int, char*)) he_AssignActionSlot)(r, q, *x, o);
			((HE_ACTION_RECORD*) o)->f_ac.s32 = 0;
			((HE_ACTION_RECORD*) o)->f_b8 = 0x1fe;
			*(pos14_7f4c00*) (o + 0xbc) = gm_GameTime;
			*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) o)->action_state = 0;
			gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, 5, 0);
			return;
		}
	}
	he_FreeAction(o);
}
