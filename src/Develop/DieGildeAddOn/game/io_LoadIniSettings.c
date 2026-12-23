#include "Develop/DieGildeAddOn/game/game_data.h"
extern int cm_StartingBonusChoices[];
__declspec(dllimport) unsigned int __stdcall GetPrivateProfileIntA(const char*, const char*, int, const char*);
__declspec(dllimport) unsigned int __stdcall GetPrivateProfileStringA(
	const char*,
	const char*,
	const char*,
	char*,
	unsigned int,
	const char*
);

#if defined(REBREW_GOLDDETL)
#define INI_CFG(off) (0x71f780 + (off))
#define INI_PATH io_GameIniPath
#define INI_ARR(off) (((int) cm_StartingBonusChoices) + (off))
#define INI_SEC_GFX "Gfx"
#define INI_SEC_SND "Sound"
#define INI_SEC_GAME "Game"
#define INI_KEY_RES "cur_res"
#define INI_DEF_STR "Augsburg"
#else
#define INI_CFG(off) (((int) gm_EntitySlotTable + 0x5ae0) + (off))
#define INI_PATH io_IniLoadPath
#define INI_ARR(off) (((int) cm_StartingBonusChoices) + (off))
#define INI_SEC_GFX "Gfx"
#define INI_SEC_SND "Sound"
#define INI_SEC_GAME "Game"
#define INI_KEY_RES "cur_res"
#define INI_DEF_STR "Augsburg"
#endif

#if defined(REBREW_GOLDDETL)
#define d3_OptTextureScale (*(unsigned char*) INI_CFG(0x05))
#define io_IniGfxDetails (*(unsigned char*) INI_CFG(0x04))
#define d3_OptLodHandling (*(unsigned char*) INI_CFG(0x06))
#define d3_OptShadowDetail (*(unsigned char*) INI_CFG(0x07))
#define io_IniFloorMipmapping (*(unsigned char*) INI_CFG(0x08))
#define io_IniCameraLimits (*(unsigned char*) INI_CFG(0x09))
#define io_IniFloorLod (*(unsigned char*) INI_CFG(0x0a))
#define io_IniCharacterDetail (*(unsigned char*) INI_CFG(0x0b))
#define io_IniFogPlane (*(unsigned char*) INI_CFG(0x0c))
#define io_IniBrightnessRed (*(float*) INI_CFG(0x10))
#define io_IniBrightnessGreen (*(float*) INI_CFG(0x14))
#define io_IniBrightnessBlue (*(float*) INI_CFG(0x18))
#define io_IniBrightnessMaster (*(float*) INI_CFG(0x1c))
#define io_IniContrastRed (*(float*) INI_CFG(0x20))
#define io_IniContrastGreen (*(float*) INI_CFG(0x24))
#define io_IniContrastBlue (*(float*) INI_CFG(0x28))
#define io_IniContrastMaster (*(float*) INI_CFG(0x2c))
#define io_IniGammaRed (*(float*) INI_CFG(0x30))
#define io_IniGammaGreen (*(float*) INI_CFG(0x34))
#define io_IniGammaBlue (*(float*) INI_CFG(0x38))
#define io_IniGammaMaster (*(float*) INI_CFG(0x3c))
#define io_IniGfxPreset (*(unsigned char*) INI_CFG(0x00))
#define io_IniMasterVolume (*(unsigned char*) INI_CFG(0x40))
#define io_IniEffectsVolume (*(unsigned char*) INI_CFG(0x41))
#define io_IniMusicVolume (*(unsigned char*) INI_CFG(0x42))
#define io_IniSpeechVolume (*(unsigned char*) INI_CFG(0x43))
#define io_IniMusicFrequency (*(unsigned char*) INI_CFG(0x44))
#define io_IniGameSpeed (*(unsigned int*) INI_CFG(0x48))
#define io_IniMouseSpeed (*(unsigned int*) INI_CFG(0x50))
#define io_IniCameraSpeed (*(unsigned char*) INI_CFG(0x4c))
#define io_IniScrollSpeed (*(unsigned int*) INI_CFG(0x54))
#define io_IniNightWatchman (*(unsigned char*) INI_CFG(0x59))
#define io_IniShowCursorText (*(unsigned char*) INI_CFG(0x5a))
#define io_IniHistoryMode (*(unsigned int*) INI_CFG(0x9c))
#define io_IniMission (*(unsigned int*) INI_CFG(0xa0))
#define io_IniNetworkMission (*(unsigned int*) INI_CFG(0xa4))
#define io_IniPanelMode (*(unsigned char*) INI_CFG(0xa8))
#define io_IniHelpEvents (*(unsigned char*) INI_CFG(0xa9))
#define io_IniDifficulty (*(unsigned char*) INI_CFG(0xaa))
#define io_IniHints (*(unsigned char*) INI_CFG(0xab))
#define io_IniPanelHelp (*(unsigned char*) INI_CFG(0xac))
#define io_IniOpponentA (*(unsigned int*) INI_ARR(0x00))
#define io_IniOpponentB (*(unsigned int*) INI_ARR(0x04))
#define io_IniOpponentC (*(unsigned int*) INI_ARR(0x08))
#define io_IniOpponentD (*(unsigned int*) INI_ARR(0x0c))
#define io_IniOpponentE (*(unsigned int*) INI_ARR(0x10))
#define io_IniOpponentF (*(unsigned int*) INI_ARR(0x14))
#define io_IniOpponentG (*(unsigned int*) INI_ARR(0x18))
#define io_IniCityName ((char*) INI_CFG(0x5c))
#else
extern char io_IniLoadPath[260];
extern unsigned char d3_OptTextureScale;
extern unsigned char io_IniGfxDetails;
extern unsigned char d3_OptLodHandling;
extern unsigned char d3_OptShadowDetail;
extern unsigned char io_IniFloorMipmapping;
extern unsigned char io_IniCameraLimits;
extern unsigned char io_IniFloorLod;
extern unsigned char io_IniCharacterDetail;
extern unsigned char io_IniFogPlane;
extern float io_IniBrightnessRed;
extern float io_IniBrightnessGreen;
extern float io_IniBrightnessBlue;
extern float io_IniBrightnessMaster;
extern float io_IniContrastRed;
extern float io_IniContrastGreen;
extern float io_IniContrastBlue;
extern float io_IniContrastMaster;
extern float io_IniGammaRed;
extern float io_IniGammaGreen;
extern float io_IniGammaBlue;
extern float io_IniGammaMaster;
extern unsigned char io_IniGfxPreset;
extern unsigned char io_IniMasterVolume;
extern unsigned char io_IniEffectsVolume;
extern unsigned char io_IniMusicVolume;
extern unsigned char io_IniSpeechVolume;
extern unsigned char io_IniMusicFrequency;
extern unsigned int io_IniGameSpeed;
extern unsigned int io_IniMouseSpeed;
extern unsigned char io_IniCameraSpeed;
extern unsigned int io_IniScrollSpeed;
extern unsigned char io_IniNightWatchman;
extern unsigned char io_IniShowCursorText;
extern unsigned int io_IniHistoryMode;
extern unsigned int io_IniMission;
extern unsigned int io_IniNetworkMission;
extern unsigned char io_IniPanelMode;
extern unsigned char io_IniHelpEvents;
extern unsigned char io_IniDifficulty;
extern unsigned char io_IniHints;
extern unsigned char io_IniPanelHelp;
extern unsigned int io_IniOpponentA;
extern unsigned int io_IniOpponentB;
extern unsigned int io_IniOpponentC;
extern unsigned int io_IniOpponentD;
extern unsigned int io_IniOpponentE;
extern unsigned int io_IniOpponentF;
extern unsigned int io_IniOpponentG;
extern char io_IniCityName[64];
#endif
/* Named in every edition: GOLDDETL raw-address stores here kept loads and pushes in English order. */
extern unsigned char io_IniInvertMouse;
extern unsigned char io_IniShowBuildingInfo;
extern unsigned int io_IniResolutionDimensions[6];
extern unsigned int io_IniScreenWidth;
extern unsigned int io_IniScreenHeight;

/* ADDRESS: GOLDDETL 0x005c3200 */
/* ADDRESS: GOLDTL 0x005e1ca0 */
/* ADDRESS: GOLD 0x005d5790 */
/* ADDRESS: GOLDDE 0x005d5640 */
void io_LoadIniSettings(void)
{
	unsigned char resolution_index;
	unsigned int resolution_pair_offset;
	unsigned int percentage;
	d3_OptTextureScale = GetPrivateProfileIntA(INI_SEC_GFX, "texture_scale", 0, INI_PATH);
	io_IniGfxDetails = GetPrivateProfileIntA(INI_SEC_GFX, "details", 0, INI_PATH);
	d3_OptLodHandling = GetPrivateProfileIntA(INI_SEC_GFX, "lod_handling", 0, INI_PATH);
	d3_OptShadowDetail = GetPrivateProfileIntA(INI_SEC_GFX, "shadow_detail", 0, INI_PATH);
	io_IniFloorMipmapping = GetPrivateProfileIntA(INI_SEC_GFX, "floor_mipmapping", 0, INI_PATH);
	io_IniCameraLimits = GetPrivateProfileIntA(INI_SEC_GFX, "camera_limits", 0, INI_PATH);
	io_IniFloorLod = GetPrivateProfileIntA(INI_SEC_GFX, "floor_lod", 0, INI_PATH);
	io_IniCharacterDetail = GetPrivateProfileIntA(INI_SEC_GFX, "character_detail", 1, INI_PATH);
	io_IniFogPlane = GetPrivateProfileIntA(INI_SEC_GFX, "fog_plane", 0, INI_PATH);
	percentage = GetPrivateProfileIntA(INI_SEC_GFX, "brightness_r", 0, INI_PATH);
	io_IniBrightnessGreen =
		GetPrivateProfileIntA(INI_SEC_GFX, (io_IniBrightnessRed = percentage * 0.01f, "brightness_g"), 0, INI_PATH) *
		0.01f;
	percentage = GetPrivateProfileIntA(INI_SEC_GFX, "brightness_b", 0, INI_PATH);
	io_IniBrightnessBlue = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA(INI_SEC_GFX, "brightness_a", 0x32, INI_PATH);
	io_IniBrightnessMaster = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA(INI_SEC_GFX, "contrast_r", 100, INI_PATH);
	io_IniContrastRed = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA(INI_SEC_GFX, "contrast_g", 100, INI_PATH);
	io_IniContrastGreen = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA(INI_SEC_GFX, "contrast_b", 100, INI_PATH);
	io_IniContrastBlue = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA(INI_SEC_GFX, "contrast_a", 100, INI_PATH);
	io_IniContrastMaster = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA(INI_SEC_GFX, "gamma_r", 100, INI_PATH);
	io_IniGammaRed = (float) percentage * 0.01f;
	percentage = GetPrivateProfileIntA(INI_SEC_GFX, "gamma_g", 100, INI_PATH);
	io_IniGammaBlue =
		GetPrivateProfileIntA(INI_SEC_GFX, (io_IniGammaGreen = percentage * 0.01f, "gamma_b"), 100, INI_PATH) * 0.01f;
	percentage = GetPrivateProfileIntA(INI_SEC_GFX, "gamma_a", 100, INI_PATH);
	io_IniGfxPreset =
		GetPrivateProfileIntA(INI_SEC_GFX, (io_IniGammaMaster = percentage * 0.01f, "gfx_set"), 0, INI_PATH);
	resolution_index = GetPrivateProfileIntA(INI_SEC_GFX, INI_KEY_RES, 0, INI_PATH);
	main_ResolutionIndex = resolution_index;
	resolution_pair_offset = (*(unsigned int*) &main_ResolutionIndex & 255) * 8;
	io_IniScreenWidth = *(unsigned int*) ((char*) io_IniResolutionDimensions + resolution_pair_offset);
	io_IniScreenHeight = *(unsigned int*) (((char*) io_IniResolutionDimensions + 4) + resolution_pair_offset);
	io_IniMasterVolume = GetPrivateProfileIntA(INI_SEC_SND, "master_vol", 0, INI_PATH);
	io_IniEffectsVolume = GetPrivateProfileIntA(INI_SEC_SND, "sfx_vol", 0, INI_PATH);
	io_IniMusicVolume = GetPrivateProfileIntA(INI_SEC_SND, "msx_vol", 0, INI_PATH);
	io_IniSpeechVolume = GetPrivateProfileIntA(INI_SEC_SND, "speech_vol", 0, INI_PATH);
	io_IniMusicFrequency = GetPrivateProfileIntA(INI_SEC_SND, "msx_freq", 0, INI_PATH);
	io_IniGameSpeed = GetPrivateProfileIntA(INI_SEC_GAME, "speed", 0, INI_PATH);
	io_IniMouseSpeed = GetPrivateProfileIntA(INI_SEC_GAME, "mouse_speed", 0, INI_PATH);
	io_IniCameraSpeed = GetPrivateProfileIntA(INI_SEC_GAME, "camera_speed", 0, INI_PATH);
	io_IniScrollSpeed = GetPrivateProfileIntA(INI_SEC_GAME, "scroll_speed", 0, INI_PATH);
	io_IniInvertMouse = GetPrivateProfileIntA(INI_SEC_GAME, "invert_mouse", 0, INI_PATH);
	io_IniNightWatchman = GetPrivateProfileIntA(INI_SEC_GAME, "nachtwaechter", 1, INI_PATH);
	io_IniShowCursorText = GetPrivateProfileIntA(INI_SEC_GAME, "show_cursor_txt", 1, INI_PATH);
	io_IniShowBuildingInfo = GetPrivateProfileIntA(INI_SEC_GAME, "show_geb_info", 1, INI_PATH);
	io_IniInvertMouse = 0;
	GetPrivateProfileStringA(INI_SEC_GAME, "stadt", INI_DEF_STR, io_IniCityName, 0x40, INI_PATH);
	io_IniHistoryMode = GetPrivateProfileIntA(INI_SEC_GAME, "historie", 0, INI_PATH);
	io_IniMission = GetPrivateProfileIntA(INI_SEC_GAME, "mission", 1, INI_PATH);
	io_IniNetworkMission = GetPrivateProfileIntA(INI_SEC_GAME, "net_mission", 1, INI_PATH);
	io_IniPanelMode = GetPrivateProfileIntA(INI_SEC_GAME, "panel_mode", 1, INI_PATH);
	io_IniHelpEvents = GetPrivateProfileIntA(INI_SEC_GAME, "help_events", 1, INI_PATH);
	io_IniDifficulty = GetPrivateProfileIntA(INI_SEC_GAME, "difficulty", 1, INI_PATH);
	io_IniHints = GetPrivateProfileIntA(INI_SEC_GAME, "hints", 1, INI_PATH);
	io_IniPanelHelp = GetPrivateProfileIntA(INI_SEC_GAME, "panel_help", 1, INI_PATH);
	io_IniOpponentA = GetPrivateProfileIntA(INI_SEC_GAME, "opponent_a", 2, INI_PATH);
	io_IniOpponentB = GetPrivateProfileIntA(INI_SEC_GAME, "opponent_b", 2, INI_PATH);
	io_IniOpponentC = GetPrivateProfileIntA(INI_SEC_GAME, "opponent_c", 2, INI_PATH);
	io_IniOpponentD = GetPrivateProfileIntA(INI_SEC_GAME, "opponent_d", 2, INI_PATH);
	io_IniOpponentE = GetPrivateProfileIntA(INI_SEC_GAME, "opponent_e", 2, INI_PATH);
	io_IniOpponentF = GetPrivateProfileIntA(INI_SEC_GAME, "opponent_f", 2, INI_PATH);
	io_IniOpponentG = GetPrivateProfileIntA(INI_SEC_GAME, "opponent_g", 2, INI_PATH);
}
