#include <stdio.h>
#include <string.h>

/* SIZE 0x84 */
struct log_425bf0 {
	int line;
	char text[0x80];
};

#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "client_script_runtime.h"
extern int evt_ScriptErrorCount;
extern void* evt_ScriptErrorLog;

/* Reports a script error: logs the message with its source line. */
/* ADDRESS: GOLDTL 0x00425bf0 */
/* ADDRESS: GOLDDETL 0x004206c0 */
/* ADDRESS: GOLDDE 0x004273d0 */
void evt_LogScriptError(char* s, unsigned int pos, const char* msg)
{
	int line;
	char buf[0x200];

	line = 0;
	if (s == 0) {
		s = evt_CurrentScript;
		pos = *(unsigned int*) &(((EVT_SCRIPT_RECORD*) (s))->skript_text_zeiger.p);
	}
	if (evt_CurrentScript != 0) {
		if (*(int*) &(((EVT_SCRIPT_RECORD*) (s))->skript_text_basis.p) != 0) {
			for (line = 0; line < *(int*) (s + 0xc2c); line++) {
				if ((*(unsigned int**) (s + 0xc30))[line] + *(int*) &(((EVT_SCRIPT_RECORD*) (s))->skript_text_basis.p) >
					pos) {
					break;
				}
			}
			if (line != 0) {
				sprintf(buf, "Line %i:%s", line, msg);
				goto log;
			}
		}
		sprintf(buf, "%s", msg);
	log:
		strncpy(((struct log_425bf0*) evt_ScriptErrorLog)[evt_ScriptErrorCount].text, buf, 0x7f);
		((struct log_425bf0*) evt_ScriptErrorLog)[evt_ScriptErrorCount].line = line;
		evt_ScriptErrorCount++;
		if (evt_ScriptErrorCount > 0x1e) {
			evt_ScriptErrorCount = 0;
		}
		sprintf(buf, "\"%s\" %s in Line: %i", evt_CurrentScript, msg, line);
	}
	else {
		sprintf(buf, "%s", msg);
		strncpy(((struct log_425bf0*) evt_ScriptErrorLog)[evt_ScriptErrorCount].text, buf, 0x7f);
		((struct log_425bf0*) evt_ScriptErrorLog)[evt_ScriptErrorCount].line = 0;
		evt_ScriptErrorCount++;
		if (evt_ScriptErrorCount > 0x1e) {
			evt_ScriptErrorCount = 0;
		}
		sprintf(buf, "%s in Line: %i", msg, 0);
	}
}
