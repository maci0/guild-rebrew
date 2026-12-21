/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

unsigned short gm_RandomMod(int);
void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, void*, int, int, int);

/* ADDRESS: GOLDDETL 0x00597020 */
/* ADDRESS: GOLDDE 0x005a9050 */
void he_NotifyFeudEscalated(ENTITY_SLOT* entity, ENTITY_SLOT* recipient)
{
	char buf[0x200];
	char t;

	t = recipient->entity_state.c;
	if (t == 6 || t == 7) {
		io_FormatTextBuffer(buf, gm_RandomMod(3) + 0x134a, entity->entity_index.u16);
		io_FormatTextBuffer(
			io_MessageFormatBuf,
			0x1343,
			entity->entity_index.u16,
			gm_RandomMod(3) + (recipient->gender.c != 0 ? 0x1347 : 0x1344),
			recipient->entity_index.u16,
			buf
		);
		he_PostEntityMessage(recipient->entity_id.s32, -1, io_MessageFormatBuf, 1, 0x5ec, 0);
	}
}
