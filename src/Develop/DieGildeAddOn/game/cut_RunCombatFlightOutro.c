/* clang-format off */
#include "Develop/Units/Msx/client_sound.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */
extern char str_cutscenes_kampf_Kampf_outro_flug_esc[];

/* clang-format off */
#include "Develop/Units/Msx/msx.h"
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
/* clang-format on */
char* evt_LoadGfxScript(char*);

/* ADDRESS: GOLDDETL 0x004c0200 */
/* ADDRESS: GOLDDE 0x004d1eb0 */
void cut_RunCombatFlightOutro(void)
{
	char* p;

	if (tp_cut_CombatAmbientTrack != 0) {
		msx_StopAmbientTrack(tp_cut_CombatAmbientTrack);
	}
	main_LoopFlags = 0x7d6c6;
	d2_SuppressOverlay = 1;
	p = evt_LoadGfxScript(str_cutscenes_kampf_Kampf_outro_flug_esc);
	if (p != 0) {
		evt_RunScript(p);
		evt_WaitAndCancelScript(*(int*) (p + 0x100));
	}
	d2_SuppressOverlay = 0;
}
