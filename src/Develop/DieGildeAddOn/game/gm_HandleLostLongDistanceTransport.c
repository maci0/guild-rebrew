/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
#include <string.h>

#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
#pragma pack(push, 2)

#pragma pack(pop)
/* SIZE 0xe */

extern pos14_7f4c00 gm_GameTime;

unsigned short* gm_LookupEntityRecordById(int);
int gm_HasActiveSpecialObject(unsigned short*, int);
char* he_StartHandlungSearch(int, int, int);
char* he_fn_Handlung(void);

int gm_CheckEntityType(char*);
unsigned short gm_RandomMod(unsigned short);
void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLDTL 0x004b9bd0 */
/* ADDRESS: GOLDDETL 0x004a7c80 */
/* ADDRESS: GOLDDE 0x004b9820 */
/* ADDRESS: GOLD 0x004b9810 */
int gm_HandleLostLongDistanceTransport(int* a1)
{
	BUILDING_RECORD* x1;
	char* x2;
	char* y;
	pos14_7f4c00 d;
	char* ys[8];
	char* ss[8];
	char buf[0x200];
	unsigned short* e;
	char* s;
	int count;
	int index;

	count = 0;
	e = gm_LookupEntityRecordById(a1[0]);
	if (e == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(e, 0x290)) {
		return 0x400;
	}
	for (s = he_StartHandlungSearch(1, 0, 0xf); s != 0 && count < 8; s = he_fn_Handlung()) {
		gm_ResolveEntityById(0, (void**) (&y), 0, *(int*) (s + 0xac));
		if (y != 0 && *(int*) (y + 0xa) == *e) {
			gm_ResolveEntityById((void**) (&x1), 0, 0, *(int*) (s + 0xb4));
			gm_ResolveEntityById((void**) (&x2), 0, 0, *(int*) (s + 0xb0));
			if ((x1 != 0 && gm_CheckEntityType((char*) x1) != 0) || (x2 != 0 && gm_CheckEntityType(x2) != 0)) {
				if ((x1 != 0 && x2 != 0 && *x2 == 'G') || x1->type.c == 'G') {
					ss[count] = s;
					ys[count] = y;
					count++;
				}
			}
		}
	}
	if (count == 0) {
		return 0x400;
	}
	d = (*&gm_GameTime);
	d.a++;
	index = gm_RandomMod(count);
	s = ss[index];
	y = ys[index];
	gm_ResolveEntityById((void**) (&x2), 0, 0, *(int*) (s + 0xb0));
	gm_ResolveEntityById((void**) (&x1), 0, 0, *(int*) (s + 0xb4));
	if (x2 != 0 && x1 != 0) {
		if (*x2 == 'G') {
			io_FormatTextBuffer(
				buf,
				*(unsigned short*) (a1 + 1) + 0x12e7,
				gm_TownTable + ((BUILDING_RECORD*) x2)->f_65.s32 * 756,
				gm_TownTable,
				&d,
				gm_TownTable
			);
		}
		else {
			io_FormatTextBuffer(
				buf,
				*(unsigned short*) (a1 + 1) + 0x12e7,
				gm_TownTable,
				gm_TownTable + x1->f_65.s32 * 756,
				&d,
				gm_TownTable + x1->f_65.s32 * 756
			);
		}
		he_PostEntityMessage(
			((ENTITY_SLOT*) e)->entity_id.s32,
			((ENTITY_SLOT*) e)->entity_id.s32,
			buf,
			strlen(buf) > 0x100,
			0x5ef,
			0
		);
	}
	return 0;
}
