#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d3/d3_object.h"

void __cdecl main_ApplyAllSettings(void)
{
	d3_ApplyGraphicsOptions();
	msx_ApplyAudioSettings();
	gm_ApplyGameSettings();
}
