/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
ENTITY_SLOT* gm_LookupEntityRecordById(int);
int gm_HasActiveSpecialObject(void*, int);
unsigned short gm_RandomMod(unsigned short);
void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);
void gm_ModifyHealth(int, int);

/* ADDRESS: GOLD 0x004b8870 */
/* ADDRESS: GOLDTL 0x004b8c20 */
/* ADDRESS: GOLDDETL 0x004a6cd0 */
/* ADDRESS: GOLDDE 0x004b8870 */
int gm_HandleMsg20SpendActionPts(int* request)
{
	char buf[0x200];
	ENTITY_SLOT* e;
	int n;

	n = gm_RandomMod(3) + 2;
	e = gm_LookupEntityRecordById(request[0]);
	if (e == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(e, 0x290) != 0) {
		return 0x400;
	}
	if (e->f_194.s32 < n) {
		return 0x400;
	}
	io_FormatTextBuffer(buf, *(unsigned short*) (request + 1) + 0x12e7, n);
	he_PostEntityMessage(e->entity_id.s32, e->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	gm_ModifyHealth(e->entity_id.s32, -n);
	return 0;
}
