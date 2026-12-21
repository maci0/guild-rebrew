/* clang-format off */
#include <string.h>
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* The caller (0x4f56b0) copies 0x2d bytes onto the stack: 11 dwords + 1 byte. */
/* SIZE 0x2d */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
typedef struct tag_req_2d {
	char raw[0x2d];
} STRAFTAT_TEXT_REQ;

ENTITY_SLOT* gm_LookupEntityRecordById(int);
void io_FormatTextBuffer(void*, int, ...);

/* ADDRESS: GOLDDETL 0x004e13a0 */
/* ADDRESS: GOLDDE 0x004f31d0 */
int gs_FormatStraftatTextMid(void* output, STRAFTAT_TEXT_REQ s, int b)
{
	unsigned short w;
	ENTITY_SLOT* p;
	int r = 1;
	int v = (b <= r);

	p = gm_LookupEntityRecordById(*(int*) ((char*) &s + 0x12));
	if (p != 0) {
		w = p->entity_index.u16;
	}
	else {
		w = 0xfffe;
	}
	switch (*(int*) ((char*) &s + 0x1c) & 0xff) {
	case 0xe:
		io_FormatTextBuffer(output, v + 0x1446, (char*) &s + 4, w);
		break;
	case 0x10:
		io_FormatTextBuffer(output, v + 0x1450, w, (char*) &s + 4);
		break;
	default:
		memcpy(output, str_Hm_das_ist_doch_nicht_verboten, 0x20);
		r = 0;
		break;
	}
	return r;
}
