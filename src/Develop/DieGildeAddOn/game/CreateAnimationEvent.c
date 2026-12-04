
#include "../command/command_internal.h"
#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/DieGildeAddOn/game/ch_queue.h"

/* Name inferred from the task allocation and animation callback. */


#include "Develop/DieGildeAddOn/game/ch_action_record.h"
/* ADDRESS: GOLDDE 0x004056b0 */
char* __cdecl CreateAnimationEvent(char* owner, char* name)
{
	CH_ACTION_RECORD* obj;
	char* d;
	char* s;

	obj = (CH_ACTION_RECORD*) ch_NewAction(owner);
	if (obj == 0) {
		return 0;
	}
	{
		s = name;
		obj->besitzer = owner;
		d = (char*) obj + 0xf0;
		obj->zustand = 0;
		*(void (__cdecl**)(char*)) obj = ch_RunAnimationEvent;
		obj->art.u8 = 0x2f;
		obj->naechste.s32 = 0;
		obj->merkmale.u8 = 0;
		while ((*d++ = *s++) != 0) {
		}
	}
	return (char*) obj;
}
