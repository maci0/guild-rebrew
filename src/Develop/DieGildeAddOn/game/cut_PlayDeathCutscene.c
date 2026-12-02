#if defined(REBREW_GOLDDE)
#define DEATH_TIME_WORD 0x79cca4
#define DEATH_SCENE_FLAG 0x71b8e8
#define DEATH_MUSIC 0x63634c
#define DEATH_SAMPLE_BANK 0x637900
#define DEATH_SCENE_NAME 0x6378f8
#define DEATH_SKY_NAME 0x6378e8
#define DEATH_SCRIPT_NAME 0x6378cc
#define DEATH_SCRIPT_CONTEXT 0x65ef80
#define DEATH_TRACK_NAME 0x6378c4
#define DEATH_CLOCK 0x6612cc
#define DEATH_VOICE_NAME 0x6378b8
#define DEATH_ENTITY_ID_BASE 0x79cd44
#define DEATH_PLAYER_SLOT 0x71da90
#define DEATH_DIALOG_ARGUMENT 0x1450d48
#define DEATH_FRAME_CALLBACK 0x52a150
#else
#define DEATH_TIME_WORD 0x7f4c04
#define DEATH_SCENE_FLAG 0x7725c8
#define DEATH_MUSIC 0x68bd14
#define DEATH_SAMPLE_BANK 0x68d2d0
#define DEATH_SCENE_NAME 0x68d2c8
#define DEATH_SKY_NAME 0x68d2b8
#define DEATH_SCRIPT_NAME 0x68d29c
#define DEATH_SCRIPT_CONTEXT 0x6b5c60
#define DEATH_TRACK_NAME 0x68d294
#define DEATH_CLOCK 0x6b7fac
#define DEATH_VOICE_NAME 0x68d288
#define DEATH_ENTITY_ID_BASE 0x7f4ca4
#define DEATH_PLAYER_SLOT 0x774970
#define DEATH_DIALOG_ARGUMENT 0x14abde8
#define DEATH_FRAME_CALLBACK 0x5438c0
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* TOD cutscene setup handler, 0x4e2b70..0x4e301e (1199 bytes).  Registered
 * with id 8 through cut_RegisterEventCallbacks at 0x4e7299; frame is a 0x23EC-byte local
 * block (single `add esp,0x23EC; ret` exit at 0x4e3018/0x4e301e). */

int __cdecl gm_LookupEntityRecordById(int);
void __cdecl msx_StartMusicIfAllowed(char* s);
int __cdecl sb_LoadLocalizedSampleBank(char* s, int a);
void __cdecl cut_StartSceneCutscene(char* s);
void __cdecl d3_InitSkyLayer(char* s);
void __cdecl d3_BlendSceneLightingPreset(int a, int b, float f, int c);
int __cdecl evt_StartGfxScript(char* s, void* p);
int __cdecl cut_WaitForTimeoutOrInput(int a, int b, int c);
void __cdecl d3snd_QueueSoundIfAllowed(int a, int b, char* s, int c, int d);
void __cdecl main_RunFrameLoop(int a, int b);
void __cdecl sb_PlayVoice(int a, char* s, int b, int c, int d, int e, int f);
int __cdecl gm_CountChildren(void* p, void* buf);
void __cdecl io_FormatTextBuffer(char* buf, ...);
int __cdecl d2_ShowMessageBox(void* buf, int n);
void __cdecl d2_RunStammbaumDialog(int a, int b, int c, int d);
void __cdecl cm_BeginPacketFieldDelta(void* a, int b);
void __cdecl cm_AppendPacketFieldDelta(int a, int b, int c, void* p);
void __cdecl cm_RequestChangeAttribute(void);
void __cdecl cm_RequestChangeBits(int a, int b, int c, int d, int e);
void __cdecl main_ExitToFrameHandler(int p);
void __cdecl gm_LiquidateEntityAssets(void* a, void* b, int c);
void __cdecl cut_FadeToBlack(void);
void __cdecl evt_StopScriptIfActive(void* h);
void __cdecl cut_WaitForScript(void* h);
void __cdecl d3_DestroySkyLayer(void);
void __cdecl cut_CleanupCutscene(void);
void __cdecl d3snd_StopTrackedVoices(void);
void __cdecl sb_ReleaseSampleBank(void* h);
void __cdecl msx_RestoreMusicIfAllowed(void);

/* ADDRESS: GOLDTL 0x004e2b70 */
/* ADDRESS: GOLDDE 0x004cf580 */
void __cdecl cut_PlayDeathCutscene(void* arg)
{
	float f10;
	int yslot;
	int xslot;
	int w[6];
	char buf1[0x400];
	char buf2[0x1fb8];
	void* obj;
	int handle;
	int i;
	int state;
	int start;
	int r;
	int idxval;
	unsigned int mask;

	obj = (void*) gm_LookupEntityRecordById(*(int*) ((char*) arg + 0x34));
	mask = *(unsigned int*) DEATH_TIME_WORD;
	i = 0;
	w[0] = 8;
	w[1] = 0xa;
	w[2] = 0xc;
	w[3] = 0xf;
	w[4] = 0x12;
	w[5] = 0x14;
	state = 6;
	cut_EventLoopFlags = 0x702c6;
	*(int*) DEATH_SCENE_FLAG = 1;
	mask &= 0xffff;
	while (i < 6) {
		if ((int) mask < w[i]) {
			state = i;
			break;
		}
		i++;
	}
	msx_StartMusicIfAllowed((char*) DEATH_MUSIC);
	handle = sb_LoadLocalizedSampleBank((char*) DEATH_SAMPLE_BANK, 1);
	cut_StartSceneCutscene((char*) DEATH_SCENE_NAME);
	d3_InitSkyLayer((char*) DEATH_SKY_NAME);
	d3_BlendSceneLightingPreset(state, 0, 1.0f, 1);
	d3_InterpolateSceneFog(0, 0, 0.0f);
	xslot = evt_StartGfxScript((char*) DEATH_SCRIPT_NAME, (void*) DEATH_SCRIPT_CONTEXT);
	r = cut_WaitForTimeoutOrInput(3000, 0, 0);
	if (r == 0) {
		d3snd_QueueSoundIfAllowed(-8, handle, (char*) DEATH_TRACK_NAME, 0, 0);
		d3snd_QueueSoundIfAllowed(-8, handle, (char*) DEATH_TRACK_NAME, 2, 4000);
		d3snd_QueueSoundIfAllowed(-8, handle, (char*) DEATH_TRACK_NAME, 3, 3000);
		d3snd_QueueSoundIfAllowed(-8, handle, (char*) DEATH_TRACK_NAME, 4, 2000);
		d3snd_QueueSoundIfAllowed(-8, handle, (char*) DEATH_TRACK_NAME, 5, 4000);
		d3snd_QueueSoundIfAllowed(-8, handle, (char*) DEATH_TRACK_NAME, 6, 500);
		state = cut_WaitForTimeoutOrInput(0x2af8, 0, 0);
		if (state == 0) {
			start = *(int*) DEATH_CLOCK;
			while (*(volatile unsigned int*) DEATH_CLOCK < (unsigned int) (start + 0x339) && state == 0) {
				main_RunFrameLoop(0, cut_EventLoopFlags);
				if (io_RightButtonReleased != 0) {
					state = 1;
				}
				if ((float) (unsigned int) (*(int*) DEATH_CLOCK - start) * (1.0f / 825.0f) < 1.0f) {
					f10 = (float) (unsigned int) (*(int*) DEATH_CLOCK - start) * (1.0f / 825.0f);
				} else {
					f10 = 1.0f;
				}
				d3_InterpolateSceneFog(0, 1, f10);
			}
			d3_InterpolateSceneFog(0, 1, 1.0f);
			cut_WaitForTimeoutOrInput(0x2cec, 0, 0);
		}
	}
	sb_PlayVoice(0, (char*) DEATH_VOICE_NAME, 1, 0x3f, 0x7f, 0, 0);
	*(int*) DEATH_SCENE_FLAG = 0;
	r = gm_CountChildren(obj, &yslot);
	if (r != 0) {
		if ((*(int*) ((char*) obj + 0x1cc) & 1) == 0)
			goto dialog_fallback;
		if ((*(int*) ((char*) obj + 0x1cc) & 2) != 0)
			goto dialog_fallback;
		idxval = *(unsigned short*) obj;
		io_FormatTextBuffer(buf1, 0x40fb, 0x40f5, idxval);
		if (d2_ShowMessageBox(buf1, 0x10) == 0) {
		dialog_fallback:
			d2_RunStammbaumDialog(*(int*) (DEATH_ENTITY_ID_BASE + 540 * (unsigned short) *(unsigned short*) DEATH_PLAYER_SLOT), 0xa, *(int*) DEATH_DIALOG_ARGUMENT, cut_EventLoopFlags);
		} else {
			int alo;
			alo = 0;
			r = *(int*) ((char*) obj + 4);
			cm_BeginPacketFieldDelta(obj, r);
			f10 = 100.0f;
			cm_AppendPacketFieldDelta(4, 1, 0x1c, &f10);
			cm_AppendPacketFieldDelta(4, 1, 0x24, &alo);
			*(char*) ((char*) obj + 8) = 100;
			cm_RequestChangeAttribute();
			cm_RequestChangeBits(*(int*) ((char*) obj + 4), 0x1cc, 4, 2, 0);
		}
	} else {
		if ((*(int*) ((char*) obj + 0x1cc) & 1) != 0 && (*(int*) ((char*) obj + 0x1cc) & 2) == 0) {
			float alo;
			idxval = *(unsigned short*) obj;
			*(int*) &f10 = 0;
			alo = 100.0f;
			io_FormatTextBuffer(buf1, 0x40fc, 0x40f5, idxval);
			d2_ShowMessageBox(buf1, 0x10);
			cm_BeginPacketFieldDelta(obj, *(int*) ((char*) obj + 4));
			cm_AppendPacketFieldDelta(4, 1, 0x1c, &alo);
			cm_AppendPacketFieldDelta(4, 1, 0x24, &f10);
			cm_RequestChangeAttribute();
			cm_RequestChangeBits(*(int*) ((char*) obj + 4), 0x1cc, 4, 2, 0);
			*(char*) ((char*) obj + 8) = 100;
		} else if ((gm_ClientModeFlags & 8) != 0) {
			*(char*) ((char*) obj + 8) = 0;
			idxval = yslot;
			g_774954 = 1;
			if (idxval != 0) {
				io_FormatTextBuffer(buf1, 0x1ab4);
			} else {
				io_FormatTextBuffer(buf1, 0x1ab3, *(unsigned short*) obj);
			}
			d2_ShowMessageBox(buf1, 0);
			main_ExitToFrameHandler(DEATH_FRAME_CALLBACK);
		} else {
			gm_LiquidateEntityAssets(obj, buf2, 1);
			d2_ShowMessageBox(buf2, 0x10);
		}
	}
	cut_FadeToBlack();
	evt_StopScriptIfActive((void*) xslot);
	cut_WaitForScript((void*) xslot);
	d3_DestroySkyLayer();
	cut_CleanupCutscene();
	d3snd_StopTrackedVoices();
	sb_ReleaseSampleBank((void*) handle);
	msx_RestoreMusicIfAllowed();
	cut_StartTick = 0;
}
