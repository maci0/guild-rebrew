


// SIZE 0x14
#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/object_instance.h"
typedef struct {
	int tag;
	int a;
	int id;
	int b;
	int c;
} Msg;

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
extern char str_clear_dunkle_ecke[];

BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, ...);
char* __cdecl gm_AddObjekt(void);
BUILDING_RECORD* __cdecl gm_FindNextFilteredEntity(void);
char* __cdecl gm_QueryEntities(int, int, int, ...);
void __cdecl cm_SendLogAction(char* s);
void __cdecl cm_SendTraceEnd(char* s);
void __cdecl cm_RequestElectionOrTrade(Msg* msg);

/* ADDRESS: GOLDDE 0x0052db20 */
void __cdecl he_ClearDunkleEcke(void)
{
	BUILDING_RECORD* e;
	char* w;

	for (e = gm_StartFilteredEntitySearch(1, 5, 0x16); e != 0; e = gm_FindNextFilteredEntity()) {
		w = gm_QueryEntities(e->f_5d.s32, 1, 0, 0x120);
		if (w == 0) {
			continue;
		}
		w = gm_QueryEntities(((OBJECT_INSTANCE*) w)->children, 1, 0, 0x12c);
		if (w == 0) {
			continue;
		}
		if ((*(int*)&gm_GameTime) - *(int*) (w + 0x28) > 1) {
			Msg msg;

			msg.tag = 0x636c6572;
			msg.id = e->entity_id.s32;
			msg.a = -1;
			msg.b = -1;
			cm_SendLogAction(str_clear_dunkle_ecke);
			cm_RequestElectionOrTrade(&msg);
			cm_SendTraceEnd(str_clear_dunkle_ecke);
		}
	}
}
