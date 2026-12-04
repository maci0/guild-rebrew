


#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#pragma pack(2)
// SIZE 0xe
struct pos14 {
	int a;
	int b;
	int c;
	short d;
};
#pragma pack()

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
#include "Develop/Units/Error/error_message.h"
HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int, int, int);
HE_ACTION_RECORD* __cdecl he_fn_Handlung(void);
void __cdecl he_FreeAction(char*);

/* ADDRESS: GOLDDE 0x00554320 */
void __cdecl he_AllocKillPlayer(char* e)
{
	char* o;

	if (gm_LookupEntityRecordById(((HE_ACTION_RECORD*) e)->f_ac.s32) == 0) {
		ReportClientMessage("he_AllocKillPlayer: player not found!");
		he_FreeAction(e);
		return;
	}
	for (o = he_StartHandlungSearch(1, 0, 0x72); o != 0; o = he_fn_Handlung()) {
		if (o != e && ((HE_ACTION_RECORD*) o)->f_ac.s32 == ((HE_ACTION_RECORD*) e)->f_ac.s32) {
			he_FreeAction(e);
			return;
		}
	}
	((HE_ACTION_RECORD*) e)->f_b4.s32 = -1;
	*(struct pos14*) (e + 0x52) = *(struct pos14*) (e + 0x44);
	((HE_ACTION_RECORD*) e)->f_b0 = -1;
	((HE_ACTION_RECORD*) e)->f_84 = -1;
}
