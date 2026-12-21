#include "Develop/DieGildeAddOn/game/evt_script_record.h"
extern char* evt_CurrentScript;

/* ADDRESS: GOLDDETL 0x00420e10 */
/* ADDRESS: GOLDDE 0x00427b20 */
int evt_SeekSemicolon(void)
{
	while (((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p <
		   (char*) (((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_laenge +
					(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_basis.s32))) {
		if (*((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p == ';') {
			(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p)++;
			return 1;
		}
		(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p)++;
	}
	return 0;
}
