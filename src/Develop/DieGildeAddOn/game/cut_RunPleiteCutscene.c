/* Pleite cutscene setup handler, 0x4e3020..0x4e32be (671 bytes).  Registered
 * with id 9 through cut_RegisterEventCallbacks at 0x4e72b9; frame is a 0x22D0-byte local
 * block with two `add esp,0x22D0; ret` exits at 0x4e329c/0x4e32a2 and
 * 0x4e32b8/0x4e32be. */

#include "Develop/DieGildeAddOn/game/entity_slot.h"
typedef struct {
	char path[0x100];    /* 0x18 sprintf path buffer */
	char msg[0x200];     /* 0x118 message buffer */
	char big[0x1fb8];    /* 0x318 work buffer */
} PLEITE_CUTSCENE_FRAME;

#include "Develop/client_types.h"

extern pos14_7f4c00 gm_GameTime;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
extern unsigned char gm_ClientModeFlags;
extern char g_5438c0[];

ENTITY_SLOT* __cdecl gm_LookupEntityRecordById(void* p);
int __cdecl sb_LoadLocalizedSampleBank(char* s, int a);
void __cdecl msx_StartMusicIfAllowed(char* s);
void __cdecl cut_StartSceneCutscene(char* s);
void __cdecl d3_BlendSceneLightingPreset(int a, int b, float f, int c);
void __cdecl d3_InitSkyLayer(char* s);
int __cdecl evt_StartGfxScript(char* s, char* buf);
int __cdecl cut_WaitForTimeoutOrInput(int a, int b, int c);
void __cdecl d3snd_QueueSoundIfAllowed(int a, int b, char* s, int c, int d);
void __cdecl d3_CreateSceneRain(int a);
int __cdecl io_FormatTextBuffer(char* buf, int a, int b);
int __cdecl d2_ShowMessageBox(void* buf, int n);
void __cdecl cut_FadeToBlack(void);
void __cdecl evt_StopScriptIfActive(void* h);
void __cdecl cut_WaitForScript(void* h);
void __cdecl d3_DestroySkyLayer(void);
void __cdecl d3_DestroySceneRain(void);
void __cdecl cut_CleanupCutscene(void);
void __cdecl d3snd_StopTrackedVoices(void);
void __cdecl sb_ReleaseSampleBank(void* h);
void __cdecl msx_RestoreMusicIfAllowed(void);
void __cdecl main_ExitToFrameHandler(int p);
void __cdecl gm_LiquidateEntityAssets(void* a, void* b, int c);
void __cdecl cut_RegisterEventCallbacks(void);

/* ADDRESS: GOLDTL 0x004e3020 */
/* ADDRESS: GOLDDE 0x004cfa30 */
void __cdecl cut_RunPleiteCutscene(void* arg)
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
#if defined(REBREW_GOLDDE)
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
	d2_SuppressOverlay = 1;	mask &= 0xffff;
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
	} else {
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
		g_774954 = 1;
		main_ExitToFrameHandler(g_5438c0);
	} else {
		gm_LiquidateEntityAssets(obj, f.big, 0);
	}
}
