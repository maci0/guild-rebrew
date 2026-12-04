#include "Develop/DieGildeAddOn/game/entity_slot.h"
void __cdecl cm_SendSetHE(int, char*);

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;




void __cdecl cm_RequestChangeBits(int, int, int, int, int);
void __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl he_PostEntityMessage(int, int, char*, int, int, char*);

/* ADDRESS: GOLDDE 0x00535850 */
void __cdecl he_AcceptDuell(char* o, ENTITY_SLOT* a, ENTITY_SLOT* b)
{
	char buf[0x400];

	cm_RequestChangeBits(a->entity_id.s32, 0x1c8, 4, 0x400, 0);
	cm_RequestChangeBits(b->entity_id.s32, 0x1c8, 4, 0x400, 0);
	if (a->entity_state.c == 6 || a->entity_state.c == 7) {
		io_FormatTextBuffer(buf, 0x1d83, b->entity_index.u16, o + 0x52, b->entity_index.u16);
		he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, buf, 0, 0x5fa,
		             "_DUELL_INTRO_EVENT_DUELLANTEN_HS_00");
	}
	if (b->entity_state.c == 6 || b->entity_state.c == 7) {
		io_FormatTextBuffer(buf, 0x1d82, a->entity_index.u16, o + 0x52, a->entity_index.u16);
		he_PostEntityMessage(b->entity_id.s32, -1, buf, 0, 0x5fb, "_DUELL_INTRO_EVENT_DUELLANTEN_HS_00");
	}
	cm_SendSetHE(2, o);
}
