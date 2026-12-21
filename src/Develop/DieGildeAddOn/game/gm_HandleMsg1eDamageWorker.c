/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include <string.h>
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

unsigned short* gm_LookupEntityRecordById(int);
int gm_HasActiveSpecialObject(void*, int);
unsigned char* gm_StartFilteredEntitySearch(int, int, int);
unsigned char* gm_AddObjekt(void);

unsigned short gm_RandomMod(unsigned short);
void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLD 0x004b84b0 */
/* ADDRESS: GOLDTL 0x004b8860 */
/* ADDRESS: GOLDDETL 0x004a6910 */
/* ADDRESS: GOLDDE 0x004b84b0 */
int gm_HandleMsg1eDamageWorker(int* request)
{
	char* ents[8];
	char buf[0x200];
	ENTITY_SLOT* e;
	unsigned char* it;
	char* chosen;
	char* sel;
	char* rec;
	int n;
	int m;
	int k;
	int i;
	int selectedIndex;
	int otherIndex;

	n = 0;
	sel = 0;
	e = (ENTITY_SLOT*) gm_LookupEntityRecordById(request[0]);
	if (e == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(e, 0x290) != 0) {
		return 0x400;
	}
	for (it = gm_StartFilteredEntitySearch(1, 3, e->entity_index.u16); it != 0 && n < 8;
		 it = (unsigned char*) gm_FindNextFilteredEntity()) {
		k = gm_GetBuildingTypeCategory(it[0]);
		if (k == 1 || k == 2) {
			ents[n++] = (char*) it;
		}
	}
	if (n == 0) {
		return 0x400;
	}
	m = 0;
	chosen = ents[gm_RandomMod(n)];
	for (i = 0; i < 768; i++) {
		if (m >= 6) {
			break;
		}
		rec = ((char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]);
		if (*&((ENTITY_RECORD_VIEW*) rec)->entity_type != 0xffff && ((ENTITY_SLOT*) rec)->home_building.p == chosen &&
			(*(char*) &((ENTITY_RECORD_VIEW*) rec)->active) != 0) {
			ents[m++] = rec;
		}
	}
	if (m > 2) {
		selectedIndex = gm_RandomMod(m);
		sel = ents[selectedIndex];
		otherIndex = gm_RandomMod(m);
		while (otherIndex == selectedIndex) {
			otherIndex = gm_RandomMod(m);
		}
	}
	if (chosen == 0 || sel == 0) {
		return 0x400;
	}
	if (gm_RandomMod(2) != 0) {
		io_FormatTextBuffer(
			buf,
			*(unsigned short*) (request + 1) + 0x12e7,
			chosen,
			(sel[9] != 0 ? 0x230 : 0x20d) + *(unsigned char*) (sel + 0x165),
			*(unsigned short*) sel,
			*(unsigned short*) sel
		);
		he_PostEntityMessage(e->entity_id.s32, e->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
		gm_ApplyEntityHealthDelta(*(unsigned short*) sel, -(*(float*) (sel + 0x1c) + 1.0f));
	}
	return 0;
}
