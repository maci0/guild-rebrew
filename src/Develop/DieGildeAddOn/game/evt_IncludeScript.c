/* SIZE 0x64 */
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/script_token_kinds.h"
typedef struct {
	int type;
	char text[0x60];
} Token;

extern char* evt_CurrentScript;
char* evt_LoadGfxScript(const char* name);
void evt_LogScriptError(char* g, char* pos, const char* msg);
int evt_RequestScriptExit(char* c);

/* ADDRESS: GOLDDETL 0x00421ee0 */
/* ADDRESS: GOLDDE 0x00428bf0 */
void evt_IncludeScript(void)
{
	Token tok;
	char* s;
	int i;

	evt_ReadToken(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p, &tok);
	if (tok.type == evt_TOKEN_STRING) {
		s = evt_LoadGfxScript(tok.text);
		if (s != 0) {
			evt_ParseScript(s);
			for (i = 0; i < 8; i++) {
				if (((char**) (evt_CurrentScript + 0xc3c))[i] == 0) {
					((char**) (evt_CurrentScript + 0xc3c))[i] = s;
					return;
				}
			}
			return;
		}
		evt_LogScriptError(
			evt_CurrentScript,
			((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p,
			"Error including the script!"
		);
		evt_RequestScriptExit(evt_CurrentScript);
		return;
	}
	evt_LogScriptError(
		evt_CurrentScript,
		((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p,
		"Wrong include parameter!"
	);
	evt_RequestScriptExit(evt_CurrentScript);
}
