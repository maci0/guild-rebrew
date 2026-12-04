#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
extern char str_NACHRICHTEN_DOMIZIL_11[];

void* __cdecl gm_LookupEntityRecordById(int);
void  __cdecl io_FormatTextBuffer(void*, int, ...);
void  __cdecl he_PostEntityMessage(int, int, void*, int, int, void*);
void  __cdecl he_FreeAction(void*);


/* ADDRESS: GOLDTL 0x00577790 */
/* ADDRESS: GOLDDE 0x0055d6b0 */
void __cdecl he_RunAction0x9b(void* action)
{
	char buf[0x100];
	ENTITY_SLOT* p1;
	void* p2;

	if (((HE_ACTION_RECORD*) action)->f_70 != 0) {
		goto done;
	}
	p1 = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_ac.s32);
	p2 = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) action)->f_b0);
	if (p1 != 0) {
		io_FormatTextBuffer(buf, 0x4035);
		he_PostEntityMessage(((HE_ACTION_RECORD*) action)->f_ac.s32, -1, buf, 1, 0x5fb, str_NACHRICHTEN_DOMIZIL_11);
	}
	if (p2 != 0) {
		io_FormatTextBuffer(buf, 0x4036, p1->entity_index.u16);
		he_PostEntityMessage(((HE_ACTION_RECORD*) action)->f_b0, -1, buf, 1, 0x5fa, 0);
	}
done:
	he_FreeAction(action);
}
