#include "Develop/DieGildeAddOn/game/entity_slot.h"
#include "Develop/Units/Msx/msx.h"
extern char str_GLOCKEN_r[10];
extern char str_Sky_Schoen_02[14];
extern char str__TOD_HS[8];
extern char str_Tod_ed3[8];
extern char str_cd2_AmKuehlenGrabe_mp3[23];
extern int g_6b5c60;
#if defined(REBREW_GOLDDETL)
#define DEATH_TIME_WORD 0x79cca4
#define DEATH_SAMPLE_BANK 0x637900
#define DEATH_SCRIPT_NAME 0x6378cc
#define DEATH_DIALOG_ARGUMENT ((int) txt_TextEntries + 0x6ac8)
#define DEATH_FRAME_CALLBACK ((int) main_RunGameLoop)
#else
#define DEATH_TIME_WORD 0x7f4c04
#define DEATH_SAMPLE_BANK ((int) "tod.sbf")
#define DEATH_SCRIPT_NAME ((int) "cutscenes\\tod\\enter_TOD.esc")
#define DEATH_DIALOG_ARGUMENT ((int) txt_TextEntries + 0x6ac8)
#define DEATH_FRAME_CALLBACK ((int) main_RunGameLoop)
#endif
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d3/d3_object.h"
extern char* txt_TextEntries[];
extern void main_RunGameLoop(int skipBuildingInit);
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
void main_RunFrameLoop(int a, int b);
void sb_PlayVoice(int a, char* s, int b, int c, int d, int e, int f);
int gm_CountChildren(void* p, void* buf);
void io_FormatTextBuffer(char* buf, ...);
int d2_ShowMessageBox(void* buf, int n);
void d2_RunStammbaumDialog(int a, int b, int c, int d);
void cm_BeginPacketFieldDelta(void* a, int b);
void cm_AppendPacketFieldDelta(int a, int b, int c, void* p);
void cm_RequestChangeAttribute(void);
void cm_RequestChangeBits(int a, int b, int c, int d, int e);
void main_ExitToFrameHandler(int p);
void gm_LiquidateEntityAssets(void* a, void* b, int c);
void evt_StopScriptIfActive(void* h);
void cut_WaitForScript(void* h);
void d3snd_StopTrackedVoices(void);
void sb_ReleaseSampleBank(void* h);
/* ADDRESS: GOLDTL 0x004e2b70 */
/* ADDRESS: GOLD 0x004e1250 */
/* ADDRESS: GOLDDETL 0x004cf580 */
/* ADDRESS: GOLDDE 0x004e1250 */
void cut_PlayDeathCutscene(void* arg)
{
	int yslot;
	int xslot;
	int w[6];
	char buf1[0x400];
	char buf2[0x1fb8];
	ENTITY_SLOT* obj;
	int handle;
	int i;
	int state;
	int start;
	int r;
	int idxval;
	unsigned int mask;

	obj = (void*) gm_LookupEntityRecordById(*(int*) ((char*) arg + 0x34));
	mask = *(unsigned int*) DEATH_TIME_WORD;
	idxval = 0;
	i = 0;
	w[0] = 8;
	w[1] = 0xa;
	w[2] = 0xc;
	w[3] = 0xf;
	w[4] = 0x12;
	w[5] = 0x14;
	state = 6;
	cut_EventLoopFlags = 0x702c6;
	d2_SuppressOverlay = 1;
	mask &= 0xffff;
	while (i < 6) {
		if ((int) mask < w[i]) {
			state = i;
			break;
		}
		i++;
	}
	msx_StartMusicIfAllowed(str_cd2_AmKuehlenGrabe_mp3);
	handle = sb_LoadLocalizedSampleBank((char*) DEATH_SAMPLE_BANK, 1);
	cut_StartSceneCutscene(str_Tod_ed3);
	d3_InitSkyLayer(str_Sky_Schoen_02);
	d3_BlendSceneLightingPreset(state, idxval, 1.0f, 1);
	d3_InterpolateSceneFog(idxval, idxval, 0.0f);
	xslot = evt_StartGfxScript((char*) DEATH_SCRIPT_NAME, &g_6b5c60);
	state = cut_WaitForTimeoutOrInput(3000, idxval, idxval);
	if (state == 0) {
		d3snd_QueueSoundIfAllowed(-8, handle, str__TOD_HS, idxval, idxval);
		d3snd_QueueSoundIfAllowed(-8, handle, str__TOD_HS, 2, 4000);
		d3snd_QueueSoundIfAllowed(-8, handle, str__TOD_HS, 3, 3000);
		d3snd_QueueSoundIfAllowed(-8, handle, str__TOD_HS, 4, 2000);
		d3snd_QueueSoundIfAllowed(-8, handle, str__TOD_HS, 5, 4000);
		d3snd_QueueSoundIfAllowed(-8, handle, str__TOD_HS, 6, 500);
		state = cut_WaitForTimeoutOrInput(0x2af8, idxval, idxval);
	}
	if (state == 0) {
		float f10;
		start = gm_GameTicks;
		while (*(volatile unsigned int*) &gm_GameTicks < (unsigned int) (start + 0x339) && state == 0) {
			main_RunFrameLoop(0, cut_EventLoopFlags);
			if (io_RightButtonReleased != 0) {
				state = 1;
			}
			if ((float) (unsigned int) (gm_GameTicks - start) * (1.0f / 825.0f) < 1.0f) {
				f10 = (float) (unsigned int) (gm_GameTicks - start) * (1.0f / 825.0f);
			}
			else {
				f10 = 1.0f;
			}
			d3_InterpolateSceneFog(0, 1, f10);
		}
		d3_InterpolateSceneFog(0, 1, 1.0f);
		cut_WaitForTimeoutOrInput(0x2cec, 0, 0);
	}
	idxval = 0;
	sb_PlayVoice(idxval, str_GLOCKEN_r, 1, 0x3f, 0x7f, idxval, idxval);
	d2_SuppressOverlay = idxval;
	r = gm_CountChildren(obj, &yslot);
	if (r != 0) {
		r = 0;
		if ((obj->entity_flags.s32 & 1) != 0 && (obj->entity_flags.s32 & 2) == 0) {
			idxval = obj->entity_index.u16;
			io_FormatTextBuffer(buf1, 0x40fb, 0x40f5, idxval);
			r = d2_ShowMessageBox(buf1, 0x10);
		}
		if (r == 0) {
			d2_RunStammbaumDialog(
				*(int*) (gm_EntityIdField + 540 * gm_LocalPlayerSlot),
				0xa,
				*(int*) DEATH_DIALOG_ARGUMENT,
				cut_EventLoopFlags
			);
		}
		else {
			float f10;
			int alo;
			alo = 0;
			f10 = 100.0f;
			cm_BeginPacketFieldDelta(obj, obj->entity_id.s32);
			cm_AppendPacketFieldDelta(4, 1, 0x1c, &f10);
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
			int f10;
			float alo;
			f10 = 0;
			alo = 100.0f;
			io_FormatTextBuffer(buf1, 0x40fc, 0x40f5, obj->entity_index.u16);
			d2_ShowMessageBox(buf1, 0x10);
			cm_BeginPacketFieldDelta(obj, obj->entity_id.s32);
			cm_AppendPacketFieldDelta(4, 1, 0x1c, &alo);
			cm_AppendPacketFieldDelta(4, 1, 0x24, &f10);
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
	sb_ReleaseSampleBank((void*) handle);
	msx_RestoreMusicIfAllowed();
	cut_StartTick = 0;
}
