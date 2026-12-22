extern char evt_CurrentScript[];
#include "Develop/DieGildeAddOn/game/ch_script.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#if !defined(REBREW_GOLD)
int d3_FindSceneObject(int rootObj, int flags, int matchPtr, int matchName);
#endif
#include "Develop/Units/d3/d3_gold_scene_lookup.h"
void evt_LogScriptError(void*, int, char*);

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDDETL 0x0040cd00 */
int CharacterSitting(char** object)
{
	unsigned char* p;

	p = (unsigned char*) *object;
	if (p == 0) {
		evt_LogScriptError(
			*(void**) &evt_CurrentScript,
			*(int*) &(((EVT_SCRIPT_RECORD*) ((char*) *(void**) &evt_CurrentScript))->skript_text_zeiger.p),
			"CharacterSitting(): invalid character"
		);
		return 0;
	}
	if ((p[0x8c] >> 4) & 1) {
		return 1;
	}
	return 0;
}
#endif

/* ADDRESS: GOLDDETL 0x0040cd40 */
/* ADDRESS: GOLD 0x0040d010 */
/* ADDRESS: GOLDDE 0x0040d010 */
int GetCharacterSubObjectHandle(char** character, int* selector)
{
	char* p;

	p = *character;
	if (p == 0) {
		evt_LogScriptError(
			*(void**) &evt_CurrentScript,
			*(int*) &(((EVT_SCRIPT_RECORD*) ((char*) *(void**) &evt_CurrentScript))->skript_text_zeiger.p),
			"GetCharacterSubObjectHandle(): invalid character"
		);
		return 0;
	}
	return (int) d3_FindSceneObject(*(int*) (p + 0x34), 0x140, 0, *selector);
}
