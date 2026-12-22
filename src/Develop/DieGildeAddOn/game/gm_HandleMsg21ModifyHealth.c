/* clang-format off */
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

ENTITY_SLOT* gm_LookupEntityRecordById(int id);
unsigned short gm_RandomMod(int a);
int gm_ConvertUnitsToAmount(int a, char b);
void io_FormatTextBuffer(char* buf, int fmt, ...);
void he_PostEntityMessage(int a, int b, char* buf, int c, int d, int e);
void gm_ModifyHealth(int a, int b);

/* ADDRESS: GOLDTL 0x004b8d00 */
/* ADDRESS: GOLDDETL 0x004a6db0 */
/* ADDRESS: GOLDDE 0x004b8950 */
/* ADDRESS: GOLD 0x004b8950 */
int gm_HandleMsg21ModifyHealth(int* request)
{
	char buf[0x200];
	ENTITY_SLOT* p;
	int n;

	p = gm_LookupEntityRecordById(*request);
	if (p == 0) {
		return 1;
	}
	io_FormatTextBuffer(
		buf,
		0x12e7 + *(unsigned short*) ((char*) request + 4),
		gm_ConvertUnitsToAmount(1, gm_ActiveTownIndex),
		n = gm_RandomMod(3) + 3
	);
	he_PostEntityMessage(p->entity_id.s32, p->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	gm_ModifyHealth(p->entity_id.s32, n);
	return 0;
}
