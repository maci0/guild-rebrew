
#include "../command/command_internal.h"
#include "Develop/DieGildeAddOn/game/ch_action.h"
#include "Develop/DieGildeAddOn/game/ch_queue.h"

/* Name inferred from the task allocation and animation callback. */


/* ADDRESS: GOLDDE 0x004056b0 */
char* __cdecl CreateAnimationEvent(char* owner, char* name)
{
	unsigned char* obj;
	char* d;
	char* s;

	obj = (unsigned char*) ch_NewAction(owner);
	if (obj == 0) {
		return 0;
	}
	{
		s = name;
		*(char**) (obj + 0x14) = owner;
		d = (char*) obj + 0xf0;
		*(int*) (obj + 0xc) = 0;
		*(void (__cdecl**)(char*)) obj = ch_RunAnimationEvent;
		obj[9] = 0x2f;
		*(int*) (obj + 0x28) = 0;
		obj[0x10] = 0;
		while ((*d++ = *s++) != 0) {
		}
	}
	return (char*) obj;
}
