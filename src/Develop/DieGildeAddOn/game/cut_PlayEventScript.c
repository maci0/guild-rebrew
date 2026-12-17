#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"

EVT_SCRIPT_RECORD* evt_LoadGfxScript(int);
int evt_RunScript(void* script);

/* ADDRESS: GOLDTL 0x004e4470 */
/* ADDRESS: GOLDDETL 0x004d0e60 */
int cut_PlayEventScript(int a)
{
	EVT_SCRIPT_RECORD* p;

	p = 0;
	if (cut_SkipMode == 0) {
		p = (void*) evt_LoadGfxScript(a);
		if (p != 0) {
			evt_RunScript(p);
			return p->f_100;
		}
	}
	return 0;
}
