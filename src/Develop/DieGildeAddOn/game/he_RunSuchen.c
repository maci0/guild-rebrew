#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/object_prototype.h" /* NOLINT(readability-duplicate-include): native MSVC needs OBJECT_PROTOTYPE. */
#include "Develop/DieGildeAddOn/game/spiel.h"
#pragma pack(1)
/* SIZE 0x41 */
struct rec {
	char pad0[0x36];
	unsigned short level;
	char pad38[9];
};
#pragma pack()

/* SIZE 0x21c */
struct house {
	unsigned short id;
	unsigned char type;
	char pad3;
	int handle;
	char pad8[0x174];
	char* who;
	char pad180[0x9c];
};

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/entity_record.h"

int gm_CompareGameTime(pos14_7f4c00* first_time, pos14_7f4c00* second_time);

unsigned short gm_RandomMod(unsigned short);
int cm_SendSellObjekt(int, int, int, int, unsigned char, int);
void io_FormatTextBuffer(char*, int, ...);
void he_MessageBoxQuickjump(int, int, char*, int, int, int, int, int, char*);
#include "Develop/DieGildeAddOn/game/he_action.h"
void he_FreeAction(char*);

/* ADDRESS: GOLDDETL 0x00558780 */
/* ADDRESS: GOLDDE 0x0056a170 */
void he_RunSuchen(char* e)
{
	BUILDING_RECORD* r;
	char buf[0x200];
	OBJECT_PROTOTYPE* p;
	int amt;
	int i;

	switch (((HE_ACTION_RECORD*) e)->action_state) {
	case 0:
		((HE_ACTION_RECORD*) e)->action_state = ((HE_ACTION_RECORD*) e)->action_state + 1;
		return;
	case 1:
		if (((HE_ACTION_RECORD*) e)->f_14 == 0 && ((HE_ACTION_RECORD*) e)->f_18 == 0) {
			break;
		}
		if (gm_CompareGameTime((pos14_7f4c00*) (e + 0x52), &gm_GameTime) >= 0) {
			return;
		}
		gm_ResolveEntityById((void**) (&r), 0, 0, ((HE_ACTION_RECORD*) e)->f_b0);
		if (r == 0) {
			((HE_ACTION_RECORD*) e)->action_state = -1;
			return;
		}
		p = &((OBJECT_PROTOTYPE*) lpObjektePROT)[((HE_ACTION_RECORD*) e)->f_ac.u16];
		amt = (gm_RandomMod((p->value_036 * 40)) + p->value_036 * 40) *
			  (((HE_ACTION_RECORD*) e)->f_18 + ((HE_ACTION_RECORD*) e)->f_14);
		cm_SendSellObjekt(
			((HE_ACTION_RECORD*) e)->f_b4.s32,
			-1,
			((HE_ACTION_RECORD*) e)->f_ac.u16,
			amt,
			gm_ActiveTownIndex,
			0
		);
		io_FormatTextBuffer(buf, 0x1bb8, ((HE_ACTION_RECORD*) e)->f_ac.u16 * 2 + 0x9a8, r, amt);
		he_MessageBoxQuickjump(
			(*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[r->slot_index.u16].entity_id),
			-1,
			buf,
			0,
			0x5f1,
			r->entity_id.s32,
			-1,
			0,
			"_NACHRICHTEN_HS_08"
		);
		for (i = 0; i < 768; i++) {
			if ((*(char**) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].assigned_action) == e) {
				((
					void (*)(char*, int, int, int)
				) he_AssignActionSlot)((char*) r, 0, (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_index), 0);
			}
		}
		he_FreeAction(e);
		return;
	case -2:
	case -1:
		for (i = 0; i < 768; i++) {
			if ((*(char**) &((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].assigned_action) == e) {
				((void (*)(char*, int, int, int))
					 he_AssignActionSlot)(0, 0, (*&((ENTITY_RECORD_VIEW*) gm_EntitySlotTable)[i].entity_index), 0);
			}
		}
		break;
	default:
		return;
	}
	he_FreeAction(e);
}
