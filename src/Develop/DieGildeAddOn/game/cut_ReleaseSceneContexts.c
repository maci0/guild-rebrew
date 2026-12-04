


extern char g_68d00c[];
extern char str_empty[];
#include "Develop/DieGildeAddOn/game/game_data.h"

void cut_FadeToBlack(void);
void sb_StopVoice(int, int);
void sb_ReleaseSampleBank(int);
void d2_DestroyForm(int);
void evt_StopScriptIfActive(int);
int evt_StartGfxScript(char*, char*);
void cut_WaitForScript(int);
void cut_CleanupCutscene(void);
void msx_RestoreMusicIfAllowed(void);

/* ADDRESS: GOLDDE 0x004cea00 */
int cut_ReleaseSceneContexts(int* scene)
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
	scene[0] = evt_StartGfxScript(g_68d00c, str_empty);
	cut_WaitForScript(scene[0]);
	scene[0] = -1;
	scene[1] = -1;
	cut_StartTick = 0;
	cut_CleanupCutscene();
	msx_RestoreMusicIfAllowed();
	d2_SuppressOverlay = 0;
	return 1;
}
