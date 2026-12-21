#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/spiel.h"

#include <string.h>
unsigned short* gm_LookupEntityRecordById(int);
int gm_HasActiveSpecialObject(void*, int);
unsigned char* gm_StartFilteredEntitySearch(int, int, int);
void* gm_FindNextFilteredEntity(void);
unsigned char* gm_AddObjekt(void);

unsigned short gm_RandomMod(unsigned short);
void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLD 0x004b82c0 */
/* ADDRESS: GOLDTL 0x004b8670 */
/* ADDRESS: GOLDDETL 0x004a6720 */
/* ADDRESS: GOLDDE 0x004b82c0 */
int gm_HandleDrainWorkerHealthMsg(int* input)
{
	char* ents[8];
	char buf[0x200];
	ENTITY_SLOT* e;
	unsigned char* it;
	char* chosen;
	char* sel;
	ENTITY_SLOT* rec;
	int n;
	int m;
	int k;
	int i;
	int a;
	int b;

	n = 0;
	sel = 0;
	e = (ENTITY_SLOT*) gm_LookupEntityRecordById(input[0]);
	if (e == 0) {
		return 1;
	}
	if (gm_HasActiveSpecialObject(e, 0x290) != 0) {
		return 0x400;
	}
	for (it = gm_StartFilteredEntitySearch(1, 3, e->entity_index.u16); it != 0 && n < 8;
		 it = gm_FindNextFilteredEntity()) {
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
		rec = ((ENTITY_SLOT*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]);
		if (rec->entity_state.u8 != 0xffff && rec->home_building.p == chosen && rec->role_id.c != 0) {
			ents[m++] = (char*) rec;
		}
	}
	if (m != 0) {
		sel = ents[gm_RandomMod(m)];
	}
	if (chosen == 0 || sel == 0) {
		return 0x400;
	}
	if (gm_RandomMod(2) != 0) {
		io_FormatTextBuffer(
			buf,
			*(unsigned short*) (input + 1) + 0x12e7,
			chosen,
			(sel[9] != 0 ? 0x230 : 0x20d) + *(unsigned char*) (sel + 0x165),
			*(unsigned short*) sel
		);
		he_PostEntityMessage(e->entity_id.s32, e->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
		a = (*(float*) (sel + 0x1c) * 0.3);
		b = (*(float*) (sel + 0x1c) * 0.1);
		gm_ApplyEntityHealthDelta(*(unsigned short*) sel, -(gm_RandomMod(a) + b));
	}
	return 0;
}
