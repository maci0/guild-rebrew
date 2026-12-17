/* clang-format off */
#include <stdio.h>
#include <string.h>
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

/* SIZE 0x84 */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/script_flags.h"
/* clang-format on */
struct log_428230 {
	int shown;
	char text[0x80];
};

extern int evt_ScriptErrorCount;
extern void* evt_ScriptErrorLog;

int evt_FindDefinition(char*, const char*);
void evt_LogScriptError(char*, int, const char*);
void evt_EnterFunction(char*, int);

/* Starts a loaded script at its main entry point and logs the start. */
/* ADDRESS: GOLD 0x004299a0 */
/* ADDRESS: GOLDTL 0x00428230 */
/* ADDRESS: GOLDDETL 0x00422c90 */
int evt_RunScript(char* script)
{
	int entry;
	char msg[0x200];

	if (script == 0) {
		return 0;
	}
	if (evt_ParseScript(script) == 0) {
		evt_FreeScript(script);
		return 0;
	}
	entry = evt_FindDefinition(script, "main");
	if (entry == 0) {
		evt_LogScriptError(script, entry, "evt_RunScript:No entrypoint(main) found in script...");
		return 0;
	}
	evt_EnterFunction(script, entry);
	*(int*) (script + 0x124) |= evt_SCRIPT_RUNNING;
	*(int*) (script + 0xc84) = 0;
	*(char**) (script + 0xc28) = script + 0x128;
	sprintf(msg, "Run script: %s", script);
	strncpy(((struct log_428230*) evt_ScriptErrorLog)[evt_ScriptErrorCount].text, msg, 0x7f);
	((struct log_428230*) evt_ScriptErrorLog)[evt_ScriptErrorCount].shown = 0;
	evt_ScriptErrorCount++;
	if (evt_ScriptErrorCount > 0x1e) {
		evt_ScriptErrorCount = 0;
	}
	return 1;
}
