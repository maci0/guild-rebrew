/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/entity_table_entry.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/entity_record.h"

#include "Develop/DieGildeAddOn/game/he_action_record.h"
/* clang-format on */
unsigned short* gm_LookupEntityRecordById(int);
void io_FormatTextBuffer(void*, int, ...);
int gm_CheckEntityStock(void*, int, char);
int d2_ShowModalMessageBox(char*, int);
void cm_RequestMoveCredits(int, int, char, int);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, int);
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x00589070 */
/* ADDRESS: GOLDDE 0x0059b030 */
void d2_AcceptLoanOffer(char* building, char* offer)
{
	char txt[0x200];
	char msg[0x400];
	unsigned short* g;
	ENTITY_SLOT* slot;
	ENTITY_TABLE_ENTRY* p;

	g = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) offer)->f_b0);
	io_FormatTextBuffer(msg, 0x18d5, ((HE_ACTION_RECORD*) offer)->f_b4.s32);
	if (building == 0) {
		return;
	}
	if (gm_CheckEntityStock(g, ((HE_ACTION_RECORD*) offer)->f_b4.s32, (*(char*) &gm_ActiveTownIndex)) == 0) {
		return;
	}
	if (d2_ShowModalMessageBox(msg, 1) == 0) {
		return;
	}
	slot = ((ENTITY_SLOT*) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[*(unsigned short*) (building + 0x27)]);
	cm_RequestMoveCredits(
		*(int*) (building + 1),
		((HE_ACTION_RECORD*) offer)->f_b0,
		(*(char*) &gm_ActiveTownIndex),
		((HE_ACTION_RECORD*) offer)->f_b4.s32
	);
	p = (ENTITY_TABLE_ENTRY*) gm_GetEntityTableEntry((char*) (g));
	if (p != 0) {
		p->f_48 += ((HE_ACTION_RECORD*) offer)->f_b4.s32;
	}
	if (slot->entity_state.c != 5) {
		io_FormatTextBuffer(txt, 0x18d8, *g, building, ((HE_ACTION_RECORD*) offer)->f_b4.s32);
		he_MessageBoxQuickjump(slot->entity_id.s32, -1, txt, 0, 0x5ec, *(int*) (building + 1), -1, 0, 0);
	}
	he_FreeAction(offer);
}
