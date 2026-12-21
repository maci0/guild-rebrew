#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"

void evt_ReadToken(char* pos, void* t);
void evt_SeekSemicolon(void);

/* ADDRESS: GOLDDETL 0x00422000 */
/* ADDRESS: GOLDDE 0x00428d10 */
int evt_TrySkipIfFalseBlock(void)
{
	int buf[0x19];
	char* g;
	char* x;

	g = evt_CurrentScript;
	x = *(char**) (g + 0xc28);
	if (*(int*) (x + *(int*) (x + 8) * 16 + 0x44) != 0) {
		evt_ReadToken(((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.p, buf);
		if (buf[0] == 0xa && buf[1] == 4) {
			evt_SkipBlock(1);
			return 0;
		}
		evt_SeekSemicolon();
	}
	return 0;
}
