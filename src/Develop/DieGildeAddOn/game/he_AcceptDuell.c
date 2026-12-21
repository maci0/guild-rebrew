/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
void cm_SendSetHE(int, char*);

/* clang-format off */
#include "Develop/client_types.h"
/* clang-format on */

void cm_RequestChangeBits(int, int, int, int, int);
void io_FormatTextBuffer(char*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, char*);

/* ADDRESS: GOLDDETL 0x00535850 */
/* ADDRESS: GOLDDE 0x005471e0 */
void he_AcceptDuell(char* o, ENTITY_SLOT* a, ENTITY_SLOT* b)
{
	char buf[0x400];

	cm_RequestChangeBits(a->entity_id.s32, 0x1c8, 4, 0x400, 0);
	cm_RequestChangeBits(b->entity_id.s32, 0x1c8, 4, 0x400, 0);
	if (a->entity_state.c == 6 || a->entity_state.c == 7) {
		io_FormatTextBuffer(buf, 0x1d83, b->entity_index.u16, o + 0x52, b->entity_index.u16);
		he_PostEntityMessage(a->entity_id.s32, a->entity_id.s32, buf, 0, 0x5fa, "_DUELL_INTRO_EVENT_DUELLANTEN_HS_00");
	}
	if (b->entity_state.c == 6 || b->entity_state.c == 7) {
		io_FormatTextBuffer(buf, 0x1d82, a->entity_index.u16, o + 0x52, a->entity_index.u16);
		he_PostEntityMessage(b->entity_id.s32, -1, buf, 0, 0x5fb, "_DUELL_INTRO_EVENT_DUELLANTEN_HS_00");
	}
	cm_SendSetHE(2, o);
}
