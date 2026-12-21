/* clang-format off */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
#include "Develop/client_types.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
/* clang-format on */
extern pos14_7f4c00 gm_GameTime;
extern char str_cd2_Krieg_mp3[];
extern char str_cd1_RuestetEuch_mp3[];
extern char str_cd1_Flucht_mp3[];
extern char str_cd2_DerSeuchenzug_mp3[];
extern char str_cd2_AmKuehlenGrabe_mp3[];
extern char str_cutscenes_kampf_Kampf_Intro_Fluege_esc[];

unsigned short gm_RandomMod(int);
char* evt_LoadGfxScript(char*);

/* ADDRESS: GOLDDETL 0x004c0150 */
/* ADDRESS: GOLDDE 0x004d1e00 */
void cut_RunGfxCutscene(void)
{
	int r;
	char* p;

	d2_SuppressOverlay = 1;
	if (msx_MusicEnabled != 0) {
		r = gm_RandomMod(100);
		if (r < 20) {
			msx_OverrideMusicTrack(str_cd2_Krieg_mp3);
		}
		else if (r < 40) {
			msx_OverrideMusicTrack(str_cd1_RuestetEuch_mp3);
		}
		else if (r < 60) {
			msx_OverrideMusicTrack(str_cd1_Flucht_mp3);
		}
		else if (r < 80) {
			msx_OverrideMusicTrack(str_cd2_DerSeuchenzug_mp3);
		}
		else {
			msx_OverrideMusicTrack(str_cd2_AmKuehlenGrabe_mp3);
		}
	}
	main_LoopFlags = 0x7d6c6;
	d3_UpdateWeatherAndSkyBlend();
	d3_UpdateDaylightPhase(((char*) &gm_GameTime));
	p = evt_LoadGfxScript(str_cutscenes_kampf_Kampf_Intro_Fluege_esc);
	if (p != 0) {
		evt_RunScript(p);
		evt_WaitAndCancelScript(*(int*) (p + 0x100));
	}
	d2_SuppressOverlay = 0;
}
