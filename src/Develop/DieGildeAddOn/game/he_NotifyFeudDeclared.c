/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

unsigned short gm_RandomMod(int);
void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, void*, int, int, int);

/* ADDRESS: GOLDDETL 0x00596f60 */
/* ADDRESS: GOLDDE 0x005a8f90 */
void he_NotifyFeudDeclared(ENTITY_SLOT* initiator, void* recipient)
{
	char buf[0x200];
	char t;

	t = *((char*) recipient + 2);
	if (t == 6 || t == 7) {
		io_FormatTextBuffer(buf, gm_RandomMod(3) + 0x1340, initiator->entity_index.u16);
		io_FormatTextBuffer(
			io_MessageFormatBuf,
			0x1339,
			initiator->entity_index.u16,
			gm_RandomMod(3) + (*((char*) recipient + 9) != 0 ? 0x133d : 0x133a),
			*(unsigned short*) recipient,
			buf
		);
		he_PostEntityMessage(*(int*) ((char*) recipient + 4), -1, io_MessageFormatBuf, 1, 0x5ec, 0);
	}
}
