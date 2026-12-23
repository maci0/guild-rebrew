/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
#include "Develop/Units/vfs/txt_text_ids.h"
/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, void*, int, int, void*);

/* ADDRESS: GOLDTL 0x005b2a40 */
/* ADDRESS: GOLDDETL 0x00597440 */
/* ADDRESS: GOLDDE 0x005a9470 */
void he_ShowZigeunerGroupMessage(ENTITY_SLOT* senderEntity, int n, char** arr)
{
	char buf[0x80];
	char* e;
	unsigned long offset;
	char ch;
	int i;
	int found;
	int limit;

	if (n < 1 || n >= 4) {
		return;
	}
	io_FormatTextBuffer(io_MessageFormatBuf, 0x41bf, senderEntity->entity_index.u16);
	for (i = 0; i < n; i++) {
		e = arr[i];
		if (e[2] == 6 || e[2] == 7) {
			he_PostEntityMessage(*(int*) (e + 4), -1, io_MessageFormatBuf, 1, 0x5fb, "_NACHRICHTEN_ZIGEUNER_06");
		}
	}
	e = txt_TextEntries[16826];
	offset = (unsigned long) io_MessageFormatBuf - (unsigned long) e;
	do {
		ch = *e;
		*(char*) ((unsigned long) e + offset) = ch;
		e++;
	} while (ch != 0);
	if (n > 1) {
		limit = n - 1;
		for (i = 0; i < 4; i++) {
			if (i >= limit) {
				break;
			}
			io_FormatTextBuffer(buf, 0x41bb, *(unsigned short*) arr[i]);
			strcat(io_MessageFormatBuf, buf);
		}
		found = 0;
		for (; i < 4; i++) {
			if (found) {
				break;
			}
			io_FormatTextBuffer(buf, 0x41bc, *(unsigned short*) arr[i]);
			strcat(io_MessageFormatBuf, buf);
			found = 1;
		}
		strcat(io_MessageFormatBuf, txt_TextEntries[16830]);
	}
	else {
		for (i = 0; i < 4; i++) {
			if (i >= 1) {
				break;
			}
			io_FormatTextBuffer(buf, 0x41bb, *(unsigned short*) arr[i]);
			strcat(io_MessageFormatBuf, buf);
		}
		strcat(io_MessageFormatBuf, txt_TextEntries[16829]);
	}
	he_PostEntityMessage(senderEntity->entity_id.s32, -1, io_MessageFormatBuf, 1, 0x5fb, "_NACHRICHTEN_ZIGEUNER_05");
}
