/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
char str_Hm_das_ist_doch_nicht_verboten[] = "Hm, das ist doch nicht verboten";

/* clang-format off */
#include <string.h>
/* clang-format on */

/* Same by-value request struct as gs_FormatStraftatTextMid: caller 0x4f56b0 copies 0x2d bytes. */
/* SIZE 0x2d */
typedef struct tag_req_2d_b {
	char raw[0x2d];
} GS_STRAFTAT_REC;

ENTITY_SLOT* gm_LookupEntityRecordById(int);
void io_FormatTextBuffer(void*, int, ...);

/* ADDRESS: GOLDDETL 0x004e1270 */
/* ADDRESS: GOLDDE 0x004f30a0 */
int gs_FormatStraftatTextLow(void* dst, GS_STRAFTAT_REC rec, int count)
{
	unsigned short targetId;
	ENTITY_SLOT* entity;
	int result = 1;
	int fmtOffset = (count <= result);

	entity = gm_LookupEntityRecordById(*(int*) ((char*) &rec + 0x12));
	if (entity != 0) {
		targetId = entity->entity_index.u16;
	}
	else {
		targetId = 0xfffe;
	}
	switch (*(int*) ((char*) &rec + 0x1c) & 0xff) {
	case 2:
		if (*(int*) ((char*) &rec + 4) < 0x75) {
			io_FormatTextBuffer(dst, fmtOffset + 0x140a, (char*) &rec + 4, *(int*) ((char*) &rec + 0x1d) + 0x13f9);
		}
		else {
			io_FormatTextBuffer(dst, fmtOffset + 0x140a, (char*) &rec + 4, *(int*) ((char*) &rec + 0x1d) + 0x13fb);
		}
		break;
	case 3:
		io_FormatTextBuffer(dst, fmtOffset + 0x140f, (char*) &rec + 4);
		break;
	case 4:
		io_FormatTextBuffer(dst, fmtOffset + 0x1414, (char*) &rec + 4, targetId);
		break;
	case 8:
		io_FormatTextBuffer(dst, fmtOffset + 0x1428, (char*) &rec + 4);
		break;
	default:
		memcpy(dst, str_Hm_das_ist_doch_nicht_verboten, 0x20);
		result = 0;
		break;
	}
	return result;
}
