#include "Develop/DieGildeAddOn/game/evt_script_record.h"
extern char* evt_CurrentScript;

#define POS (((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p)
#define BASE (((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_basis.p)
#define LEN (((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_laenge)

/* ADDRESS: GOLDDETL 0x00420e80 */
/* ADDRESS: GOLDDE 0x00427b90 */
int evt_SkipBlock(char dir)
{
	int depth;

	depth = 0;
	if (dir == 1) {
		while (POS < BASE + LEN) {
			if (*POS == '{') {
				depth++;
			}
			else if (*POS == '}') {
				depth--;
				if (depth <= 0) {
					POS++;
					return 1;
				}
			}
			POS++;
		}
	}
	else if (dir == 2) {
		while (POS >= BASE) {
			if (*POS == '{') {
				depth--;
				if (depth <= 0) {
					return 1;
				}
				depth--;
			}
			else if (*POS == '}') {
				depth++;
			}
			POS--;
		}
	}
	return 0;
}
