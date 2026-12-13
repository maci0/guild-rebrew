#include "Develop/DieGildeAddOn/game/game_player.h"
#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"

ENTITY_SLOT* gm_LookupEntityRecordById(int entityId);
HE_ACTION_RECORD* he_StartHandlungSearch(int mode, int ownerId, int actionType);
HE_ACTION_RECORD* he_fn_Handlung(void);
void io_FormatTextBuffer(char* buf, int fmt, int arg);


/* ADDRESS: GOLD 0x004f4e20 */
/* ADDRESS: GOLDTL 0x004f7210 */
/* ADDRESS: GOLDDE 0x004e2ff0 */
int gm_HandleCourtshipCommand(int entity, int* command)
{
	HE_ACTION_RECORD* e;
	ENTITY_SLOT* s;
	ENTITY_SLOT* p;
	int r;

	switch (*command) {
	case 3:
	case 1:
		if (*(int*) (entity + 0x5c) == -1) {
			goto courtship_mid;
		}
		s = gm_LookupEntityRecordById(*(int*) (entity + 0x5c));
		if (s == 0) {
			goto courtship_fail;
		}
		if (s->health.c == 0) {
			goto courtship_mid;
		}
		if (s->entity_state.c == 0x0f) {
		}
		else {
			goto courtship_fail;
		}
	courtship_mid:
		r = 2;
		if (*command == 3) {
			r = d2_RunCourtshipDialog(entity, command) | 2;
		}
		else if (*command == 1 && *(char*) (entity + 2) == 6) {
			for (e = he_StartHandlungSearch(1, 0, 0x41); e != 0; e = he_fn_Handlung()) {
				if (e->f_ac.s32 == ((int*) gm_EntityIdField)[gm_LocalPlayerSlot * 135]) {
					p = gm_LookupEntityRecordById(e->f_b0);
					io_FormatTextBuffer((char*) command + 0x14, 0x1ce2, p->entity_index.u16);
					return r;
				}
			}
			io_FormatTextBuffer((char*) command + 0x14, (int) str_fmt_s, 0x1ce1);
		}
		return r;
	default:
		break;
	}
courtship_fail:
	return 1;
}
