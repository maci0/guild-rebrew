/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;

ENTITY_SLOT* gm_LookupEntityRecordById(int);
void* gm_SearchTable67(int);
void* gm_FindRecordById(int);
void gm_AddTime(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLDDETL 0x00553b10 */
/* ADDRESS: GOLDDE 0x00565500 */
void he_StartHeilen(char* u)
{
	ENTITY_SLOT* h;
	char* t;
	char* rec;

	rec = 0;
	h = gm_LookupEntityRecordById(*(int*) (u + 0xac));
	t = gm_SearchTable67(*(int*) (u + 0x10));
	if (*(int*) (u + 0xc4) != -1) {
		rec = gm_FindRecordById(*(int*) (u + 0xc4));
	}
	he_AssignActionSlot((struct BUILDING_RECORD*) t, rec, h->entity_index.u16, (unsigned char*) u);
	*(int*) (u + 0xb0) = 200;
	*(pos14_7f4c00*) (u + 0xb4) = gm_GameTime;
	*(pos14_7f4c00*) (u + 0x44) = gm_GameTime;
	*(pos14_7f4c00*) (u + 0x52) = gm_GameTime;
	*(pos14_7f4c00*) (u + 0x60) = gm_GameTime;
	gm_AddTime((pos14_7f4c00*) (u + 0xb4), 0, 400, 0);
}
