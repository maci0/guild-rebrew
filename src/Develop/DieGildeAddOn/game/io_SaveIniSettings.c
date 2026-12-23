#include "Develop/DieGildeAddOn/game/game_data.h"

#include <stdlib.h>

__declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);

extern unsigned char d3_GfxDetails;
extern unsigned char d3_OptTextureScale;
extern unsigned char d3_OptLodHandling;
extern unsigned char d3_OptShadowDetail;
extern unsigned char d3_OptFloorMipmapping;
extern unsigned char d3_OptCameraLimits;
extern char d3_TerrainDetailSetting;
extern unsigned char d3_OptCharacterDetail;
extern int d3_FogDensitySetting;
extern unsigned char io_OptGfxPreset;
extern unsigned char msx_AudioVolumeSettings[4]; /* master, effects, music, speech */
extern unsigned char msx_AudioExtraSettings[4];
extern char io_OptCityName[64];
extern int d2_HistorySpeedMode;
extern int d2_HistoryMenuSelection;
extern int d2_HistorySelectedMission;
extern int cm_StartingBonusChoices[7]; /* one per opponent */

/* ADDRESS: GOLDTL 0x005e12d0 */
/* ADDRESS: GOLDDETL 0x005c2830 */
/* ADDRESS: GOLD 0x005d4dc0 */
/* ADDRESS: GOLDDE 0x005d4c70 */
void io_SaveIniSettings(void)
{
	char decimal_value_text[32];
	_itoa(d3_OptTextureScale, decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "texture_scale", decimal_value_text, io_GameIniPath);
	_itoa((*(unsigned int*) &d3_GfxDetails & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "details", decimal_value_text, io_GameIniPath);
	_itoa(d3_OptLodHandling, decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "lod_handling", decimal_value_text, io_GameIniPath);
	_itoa(d3_OptShadowDetail, decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "shadow_detail", decimal_value_text, io_GameIniPath);
	_itoa((*(unsigned int*) &d3_OptFloorMipmapping & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "floor_mipmapping", decimal_value_text, io_GameIniPath);
	_itoa((*(unsigned int*) &io_OptGfxPreset & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "gfx_set", decimal_value_text, io_GameIniPath);
	_itoa(d3_OptCameraLimits, decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "camera_limits", decimal_value_text, io_GameIniPath);
	_itoa((unsigned char) d3_TerrainDetailSetting, decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "floor_lod", decimal_value_text, io_GameIniPath);
	_itoa(d3_OptCharacterDetail, decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "character_detail", decimal_value_text, io_GameIniPath);
	_itoa((d3_FogDensitySetting & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "fog_plane", decimal_value_text, io_GameIniPath);
	_itoa((*(unsigned int*) &main_ResolutionIndex & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "cur_res", decimal_value_text, io_GameIniPath);
	_itoa((int) (io_OptGfxOffsetChannels[0] * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "brightness_r", decimal_value_text, io_GameIniPath);
	_itoa((int) (io_OptGfxOffsetChannels[1] * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "brightness_g", decimal_value_text, io_GameIniPath);
	_itoa((int) (io_OptGfxOffsetChannels[2] * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "brightness_b", decimal_value_text, io_GameIniPath);
	_itoa((int) (io_OptGfxOffsetMaster * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "brightness_a", decimal_value_text, io_GameIniPath);
	_itoa((int) (io_OptGfxScaleChannels[0] * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "contrast_r", decimal_value_text, io_GameIniPath);
	_itoa((int) (io_OptGfxScaleChannels[1] * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "contrast_g", decimal_value_text, io_GameIniPath);
	_itoa((int) (io_OptGfxScaleChannels[2] * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "contrast_b", decimal_value_text, io_GameIniPath);
	_itoa((int) (io_OptGfxScaleMaster * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "contrast_a", decimal_value_text, io_GameIniPath);
	_itoa((int) (io_OptGfxGammaChannels[0] * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "gamma_r", decimal_value_text, io_GameIniPath);
	_itoa((int) (io_OptGfxGammaChannels[1] * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "gamma_g", decimal_value_text, io_GameIniPath);
	_itoa((int) (io_OptGfxGammaChannels[2] * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "gamma_b", decimal_value_text, io_GameIniPath);
	_itoa((int) (io_OptGfxGammaMaster * 1e+02f), decimal_value_text, 10);
	WritePrivateProfileStringA("Gfx", "gamma_a", decimal_value_text, io_GameIniPath);
	_itoa((*(unsigned int*) &msx_AudioVolumeSettings[0] & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Sound", "master_vol", decimal_value_text, io_GameIniPath);
	_itoa(msx_AudioVolumeSettings[1], decimal_value_text, 10);
	WritePrivateProfileStringA("Sound", "sfx_vol", decimal_value_text, io_GameIniPath);
	_itoa(msx_AudioVolumeSettings[2], decimal_value_text, 10);
	WritePrivateProfileStringA("Sound", "msx_vol", decimal_value_text, io_GameIniPath);
	_itoa(msx_AudioVolumeSettings[3], decimal_value_text, 10);
	WritePrivateProfileStringA("Sound", "speech_vol", decimal_value_text, io_GameIniPath);
	_itoa((*(unsigned int*) &msx_AudioExtraSettings[0] & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Sound", "msx_freq", decimal_value_text, io_GameIniPath);
	_itoa(io_OptGameSpeed, decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "speed", decimal_value_text, io_GameIniPath);
	_itoa(io_OptMouseSpeed, decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "mouse_speed", decimal_value_text, io_GameIniPath);
	_itoa(io_OptScrollSpeed, decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "scroll_speed", decimal_value_text, io_GameIniPath);
	_itoa((*(unsigned int*) &io_OptCameraSpeed & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "camera_speed", decimal_value_text, io_GameIniPath);
	_itoa((*(unsigned int*) &io_OptInvertMouse & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "invert_mouse", decimal_value_text, io_GameIniPath);
	_itoa((unsigned char) io_OptNightWatchman[0], decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "nachtwaechter", decimal_value_text, io_GameIniPath);
	WritePrivateProfileStringA("Game", "stadt", io_OptCityName, io_GameIniPath);
	_itoa(d2_HistorySpeedMode, decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "historie", decimal_value_text, io_GameIniPath);
	_itoa(d2_HistoryMenuSelection, decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "mission", decimal_value_text, io_GameIniPath);
	_itoa(d2_HistorySelectedMission, decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "net_mission", decimal_value_text, io_GameIniPath);
	_itoa(io_OptShowCursorTxt, decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "show_cursor_txt", decimal_value_text, io_GameIniPath);
	_itoa(io_OptShowGebInfo, decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "show_geb_info", decimal_value_text, io_GameIniPath);
	_itoa((*(unsigned int*) &io_OptPanelMode & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "panel_mode", decimal_value_text, io_GameIniPath);
	_itoa(io_OptHelpEvents, decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "help_events", decimal_value_text, io_GameIniPath);
	_itoa(io_OptDifficultyLevel, decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "difficulty", decimal_value_text, io_GameIniPath);
	_itoa(io_OptHints, decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "hints", decimal_value_text, io_GameIniPath);
	_itoa((*(unsigned int*) &io_OptPanelHelp & 0xff), decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "panel_help", decimal_value_text, io_GameIniPath);
	_itoa(cm_StartingBonusChoices[0], decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "opponent_a", decimal_value_text, io_GameIniPath);
	_itoa(cm_StartingBonusChoices[1], decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "opponent_b", decimal_value_text, io_GameIniPath);
	_itoa(cm_StartingBonusChoices[2], decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "opponent_c", decimal_value_text, io_GameIniPath);
	_itoa(cm_StartingBonusChoices[3], decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "opponent_d", decimal_value_text, io_GameIniPath);
	_itoa(cm_StartingBonusChoices[4], decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "opponent_e", decimal_value_text, io_GameIniPath);
	_itoa(cm_StartingBonusChoices[5], decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "opponent_f", decimal_value_text, io_GameIniPath);
	_itoa(cm_StartingBonusChoices[6], decimal_value_text, 10);
	WritePrivateProfileStringA("Game", "opponent_g", decimal_value_text, io_GameIniPath);
}
