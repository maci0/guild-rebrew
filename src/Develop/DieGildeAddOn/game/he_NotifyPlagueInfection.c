/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
extern char str_KATASTROPHE_PEST_HS_0_i[];

unsigned short gm_RandomMod(int);
int sprintf(char*, const char*, ...);
void io_FormatTextBuffer(void*, int);
void he_PostEntityMessage(int, int, void*, int, int, void*);

/* ADDRESS: GOLDDETL 0x00597210 */
/* ADDRESS: GOLDDE 0x005a9240 */
void he_NotifyPlagueInfection(ENTITY_SLOT* recipient)
{
	char buf[0x40];
	int id;
	char t;

	id = gm_RandomMod(2);
	t = recipient->entity_state.c;
	if (t == 6 || t == 7) {
		sprintf(buf, str_KATASTROPHE_PEST_HS_0_i, id + 3);
		io_FormatTextBuffer(io_MessageFormatBuf, id + 0x20ca);
		he_PostEntityMessage(recipient->entity_id.s32, -1, io_MessageFormatBuf, 0, 0x600, buf);
	}
}
