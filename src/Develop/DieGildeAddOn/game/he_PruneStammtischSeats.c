/* SIZE 0xc */
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
typedef struct {
	int tag;
	int id;
	int who;
} Msg;

extern char str_stammtisch_supervisor[];

char* gm_StartFilteredEntitySearch(int, ...);
char* gm_AddObjekt(void);
char* gm_FindNextFilteredEntity(void);
char* gm_QueryEntities(int, int, int, ...);
char* gm_LookupEntityRecordById(int k);
void cm_SendLogAction(char* s);
void cm_SendTraceEnd(char* s);
void cm_RequestJoinLeaveElection(Msg* msg);

/* ADDRESS: GOLDDETL 0x0052da50 */
/* ADDRESS: GOLDDE 0x0053f430 */
void he_PruneStammtischSeats(void)
{
	char* e;
	char* w;
	char* u;
	int i;

	for (e = gm_StartFilteredEntitySearch(1, 5, 0x16); e != 0; e = gm_FindNextFilteredEntity()) {
		w = gm_QueryEntities(((BUILDING_RECORD*) e)->object_list_head.s32, 1, 0, 0x120);
		if (w == 0) {
			continue;
		}
		w = gm_QueryEntities(((OBJECT_INSTANCE*) w)->children, 1, 0, 0x12d);
		if (w == 0) {
			continue;
		}
		for (i = 0; i < 4; i++) {
			if (((int*) (w + 0x1c))[i] == -1) {
				continue;
			}
			u = gm_LookupEntityRecordById(((int*) (w + 0x1c))[i]);
			if (u == 0 || u[8] == 0 || u[2] == 0xf) {
				Msg msg;

				msg.tag = 0x6c656176;
				msg.who = ((BUILDING_RECORD*) e)->entity_id.s32;
				msg.id = ((int*) (w + 0x1c))[i];
				cm_SendLogAction(str_stammtisch_supervisor);
				cm_RequestJoinLeaveElection(&msg);
				cm_SendTraceEnd(str_stammtisch_supervisor);
			}
		}
	}
}
