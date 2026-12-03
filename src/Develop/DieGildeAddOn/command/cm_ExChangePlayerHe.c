


#include "Develop/DieGildeAddOn/game/entity_slot.h"
extern char g_68b2d8[];

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int);
#include "Develop/Units/Error/error_message.h"
void __cdecl he_AssignActionSlot(int, int, int, int);

/* ADDRESS: GOLDDE 0x004b9ca0 */
int __cdecl cm_ExChangePlayerHe(char* x, char* out)
{
	ENTITY_SLOT* e;

	e = gm_LookupEntityRecordById(*(int*) (x + 0x10));
	if (e == 0)
		ReportClientMessage(g_68b2d8);
	if (e->entity_index.u16 != 0xffff)
		he_AssignActionSlot(e->home_building.s32, *(int*) (x + 0x14), e->entity_index.u16, 0);
	if (out != 0) {
		out[0] = 1;
		out[1] = 0;
		*(int*) (out + 6) = 0;
	}
	return 0;
}
