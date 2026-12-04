#include "Develop/Units/Msx/msx.h"
extern char str_cutscenes_hochzeit_hochzeit_exit_esc[];
extern char str_empty[];
#include "Develop/DieGildeAddOn/game/game_data.h"

void __cdecl sb_StopVoice(int, int);
void __cdecl sb_ReleaseSampleBank(int);
void __cdecl d2_DestroyForm(int);
void __cdecl evt_StopScriptIfActive(int);
int __cdecl evt_StartGfxScript(char*, char*);
void __cdecl cut_WaitForScript(int);

/* ADDRESS: GOLDDE 0x004cea00 */
int __cdecl cut_ReleaseSceneContexts(int* scene)
{
	cut_FadeToBlack();
	if (scene[3] != 0)
		sb_StopVoice(scene[3], 0);
	scene[3] = 0;
	sb_ReleaseSampleBank(scene[2]);
	if (scene[1] != -1)
		d2_DestroyForm(scene[1]);
	if (scene[0] != -1)
		evt_StopScriptIfActive(scene[0]);
	scene[0] = evt_StartGfxScript(str_cutscenes_hochzeit_hochzeit_exit_esc, str_empty);
	cut_WaitForScript(scene[0]);
	scene[0] = -1;
	scene[1] = -1;
	cut_StartTick = 0;
	cut_CleanupCutscene();
	msx_RestoreMusicIfAllowed();
	d2_SuppressOverlay = 0;
	return 1;
}
