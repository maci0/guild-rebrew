/* clang-format off */
#include "Develop/DieGildeAddOn/game/event_callbacks.h"
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
#include "Develop/Units/vfs/txt_text_ids.h"
extern char str_empty[];

char* gm_LookupEntityRecordById(int);
void io_FormatTextBuffer(char*, int, ...);
void he_SendCmdMessage(char*, char*, char*, char*);

/* ADDRESS: GOLD 0x004e0040 */
/* ADDRESS: GOLDTL 0x004e1960 */
/* ADDRESS: GOLDDETL 0x004ce370 */
/* ADDRESS: GOLDDE 0x004e0040 */
int cut_NotifyHinrichtung(char* x)
{
	char buf[0x200];
	char* a;
	char* o;
	int i;

	if (x[0x7d] == 0) {
		a = gm_LookupEntityRecordById(*(int*) (x + 0x34));
		if (a == 0) {
			return 0;
		}
		if (a[2] == 6 || a[2] == 7) {
			io_FormatTextBuffer(buf, 0x11c5);
			strcat(buf, txt_TextEntries[4553]);
			he_SendCmdMessage(a, x, buf, str_empty);
		}
		io_FormatTextBuffer(buf, 0x11c8, ((ENTITY_SLOT*) a)->entity_index.u16);
		for (i = 1; i < (unsigned char) x[0x30]; i++) {
			o = gm_LookupEntityRecordById(*(int*) (x + 0x34 + i * 4));
			if (o != 0 && (o[2] == 6 || o[2] == 7)) {
				he_SendCmdMessage(o, x, buf, str_empty);
			}
		}
		return 1;
	}
	a = gm_LookupEntityRecordById(*(int*) (x + 0x34));
	if (a == 0) {
		return 0;
	}
	io_FormatTextBuffer(buf, 0x11c8, ((ENTITY_SLOT*) a)->entity_index.u16);
	for (i = 1; i < (unsigned char) x[0x30]; i++) {
		o = gm_LookupEntityRecordById(*(int*) (x + 0x34 + i * 4));
		if (o != 0 && (o[2] == 6 || o[2] == 7)) {
			he_SendCmdMessage(o, x, buf, str_empty);
		}
	}
	return 1;
}
