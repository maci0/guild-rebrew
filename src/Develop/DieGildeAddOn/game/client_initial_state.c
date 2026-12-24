/* Start values of the game variables whose original source file is not known, in GOLDTL address order. */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/hst_historical_entry.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d2.v1/client_cursor.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"

const unsigned int vfs_Crc32Table[256] = {
	0,          0x77073096, 0xee0e612c, 0x990951ba, 0x76dc419,  0x706af48f, 0xe963a535, 0x9e6495a3, 0xedb8832,
	0x79dcb8a4, 0xe0d5e91e, 0x97d2d988, 0x9b64c2b,  0x7eb17cbd, 0xe7b82d07, 0x90bf1d91, 0x1db71064, 0x6ab020f2,
	0xf3b97148, 0x84be41de, 0x1adad47d, 0x6ddde4eb, 0xf4d4b551, 0x83d385c7, 0x136c9856, 0x646ba8c0, 0xfd62f97a,
	0x8a65c9ec, 0x14015c4f, 0x63066cd9, 0xfa0f3d63, 0x8d080df5, 0x3b6e20c8, 0x4c69105e, 0xd56041e4, 0xa2677172,
	0x3c03e4d1, 0x4b04d447, 0xd20d85fd, 0xa50ab56b, 0x35b5a8fa, 0x42b2986c, 0xdbbbc9d6, 0xacbcf940, 0x32d86ce3,
	0x45df5c75, 0xdcd60dcf, 0xabd13d59, 0x26d930ac, 0x51de003a, 0xc8d75180, 0xbfd06116, 0x21b4f4b5, 0x56b3c423,
	0xcfba9599, 0xb8bda50f, 0x2802b89e, 0x5f058808, 0xc60cd9b2, 0xb10be924, 0x2f6f7c87, 0x58684c11, 0xc1611dab,
	0xb6662d3d, 0x76dc4190, 0x1db7106,  0x98d220bc, 0xefd5102a, 0x71b18589, 0x6b6b51f,  0x9fbfe4a5, 0xe8b8d433,
	0x7807c9a2, 0xf00f934,  0x9609a88e, 0xe10e9818, 0x7f6a0dbb, 0x86d3d2d,  0x91646c97, 0xe6635c01, 0x6b6b51f4,
	0x1c6c6162, 0x856530d8, 0xf262004e, 0x6c0695ed, 0x1b01a57b, 0x8208f4c1, 0xf50fc457, 0x65b0d9c6, 0x12b7e950,
	0x8bbeb8ea, 0xfcb9887c, 0x62dd1ddf, 0x15da2d49, 0x8cd37cf3, 0xfbd44c65, 0x4db26158, 0x3ab551ce, 0xa3bc0074,
	0xd4bb30e2, 0x4adfa541, 0x3dd895d7, 0xa4d1c46d, 0xd3d6f4fb, 0x4369e96a, 0x346ed9fc, 0xad678846, 0xda60b8d0,
	0x44042d73, 0x33031de5, 0xaa0a4c5f, 0xdd0d7cc9, 0x5005713c, 0x270241aa, 0xbe0b1010, 0xc90c2086, 0x5768b525,
	0x206f85b3, 0xb966d409, 0xce61e49f, 0x5edef90e, 0x29d9c998, 0xb0d09822, 0xc7d7a8b4, 0x59b33d17, 0x2eb40d81,
	0xb7bd5c3b, 0xc0ba6cad, 0xedb88320, 0x9abfb3b6, 0x3b6e20c,  0x74b1d29a, 0xead54739, 0x9dd277af, 0x4db2615,
	0x73dc1683, 0xe3630b12, 0x94643b84, 0xd6d6a3e,  0x7a6a5aa8, 0xe40ecf0b, 0x9309ff9d, 0xa00ae27,  0x7d079eb1,
	0xf00f9344, 0x8708a3d2, 0x1e01f268, 0x6906c2fe, 0xf762575d, 0x806567cb, 0x196c3671, 0x6e6b06e7, 0xfed41b76,
	0x89d32be0, 0x10da7a5a, 0x67dd4acc, 0xf9b9df6f, 0x8ebeeff9, 0x17b7be43, 0x60b08ed5, 0xd6d6a3e8, 0xa1d1937e,
	0x38d8c2c4, 0x4fdff252, 0xd1bb67f1, 0xa6bc5767, 0x3fb506dd, 0x48b2364b, 0xd80d2bda, 0xaf0a1b4c, 0x36034af6,
	0x41047a60, 0xdf60efc3, 0xa867df55, 0x316e8eef, 0x4669be79, 0xcb61b38c, 0xbc66831a, 0x256fd2a0, 0x5268e236,
	0xcc0c7795, 0xbb0b4703, 0x220216b9, 0x5505262f, 0xc5ba3bbe, 0xb2bd0b28, 0x2bb45a92, 0x5cb36a04, 0xc2d7ffa7,
	0xb5d0cf31, 0x2cd99e8b, 0x5bdeae1d, 0x9b64c2b0, 0xec63f226, 0x756aa39c, 0x26d930a,  0x9c0906a9, 0xeb0e363f,
	0x72076785, 0x5005713,  0x95bf4a82, 0xe2b87a14, 0x7bb12bae, 0xcb61b38,  0x92d28e9b, 0xe5d5be0d, 0x7cdcefb7,
	0xbdbdf21,  0x86d3d2d4, 0xf1d4e242, 0x68ddb3f8, 0x1fda836e, 0x81be16cd, 0xf6b9265b, 0x6fb077e1, 0x18b74777,
	0x88085ae6, 0xff0f6a70, 0x66063bca, 0x11010b5c, 0x8f659eff, 0xf862ae69, 0x616bffd3, 0x166ccf45, 0xa00ae278,
	0xd70dd2ee, 0x4e048354, 0x3903b3c2, 0xa7672661, 0xd06016f7, 0x4969474d, 0x3e6e77db, 0xaed16a4a, 0xd9d65adc,
	0x40df0b66, 0x37d83bf0, 0xa9bcae53, 0xdebb9ec5, 0x47b2cf7f, 0x30b5ffe9, 0xbdbdf21c, 0xcabac28a, 0x53b39330,
	0x24b4a3a6, 0xbad03605, 0xcdd70693, 0x54de5729, 0x23d967bf, 0xb3667a2e, 0xc4614ab8, 0x5d681b02, 0x2a6f2b94,
	0xb40bbe37, 0xc30c8ea1, 0x5a05df1b, 0x2d02ef8d
};
const int ai_SlotSearchStepTable[16] = {1, 5, 7, 11, 13, 17, 19, 23, 745, 749, 751, 755, 757, 761, 763, 767};
const int ai_SmallCellSearchSteps[16] = {1, 3, 5, 7, 11, 13, 17, 19, 237, 239, 243, 245, 249, 251, 253, 255};
const int ai_SmallPrimeSteps[11] = {1, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31};
const int gm_SpecialOfficeIds[3] = {35, 36, 37};
const int gm_OfficeCandidateIncludeMasks[3] = {64, 128, 256};
const int gm_OfficeCandidateExcludeMasks[3] = {15872, 15872, 15872};
const int amt_SpecialOfficeFlagMasks[3] = {16384, 32768, 0x10000};
const int gm_DaylightScheduleTable[4][6] = {
	{390, 510, 630, 1050, 1170, 1290},
	{300, 420, 540, 1140, 1260, 1380},
	{420, 540, 660, 1020, 1140, 1260},
	{480, 600, 690, 960, 1020, 1140}
};
const int he_GraveSlotTextIds[4] = {3476, 3482, 3490, 3498};
const __int64 gm_TargetPersonTypeMask = 0x1a7fdfbb6i64;
const int gm_ResidenceBuildingMaskLo = 0xe07d43b0;
const int gm_ResidenceBuildingMaskHi = 1;
const unsigned int gm_ActionClassMaskLo = 0xf82806f;
const unsigned int gm_ActionClassMaskHi = 2;
unsigned int ch_LastUpdateTime = 0xffffffff;
unsigned char ch_DefaultMirrorFlag = 1;
char ch_StepSampleName[96] = "normal_s";
float ch_GameWalkSpeedScale = 1.0f;
int ch_RenderSceneId = -1;
int ch_RenderSectorId = -1;
int ch_AttachFrameValue = 2;
int ch_SkipUpdateFlag = 1;
int ch_DirtyGridMinX = 256;
int ch_DirtyGridMinY = 256;
int evt_SoundVarW2 = -1;
int evt_SoundVarW1 = -2;
int evt_SoundVarM3 = -3;
int evt_SoundVarM2 = -4;
int evt_SoundVarM1 = -5;
int evt_SoundVarHS = -6;
int evt_SoundVarNone = -7;
int evt_SoundVarVar = -8;
int io_MouseSensitivityLevel = 512;
int io_MouseRightBound = 790;
int io_MouseBottomBound = 599;
int CursorOsBypass = 1;
int g_677508 = -1;
float msx_MasterFadeScale = 1.0f;
float msx_MasterFadeStart = -1.0f;
float msx_MasterFadeTarget = -1.0f;
unsigned int msx_MasterFadeDuration = 5000;
int msx_MasterVolume = 127;
int msx_AmbientVolume = 127;
int msx_TrackFadeDuration = 10000;
int ch_PathGridMask = 63;
int ch_PathGridShift = 6;
short g_678c10[8] = {-1, 0, 1, 0, -1, 1, 1, -1};
short ch_PathNeighborRowOffsets[8] = {0, -64, 0, 64, -64, -64, 64, 64};
float g_678c30[8] = {1.0f, 1.0f, 1.0f, 1.0f, 1.41421f, 1.41421f, 1.41421f, 1.41421f};
float ch_PathTerrainCostMatrix[6][15] = {
	{999.0f, 20.0f, 30.0f, 30.0f, 30.0f, 30.0f, 1.0f, 30.0f, 40.0f, 30.0f, -1.0f, 10.0f, 0.5f, -1.0f, 99.0f},
	{99.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.25f, 0.75f, -1.0f, 99.0f},
	{99.0f, 50.0f, 50.0f, 50.0f, 50.0f, 50.0f, 1.0f, 50.0f, 60.0f, 50.0f, -1.0f, 10.0f, 0.5f, -1.0f, 99.0f},
	{99.0f, 50.0f, 50.0f, 50.0f, 50.0f, 50.0f, 1.0f, 50.0f, 50.0f, 50.0f, -1.0f, 1.0f, 1.0f, -1.0f, 99.0f},
	{99.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 99.0f, 1.0f, 1.0f, -1.0f, 1.0f},
	{999.0f, 99.0f, 90.0f, 90.0f, 90.0f, 90.0f, 90.0f, 90.0f, 90.0f, 90.0f, 99.0f, 10.0f, 0.5f, -1.0f, 99.0f}
};
int sb_SampleFadeDuration = 3000;
int sb_StopAllFadeDuration = 3000;
char evt_ScriptPath[256] = "x:\\engine\\gfx\\scripts\\";
int evt_ActiveContextId = -1;
int evt_NextScriptId = 1;
char main_IniLanguage[64] = "german";
int sv_ActiveSceneDialogId = -1;
int gm_LastDomizilActionTick = -1;
int hst_HistoricalEntryCount = -1;
int hst_HistoricalRulerEntryCount = -1;
int hst_HistoryTextSize = -1;
int hst_HistoryTextCursor = -1;
int hst_DueEventStartOffset = -1;
int hst_DueEventEndOffset = -1;
int hst_DueEventReadOffset = -1;
char ch_AmbientLivestockNames[8][32] = {"DOG", "CAT", "BIRD", "COW", "SHEEP", "CHICK", "PIG", "HORSE"};
float msx_MusicFrequency = 0.5f;
int msx_PauseStartTime = 1;
int cm_LastEntityId = -1;
int cm_LastBuildingId = -1;
int cm_LastObjectId = -1;
int cm_SessionQuitEntityId = -1;
float cut_CombatDamageScale = 1.0f;
int cut_CombatActive = -1;
int cut_EventLoopFlags = 0x717c6;
int cut_TurnDurationTicks = 10;
int cut_DuelHudFormId = -1;
int cut_SceneScriptId = -1;
int ahm_DrawStepCandidates[8] = {1, 3, 7, 11, 13, 17, 19, 21};
float gm_PregnancyAgeWeights[6] = {0.2400154f, 0.2222f, 0.125f, 0.05555f, 0.01385f};
int evt_ShopIntroScriptId = -1;
int main_LanguageId = 65535;
float main_FrameRate = 30.0f;
int main_FrameCounter = 30;
char cut_CameraUpdateEnabled = 1;
int sv_HoverCursorX = -1;
int sv_HoverCursorY = -1;
int ch_UpdateCharactersEnabled = 1;
int main_RenderSceneLayerFlag = 1;
int main_RenderHudLayerFlag = 1;
int cut_PendingCutscenesReady = 1;
int gm_DebugSetupLogFlag = 1;
int main_MultiplayerSyncGateFlag = 1;
int ai_TickEnabled = 1;
int gm_PopulationTickEnabled = 1;
int he_ActionsTickEnabled = 1;
int g_6a3444 = 1;
char main_GfxPath[260] = "\\project\\gfx\\";
char main_MoviePath[260] = "\\project\\movie\\";
int gm_ActiveMissionEntityId = -1;
int gm_BaseGameSpeedStep = 100;
char main_CitiesDataPath[128] = "gamedata/cities";
unsigned char he_HandlungFilterKind = 255;
int he_HandlungFilterId = -1;
unsigned short he_HandlungFilterHouse = 0xffff;
int he_HandlungFilterTarget = -1;
int main_ScreenWidth = 800;
int main_ScreenHeight = 600;

#ifdef REBREW_GOLD
int dd_LastDriver = -1;
int g_5fbcfc = -1;
unsigned char g_5fe71c = 1;
int g_5fe720 = 655;
int g_624584 = 1;
#endif

#ifndef REBREW_GOLD
int dd_LineVertexCount = -1;
int g_67d8e8 = -1;
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
int main_ScriptTickEnabled = 1;
int main_D2TickEnabled = 1;
#endif

#ifdef REBREW_GOLDDETL
int ch_MorphFrameValue = -1;
#endif
