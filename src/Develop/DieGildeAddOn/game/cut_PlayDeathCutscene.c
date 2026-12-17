#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/Msx/msx.h"
extern char str_GLOCKEN_r[10];
extern char str_Sky_Schoen_02[14];
extern char str_TOD_HS[8];
extern char str_Tod_ed3[8];
extern char str_cd2_AmKuehlenGrabe_mp3[23];
extern int d2_SuppressOverlay;
extern volatile int gm_GameTicks;
extern char str_empty[];
#if defined(REBREW_GOLDDETL)
#define DEATH_TIME_WORD 0x79cca4
#define DEATH_SAMPLE_BANK 0x637900
#define DEATH_SCRIPT_NAME 0x6378cc
#define DEATH_DIALOG_ARGUMENT 0x1450d48
#define DEATH_FRAME_CALLBACK 0x52a150
#else
#define DEATH_TIME_WORD 0x7f4c04
#define DEATH_SAMPLE_BANK 0x68d2d0
#define DEATH_SCRIPT_NAME 0x68d29c
#define DEATH_DIALOG_ARGUMENT 0x14abde8
#define DEATH_FRAME_CALLBACK 0x5438c0
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
/* TOD cutscene setup handler, 0x4e2b70..0x4e301e (1199 bytes).  Registered
 * with id 8 through cut_RegisterEventCallbacks at 0x4e7299; frame is a 0x23EC-byte local
 * block (single `add esp,0x23EC; ret` exit at 0x4e3018/0x4e301e). */

ENTITY_SLOT* gm_LookupEntityRecordById(int);
void msx_StartMusicIfAllowed(char* s);
void d3_InitSkyLayer(char* s);
void d3_BlendSceneLightingPreset(int a, int b, float f, int c);
int evt_StartGfxScript(char* s, void* p);
int cut_WaitForTimeoutOrInput(int a, int b, int c);
void d3snd_QueueSoundIfAllowed(int a, int b, char* s, int c, int d);
void main_RunFrameLoop(int handler_fn, int flags);
void sb_PlayVoice(int a, char* s, int b, int c, int d, int e, int f);
int gm_CountChildren(void* p, void* buf);
void io_FormatTextBuffer(char* buf, ...);
int d2_ShowMessageBox(void* buf, int n);
void d2_RunStammbaumDialog(int a, int b, int c, int d);
void cm_BeginPacketFieldDelta(void* a, int b);
void cm_AppendPacketFieldDelta(int a, int b, int c, void* p);
void cm_RequestChangeAttribute(void);
void cm_RequestChangeBits(int entityId, int offset, int size, int setMask, int clearMask);
void main_ExitToFrameHandler(int p);
void gm_LiquidateEntityAssets(void* a, void* b, int c);
void evt_StopScriptIfActive(void* h);
void cut_WaitForScript(void* h);
void d3snd_StopTrackedVoices(void);
void sb_ReleaseSampleBank(void* h);

/* ADDRESS: GOLDTL 0x004e2b70 */
/* ADDRESS: GOLDDETL 0x004cf580 */
void cut_PlayDeathCutscene(void* arg)
{
	float fog_blend_or_packet_value;
	int yslot;
	int xslot;
	int timing_thresholds[6];
	char buf1[0x400];
	char buf2[0x1fb8];
	ENTITY_SLOT* obj;
	int sample_bank;
	int i;
	int state;
	int fog_start_tick;
	int r;
	int entity_index;
	unsigned int mask;

	obj = (void*) gm_LookupEntityRecordById(*(int*) ((char*) arg + 0x34));
	mask = *(unsigned int*) DEATH_TIME_WORD;
	i = 0;
	timing_thresholds[0] = 8;
	timing_thresholds[1] = 0xa;
	timing_thresholds[2] = 0xc;
	timing_thresholds[3] = 0xf;
	timing_thresholds[4] = 0x12;
	timing_thresholds[5] = 0x14;
	state = 6;
	cut_EventLoopFlags = 0x702c6;
	d2_SuppressOverlay = 1;
	mask &= 0xffff;
	while (i < 6) {
		if ((int) mask < timing_thresholds[i]) {
			state = i;
			break;
		}
		i++;
	}
	msx_StartMusicIfAllowed(str_cd2_AmKuehlenGrabe_mp3);
	sample_bank = sb_LoadLocalizedSampleBank((char*) DEATH_SAMPLE_BANK, 1);
	cut_StartSceneCutscene(str_Tod_ed3);
	d3_InitSkyLayer(str_Sky_Schoen_02);
	d3_BlendSceneLightingPreset(state, 0, 1.0f, 1);
	d3_InterpolateSceneFog(0, 0, 0.0f);
	xslot = evt_StartGfxScript((char*) DEATH_SCRIPT_NAME, str_empty);
	r = cut_WaitForTimeoutOrInput(3000, 0, 0);
	if (r == 0) {
		d3snd_QueueSoundIfAllowed(-8, sample_bank, str_TOD_HS, 0, 0);
		d3snd_QueueSoundIfAllowed(-8, sample_bank, str_TOD_HS, 2, 4000);
		d3snd_QueueSoundIfAllowed(-8, sample_bank, str_TOD_HS, 3, 3000);
		d3snd_QueueSoundIfAllowed(-8, sample_bank, str_TOD_HS, 4, 2000);
		d3snd_QueueSoundIfAllowed(-8, sample_bank, str_TOD_HS, 5, 4000);
		d3snd_QueueSoundIfAllowed(-8, sample_bank, str_TOD_HS, 6, 500);
		state = cut_WaitForTimeoutOrInput(0x2af8, 0, 0);
		if (state == 0) {
			fog_start_tick = gm_GameTicks;
			while (*(volatile unsigned int*) &gm_GameTicks < (unsigned int) (fog_start_tick + 0x339) && state == 0) {
				main_RunFrameLoop(0, cut_EventLoopFlags);
				if (io_RightButtonReleased != 0) {
					state = 1;
				}
				if ((float) (unsigned int) (gm_GameTicks - fog_start_tick) * (1.0f / 825.0f) < 1.0f) {
					fog_blend_or_packet_value =
						(float) (unsigned int) (gm_GameTicks - fog_start_tick) * (1.0f / 825.0f);
				}
				else {
					fog_blend_or_packet_value = 1.0f;
				}
				d3_InterpolateSceneFog(0, 1, fog_blend_or_packet_value);
			}
			d3_InterpolateSceneFog(0, 1, 1.0f);
			cut_WaitForTimeoutOrInput(0x2cec, 0, 0);
		}
	}
	sb_PlayVoice(0, str_GLOCKEN_r, 1, 0x3f, 0x7f, 0, 0);
	d2_SuppressOverlay = 0;
	r = gm_CountChildren(obj, &yslot);
	if (r != 0) {
		if ((obj->entity_flags.s32 & 1) == 0) {
			goto dialog_fallback;
		}
		if ((obj->entity_flags.s32 & 2) != 0) {
			goto dialog_fallback;
		}
		entity_index = obj->entity_index.u16;
		io_FormatTextBuffer(buf1, 0x40fb, 0x40f5, entity_index);
		if (d2_ShowMessageBox(buf1, 0x10) == 0) {
		dialog_fallback:
			d2_RunStammbaumDialog(
				*(int*) (gm_EntityIdField + 540 * gm_LocalPlayerSlot),
				0xa,
				*(int*) DEATH_DIALOG_ARGUMENT,
				cut_EventLoopFlags
			);
		}
		else {
			int alo;
			alo = 0;
			cm_BeginPacketFieldDelta(obj, obj->entity_id.s32);
			fog_blend_or_packet_value = 100.0f;
			cm_AppendPacketFieldDelta(4, 1, 0x1c, &fog_blend_or_packet_value);
			cm_AppendPacketFieldDelta(4, 1, 0x24, &alo);
#if !defined(REBREW_GOLDDETL)
			obj->health.c = 100;
#endif
			cm_RequestChangeAttribute();
			cm_RequestChangeBits(obj->entity_id.s32, 0x1cc, 4, 2, 0);
		}
	}
	else {
		if ((obj->entity_flags.s32 & 1) != 0 && (obj->entity_flags.s32 & 2) == 0) {
			float alo;
			*(int*) &fog_blend_or_packet_value = 0;
			alo = 100.0f;
			io_FormatTextBuffer(buf1, 0x40fc, 0x40f5, obj->entity_index.u16);
			d2_ShowMessageBox(buf1, 0x10);
			cm_BeginPacketFieldDelta(obj, obj->entity_id.s32);
			cm_AppendPacketFieldDelta(4, 1, 0x1c, &alo);
			cm_AppendPacketFieldDelta(4, 1, 0x24, &fog_blend_or_packet_value);
			cm_RequestChangeAttribute();
			cm_RequestChangeBits(obj->entity_id.s32, 0x1cc, 4, 2, 0);
#if !defined(REBREW_GOLDDETL)
			obj->health.c = 100;
#endif
		}
		else if ((gm_ClientModeFlags & 8) != 0) {
			obj->health.c = 0;
			main_ExitGameLoopFlag = 1;
			if (yslot != 0) {
				io_FormatTextBuffer(buf1, 0x1ab4);
			}
			else {
				io_FormatTextBuffer(buf1, 0x1ab3, obj->entity_index.u16);
			}
			d2_ShowMessageBox(buf1, 0);
			main_ExitToFrameHandler(DEATH_FRAME_CALLBACK);
		}
		else {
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
	sb_ReleaseSampleBank((void*) sample_bank);
	msx_RestoreMusicIfAllowed();
	cut_StartTick = 0;
}
