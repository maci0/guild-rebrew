#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
extern int cut_SkipMode;

EVT_SCRIPT_RECORD* evt_LoadGfxScript(int);
int evt_RunScript(void* script);

/* ADDRESS: GOLDTL 0x004e4470 */
/* ADDRESS: GOLDDETL 0x004d0e60 */
/* ADDRESS: GOLDDE 0x004e2bf0 */
/* ADDRESS: GOLD 0x004e2bf0 */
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
