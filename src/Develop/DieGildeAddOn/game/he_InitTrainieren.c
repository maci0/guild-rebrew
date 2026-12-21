#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;

char* gm_LookupEntityRecordById(int);
char* gm_StartFilteredEntitySearch(int, int, int);
unsigned short* gm_QueryEntities(int, int, ...);
void gm_AddTime(pos14_7f4c00*, int, int, int);
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x00546f00 */
/* ADDRESS: GOLDDE 0x005588c0 */
void he_InitTrainieren(char* u)
{
	ENTITY_SLOT* h;
	char* e;
	char* q;

	q = 0;
	h = (ENTITY_SLOT*) gm_LookupEntityRecordById(((HE_ACTION_RECORD*) u)->f_b0);
	if (h != 0 && (h->f_17c.p == 0 || *h->f_17c.p != 0x16)) {
		e = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) u)->f_10);
		if (e != 0) {
			if (((HE_ACTION_RECORD*) u)->f_b4.s32 != -1) {
				q = (char*) gm_QueryEntities(
					((BUILDING_RECORD*) e)->object_list_head.s32,
					2,
					6,
					1,
					((HE_ACTION_RECORD*) u)->f_b4.s32
				);
			}
			*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
			*(pos14_7f4c00*) (u + 0x44) = gm_GameTime;
			if (q != 0) {
				he_AssignActionSlot((BUILDING_RECORD*) e, q, h->entity_index.u16, (unsigned char*) u);
			}
			else {
				he_AssignActionSlot((BUILDING_RECORD*) e, 0, h->entity_index.u16, (unsigned char*) u);
			}
			*(pos14_7f4c00*) (u + 0x60) = gm_GameTime;
			gm_AddTime((pos14_7f4c00*) (u + 0x52), 0, 0x1e, 0);
			*(pos14_7f4c00*) (u + 0xb8) = *(pos14_7f4c00*) (u + 0x52);
			gm_AddTime((pos14_7f4c00*) (u + 0xb8), 6, 0, 0);
			if (*(unsigned short*) (u + 0xbc) < 6) {
				*(unsigned short*) (u + 0xbc) =
					*(unsigned short*) (u + 0xbc) - ((HE_ACTION_RECORD*) u)->f_56.u16 + 0x1d;
			}
			return;
		}
	}
	he_FreeAction(u);
}
