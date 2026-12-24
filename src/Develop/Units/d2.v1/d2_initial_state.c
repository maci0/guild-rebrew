/* Start values of the d2 variables whose original source file is not known, in GOLDTL address order. */
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/d2.v1/d2_gui.h"

const int d2_CardSpriteBaseOffset = 24;
/* The tutorial state is reached through the pointer only; its size is the distance to the next variable. */
int d2_TutorialStateData[32];
int* const d2_TutorialState = d2_TutorialStateData;
const int d2_GraveSlotIconIds[4] = {725, 728, 732, 736};
const int d2_GraveSlotObjektIds[4] = {502, 505, 509, 513};
char d2_FormsPath[256] = "forms\\";
float d2_UiCenterScale = 1.0f;
#ifdef REBREW_GOLD
unsigned int d2_ResourceCacheLimit = 0x7a1200;
#else
unsigned int d2_ResourceCacheLimit = 0x989680;
#endif
int d2_CurrentElementId = -1;
int d2_HitControlId = -1;
int d2_CurrentFont = -1;
int d2_DefaultFontSpaceWidth = 8;
int d2_DefaultFontSpacing = 2;
int d2_HitWindowResult = -1;
int d2_HoverWheelWindow = -1;
int d2_WinIconsResourceId = -1;
int d2_SliderInputResourceId = -1;
int d2_DefaultFontId = -1;
int d2_ButtonPulldownResourceId = -1;
int d2_WinBorderResourceId = -1;
int d2_WinBorderPergaResourceId = -1;
int d2_MiscResourceId = -1;
int d2_MouseCursorResourceId = -1;
int d2_ExtraSymbolsResourceId = -1;
int d2_HeadlineGoldBigResourceId = -1;
int d2_RadioGroupCursorInit = 1;
int d2_OverlayAnimSlotId = -1;
int d2_MousePressedRectId = -1;
int d2_TextCaretElementId = -1;
int d2_ClipRight = 640;
int d2_ClipBottom = 480;
int d2_CombatCommandFormId = -1;
int d2_CombatTurnTimerGaugeId = -1;
int d2_CombatSpecialActionBtnId = -1;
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
int d2_ActionPopupCount = -1;
int d2_ActionPopupSelectedIndex = -1;
int d2_CompletedTutorialFlags[5] = {1, 1, 1, 1, 1};
int d2_SceneTooltipFormId = -1;
int d2_SceneTooltipEntityId = -1;
int d2_SceneTooltipWindowId = -1;
int d2_NetLobbyReadyButtonId = -1;
int d2_NetLobbyLeaveBtnId = -1;
int d2_BuildMenuSelectedCategory = 6;
int d2_CityScrollMapDragEnabled = 1;
int d2_CardGameFormId = -1;
const int d2_GraveyardActiveSlotIcons[4] = {2010, 2011, 2012, 2013};

#ifndef REBREW_GOLD
float d2_SpriteQuadScaleTable[3] = {1.0f, 1.0f, 1.5f};
int d2_BackdropResourceId = -1;
int d2_HoverTextEnabled = 1;
int d2_HoverAnchorX = -1;
int d2_HoverAnchorY = -1;
signed char d2_CreateSurfFlagBit1 = 1;
signed char d2_CreateSurfFlagBit5 = 1;
int d2_MaxBmpTextureSize = 256;
int d2_DefaultShapeSurfaceFmt = 25;
int d2_UseDxt5Textures = 1;
int d2_MaxTextureSize = 1024;
int d2_HudTopBarXOffsets[3] = {10, 124, 190};
#endif

#ifdef REBREW_GOLD
int d2_TextCursorOffsetY = -7;
int d2_GoldHoverAnchorX = -1;
int d2_GoldHoverAnchorY = -1;
int d2_GoldSelectionHoverAnchorY = -1;
#endif

#ifndef REBREW_GOLDDETL
unsigned int shp_KeyColorRedMask = 0xff0000;
unsigned char shp_KeyColorBlue[3] = {255};
int d2_RenderSurfaceWidth = 800;
#ifdef REBREW_GOLD
int d2_RleSpriteDataOffset = 50;
#else
int d2_RleSpriteDataOffset;
#endif
#endif
