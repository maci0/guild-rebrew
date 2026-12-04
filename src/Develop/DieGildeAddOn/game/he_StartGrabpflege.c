#include "Develop/DieGildeAddOn/game/building_record.h"
#include "Develop/DieGildeAddOn/game/he_action_record.h"
void __cdecl he_FreeAction(char*);

#include "Develop/client_types.h"
extern pos14_7f4c00 gm_GameTime;




unsigned short* __cdecl gm_LookupEntityRecordById(int);
BUILDING_RECORD* __cdecl gm_SearchTable67(int);
char* __cdecl gm_QueryEntities(int, int, int, int);
void __cdecl he_AssignActionSlot(char*, char*, int, char*);
void __cdecl gm_AddTime(pos14_7f4c00*, int, int, int);

/* ADDRESS: GOLDDE 0x0055fb50 */
void __cdecl he_StartGrabpflege(char* o)
{
	unsigned short* x;
	char* r;
	char* q;

	x = gm_LookupEntityRecordById(((HE_ACTION_RECORD*) o)->f_8c);
	if (x != 0) {
		r = gm_SearchTable67(((HE_ACTION_RECORD*) o)->f_10);
		if (r != 0) {
			q = gm_QueryEntities(((BUILDING_RECORD*) r)->f_5d.s32, 1, 0, 0xfd);
			he_AssignActionSlot(r, q, *x, o);
			((HE_ACTION_RECORD*) o)->f_ac.s32 = 0;
			((HE_ACTION_RECORD*) o)->f_b8 = 0x1fe;
			*(pos14_7f4c00*) (o + 0xbc) = gm_GameTime;
			*(pos14_7f4c00*) (o + 0x52) = gm_GameTime;
			((HE_ACTION_RECORD*) o)->f_70 = 0;
			gm_AddTime((pos14_7f4c00*) (o + 0x52), 0, 5, 0);
			return;
		}
	}
	he_FreeAction(o);
}
