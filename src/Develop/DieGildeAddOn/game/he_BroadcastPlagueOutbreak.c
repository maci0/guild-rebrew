/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char str_KATASTROPHE_PEST_HS_0_i[];

unsigned short gm_RandomMod(int);
int sprintf(char*, const char*, ...);
void io_FormatTextBuffer(void*, int);
void he_PostEntityMessage(int, int, void*, int, int, void*);

/* ADDRESS: GOLDDETL 0x00597190 */
/* ADDRESS: GOLDDE 0x005a91c0 */
void he_BroadcastPlagueOutbreak(void)
{
	char buf[0x100];
	int id;
	int p;

	id = gm_RandomMod(3);
	sprintf(buf, str_KATASTROPHE_PEST_HS_0_i, id);
	io_FormatTextBuffer(io_MessageFormatBuf, id + 0x20c7);
	for (p = (int) gm_EntitySlotTable + 2; p < (int) gm_EntitySlotTable + 0x65402; p += 0x21c) {
		if (*(char*) p == 6 || *(char*) p == 7) {
			he_PostEntityMessage(*(int*) (p + 2), -1, io_MessageFormatBuf, 0, 0x600, buf);
		}
	}
}
