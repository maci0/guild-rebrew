/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
#include <string.h>

#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
typedef struct {
	char x0[2];
	char kind;
	char pad3[0x169];
	char* owner;
	char pad170[0xac];
} Ent;
/* SIZE 0x21c */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_record.h"
#include "Develop/DieGildeAddOn/command/command.h"
/* clang-format on */

unsigned short* gm_LookupEntityRecordById(int);
unsigned char* gm_StartFilteredEntitySearch(int, int, int);
unsigned char* gm_AddObjekt(void);
unsigned char* gm_FindNextFilteredEntity(void);

unsigned short gm_RandomMod(unsigned short);
void io_FormatTextBuffer(void*, int, ...);
void he_PostEntityMessage(int, int, char*, int, int, int);

/* ADDRESS: GOLD 0x004ba2c0 */
/* ADDRESS: GOLDTL 0x004ba690 */
/* ADDRESS: GOLDDETL 0x004a8730 */
/* ADDRESS: GOLDDE 0x004ba2d0 */
int gm_BoostRandomBuildingLevel(int* request)
{
	char* ents[8];
	char buf[0x100];
	ENTITY_SLOT* e;
	unsigned char* it;
	char* chosen;
	ENTITY_SLOT* rec;
	int n;
	int i;
	int amount;

	n = 0;
	rec = 0;
	e = (ENTITY_SLOT*) gm_LookupEntityRecordById(request[0]);
	if (e == 0) {
		return 1;
	}
	for (it = gm_StartFilteredEntitySearch(1, 3, e->entity_index.u16); it != 0 && n < 8;
		 it = gm_FindNextFilteredEntity()) {
		if (gm_GetBuildingTypeCategory(it[0]) == 1) {
			ents[n++] = (char*) it;
		}
	}
	if (n == 0) {
		return 0x400;
	}
	chosen = ents[gm_RandomMod(n)];
	for (i = 0; i < 768; i++) {
		if ((*(char*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_type) == 1 &&
			(*(char**) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].ptr_16c) == chosen) {
			rec = (ENTITY_SLOT*) ((Ent*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i]);
			break;
		}
	}
	if (chosen == 0 || rec == 0) {
		return 0x400;
	}
	amount = 0xfc - rec->slot_name.u8[1];
	if (amount <= 0) {
		return 0x400;
	}
	cm_RequestModifyEntityLevel(
		rec->entity_id.s32,
		1,
		(char) (amount < gm_RandomMod(10) + 5 ? amount : gm_RandomMod(10) + 5)
	);
	io_FormatTextBuffer(buf, *(unsigned short*) (request + 1) + 0x12e7, 0x16b8, rec->entity_index.u16, chosen);
	he_PostEntityMessage(e->entity_id.s32, e->entity_id.s32, buf, strlen(buf) > 0x100, 0x603, 0);
	return 0;
}
