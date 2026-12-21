/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include <string.h>

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

unsigned short* gm_LookupEntityRecordById(int);
char* he_StartHandlungSearch(int, int, int);
char* he_fn_Handlung(void);

int gm_CheckEntityType(char*);
unsigned short gm_RandomMod(unsigned short);
void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLD 0x004b9aa0 */
/* ADDRESS: GOLDTL 0x004b9e60 */
/* ADDRESS: GOLDDETL 0x004a7f10 */
/* ADDRESS: GOLDDE 0x004b9ab0 */
int gm_PostRepairBuildingMessage(int* a1)
{
	char* x2;
	BUILDING_RECORD* x1;
	char* y;
	char* ys[8];
	char* ss[8];
	char buf[0x200];
	ENTITY_SLOT* e;
	char* s;
	int n;
	int cnt;
	int choice;

	n = 0;
	e = (ENTITY_SLOT*) gm_LookupEntityRecordById(a1[0]);
	if (e == 0) {
		return 1;
	}
	for (s = he_StartHandlungSearch(1, 0, 0xf); s != 0 && n < 8; s = he_fn_Handlung()) {
		gm_ResolveEntityById(0, (void**) (&y), 0, *(int*) (s + 0xac));
		if (y != 0 && *(int*) (y + 0xa) == e->entity_index.u16) {
			gm_ResolveEntityById((void**) (&x1), 0, 0, *(int*) (s + 0xb4));
			gm_ResolveEntityById((void**) (&x2), 0, 0, *(int*) (s + 0xb0));
			if ((x1 != 0 && gm_CheckEntityType((char*) x1) != 0) || (x2 != 0 && gm_CheckEntityType(x2) != 0)) {
				if (*x2 == 'G' || x1->type.c == 'G') {
					ss[n] = s;
					ys[n] = y;
					n++;
				}
			}
		}
	}
	if (n == 0) {
		return 0x400;
	}
	cnt = gm_RandomMod(3) + 2;
	choice = gm_RandomMod(n);
	s = ss[choice];
	y = ys[choice];
	gm_ResolveEntityById((void**) (&x2), 0, 0, *(int*) (s + 0xb0));
	gm_ResolveEntityById((void**) (&x1), 0, 0, *(int*) (s + 0xb4));
	if (*x2 == 'G') {
		io_FormatTextBuffer(
			buf,
			*(unsigned short*) (a1 + 1) + 0x12e7,
			gm_TownTable + ((BUILDING_RECORD*) x2)->f_65.s32 * 756,
			gm_TownTable,
			cnt,
			gm_TownTable
		);
	}
	else {
		io_FormatTextBuffer(
			buf,
			*(unsigned short*) (a1 + 1) + 0x12e7,
			gm_TownTable,
			gm_TownTable + x1->f_65.s32 * 756,
			cnt,
			gm_TownTable + x1->f_65.s32 * 756
		);
	}
	he_PostEntityMessage(e->entity_id.s32, e->entity_id.s32, buf, strlen(buf) > 0x100, 0x5ef, 0);
	return 0;
}
