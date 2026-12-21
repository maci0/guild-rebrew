#include "Develop/DieGildeAddOn/game/game_law.h"
#include "Develop/DieGildeAddOn/game/game_law_record.h"
void io_FormatTextBuffer(void*, int, ...);

/* ADDRESS: GOLDDETL 0x004e11b0 */
/* ADDRESS: GOLDDE 0x004f2fe0 */
int gm_FormatLawName(void* buf, int a2)
{
	GM_LAW_ENTRY local;
	unsigned char a;
	unsigned char b;
	int formatId;
	int r = 1;

	if (!gm_GetLawEntry(a2, &local)) {
		return 0;
	}
	a = local.id;
	b = local.category;
	formatId = a * 5 + 0x13fd;
	switch (b) {
	case 0:
		io_FormatTextBuffer(buf, formatId + 1, formatId, local.value);
		break;
	case 1:
		io_FormatTextBuffer(buf, formatId + 1, formatId, local.value + 0x13dd);
		break;
	case 2:
		io_FormatTextBuffer(buf, formatId + 1, formatId, local.value + 0x13e6);
		break;
	case 3:
		io_FormatTextBuffer(buf, formatId + 1, formatId, local.value + 0x13ec);
		break;
	default:
		r = 0;
		break;
	}
	return r;
}
