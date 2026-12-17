#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_gold_gauge_calls.h"
#endif
extern char s_6ad2f8[];
extern char s_6ad2e8[];
extern unsigned char msx_AudioVolumeSettings[4];
extern unsigned char msx_AudioExtraSettings[4];
#include "Develop/DieGildeAddOn/game/game_data.h"
extern char io_LastKeyScancode;
#include "Develop/Units/d2.v1/client_dialog_state.h"
#include "Develop/Units/vfs/txt_text_entries.h"
extern char* d3snd_SystemSampleBank;

int d2_LoadForm(int, int, char*);
void d2_UpdateViewportCenter(int);
void d2_PositionFormWindows(int, int);
void d2_CenterForm(int, int);
void d2_SetForm(int, int);
void d2_InitWindowBounds(int);
void d2_SetOverlayAnimation(int, int);
int io_AppendText(char*, ...);
int d2_GetWindowListItem(int, int, int);
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#ifndef REBREW_GOLD
void d2_SetValueGaugeLabel(int, int);
void d2_SetValueGaugeStepLabels(int slot, int labelCount, int label1, int label2, int label3, int label4, int label5);
#endif
void d2_CreateButtonRow(int, int, int*, int, ...);
int main_RunFrameLoop(void*, int);
int d2_GetControlValue(int);
void SetMasterVolume(int);
int sb_PlayVoice(char*, char*, int, int, int, int, int);
void d2_DestroyForm(int);

enum {
	SOUND_TEXT_FIRST_FREQUENCY_STEP = 0x1c87,
	SOUND_TEXT_MASTER_VOLUME = 0x1c91,
	SOUND_TEXT_MUSIC_VOLUME,
	SOUND_TEXT_EFFECT_VOLUME,
	SOUND_TEXT_VOICE_VOLUME,
	SOUND_TEXT_MUSIC_FREQUENCY,
	SOUND_TEXT_OK = 0x1ca2,
	SOUND_TEXT_CANCEL
};

/* ADDRESS: GOLDDETL 0x005c46a0 */
void d2_ShowSoundOptions(void)
{
	int s2;
	int s0;
	int s3;
	float master;
	int playing;
	int changed;
	int ok;
	int cancel;
	float sfx;
	float music;
	int btn[2];
	int dlg;
	int wait;
	int s1;
	int s4;

	changed = 0;
	playing = 0;
	wait = main_LoopFlags & ~0x2000;
	dlg = d2_LoadForm(0, 0, s_6ad2f8);
	d2_UpdateViewportCenter(wait);
	d2_PositionFormWindows(dlg, 1);
	d2_CenterForm(dlg, 2);
	d2_SetForm(dlg, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_SetOverlayAnimation(0, 0);
	d2_SetForm(dlg, 2);
	io_AppendText((char*) (0x1c5b));
	d2_SetForm(dlg, 1);
	s0 = d2_GetWindowListItem(dlg, 1, 0);
	s1 = d2_GetWindowListItem(dlg, 1, 1);
	s2 = d2_GetWindowListItem(dlg, 1, 2);
	s3 = d2_GetWindowListItem(dlg, 1, 3);
	s4 = d2_GetWindowListItem(dlg, 1, 4);
	d2_SetElementValue(s0, 0, 0x7f, msx_AudioVolumeSettings[0]);
	d2_SetValueGaugeFlags(s0, 0x882);
	d2_SetValueGaugeLabel(s0, (int) txt_TextEntries[SOUND_TEXT_MASTER_VOLUME]);
	d2_SetElementValue(s1, 0, 0x7f, msx_AudioVolumeSettings[1]);
	d2_SetValueGaugeFlags(s1, 0x882);
	d2_SetValueGaugeLabel(s1, (int) txt_TextEntries[SOUND_TEXT_MUSIC_VOLUME]);
	d2_SetElementValue(s2, 0, 0x7f, msx_AudioVolumeSettings[2]);
	d2_SetValueGaugeFlags(s2, 0x882);
	d2_SetValueGaugeLabel(s2, (int) txt_TextEntries[SOUND_TEXT_EFFECT_VOLUME]);
	d2_SetElementValue(s3, 0, 0x7f, msx_AudioVolumeSettings[3]);
	d2_SetValueGaugeFlags(s3, 0x882);
	d2_SetValueGaugeLabel(s3, (int) txt_TextEntries[SOUND_TEXT_VOICE_VOLUME]);
	d2_SetElementValue(s4, 0, 4, msx_AudioExtraSettings[0]);
	d2_SetValueGaugeFlags(s4, 0x82);
	d2_SetValueGaugeLabel(s4, (int) txt_TextEntries[SOUND_TEXT_MUSIC_FREQUENCY]);
	d2_SetValueGaugeStepLabels(
		s4,
		5,
		(int) txt_TextEntries[SOUND_TEXT_FIRST_FREQUENCY_STEP],
		(int) txt_TextEntries[SOUND_TEXT_FIRST_FREQUENCY_STEP + 1],
		(int) txt_TextEntries[SOUND_TEXT_FIRST_FREQUENCY_STEP + 2],
		(int) txt_TextEntries[SOUND_TEXT_FIRST_FREQUENCY_STEP + 3],
		(int) txt_TextEntries[SOUND_TEXT_FIRST_FREQUENCY_STEP + 4]
	);
	d2_SetForm(dlg, 3);
	d2_CreateButtonRow(
		d2_CurrentWindowId,
		0,
		btn,
		2,
		(int) txt_TextEntries[SOUND_TEXT_OK],
		(int) txt_TextEntries[SOUND_TEXT_CANCEL]
	);
	ok = btn[0];
	cancel = btn[1];
	while (main_RunFrameLoop((void*) d2_ShowSoundOptions, wait) != 0) {
		if (io_RightButtonReleased != 0 || io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (d2_DialogButtonAction != -1) {
			if (d2_CurrentElementId == ok) {
				changed = 1;
				d2_DialogCloseRequested = 1;
			}
			else if (d2_CurrentElementId == cancel) {
				d2_DialogCloseRequested = 1;
			}
		}
		if (io_LeftButtonHeld != 0 && (d2_CurrentElementId == s0 || d2_CurrentElementId == s1 ||
									   d2_CurrentElementId == s2 || d2_CurrentElementId == s3)) {
			master = d2_GetControlValue(s0) * 0.01f;
			music = (d2_GetControlValue(s1));
			sfx = (d2_GetControlValue(s2));
			sb_SetMasterVolume((int) (music * master));
			SetMasterVolume((sfx * master));
			if (d2_CurrentElementId == s1 && playing == 0) {
				playing = sb_PlayVoice(d3snd_SystemSampleBank, s_6ad2e8, 1, 0x3f, 0x7f, 0, 0);
			}
		}
	}
	if (changed) {
		msx_AudioVolumeSettings[0] = d2_GetControlValue(s0);
		msx_AudioVolumeSettings[1] = d2_GetControlValue(s1);
		msx_AudioVolumeSettings[2] = d2_GetControlValue(s2);
		msx_AudioVolumeSettings[3] = d2_GetControlValue(s3);
		msx_AudioExtraSettings[0] = d2_GetControlValue(s4);
		io_SaveIniSettings();
		msx_ApplyAudioSettings();
	}
	d2_DestroyForm(dlg);
}
