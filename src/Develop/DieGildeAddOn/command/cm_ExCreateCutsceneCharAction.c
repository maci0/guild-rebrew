


#include <string.h>

#include "Develop/DieGildeAddOn/game/ch_action_record.h"
#include "Develop/DieGildeAddOn/game/ch_character_record.h"
char* __cdecl ch_FindCharacterByName(char*);
int __cdecl d3_GetContextIndex(int);
char* __cdecl ch_CreateAction(char*, int, int, int, int);

/* ADDRESS: GOLDDE 0x004ba3b0 */
int __cdecl cm_ExCreateCutsceneCharAction(char* x, char* out)
{
	char* a;
	char* b;
	char* o;

	b = 0;
	a = ch_FindCharacterByName(x + 0x10);
	if (a == 0)
		return 1;
	if (x[0x10] != 0)
		b = ch_FindCharacterByName(x + 0x30);
	if (out != 0) {
		o = ch_CreateAction(a, 0x2d, *(int*) (x + 0x28), *(int*) (x + 0x2c), d3_GetContextIndex(((CH_CHARACTER_RECORD*) a)->f_88));
		((CH_ACTION_RECORD*) o)->f_160 |= 2;
		if (b != 0) {
			strcpy(o + 0x114, x + 0x30);
			((CH_ACTION_RECORD*) o)->f_160 |= 8;
		}
		out[0] = 1;
		out[1] = 0;
		*(int*) (out + 6) = 0;
		return 0;
	}
	ch_CreateAction(a, 0x3a, *(int*) (x + 0x28), *(int*) (x + 0x2c), d3_GetContextIndex(((CH_CHARACTER_RECORD*) a)->f_88));
	return 0;
}
