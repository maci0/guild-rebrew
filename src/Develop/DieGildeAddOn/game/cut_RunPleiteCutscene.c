/* Pleite cutscene setup handler, 0x4e3020..0x4e32be (671 bytes).  Registered
 * with id 9 through cut_RegisterEventCallbacks at 0x4e72b9; frame is a 0x22D0-byte local
 * block with two `add esp,0x22D0; ret` exits at 0x4e329c/0x4e32a2 and
 * 0x4e32b8/0x4e32be. */

/* clang-format off */
#include "Develop/DieGildeAddOn/game/entity_slot.h"
/* clang-format on */
typedef struct {
	char path[0x100]; /* 0x18 sprintf path buffer */
	char msg[0x200];  /* 0x118 message buffer */
	char big[0x1fb8]; /* 0x318 work buffer */
} PLEITE_CUTSCENE_FRAME;

/* clang-format off */
#include "Develop/client_types.h"
#include "Develop/Units/Msx/msx.h"

#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* clang-format on */
extern void main_RunGameLoop(int skipBuildingInit);

ENTITY_SLOT* gm_LookupEntityRecordById(void* p);
void msx_StartMusicIfAllowed(char* s);
void d3_BlendSceneLightingPreset(int a, int b, float f, int c);
int evt_StartGfxScript(char* s, char* buf);
int cut_WaitForTimeoutOrInput(int a, int b, int c);
void d3snd_QueueSoundIfAllowed(int a, int b, char* s, int c, int d);
int io_FormatTextBuffer(char* buf, int a, int b);
int d2_ShowMessageBox(void* buf, int n);
void evt_StopScriptIfActive(void* h);
void cut_WaitForScript(void* h);
void d3snd_StopTrackedVoices(void);
void sb_ReleaseSampleBank(void* h);
void main_ExitToFrameHandler(int p);
void gm_LiquidateEntityAssets(void* a, void* b, int c);
void cut_RegisterEventCallbacks(void);
/* ADDRESS: GOLDTL 0x004e3020 */
/* ADDRESS: GOLDDETL 0x004cfa30 */
/* ADDRESS: GOLDDE 0x004e1700 */
/* ADDRESS: GOLD 0x004e1700 */
void cut_RunPleiteCutscene(void* arg)
{
	int table[6];
	PLEITE_CUTSCENE_FRAME f;
	ENTITY_SLOT* obj;
	int handle;
	int h2;
	int i;
	int state;
	int r;
	unsigned int mask;
	unsigned char flags;

	obj = (void*) gm_LookupEntityRecordById(*(void**) ((char*) arg + 0x34));
#if defined(REBREW_GOLD)
	mask = *(unsigned int*) 0x770ae4;
#elif defined(REBREW_GOLDDETL)
	mask = *(unsigned int*) 0x79cca4;
#else
	mask = *(unsigned int*) 0x7f4c04;
#endif
	i = 0;
	table[0] = 8;
	table[1] = 0xa;
	table[2] = 0xc;
	table[3] = 0xf;
	table[4] = 0x12;
	table[5] = 0x14;
	state = 6;
	cut_EventLoopFlags = 0x702c6;
	d2_SuppressOverlay = 1;
	mask &= 0xffff;
	while (i < 6) {
		if ((int) mask < table[i]) {
			state = i;
			break;
		}
		i++;
	}
	handle = sb_LoadLocalizedSampleBank("pleite.sbf", 1);
	msx_StartMusicIfAllowed("cd2\\DerSeuchenzug.mp3");
	cut_StartSceneCutscene("Pleite.ed3");
	d3_BlendSceneLightingPreset(state, 0, 1.0f, 1);
	d3_InterpolateSceneFog(0, 0, 0.0f);
	d3_InitSkyLayer("sky_dunkel_01");
	sprintf(f.path, "%i", state);
	h2 = evt_StartGfxScript("cutscenes\\pleite\\enter_Pleite.esc", f.path);
	r = cut_WaitForTimeoutOrInput(0x1770, 0, 0);
	if (r == 0) {
		d3snd_QueueSoundIfAllowed(-8, handle, "_PLEITE_HS", 0, 0);
		d3snd_QueueSoundIfAllowed(-8, handle, "_PLEITE_HS", 1, 2500);
		d3snd_QueueSoundIfAllowed(-8, handle, "_PLEITE_HS", 2, 500);
		r = cut_WaitForTimeoutOrInput(0x3e80, 0, 0);
		if (r == 0) {
			d3_CreateSceneRain(250);
			r = cut_WaitForTimeoutOrInput(0x2af8, 0, 0);
			if (r == 0) {
				d3snd_QueueSoundIfAllowed(-8, handle, "_PLEITE_HS", 3, 0x251c);
				d3snd_QueueSoundIfAllowed(-8, handle, "_PLEITE_HS", 4, 0x1194);
				d3snd_QueueSoundIfAllowed(-8, handle, "_PLEITE_HS", 5, 500);
				cut_WaitForTimeoutOrInput(0x5dc0, 0, 0);
			}
		}
	}
	flags = gm_ClientModeFlags;
	d2_SuppressOverlay = 0;
	if ((flags & 4) != 0) {
		io_FormatTextBuffer(f.msg, 0x3fda, obj->entity_index.u16);
	}
	else {
		io_FormatTextBuffer(f.msg, 0x1ab1, obj->entity_index.u16);
	}
	d2_ShowMessageBox(f.msg, 0);
	cut_FadeToBlack();
	evt_StopScriptIfActive((void*) h2);
	cut_WaitForScript((void*) h2);
	d3_DestroySkyLayer();
	d3_DestroySceneRain();
	cut_CleanupCutscene();
	d3snd_StopTrackedVoices();
	sb_ReleaseSampleBank((void*) handle);
	msx_RestoreMusicIfAllowed();
	flags = gm_ClientModeFlags;
	cut_StartTick = 0;
	if ((flags & 8) != 0) {
		obj->health.c = 0;
		main_ExitGameLoopFlag = 1;
		main_ExitToFrameHandler((int) main_RunGameLoop);
	}
	else {
		gm_LiquidateEntityAssets(obj, f.big, 0);
	}
}
