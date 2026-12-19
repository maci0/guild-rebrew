#if defined(REBREW_GOLD)
#include "Develop/DieGildeAddOn/command/command.h"
extern char io_LastKeyScancode;
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/sound/sound.h"
#include <string.h>

extern unsigned char msx_AudioVolumeSettings[];
extern unsigned char g_766320[];
extern int g_1441330;
extern int g_1441334;
extern int g_1441338;
extern int g_144133c;
extern int g_1441340;
extern int g_1441344;
extern int g_1441348;

void fcn_005d72b0(void);
void d2_RunTownViewFadeIn(void);
int d2_LoadForm(short, short, char*);
void d2_UpdateViewportCenter(int);
void d2_PositionFormWindows(int, int);
void fcn_00475840(int, int);
int d2_SetForm(int, int);
void d2_UpdateWindowSpriteBounds(int);
void d2_ResetScreenInputState(void);
int d2_AddDialogChoiceButton(int, int, int);
void d2_SetElementEnabledVisibility(int, int);
void d2_ClearFlag0x6f2660(void);
int d2_CreateRadioGroup(int, ...);
void msx_SetAmbientVolumeImpl(int);
void snd_StopMarketAmbient(void);
int main_RunFrameLoop(int, unsigned int);
void d2_UpdateRadioGroup(int);
void d2_SetFormVisibility(int, int);
int d2_ShowLoadGameMenu(void);
void main_ExitToFrameHandler(int);
int d2_RunSaveGameDialog(void*);
int d2_ShowNetworkLoadGame(const char*);
void io_FormatTextBuffer(char*, int, ...);
int d2_ConfirmTextIdMessageBox(int, unsigned int);
int cm_SendQuitGameCommand(void);
int cm_GetCommandStatus(int);
void cm_StepCommandQueue(void);
void d2_ShowGameOptions(void);
void d2_ShowGraphicsOptions(void);
void d2_ShowSoundOptions(void);
void d2_RunTownViewReturn(void);
void d2_ClearRadioGroup(int);
void d2_FreeWindowSlot(int);
void d2_SetFlag0x6f2660(void);
void snd_PlayMarketAmbient(void);
/* ADDRESS: GOLD 0x005d78c0 */
void d2_RunPauseOptionsMenu(void)
{
	char message[0x200], preview[0x9600];
	int dialog, load_button, save_button, game_options_button, graphics_options_button, sound_options_button,
		quit_button, resume_button, radio_group_id, clicked_element_id, quit_command;
	int ambient_was_enabled;

	fcn_005d72b0();
	memcpy(preview, g_766320, 0x9600);
	d2_RunTownViewFadeIn();
	dialog = d2_LoadForm(0, 0, "menu\\options");
	d2_UpdateViewportCenter(0x24087);
	d2_PositionFormWindows(dialog, 1);
	fcn_00475840(dialog, 2);
	d2_SetForm(dialog, 0);
	d2_UpdateWindowSpriteBounds(d2_CurrentWindowId);
	d2_ResetScreenInputState();
	d2_SetForm(0, 0);
	load_button = d2_AddDialogChoiceButton(0, g_1441330, d2_CurrentWindowId);
	save_button = d2_AddDialogChoiceButton(1, g_1441334, d2_CurrentWindowId);
	if (gm_ClientModeFlags & 4) {
		d2_SetElementEnabledVisibility(load_button, 0);
		if (!(gm_ClientModeFlags & 0x10)) {
			d2_SetElementEnabledVisibility(save_button, 0);
		}
	}
	if (*(signed char*) &gm_ClientModeFlags & 0x80) {
		d2_ClearFlag0x6f2660();
		d2_SetElementEnabledVisibility(load_button, 0);
		d2_SetElementEnabledVisibility(save_button, 0);
	}
	main_PauseMenuOpen = 1;
	game_options_button = d2_AddDialogChoiceButton(2, g_1441338, d2_CurrentWindowId);
	graphics_options_button = d2_AddDialogChoiceButton(3, g_144133c, d2_CurrentWindowId);
	sound_options_button = d2_AddDialogChoiceButton(4, g_1441340, d2_CurrentWindowId);
	quit_button = d2_AddDialogChoiceButton(5, g_1441344, d2_CurrentWindowId);
	if (!(gm_ClientModeFlags & 4)) {
		tb_TimerPaused = 1;
	}
	resume_button = d2_AddDialogChoiceButton(7, g_1441348, d2_CurrentWindowId);
	radio_group_id = d2_CreateRadioGroup(
		7, load_button, save_button, game_options_button,
		graphics_options_button, sound_options_button, quit_button, resume_button);
	msx_SetAmbientVolumeImpl(0);
	ambient_was_enabled = d3snd_AmbientEnabled;
	d3snd_AmbientEnabled = 0;
	snd_StopMarketAmbient();
	while (main_RunFrameLoop((int) d2_RunPauseOptionsMenu, 0x24087)) {
		d2_UpdateRadioGroup(radio_group_id);
		if (io_RightButtonReleased || *(unsigned char*) &io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (io_LeftButtonPressed) {
			clicked_element_id = d2_CurrentElementId;
			if (clicked_element_id != -1) {
				if (clicked_element_id == load_button) {
					d2_SetFormVisibility(dialog, 0);
					if (d2_ShowLoadGameMenu()) {
						main_QuitAppFlag = 1;
						main_ExitGameLoopFlag = 1;
						main_ExitToFrameHandler(0x53bd80);
					}
					else {
						d2_SetFormVisibility(dialog, 1);
					}
				}
				else if (clicked_element_id == save_button) {
					d2_SetFormVisibility(dialog, 0);
					if (!(gm_ClientModeFlags & 4)) {
						d2_RunSaveGameDialog(preview);
					}
					else {
						d2_ShowNetworkLoadGame(preview);
					}
					d2_SetFormVisibility(dialog, 1);
				}
				else if (clicked_element_id == quit_button) {
					d2_SetFormVisibility(dialog, 0);
					io_FormatTextBuffer(message, 0x1ca4);
					if (d2_ConfirmTextIdMessageBox((int) message, 1)) {
						quit_command = cm_SendQuitGameCommand();
						while (quit_command != -1) {
							if (cm_GetCommandStatus(quit_command)) {
								break;
							}
							cm_StepCommandQueue();
						}
						main_ExitGameLoopFlag = 1;
						main_ExitToFrameHandler(0x53bd80);
					}
					else {
						d2_SetFormVisibility(dialog, 1);
					}
				}
				else if (clicked_element_id == game_options_button) {
					d2_SetFormVisibility(dialog, 0);
					d2_ShowGameOptions();
					d2_SetFormVisibility(dialog, 1);
				}
				else if (clicked_element_id == graphics_options_button) {
					d2_SetFormVisibility(dialog, 0);
					d2_ShowGraphicsOptions();
					d2_SetFormVisibility(dialog, 1);
				}
				else if (clicked_element_id == sound_options_button) {
					d2_SetFormVisibility(dialog, 0);
					d2_ShowSoundOptions();
					d2_SetFormVisibility(dialog, 1);
				}
				else if (clicked_element_id == resume_button) {
					d2_DialogCloseRequested = 1;
				}
			}
		}
	}
	d2_RunTownViewReturn();
	if (!(gm_ClientModeFlags & 4)) {
		tb_TimerPaused = 0;
	}
	main_PauseMenuOpen = 0;
	d2_ClearRadioGroup(radio_group_id);
	d2_FreeWindowSlot(dialog);
	msx_SetAmbientVolumeImpl((unsigned int) msx_AudioVolumeSettings[1]);
	d3snd_AmbientEnabled = ambient_was_enabled;
	snd_PlayMarketAmbient();
	if ((*(signed char*) &gm_ClientModeFlags & 0x80) && !main_ExitGameLoopFlag) {
		d2_SetFlag0x6f2660();
	}
}
#else
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/Units/sound/sound.h"

#include <string.h>
extern char str_menu_options[13];

extern int g_14ac498;
extern int g_14ac49c;
extern int g_14ac4a0;

void main_RunGameLoop(int skipBuildingInit);

int d2_LoadForm(int, int, char*);
void d2_CenterForm(int, int);
int d2_SetForm(int, int);
void d2_InitWindowBounds(int);
int d2_SetElementEnabled(int, int);
int d2_CreateRadioGroup(int, ...);
void msx_SetAmbientVolume(void*);
int main_RunFrameLoop(void*, int);
void d2_UpdateRadioGroup(int);
void d2_SetFormVisibility(int, int);
int d2_RunSaveGameDialog(void*);
void io_FormatTextBuffer(char*, int, ...);
int cm_SendQuitGameCommand(void);
void cm_StepCommandQueue(void);
void main_ExitToFrameHandler(int);
void d2_DestroyForm(int);

#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x5c5800: addresses read from its body (D18) */
#define ADDR_7EA3C0 0x7924e0
#define ADDR_7766A1 0x71f7c1
#define ADDR_14AC490 0x14513f0
#define ADDR_14AC494 0x14513f4
#define ADDR_14AC4A4 0x1451404
#define ADDR_14AC4A8 0x1451408
#else
#define ADDR_7EA3C0 0x7ea3c0
#define ADDR_7766A1 0x7766a1
#define ADDR_14AC490 0x14ac490
#define ADDR_14AC494 0x14ac494
#define ADDR_14AC4A4 0x14ac4a4
#define ADDR_14AC4A8 0x14ac4a8
#endif
/* ADDRESS: GOLDTL 0x005e43f0 */
/* ADDRESS: GOLDDETL 0x005c5800 */
void d2_RunPauseOptionsMenu(void)
{
	char message[0x200], preview[0x9600];
	int dialog, load_button, save_button, game_options_button, graphics_options_button, sound_options_button,
		quit_button, resume_button, radio_group_id, clicked_element_id, quit_command;
	int ambient_was_enabled;

	ls_CaptureSavePreview();
	memcpy(preview, (void*) ADDR_7EA3C0, 0x9600);
	d2_EnterMenuScreen();
	dialog = d2_LoadForm(0, 0, str_menu_options);
	d2_UpdateViewportCenter(0x24087);
	d2_PositionFormWindows(dialog, 1);
	d2_CenterForm(dialog, 2);
	d2_SetForm(dialog, 0);
	d2_InitWindowBounds(d2_CurrentWindowId);
	d2_ResetUiInputAndBounds();
	d2_SetForm(0, 0);
	load_button = d2_AddMenuOptionButton(0, *(int*) ADDR_14AC490, d2_CurrentWindowId);
	save_button = d2_AddMenuOptionButton(1, *(int*) ADDR_14AC494, d2_CurrentWindowId);
	if (gm_ClientModeFlags & 4) {
		d2_SetElementEnabled(load_button, 0);
		if (!(gm_ClientModeFlags & 0x10)) {
			d2_SetElementEnabled(save_button, 0);
		}
	}
	if (*(signed char*) &gm_ClientModeFlags & 0x80) {
		d2_PauseTutorialUpdates();
		d2_SetElementEnabled(load_button, 0);
		d2_SetElementEnabled(save_button, 0);
	}
	main_PauseMenuOpen = 1;
	game_options_button = d2_AddMenuOptionButton(2, g_14ac498, d2_CurrentWindowId);
	graphics_options_button = d2_AddMenuOptionButton(3, g_14ac49c, d2_CurrentWindowId);
	sound_options_button = d2_AddMenuOptionButton(4, g_14ac4a0, d2_CurrentWindowId);
	quit_button = d2_AddMenuOptionButton(5, *(int*) ADDR_14AC4A4, d2_CurrentWindowId);
	if (!(gm_ClientModeFlags & 4)) {
		tb_TimerPaused = 1;
	}
	resume_button = d2_AddMenuOptionButton(7, *(int*) ADDR_14AC4A8, d2_CurrentWindowId);
	radio_group_id = d2_CreateRadioGroup(
		7,
		load_button,
		save_button,
		game_options_button,
		graphics_options_button,
		sound_options_button,
		quit_button,
		resume_button
	);
	msx_SetAmbientVolume(0);
	ambient_was_enabled = d3snd_AmbientEnabled;
	d3snd_AmbientEnabled = 0;
	snd_StopMarketAmbient();
	while (main_RunFrameLoop((void*) d2_RunPauseOptionsMenu, 0x24087)) {
		d2_UpdateRadioGroup(radio_group_id);
		if (io_RightButtonReleased || *(unsigned char*) &io_LastKeyScancode == 1) {
			d2_DialogCloseRequested = 1;
		}
		if (io_LeftButtonPressed) {
			clicked_element_id = d2_CurrentElementId;
			if (clicked_element_id != -1) {
				if (clicked_element_id == load_button) {
					d2_SetFormVisibility(dialog, 0);
					if (d2_ShowLoadGameMenu()) {
						main_QuitAppFlag = 1;
						main_ExitGameLoopFlag = 1;
						main_ExitToFrameHandler((int) main_RunGameLoop);
					}
					else {
						d2_SetFormVisibility(dialog, 1);
					}
				}
				else if (clicked_element_id == save_button) {
					d2_SetFormVisibility(dialog, 0);
					if (!(gm_ClientModeFlags & 4)) {
						d2_RunSaveGameDialog(preview);
					}
					else {
						d2_ShowNetworkLoadGame(preview);
					}
					d2_SetFormVisibility(dialog, 1);
				}
				else if (clicked_element_id == quit_button) {
					d2_SetFormVisibility(dialog, 0);
					io_FormatTextBuffer(message, 0x1ca4);
					if (d2_ConfirmTextIdMessageBox((int) message, 1)) {
						quit_command = cm_SendQuitGameCommand();
						while (quit_command != -1) {
							if (cm_GetCommandStatus(quit_command)) {
								break;
							}
							cm_StepCommandQueue();
						}
						main_ExitGameLoopFlag = 1;
						main_ExitToFrameHandler((int) main_RunGameLoop);
					}
					else {
						d2_SetFormVisibility(dialog, 1);
					}
				}
				else if (clicked_element_id == game_options_button) {
					d2_SetFormVisibility(dialog, 0);
					d2_ShowGameOptions();
					d2_SetFormVisibility(dialog, 1);
				}
				else if (clicked_element_id == graphics_options_button) {
					d2_SetFormVisibility(dialog, 0);
					d2_ShowGraphicsOptions();
					d2_SetFormVisibility(dialog, 1);
				}
				else if (clicked_element_id == sound_options_button) {
					d2_SetFormVisibility(dialog, 0);
					d2_ShowSoundOptions();
					d2_SetFormVisibility(dialog, 1);
				}
				else if (clicked_element_id == resume_button) {
					d2_DialogCloseRequested = 1;
				}
			}
		}
	}
	d2_RestoreHudAfterPause();
	if (!(gm_ClientModeFlags & 4)) {
		tb_TimerPaused = 0;
	}
	main_PauseMenuOpen = 0;
	d2_ClearRadioGroup(radio_group_id);
	d2_DestroyForm(dialog);
	msx_SetAmbientVolume((void*) (unsigned int) *(unsigned char*) ADDR_7766A1);
	d3snd_AmbientEnabled = ambient_was_enabled;
	snd_PlayMarketAmbient();
	if ((*(signed char*) &gm_ClientModeFlags & 0x80) && !main_ExitGameLoopFlag) {
		d2_ResumeTutorialUpdates();
	}
}
#endif
