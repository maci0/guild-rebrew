/* Start values of the game variables whose original source file is not known, in GOLDTL address order. */
#include "Develop/DieGildeAddOn/command/command.h"
#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/hst_historical_entry.h"
#include "Develop/Units/Msx/msx.h"
#include "Develop/Units/d2.v1/client_cursor.h"
#include "Develop/Units/d2.v1/d2_gui.h"
#include "Develop/Units/d8_vesa/d3d_device_view.h"

const int gm_DaylightScheduleTable[4][6] = {
	{390, 510, 630, 1050, 1170, 1290},
	{300, 420, 540, 1140, 1260, 1380},
	{420, 540, 660, 1020, 1140, 1260},
	{480, 600, 690, 960, 1020, 1140}
};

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

char main_IniLanguage[64] = "german";

int hst_HistoryTextSize = -1;
int hst_HistoryTextCursor = -1;
int hst_DueEventStartOffset = -1;
int hst_DueEventEndOffset = -1;
int hst_DueEventReadOffset = -1;

int cut_EventLoopFlags = 0x717c6;
int cut_TurnDurationTicks = 10;
int cut_DuelHudFormId = -1;
int cut_SceneScriptId = -1;

float gm_PregnancyAgeWeights[6] = {0.2400154f, 0.2222f, 0.125f, 0.05555f, 0.01385f};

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
int main_AmbientSoundEnabled = 1;
char main_GfxPath[260] = "\\project\\gfx\\";
char main_MoviePath[260] = "\\project\\movie\\";
int gm_ActiveMissionEntityId = -1;
int gm_BaseGameSpeedStep = 100;
char main_CitiesDataPath[128] = "gamedata/cities";

#ifdef REBREW_GOLD

unsigned char g_5fe71c = 1;
int g_5fe720 = 655;
int main_RenderElementsEnabled = 1;
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
int main_ScriptTickEnabled = 1;
int main_D2TickEnabled = 1;
#endif

#ifdef REBREW_GOLDDETL
int ch_MorphFrameValue = -1;
#endif
