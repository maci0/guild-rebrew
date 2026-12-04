#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
BUILDING_RECORD* __cdecl gm_StartFilteredEntitySearch(int, int, int);
char* __cdecl gm_FindBuildingOwner(char*);
void __cdecl io_FormatTextBuffer(char*, int, ...);
void __cdecl fcn_00545e80(int, int, char*, int, int, int, int, int, int);
void __cdecl cm_RequestChangeBits(int, int, int, int, int);
void __cdecl he_FreeAction(char*);
#include "Develop/DieGildeAddOn/game/entity_record.h"
/* ADDRESS: GOLDTL 0x00563cc0 */
/* ADDRESS: GOLDDE 0x00549e70 */
void __cdecl he_RunSetGebUpgrade(char* action)
{
	char buf[0x400];
	ENTITY_SLOT* rec;
	int i;
	BUILDING_RECORD* ent;
	char* p;
	char* e;
	int mode;
	int state;

	state = ((HE_ACTION_RECORD*) action)->f_70;
	mode = 0x5f6;
	if (state < -2) {
		return;
	}
	if (state >= 0) {
		if (state != 0) {
			return;
		}
		ent = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (ent != 0) {
			p = gm_FindBuildingOwner((char *) ent);
			if (p != 0) {
				if (((ENTITY_SLOT*) p)->f_1b4.u8 & 1) {
					mode = 0x60b;
				}
			}
			rec = (ENTITY_SLOT*) (gm_EntitySlotTable + (((HE_ACTION_RECORD*) action)->house) * 0x21c);
			if (rec->entity_state.u8 == 6) {
				io_FormatTextBuffer(buf, 0x17e7, ent);
				fcn_00545e80(((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[((HE_ACTION_RECORD*) action)->house].entity_id, ((ENTITY_RECORD_VIEW*)gm_EntitySlotTable)[((HE_ACTION_RECORD*) action)->house].entity_id,
					buf, 0, mode,
					ent->entity_id.s32, -1, 0, (int) "_NACHRICHTEN_HS_51");
			}
			if (rec->entity_state.u8 == 5 || rec->entity_state.u8 == 6) {
				i = 0;
				e = gm_EntitySlotTable + 2;
				do {
					int c;

					if ((*e == 6 || *e == 7) && i != rec->entity_index.u16) {
						c = (int) (ent->type.u8) * 14 + 0x49c;
						io_FormatTextBuffer(buf, 0x1c32,
							(int) (((HE_ACTION_RECORD*) action)->house),
							(int) (((HE_ACTION_RECORD*) action)->house), c);
						fcn_00545e80(*(int*) (e + 2), -1, buf, 0, 0x607,
							ent->entity_id.s32, -1, 0, (int) "_NACHRICHTEN_HS_52");
					}
					e += 0x21c;
					i++;
				} while ((int) e < (int) gm_EntitySlotTable + 0x65402);
			}
			cm_SendSetGebUpgrade(ent->entity_id.s32);
			cm_RequestChangeBits(ent->entity_id.s32, 0x5a, 2, 0, 0x40);
		}
		he_FreeAction(action);
	} else {
		BUILDING_RECORD* ne;

		ne = gm_StartFilteredEntitySearch(1, 1, ((HE_ACTION_RECORD*) action)->f_ac.s32);
		if (ne != 0) {
			cm_RequestChangeBits(ne->entity_id.s32, 0x5a, 2, 0, 0x40);
		}
		he_FreeAction(action);
	}
}
