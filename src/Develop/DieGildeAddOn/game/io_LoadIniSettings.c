#include "Develop/DieGildeAddOn/game/game_data.h"
__declspec(dllimport) unsigned int __stdcall GetPrivateProfileIntA(const char*, const char*, int, const char*);
__declspec(dllimport) unsigned int __stdcall GetPrivateProfileStringA(
	const char*,
	const char*,
	const char*,
	char*,
	unsigned int,
	const char*
);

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

typedef struct screen_size {
	int width;
	int height;
} ScreenSize;

extern ScreenSize main_ScreenSizes[3];

/* ADDRESS: GOLDDETL 0x005c3200 */
/* ADDRESS: GOLDTL 0x005e1ca0 */
/* ADDRESS: GOLD 0x005d5790 */
/* ADDRESS: GOLDDE 0x005d5640 */
void io_LoadIniSettings(void)
{
	unsigned char resolution_index;
	unsigned int resolution_pair_offset;
	unsigned int percentage;
	d3_OptTextureScale = GetPrivateProfileIntA("Gfx", "texture_scale", 0, io_GameIniPath);
	d3_GfxDetails = GetPrivateProfileIntA("Gfx", "details", 0, io_GameIniPath);
	d3_OptLodHandling = GetPrivateProfileIntA("Gfx", "lod_handling", 0, io_GameIniPath);
	d3_OptShadowDetail = GetPrivateProfileIntA("Gfx", "shadow_detail", 0, io_GameIniPath);
	d3_OptFloorMipmapping = GetPrivateProfileIntA("Gfx", "floor_mipmapping", 0, io_GameIniPath);
	d3_OptCameraLimits = GetPrivateProfileIntA("Gfx", "camera_limits", 0, io_GameIniPath);
	d3_TerrainDetailSetting = GetPrivateProfileIntA("Gfx", "floor_lod", 0, io_GameIniPath);
	d3_OptCharacterDetail = GetPrivateProfileIntA("Gfx", "character_detail", 1, io_GameIniPath);
	*(unsigned char*) &d3_FogDensitySetting = GetPrivateProfileIntA("Gfx", "fog_plane", 0, io_GameIniPath);
	percentage = GetPrivateProfileIntA("Gfx", "brightness_r", 0, io_GameIniPath);
	io_OptGfxOffsetChannels[1] = GetPrivateProfileIntA(
									 "Gfx",
									 (io_OptGfxOffsetChannels[0] = percentage * 0.01f, "brightness_g"),
									 0,
									 io_GameIniPath
								 ) *
								 0.01f;
	percentage = GetPrivateProfileIntA("Gfx", "brightness_b", 0, io_GameIniPath);
	io_OptGfxOffsetChannels[2] = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA("Gfx", "brightness_a", 0x32, io_GameIniPath);
	io_OptGfxOffsetMaster = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA("Gfx", "contrast_r", 100, io_GameIniPath);
	io_OptGfxScaleChannels[0] = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA("Gfx", "contrast_g", 100, io_GameIniPath);
	io_OptGfxScaleChannels[1] = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA("Gfx", "contrast_b", 100, io_GameIniPath);
	io_OptGfxScaleChannels[2] = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA("Gfx", "contrast_a", 100, io_GameIniPath);
	io_OptGfxScaleMaster = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA("Gfx", "gamma_r", 100, io_GameIniPath);
	io_OptGfxGammaChannels[0] = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA("Gfx", "gamma_g", 100, io_GameIniPath);
	io_OptGfxGammaChannels[2] =
		GetPrivateProfileIntA("Gfx", (io_OptGfxGammaChannels[1] = percentage * 0.01f, "gamma_b"), 100, io_GameIniPath) *
		0.01f;
	percentage = GetPrivateProfileIntA("Gfx", "gamma_a", 100, io_GameIniPath);
	io_OptGfxPreset =
		GetPrivateProfileIntA("Gfx", (io_OptGfxGammaMaster = percentage * 0.01f, "gfx_set"), 0, io_GameIniPath);
	resolution_index = GetPrivateProfileIntA("Gfx", "cur_res", 0, io_GameIniPath);
	main_ResolutionIndex = resolution_index;
	resolution_pair_offset = (*(unsigned int*) &main_ResolutionIndex & 255) * 8;
	main_ScreenWidth = *(unsigned int*) ((char*) main_ScreenSizes + resolution_pair_offset);
	main_ScreenHeight = *(unsigned int*) (((char*) main_ScreenSizes + 4) + resolution_pair_offset);
	msx_AudioVolumeSettings[0] = GetPrivateProfileIntA("Sound", "master_vol", 0, io_GameIniPath);
	msx_AudioVolumeSettings[1] = GetPrivateProfileIntA("Sound", "sfx_vol", 0, io_GameIniPath);
	msx_AudioVolumeSettings[2] = GetPrivateProfileIntA("Sound", "msx_vol", 0, io_GameIniPath);
	msx_AudioVolumeSettings[3] = GetPrivateProfileIntA("Sound", "speech_vol", 0, io_GameIniPath);
	msx_AudioExtraSettings[0] = GetPrivateProfileIntA("Sound", "msx_freq", 0, io_GameIniPath);
	io_OptGameSpeed = GetPrivateProfileIntA("Game", "speed", 0, io_GameIniPath);
	io_OptMouseSpeed = GetPrivateProfileIntA("Game", "mouse_speed", 0, io_GameIniPath);
	io_OptCameraSpeed = GetPrivateProfileIntA("Game", "camera_speed", 0, io_GameIniPath);
	io_OptScrollSpeed = GetPrivateProfileIntA("Game", "scroll_speed", 0, io_GameIniPath);
	io_OptInvertMouse = GetPrivateProfileIntA("Game", "invert_mouse", 0, io_GameIniPath);
	io_OptNightWatchman[0] = GetPrivateProfileIntA("Game", "nachtwaechter", 1, io_GameIniPath);
	io_OptShowCursorTxt = GetPrivateProfileIntA("Game", "show_cursor_txt", 1, io_GameIniPath);
	io_OptShowGebInfo = GetPrivateProfileIntA("Game", "show_geb_info", 1, io_GameIniPath);
	io_OptInvertMouse = 0;
	GetPrivateProfileStringA("Game", "stadt", "Augsburg", io_OptCityName, 0x40, io_GameIniPath);
	d2_HistorySpeedMode = GetPrivateProfileIntA("Game", "historie", 0, io_GameIniPath);
	d2_HistoryMenuSelection = GetPrivateProfileIntA("Game", "mission", 1, io_GameIniPath);
	d2_HistorySelectedMission = GetPrivateProfileIntA("Game", "net_mission", 1, io_GameIniPath);
	io_OptPanelMode = GetPrivateProfileIntA("Game", "panel_mode", 1, io_GameIniPath);
	io_OptHelpEvents = GetPrivateProfileIntA("Game", "help_events", 1, io_GameIniPath);
	io_OptDifficultyLevel = GetPrivateProfileIntA("Game", "difficulty", 1, io_GameIniPath);
	io_OptHints = GetPrivateProfileIntA("Game", "hints", 1, io_GameIniPath);
	io_OptPanelHelp = GetPrivateProfileIntA("Game", "panel_help", 1, io_GameIniPath);
	cm_StartingBonusChoices[0] = GetPrivateProfileIntA("Game", "opponent_a", 2, io_GameIniPath);
	cm_StartingBonusChoices[1] = GetPrivateProfileIntA("Game", "opponent_b", 2, io_GameIniPath);
	cm_StartingBonusChoices[2] = GetPrivateProfileIntA("Game", "opponent_c", 2, io_GameIniPath);
	cm_StartingBonusChoices[3] = GetPrivateProfileIntA("Game", "opponent_d", 2, io_GameIniPath);
	cm_StartingBonusChoices[4] = GetPrivateProfileIntA("Game", "opponent_e", 2, io_GameIniPath);
	cm_StartingBonusChoices[5] = GetPrivateProfileIntA("Game", "opponent_f", 2, io_GameIniPath);
	cm_StartingBonusChoices[6] = GetPrivateProfileIntA("Game", "opponent_g", 2, io_GameIniPath);
}
