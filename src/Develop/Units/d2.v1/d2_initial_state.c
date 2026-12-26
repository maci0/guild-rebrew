/* Start values of the d2 variables whose original source file is not known, in GOLDTL address order. */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"

extern int d2_TutorialStateData[32];
int* const d2_TutorialState = d2_TutorialStateData;

int d2_ProgressBarTotalDuration = 1;
int d2_StatusBannerStartTick = -1;
int d2_SelectionPanelDirty = 1;
int d2_HudFamilyTreeButtonId = -1;
int d2_HudRankingButtonId = -1;
int d2_HudCityStatsButtonId = -1;
int d2_HudInventoryButtonId = -1;
int d2_HudPlayerStatsButtonId = -1;
int d2_HudMsgFilterBtnId = -1;
int d2_HudCityMapButtonId = -1;
int d2_HudCompassButtonId = -1;
int d2_HudUnusedBtnId = -1;
int d2_HudPlayerTitleButtonId = -1;
int d2_HudTreasuryLabelId = -1;
int d2_HudClockRectSlot = -1;
int d2_HudThemeResourceId = -1;
int d2_PlayerBarFormId = -1;
int d2_InfoPanelFormId = -1;
int d2_InfoPanelBuildingIconId = -1;
int d2_CurrentValueBar = -1;
int d2_InfoPanelSlotIconIds[4] = {-1, -1, -1, -1};
int d2_TransporterPanelWinId = -1;
int d2_PersonPanelPortraitId = -1;
int d2_InfoPanelBuildBtnId = -1;
int d2_InfoPanelPickerBtnId = -1;
int d2_InfoPanelInventoryBtnId = -1;
int d2_InfoPanelTradeRouteBtnId = -1;
int d2_InfoPanelTopButtonId = -1;
int d2_InfoPanelPlantingBtnId = -1;
int d2_EventBarToggleButtonId = -1;
int d2_ProgressOverlayGaugeId = -1;
int d2_HudVisibleFlag = 1;
int d2_GroundplanCachedContextIdx = -1;
int d2_EventBarLastCount = -1;
unsigned char d2_ChatFilterChannelFlags[8] = {1, 1, 1, 1, 1, 1, 1, 1};
int d2_QuickChatFormId = -1;
int d2_HistoryMessageBoxForm = -1;

int d2_CompletedTutorialFlags[5] = {1, 1, 1, 1, 1};

/* Temporary home for GOLDTL 0x00699368 (near spiel.c) pending final TU owner. */
int cut_NextCutsceneId = 1;

#ifndef REBREW_GOLD
int d2_HudTopBarXOffsets[3] = {10, 124, 190};
#endif
