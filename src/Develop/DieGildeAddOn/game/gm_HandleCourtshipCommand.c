#include "Develop/DieGildeAddOn/game/game_player.h"

#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(int entityId);
int __cdecl d2_RunCourtshipDialog(int entity, int* request);
HE_ACTION_RECORD* __cdecl he_StartHandlungSearch(int mode, int ownerId, int actionType);
HE_ACTION_RECORD* __cdecl he_fn_Handlung(void);
void __cdecl io_FormatTextBuffer(char* buf, int fmt, int arg);

#if defined(REBREW_GOLDDE)
#define COURTSHIP_PLAYER_BASE 0x79cd44
#define COURTSHIP_FALLBACK_FORMAT 0x623dd8
#elif defined(REBREW_GOLD)
#define COURTSHIP_PLAYER_BASE 0x770b84
#define COURTSHIP_FALLBACK_FORMAT 0x5f8318
#else
#define COURTSHIP_PLAYER_BASE 0x7f4ca4
#define COURTSHIP_FALLBACK_FORMAT 0x679060
#endif

/* ADDRESS: GOLD 0x004f4e20 */
/* ADDRESS: GOLDTL 0x004f7210 */
/* ADDRESS: GOLDDE 0x004e2ff0 */
int __cdecl gm_HandleCourtshipCommand(int entity, int* command)
{
	HE_ACTION_RECORD* e;
	ENTITY_SLOT* s;
	ENTITY_SLOT* p;
	int r;

	if ((*command == 3 || *command == 1)
	    && (*(int*) (entity + 0x5c) == -1
	        || ((s = gm_LookupEntityRecordById(*(int*) (entity + 0x5c))) != 0
	            && (s->health.c == 0 || s->entity_state.c == 0x0f)))) {
		r = 2;
		if (*command == 3) {
			r = d2_RunCourtshipDialog(entity, command) | 2;
		} else if (*command == 1 && *(char*) (entity + 2) == 6) {
			for (e = he_StartHandlungSearch(1, 0, 0x41); e != 0; e = he_fn_Handlung()) {
				if (e->f_ac.s32 == *(int*) (gm_LocalPlayerSlot * 0x21c + COURTSHIP_PLAYER_BASE)) {
					p = gm_LookupEntityRecordById(e->f_b0);
					io_FormatTextBuffer((char*) command + 0x14, 0x1ce2, p->entity_index.u16);
					return r;
				}
			}
			io_FormatTextBuffer((char*) command + 0x14, COURTSHIP_FALLBACK_FORMAT, 0x1ce1);
		}
		return r;
	}
	return 1;
}
