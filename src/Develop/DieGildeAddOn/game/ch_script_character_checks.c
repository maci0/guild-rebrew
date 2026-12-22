extern char evt_CurrentScript[];
#include "Develop/DieGildeAddOn/game/ch_script.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"

#include <string.h>
void evt_LogScriptError(void*, int, char*);

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x0040cf10 */
int CharacterSitsDown(char** object)
{
	unsigned char* p;

	p = (unsigned char*) *object;
	if (p == 0) {
		evt_LogScriptError(
			*(void**) &evt_CurrentScript,
			*(int*) &(((EVT_SCRIPT_RECORD*) ((char*) *(void**) &evt_CurrentScript))->skript_text_zeiger.p),
			"CharacterSitsDown(): invalid character"
		);
		return 0;
	}
	if ((p[0x8c] >> 4) & 1) {
		return 1;
	}
	return 0;
}
#endif

/* ADDRESS: GOLDDETL 0x0040cf50 */
/* ADDRESS: GOLD 0x0040d220 */
/* ADDRESS: GOLDDE 0x0040d220 */
int FindInCharacterName(char** character, int* needle)
{
	char* p;

	p = *character;
	if (p == 0) {
		evt_LogScriptError(
			*(void**) &evt_CurrentScript,
			*(int*) &(((EVT_SCRIPT_RECORD*) ((char*) *(void**) &evt_CurrentScript))->skript_text_zeiger.p),
			"FindInCharacterName(): invalid character"
		);
		return 0;
	}
	return strstr(p + 8, (char*) *needle) != 0;
}
