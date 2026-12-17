#include "Develop/DieGildeAddOn/game/script_flags.h"
extern int evt_GfxScriptStackDepth;
extern char* evt_GfxScriptStack[0x20];
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

void d3_SelectSceneContext(int, int);

/* Runs a script until it blocks, with the script pushed as the current one
 * for the duration. */
/* ADDRESS: GOLDTL 0x00429670 */
/* ADDRESS: GOLDDETL 0x00424090 */
void evt_RunGfxScript(char* s)
{
	int saved;
	char* c;

	saved = -1;
	evt_LastGfxScriptId = -1;
	if (evt_GfxScriptStackDepth < 0x20) {
		evt_GfxScriptStack[evt_GfxScriptStackDepth] = evt_CurrentScript;
		evt_GfxScriptStackDepth++;
	}
	evt_CurrentScript = s;
	if (*(int*) (s + 0x104) == -1 || *(int*) (s + 0x104) == evt_ActiveContextId || *(int*) (s + 0xc8c) != 0 ||
		(s[0x124] & evt_SCRIPT_EXIT_REQUESTED) || *(int*) &(((EVT_SCRIPT_RECORD*) (s))->skript_text_zeiger.p) == 0) {
		c = *(char**) (s + 0xc94);
		if (c != 0 && *(int*) (c + 0x30) != *(int*) (s + 0x104) && *(int*) (c + 0x2c) != *(int*) (s + 0x104)) {
			if (evt_GfxScriptStackDepth > 0) {
				evt_CurrentScript = evt_GfxScriptStack[--evt_GfxScriptStackDepth];
				evt_GfxScriptStack[evt_GfxScriptStackDepth] = 0;
			}
			return;
		}
		if (*(int*) (s + 0xc8c) != 0 || (s[0x124] & evt_SCRIPT_EXIT_REQUESTED)) {
			saved = d3_CurrentContextIndex;
			d3_SelectSceneContext(*(int*) (s + 0xc90), 1);
		}
		if (*(int*) (s + 0xc60) != 0) {
			evt_InvokeExternalCommand(s);
		}
		if (*(int*) (s + 0xc60) == 0) {
			do {
				evt_ExecuteStatements(s);
			} while (*(int*) (s + 0xc84) == 2 && (s[0x124] & evt_SCRIPT_RUNNING));
		}
		if (saved != -1) {
			d3_SelectSceneContext(saved, 1);
		}
	}
	if (evt_GfxScriptStackDepth > 0) {
		evt_CurrentScript = evt_GfxScriptStack[--evt_GfxScriptStackDepth];
		evt_GfxScriptStack[evt_GfxScriptStackDepth] = 0;
	}
}
