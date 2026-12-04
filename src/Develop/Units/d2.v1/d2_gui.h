/* Draft header: included by Gold and GoldTL; D2_CONTROL_TL is GoldTL only.
 * Intended to replace GoldTL control table local views, including D2_TEXT_ENTRY
 * in d2_ShowTxt.c and the Slot/array-cast views documented in t2f4-struct.md.
 * D2_GUI_ITEM and the char-pointer declaration remain pending reconciliation.
 * Payload and mixed-width views are provisional; strings have no proven bound.
 *
 * Resolved (lane 21 review):
 * - Gold keeps GuiEnt and g_00f8f080; the TL view is in the non-Gold branch.
 * - D2_GUI_ITEM, its caller member names, and char *g_1015ea0 remain unchanged;
 *   the new type is an alternate view of the same records, not another object.
 * - D2_TEXT_ENTRY remains local: w/f16/f1c/f1e/f20/f22/f24/f40/bild_offset
 *   correspond to width/height/mode/clip_left/clip_right/clip_top/clip_bottom/
 *   value_050/value_088. Preserve its typed parent and char *data casts when
 *   migrating; no typedef or pointer-type substitution is implied here.
 * - The payload byte/int overlap and low-byte flags views remain intact; no
 *   universal string capacity or cross-target pointer correspondence is claimed.
 * Further caller/type-binding reconciliation and target builds are required
 * before any existing declaration or local view can be migrated.
 */
#ifndef D2_GUI_H
#define D2_GUI_H

typedef struct D2_BILD_GROESSE {
    char pad00[0x50];
    short breite;
    short hoehe;
} D2_BILD_GROESSE;

#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/gold_gui.h"
typedef GuiEnt D2_GUI_ITEM;
extern GuiEnt* d2_Controls;
extern short d2_ScreenHeight;
extern short d2_ViewportWidth;
#else
/* // SIZE 0x2f4 */
typedef struct D2_CONTROL_TL {
    int value_000; /* 0x000, 4 byte(s): allocation/index field; address and whole-record views also occur */
    int value_004; /* 0x004, 4 byte(s): used state in some views */
    int value_008; /* 0x008, 4 byte(s): element id or value */
    void * data; /* 0x00c, 4 byte(s): type-specific data pointer; some sources use an integer view */
    int x; /* 0x010, 4 byte(s): x coordinate */
    int y; /* 0x014, 4 byte(s): y coordinate */
    int width; /* 0x018, 4 byte(s): width */
    int height; /* 0x01c, 4 byte(s): height */
    int kind; /* 0x020, 4 byte(s): element type */
    int mode; /* 0x024, 4 byte(s): element mode */
    int clip_left; /* 0x028, 4 byte(s): left clip bound */
    int clip_right; /* 0x02c, 4 byte(s): right clip bound */
    int clip_top; /* 0x030, 4 byte(s): top clip bound */
    int clip_bottom; /* 0x034, 4 byte(s): bottom clip bound */
    int value_038; /* 0x038, 4 byte(s): selection or text value */
    int value_03c; /* 0x03c, 4 byte(s): selection state */
    void * parent; /* 0x040, 4 byte(s): parent window view; some sources use integer */
    unsigned char unk_044[0x4]; /* 0x044..0x047 */
    int value_048; /* 0x048, 4 byte(s): visibility or inherited value */
    int disabled; /* 0x04c, 4 byte(s): disabled state in some users */
    int value_050; /* 0x050, 4 byte(s): window/context value; pointer view also used */
    int value_054; /* 0x054, 4 byte(s): display setting */
    int value_058; /* 0x058, 4 byte(s): display or dirty state */
    int value_05c; /* 0x05c, 4 byte(s): visibility or display flag */
    int value_060; /* 0x060, 4 byte(s): display state */
    int value_064; /* 0x064, 4 byte(s): element state */
    int value_068; /* 0x068, 4 byte(s): element state */
    int value_06c; /* 0x06c, 4 byte(s): center/alignment flag */
    int value_070; /* 0x070, 4 byte(s): display state */
    int value_074; /* 0x074, 4 byte(s): dirty state */
    int value_078; /* 0x078, 4 byte(s): element flag */
    unsigned char value_07c; /* 0x07c, 1 byte(s): byte setting */
    unsigned char value_07d; /* 0x07d, 1 byte(s): byte setting */
    unsigned char unk_07e[0x2]; /* 0x07e..0x07f */
    int value_080; /* 0x080, 4 byte(s): scale or integer field */
    int font; /* 0x084, 4 byte(s): font id or control setting */
    int value_088; /* 0x088, 4 byte(s): type-dependent value, including stored pointer views */
    /* Provisional overlapping views; bytes[] does not establish a text bound.
     * Access 0x098 as payload.bytes[0x0c] when a byte operation is required.
     */
    union {
        struct {
            int value_08c; /* 0x08c, 4 byte(s): 4-byte integer or pointer view; inline-byte accesses overlap */
            int value_090; /* 0x090, 4 byte(s): integer view or start of string */
            int value_094; /* 0x094, 4 byte(s): integer view */
            int value_098; /* 0x098, 4 byte(s): integer view; low-byte access also reported */
            int value_09c; /* 0x09c, 4 byte(s): integer view */
            int value_0a0; /* 0x0a0, 4 byte(s): integer view */
            int value_0a4; /* 0x0a4, 4 byte(s): integer view */
            unsigned char value_0a8; /* 0x0a8, 1 byte(s): first byte of text in some users */
            unsigned char unk_0a9[0x23]; /* 0x0a9..0x0cb */
            unsigned char value_0cc; /* 0x0cc, 1 byte(s): first byte of inline text in some users */
            unsigned char unk_0cd[0x3]; /* 0x0cd..0x0cf */
            int value_0d0; /* 0x0d0, 4 byte(s): integer/text-length view overlapping text */
            unsigned char unk_0d4[0x14]; /* 0x0d4..0x0e7 */
            unsigned char value_0e8; /* 0x0e8, 1 byte(s): text byte in some users */
            unsigned char unk_0e9[0xe3]; /* 0x0e9..0x1cb */
        } fields;
        unsigned char bytes[0x140]; /* 0x08c..0x1cb */
    } payload; /* 0x08c */
    int value_1cc; /* 0x1cc, 4 byte(s): text color or display parameter */
    /* Byte operations on the low byte must retain their original width. */
    int flags_1d0; /* 0x1d0, 4 byte(s): style flags; low-byte accesses also reported */
    int value_1d4; /* 0x1d4, 4 byte(s): integer field */
    int value_1d8; /* 0x1d8, 4 byte(s): integer field */
    int value_1dc; /* 0x1dc, 4 byte(s): display parameter */
    int value_1e0; /* 0x1e0, 4 byte(s): display parameter */
    int value_1e4; /* 0x1e4, 4 byte(s): image/resource or display value */
    int value_1e8; /* 0x1e8, 4 byte(s): display parameter */
    int value_1ec; /* 0x1ec, 4 byte(s): display parameter */
    int value_1f0; /* 0x1f0, 4 byte(s): window or other integer field */
    union { float real; int bits; } value_1f4; /* 0x1f4, 4 byte(s): float progress or integer bit-pattern view */
    unsigned char unk_1f8[0xf4]; /* 0x1f8..0x2eb */
    unsigned char value_2ec; /* 0x2ec, 1 byte(s): interaction byte */
    unsigned char value_2ed; /* 0x2ed, 1 byte(s): interaction byte */
    unsigned char unk_2ee[0x2]; /* 0x2ee..0x2ef */
    void * associated_object; /* 0x2f0, 4 byte(s): associated object pointer; integer views also occur */
} D2_CONTROL_TL;

typedef struct D2_GUI_ITEM {
    int id;
    char pad04[4];
    int f08;
    char* data;
    int x;
    int y;
    int w;
    int f16;
    int kind;
    char pad24[4];
    int f1e;
    int f20;
    int f22;
    int f24;
    char pad38[0x88 - 0x38];
    int bild_offset;
    char pad8c[0x2f4 - 0x8c];
} D2_GUI_ITEM;
extern char* d2_Controls;
extern int d2_ScreenHeight;
extern int d2_ViewportWidth;
#endif

extern char* d2_FileObjTable;
extern int d2_ResourceOffset;
/* Liegeplan status text id (inferred role). */
extern int g_14b5730;

/* Inferred argument-slot view; complete backing allocation and owner unknown. */
/* ADDRESS: GOLD 0x00fa6038 */
/* ADDRESS: GOLDTL 0x0102d158 */
extern char d2_BildArgument2[];

void* d2_GetResourceData(int bild);
void d2_SubRefcount(int bild);
void d2_AddRefcount(int bild);
void d2_SetElementImage(int element, int bild);
/* Inferred name and contract; widget kind/flags select the payload. */
void d2_SetElementValue(int element, ...);
int d2_GetValueStep(char* sub);


/* Inferred from d2:ShowTxt; coordinates are words in Gold and dwords in TL. */
#ifdef REBREW_GOLD
int d2_ShowTxt(short x, short y, char* text, int win);
#else
int d2_ShowTxt(int x, int y, char* text, int win);
#endif

#ifndef REBREW_SERVER
int d2_CreateField(int x, int y, int def, unsigned char flags);
#endif

#ifndef REBREW_SERVER
void d2_RunBlutracheDialog(char* entity);
#endif

#ifndef REBREW_SERVER
int d2_CreateBitmapElement(int x, int y, int w, int h, char* src);
#endif

#ifndef REBREW_SERVER
int d2_HitTestWindow(int x, int y);
#endif

void d2_BlitRleSprite(int x, int y, int dst_bits, int sprite);
void d2_ClearDrawnSpriteSize(void);
int d2_ConfirmEinbruch(int unused, char* e);
int d2_ConfirmUseObjekt(unsigned short* item);
int d2_CreateRenderToSurface(void);
int d2_FindRadioSlotByValue(int a);
int d2_OpenFileSelector(int wait, int mode, int title, int a4, int a5, char* out);
int d2_RunPaymentTargetDialog(char* entity);
int d2_RunSpionageDialog(char* rec);
void d2_RunTagesordnungDialog(int a0, int a1, int level);
int d2_SelectBetriebsPruefungTarget(int unused, char* e);
void d2_SelectPlauschTarget(void);
void d2_SetHoverTooltip(char* obj, int text_id, char* name);
int d2_CheckTutCh4Cat02ActionGate(int* m);
void d2_RunAlternLassenDialog(const unsigned char* entity);
int d2_RunDeathPactDialog(char* gebaeude);
void d2_ShowCityTradeInfoDialog(char* building);

#ifndef REBREW_SERVER
void d2_RunGraveyardDialog(unsigned char* input);
#endif

int d2_ShowGraveyardConfirm(int building, int itemId, unsigned char slotIndex);
void d2_ShowMeisterbriefDialog(void);
void d2_ShowNewCartDialog(int sourceObj);
int d2_ShowTaschendiebstahlDialog(char* obj);
void d2_StoreShapeSize(int x, int y, int surf, short* shape);
int d2_UpdateTutCh1Cat0aStep(int* ev);
int d2_UpdateTutCh2Node13Step(int* m);
int d2_UpdateTutCh4Cat12Msg11Step(int* ev);

#ifndef REBREW_SERVER
int d2_RunTaschendiebstahlDialog(int unused, char* param);
#endif

#ifndef REBREW_SERVER
char d2_CollectDebugObject(int value);
#endif

#ifndef REBREW_SERVER
unsigned int d2_EvictOldestActionPopupSlot(void);
void d2_SelectBriberyTarget(int e);
#endif

#ifndef REBREW_SERVER
int d2_RunStudiumOfferDialog(int unused, unsigned short* p);
#endif

#ifndef REBREW_SERVER
void d2_ShowCabinetSpyDialog(char* building);
int d2_ShowHauntingDialog(char* subject);
void d2_ShowWeinkellerDialog(void);
#endif

#ifndef REBREW_SERVER
int d2_ShowNetworkLoadGame(void);
#endif

#ifndef REBREW_SERVER
void d2_StartZollkasseTargetSelect(int building);
#endif

#ifndef REBREW_SERVER
void d2_UpdateEntityOverlays(int context);
#endif
int shp_ConvertTo16(char* p, int mode);
int d2_OpenInputIcon(int x, int y, int w, int h, unsigned char flags);
void d2_SetEditControlText(int slot, char* text);
void d2_ShowAlchemyFormulaBook(int alchemyObjectArg);
int d2_ShowProductionDialog(char* building);
void d2_StartThievesGuildSpyPicker(unsigned char* building);
void d2_RunRohstoffsuchenDialog(unsigned char* gebaeude);
void d2_ShowGeliebteDialog(char *building);
void d2_ClearGauge(int* gauge);
void d2_RunDiebesgildeInfoDialog(char* p);
void d2_RefreshTownView(unsigned char a0, int a1);
void d2_DrawProduktionSlotGrid(int win, int form, int refreshCounters, int extra, short *modePtr);

#ifndef REBREW_SERVER
int d2_DrawPersonTile(int x, int y, int win, void* selection);
#endif

#ifndef REBREW_SERVER
void d2_SetQuadAlpha(void* verts, unsigned char alpha);
void d2_OpenBeichteDialog(unsigned char* e);
#endif
int d2_ConfirmTextIdMessageBox(int arg, unsigned int flags);
void d2_DrawLawCandidateStatus(int* o);
void d2_SelectControl(int slot);
void d2_SetBildArgument(int i, int v);


#ifndef REBREW_SERVER
int ConfirmProductionSelection(int unused, char* a);
int CountDisplayCounters(void);
extern int CursorOsBypass;
extern short CursorY1;
void ResetDisplayCounters(void);
extern unsigned char _dpad_6a2938[224];
extern unsigned char _dpad_6a2a88[224];
void d2_AcceptLoanOffer(char* building, char* offer);
void d2_AddCouncilSeatMarker(int a1, void* ctx);
int d2_AddMainMenuButton(int a1, int a2, int a3);
int d2_AddMenuOptionButton(int a, int b, int c);
void d2_AddSlotDirtyRect(int x, int y, int w, int h);
void d2_AddToRadioGroup(int g, int id);
int d2_AddWindowChild(int id, int win);
void d2_AddWindowFrame(int layer, int id);
int d2_AddWindowImage(int x, int y, int image, int window_id, int context);
int d2_AddWindowInputIcon(int x, int y, int width, int height, int flags, int win);
void d2_AddWindowScrollButtons(int x, int y, int win, int target, int id);
int d2_AllocGuiElement(void);
int d2_AllocHudRectSlot(int a, int b, int c, int d, int e);
int d2_AllocateElement(void);
extern int d2_AlternLassenTitleTextId;
void d2_AppendFormattedText61166c(int arg, int textBuf);
void d2_AppendPendingPlayerNames(unsigned char* ctx);
int d2_AppendWindowText(int x, int y, char* text, int win);
void d2_ApplyElementEnabled(int id, int flag);
void d2_BindQuadVertexBuffer(void);
int d2_BindTutorialAction(int action);
void d2_BringFormToFront(int k);
void d2_BringWindowToFront(int win);
void d2_BroadcastCutscene0xa2(char* p);
int d2_BuildDependencyDiagram(unsigned char* a0, unsigned short* a1, int width, int height);
void d2_BuildRadioGroupFromSlots(void);
float d2_CalcKanoneProgress(float* a);
int d2_CalculateDependencyDepth(int i);
void d2_CaptureFormPageTextures(int slot, char* upper, char* lower);
void d2_CenterElement(int slot);
void d2_CenterTopLevelWindows(int k);
void d2_CenterWindow(int idx, unsigned char flags);
void d2_CenterWindowAxes(int index, unsigned char flags);
extern int d2_CenterX;
int d2_CheckTutMsg1aNotCat12Node74(int* msg);
int d2_CheckTutorialCueClicked(void);
unsigned int d2_ChooseCharacterModel(int jobCode);
int d2_ChooseMission(int missionKey);
void d2_ChooseNewLoan(char* p);
int d2_ChoosePlayerCount(void);
int d2_ChooseProfession(int a1);
int d2_ChooseTutorial(void);
void d2_ChooseWappen(void);
void d2_ClearActionPopupSlots(void);
void d2_ClearAnimationSlot(int i);
void d2_ClearBookmarkSlot(char* p);
void d2_ClearCombatHudSlots(void);
void d2_ClearOverlaySprites(void);
void d2_ClearPaintbox(void);
void d2_ClearPaintboxRect(int a, int b, int c, int d);
void d2_ClearPreviewTexture(void);
void d2_ClearRadioGroup(int i);
void d2_ClearRouteMarkerGroup(void);
void d2_ClearRouteMarkerSlot(int index);
void d2_ClearRoutePointSlot(int index);
void d2_ClearScreen(void);
void d2_ClearSelectedControl(void);
void d2_ClearStatusTextSlots(void);
void d2_ClearTabGroups(void);
int d2_ClearTutorialText(void);
extern int d2_ClipBottom;
extern int d2_ClipLeft;
extern int d2_ClipRight;
extern int d2_ClipTop;
void d2_CloseActionPopup(char* obj);
void d2_CloseAllEntityStatusPopups(void);
void d2_CloseDependencyDiagram(void);
void d2_CloseInventoryPanel(void);
void d2_CloseTutorialProgress(void);
int d2_CompareRgb(char* left, char* right);
int d2_ComputeShapeSheetSizes(int shapeCount, int cellW, int cellH, int* countOut, int* sizesOut, int allowSplit);
int d2_ConfirmExchangeGoods(char* who, int n, int w, unsigned char k);
int d2_ConfirmFireAlchemist(char* a, int* unused);
void d2_ConfirmMeisterbrief(unsigned char* obj, int mode);
int d2_ConfirmRentAGrave(char* who, int k);
int d2_CreateElementAt(short x, short y, int type);
void d2_CreateEventBar(void);
int d2_CreateGebaeudeListPanel(void);
int d2_CreateGebaeudeTooltip(int i);
int d2_CreateItemRowControls(int row, int id, int* out, int layer);
int d2_CreateRentAGraveDialog(int* s, int a2);
void d2_CreateRightAlignedText(int text, int b, int c, int d, int e);
int d2_CreateRouteWareSlot(unsigned short* a1, int a2, int a3, int col, int x, int y, int layer, int* out);
int d2_CreateScrollPerga(void);
int d2_CreateShowTxtElement(int xpos, int ypos, char* name);
int d2_CreateTextButton(int x, int y, int a3, int a4);
int d2_CreateValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags);
int d2_CreateWindowTextButton(int a, int b, int c);
extern int d2_CurrentElementId;
extern int d2_CurrentFont;
extern int d2_CurrentValueBar;
extern int d2_CurrentWindowId;
void d2_DecrementRefcount(int i);
extern int d2_DefaultFont;
extern int d2_DefaultFontId;
void d2_DestroyCardGameForm(void);
void d2_DestroyCombatHud(void);
void d2_DestroyElementTriple(int* p);
void d2_DestroyGuiElement(int index);
void d2_DestroyHudForm(void);
void d2_DestroyHudOverlay(void);
void d2_DestroyMapDialog(int* obj);
void d2_DestroyScrollPerga(void);
void d2_DestroySelectionPanel(void);
int d2_DestroyWindow(int win);
extern int d2_DialogButtonAction;
extern int d2_DialogCenterY;
extern int d2_DialogCloseRequested;
extern int d2_DirtyMaxX;
extern int d2_DirtyMinY;
int d2_DispatchLawTargetDialog(char* s, int a2, int a3, int a4);
int d2_DispatchTutorialEvent(int a, int b, int c, int d);
void d2_DrawAllSprites(void);
void d2_DrawAnimSlotFrame(int slot, int dst);
void d2_DrawAnimationSlot(int i, int tex);
void d2_DrawBitmapElement(int slot, int surface);
void d2_DrawCityCoatOfArms(void);
void d2_DrawCombatParticipants(char* ids, int originX, int originY);
void d2_DrawDependencyLine(int x0, int y0, int x1, int y1);
extern int d2_DrawDepthIndex;
void d2_DrawElementTooltip(char* e);
void d2_DrawField(int idx, int surf);
void d2_DrawFieldSliderPopup(char* f, int surf);
int d2_DrawMouseCursor(int x, int y);
void d2_DrawNetLobbyPlayerInfo(void);
int d2_DrawOrMeasureSpriteFrame(int x, int y, char* context, char* h, unsigned char idx, char scale, int alt);
int d2_DrawPartyStoreItems(int x, int y, int mode);
int d2_DrawPricedItemSlot(int x, int y, int layer, int itemId, int a5);
int d2_DrawResource(int x, int y, int idx, int surface);
int d2_DrawScaledSpriteQuad(int x, int y, int surf, void* shapeBank, int idx, float scale, int tint);
void d2_DrawSegmentedBar(int x0, int y, int len, int t);
int d2_DrawShapeFrameDispatch(int x, int y, void* surf, void* bank, unsigned int frameIdx);
void d2_DrawSkillBar(int x, int y, char* entity, int skillIndex, int bar);
void d2_DrawTextButton(int slotIndex, int surface);
void d2_DrawTexturedQuad(int a1, int a2, int a3, int a4, int tex, float alpha);
void d2_DrawValueGauge(int slotIndex, int surfaceArg);
void d2_DrawWindowFrame(int wnd, int page, int icon);
void d2_DrawWrappedText(int slot, int n, char* out);
int d2_EditSlotTextInput(int a, int b, char* text);
void d2_EvalCubicBezier2D(float* a, float* b, float* c, float* d, float t, float* out);
int d2_FindFreeElementSlot(void);
int d2_FindLinkedRecordIndex(char* p, char* target);
void d2_FocusBookmarkSlot(void);
extern int d2_FontHeight;
void d2_FormatCandidateRolePair(char* o, char* buf);
void d2_FormatPriceText(int a1, int output);
void d2_FormatWorkerFullName(void* record, void* output);
extern char d2_FormsPath[256];
void d2_FreeAllSprites(void);
void d2_FreeAnimationSlot(int index);
void d2_FreeHudRectSlot(int i);
void d2_FreeOverlaySprite(void* node);
void d2_FreeSpriteRemapLut(void);
void d2_FreeWindowSlot(int index);
unsigned short d2_GetBardPoemTextId(unsigned short a0, unsigned short a1);
char* d2_GetCurrentTextLogRecord(void);
int d2_GetEntityGearIcons(char* entity, int* out);
int d2_GetHudThemeResourceId(void);
int d2_GetRadioGroupSelection(int a);
char* d2_GetShapeListEntry(char* p, int i);
void d2_GetValueGaugeStepLabel(int slot, int n, char* out);
extern int d2_GrabpflegeTitleId;
void d2_HandleEntityChooser(void);
void d2_HandleErnten(char* building, int plant_table);
void d2_HandleMarketSquareObjects(int arg);
void d2_HandleSliderDrag(void);
void d2_HandleSliderInput(void);
void d2_HandleTextInput(void);
void d2_HideTutorialHint(void);
void d2_HideTutorialPrompt(void);
int d2_HitTestGui(int x, int y);
extern int d2_HoveredWindow;
void d2_InitCombatUnitCards(void);
void d2_InitDefaultBookmarks(void);
void d2_InitDefaultMenueProfile(void);
void d2_InitNetLobbyButtons(void);
void d2_InitOverlayState(void);
void d2_InitWorkerOverlaySlots(char* windowContext, char* entityName);
int d2_IsTutorialActionAllowed(int mask);
int d2_IsTutorialInactive(void);
extern char d2_KanoneHitTable[];
void d2_LoadBackgroundTexture(char* name, int index);
void d2_LoadBuildingGroundplan(void);
void d2_LoadingScreenTimerCallback(void);
void d2_MarkDialogFormControls(int mark);
extern int d2_MouseBottomBoundary;
extern int d2_MouseRightBoundary;
extern int d2_MouseTopBoundary;
extern int d2_MouseX;
extern int d2_MouseY;
int d2_NextPowerOfTwo(int n);
char* d2_NextTextLogRecord(void);
int d2_NoopTargetPickerCallback(void);
void d2_NormalizeWindowButtonWidths(int win);
void d2_OnLostRenderToSurface(void);
int d2_Open(int a0, int a1, int screenHeight, char* a3, char* a4);
void d2_OpenBuildingInfoPanel(void);
void d2_OpenContactEinkaufPanel(char* e);
void d2_OpenDuelTargetPicker(int enabled);
void d2_OpenDunkleEcke(char* building, char* context);
void d2_OpenFriedhofFogDialog(int building);
void d2_OpenMarktstandPanel(int buildingArg, int queryTypeId);
int d2_OpenObjektUpgradeTooltip(int id);
void d2_OpenPersonInfoPanel(char* e);
void d2_OpenRathausGebInfo(void);
void d2_OpenRaubzugDialog(int unused, char* e);
void d2_OpenRazziaDialog(int e);
void d2_OpenRentAGraveDialog(unsigned char* a0Arg);
void d2_OpenStammtischDialog(char* building, char* room);
void d2_OpenTagesordnungDialog(void);
void d2_OpenTransporterInfoPanel(unsigned short* e);
int d2_OpenTutorialMainDialog(void);
void d2_OpenTutorialProgress(void);
void d2_OpenUeberfallDialog(char* a);
extern char * d2_OverlaySprites[];
void d2_PauseTutorialUpdates(void);
extern int d2_PlayerStatsActiveTab;
extern unsigned char d2_PlotRadius;
void d2_PollRadioSlotControl(int* p);
void d2_PollRadioSlots(void);
int d2_PollTutorialVoiceDone(void);
void d2_PopulateBookActionGauge(int eArg, int gArg, int a3, int a4);
void d2_PopulateDealSummaryList(int win, int sub, int idx, int unused);
void d2_PopulateHireCandidateRows(unsigned int a0, unsigned int* a1, int a2, int a3);
void d2_PopulateProdSettingBars(int dlg, int* rawList, int* bars, int* icons);
void d2_PositionFormWindows(int groupIndex, int a1);
void d2_ProjectMapCoordToScreen(char* obj, int offsetX, int offsetY);
int d2_PromptNetworkHost(void);
int d2_PromptSoeldnerAmountDialog(void);
void d2_PruneBookmarkSlots(void);
int d2_QueryElementResourceSize(int id, int* out, int* out2);
int d2_QuerySurfaceDesc(char *parent, int *out);
extern int d2_QueuedQuadCount;
extern int d2_QuickChatLastTick;
extern char d2_RadioGroups[];
int d2_ReadBmp24Dimensions(const char* name);
void d2_RebuildQuadVertexBuffer(void);
void d2_RefreshNetLobbyChatLog(void);
void d2_RefreshRentAGraveOptions(char* a, int dlg, int mode, int* ids, int* sel);
int d2_ReleaseQuadVertexBuffer(void);
void d2_ReleaseRenderToSurface(void);
void d2_RemoveElement(int slot);
void d2_RenderAllElements(int clearAll);
void d2_RenderAndPresentFrame(void);
void d2_RenderCandidateStatCards(int* ctx);
void d2_RenderDialogIconsAndText(int a);
void d2_RenderDiceRollIcons(int a, unsigned char* p);
void d2_RenderFormToTextures(int slot);
void d2_RenderMarkupLine(int unused, int y, int surf, int win, int flag, int newflags, int xstart, int xlimit);
void d2_RenderMarkupText(int a0, int a1);
void d2_RenderPlayerDiceIcons(int text, unsigned char* player);
void d2_RenderProduktionStockRows(int windowId, int formId, int rowCount, int filterId, int mode);
extern int d2_RenderSurfaceWidth;
extern void * d2_RenderToSurface;
void d2_ReorderControlStack(int slot);
void d2_ResetBookmarkSlots(void);
void d2_ResetDirtyRectOwner(char *p);
int d2_ResetDisplaySurface(void);
void d2_ResetElementTriple(char* obj);
void d2_ResetFormBackground(int form_idx);
void d2_ResetKanoneHitTable(void);
void d2_ResetQuadDeviceState(void);
void d2_ResetRenderToSurface(void);
void d2_ResetRouteRadioGroup(void);
void d2_ResetSelectedControl(void);
void d2_ResetSelectionAndInput(void);
void d2_ResetTutorialStep(void);
void d2_ResetUiInputAndBounds(void);
void d2_ResizeWindow(int w, int h, int win);
void d2_RestoreFormPageTextures(int slot);
void d2_RestoreHudAfterDialog(void);
void d2_RestoreHudAfterPause(void);
void d2_RestoreHudPanels(void);
void d2_ResumeTutorialUpdates(void);
void d2_RollSeanceAudioPairs(int n, int* a, int* b, int base);
extern int d2_RouteRadioGroupId;
void d2_RunAblassDialog(int churchBuilding, int message);
void d2_RunAdvancedGfxOptionsDialog(void);
void d2_RunAlchemistryWorkshopDialog(char* e);
void d2_RunAlchemyDialog(char* a0);
void d2_RunAmtCandidatesMenu(void);
void d2_RunAmtChamberMenu(void* cb, int textId, int enableFirst);
int d2_RunBeatupDialog(unsigned short* entity);
int d2_RunBeweiseDetailsTrialDialog(char* actor, char* target);
int d2_RunBeweiseSichtenDialog(char* e, char* a2);
int d2_RunBonusAmountDialog(void);
void d2_RunBorrowerKrediteDialog(char* owner, int id);
int d2_RunCardGameDialog(void);
void d2_RunChatConsole(void);
int d2_RunChooseCityDialog(int unused, int network);
int d2_RunChooseHistoryDialog(void);
int d2_RunChooseHistoryLevelDialog(int n);
int d2_RunChooseIntroMenu(void);
int d2_RunChooseMissionDialog(void);
void d2_RunChooseOpponentsDialog(int n);
int d2_RunChoosePlayerDialog(int a0, int a1);
int d2_RunChooseTalentDialog(void);
void d2_RunChurchSermonDialog(char* building);
void d2_RunContactMenu(void *a);
int d2_RunCourtshipDialog(int entity, int* request);
int d2_RunDomizilSkillConfirmDialog(char* entity, int* who, int kind);
int d2_RunDomizilSkillDialog(char* e, int* unused);
void d2_RunDuellPromptDialog(void);
void d2_RunDunkleEckeOwnerDialog(char* building, char* context, char* entry);
int d2_RunErpressungDialog(void* entity, void* request);
void d2_RunFriedhofActions(int arg);
void d2_RunGebHotkeysDialog(void);
void d2_RunGelageDialog(char* a);
int d2_RunGeldInfoDialog(void);
void d2_RunGeldleiheWechselDialog(char* obj);
void d2_RunGesetzbuchDialog(int cmd);
void d2_RunGesetzbuchInfoDialog(int textId, int value);
void d2_RunHandelSuchenDialog(int gebaeude, int a1);
void d2_RunHighOfficePrivilegeDialog(void);
void d2_RunKerkermeisterBribeDialog(char* building);
void d2_RunKerkerplanDialog(int obj);
void d2_RunKircheSpendenDialog(char* gebaeude);
void d2_RunKontorTradeHud(int a);
void d2_RunKreditFreigabeDialog(char* o);
void d2_RunKreditGeberDialog(char* building);
void d2_RunLiegeplanDialog(int p);
int d2_RunLoadNetworkGameDialog(void);
int d2_RunMeisterListeDialog(void);
int d2_RunNetLobbySetup(void);
void d2_RunOfficeDiscordDialog(int officeKind);
int d2_RunOfficeDismissalDialog(unsigned short* target);
void d2_RunOfficeFeudDialog(int a1);
void d2_RunOwnBeweiseSichtenDialog(char* unused);
void d2_RunPersonalbuchDialog(char* building, char* winCtx);
int d2_RunPlayerEditorDialog(int msg, int param);
void d2_RunProdSettingsDialog(int building, unsigned short* actor);
int d2_RunRaeuberlagerTargetDialog(int unusedFlags, char* object);
void d2_RunRoomUpgradeDialog(unsigned char* productionBuilding);
void d2_RunRoundSummaryDialog(void);
void d2_RunSchleichendeLaehmungDialog(int gebaeudeArg);
void d2_RunSchwarzesBrettDialog(void);
char* d2_RunSeance(char* a1, char* scriptSubjectArg);
void d2_RunSeanceDialog(char* e, char* res);
void d2_RunSeanceItemsDialog(char* e, char* res);
int d2_RunSeanceMenu(int entity, char* s, int resultOut);
void d2_RunSeanceTreasureDialog(char* e, char* res);
void d2_RunSpecialMissionDialog(int flags);
void d2_RunSpyCabinetDialog(int a0);
void d2_RunStammbaumDialog(int a0, int a1, int a2, int a3);
void d2_RunTaufeDialog(char* e, int unused);
void d2_RunTheatreCutscenePicker(void);
int d2_RunTradeInventoryPanel(int buildingArg, int modeFlags);
int d2_RunUnterschlagungDialog(char* entity, int* request);
void d2_RunWechselGebuehrenDialog(char* o);
void d2_RunWeinkellerDialog(void);
int d2_RunWerbungDialog(unsigned short* target);
void d2_RunWorldHudLoop(void);
void d2_RunZigeunerBlutracheDialog(void *arg);
void d2_RunZigeunerInteriorHud(int a);
void d2_RunZunftLevel2Menu(int a);
void d2_RunZunftPreismanipulationDialog(int menu);
void d2_SaveBookmarkSlot(int index);
void d2_SaveScreenshot(void);
extern int d2_ScreenSurface;
int d2_ScrollMapViewport(char* w);
int d2_ScrollMinimapViewport(char* widget);
extern int d2_ScrollPergaBottomElem;
extern int d2_ScrollPergaTopElem;
void d2_ScrollWindow(int delta, int step, int k);
void d2_SelectClickedCombatWorker(void);
void d2_SelectRadioGroup(int g, int sel);
void d2_SelectSchutzgeldTarget(char* building);
int d2_SendAlchemyResearch(char* e, int* list);
void d2_SetActiveTextColor(unsigned char r, unsigned char g, unsigned char b);
void d2_SetDisplayCounter(int id, int val);
void d2_SetElementPipeStrings(int index, int count, ...);
void d2_SetElementScale(int id, int scale);
void d2_SetElementWidth(int index, int width);
void d2_SetEventLeisteVisibility(int a1);
void d2_SetFieldEntryText(int index, int text_index);
void d2_SetFormVisibilityIfAllowed(int k, int flag);
void d2_SetFormVisible(int k, int flag);
void d2_SetGroupVisibility(int k, int flag);
void d2_SetProgressPercent(int a, int pct);
void d2_SetSurfaceClipRect(int x, int y, int w, int h, char* surf);
void d2_SetTooltipPanelVisible(int visible);
void d2_SetValueGaugeFlags(int i, int v);
void d2_ShowAmountDialog(void);
void d2_ShowAnschwaerzenDialog(int selected_obj);
void d2_ShowBardPoemDialog(void);
int d2_ShowBecircenDialog(unsigned short* target);
void d2_ShowBeweiseDetails(unsigned short* who, unsigned short* e);
void d2_ShowBuildingInfoPanel(unsigned char* building);
void d2_ShowBuildingMenu(void);
void d2_ShowCharacterActionDebug(void);
int d2_ShowChooseNetworkDialog(void);
int d2_ShowChooseProfessionDialog2(void* actor, void* request);
int d2_ShowDuelChallengeDialog(unsigned char* e);
void d2_ShowDunkleEcke(char* building, char* a1);
void d2_ShowFestInvitation(int a0,int a1);
void d2_ShowGameOptions(void);
void d2_ShowGebaeudeItemInfoPanel(unsigned short* item);
int d2_ShowGesetzDialog(char* entity, int* request);
void d2_ShowGraphicsOptions(void);
int d2_ShowIncitingHatredDialog(char* actor, char* request);
void d2_ShowKircheTop5(void);
void d2_ShowLagerInventoryDebug(void);
int d2_ShowLoadGameMenu(void);
void d2_ShowLoadingScreen(void);
void d2_ShowLoanDialog(char* p);
void d2_ShowMeisterbriefPendingDialog(void);
void d2_ShowMemoryStats(void);
int d2_ShowMessageBox(char *text, unsigned int flags);
int d2_ShowMissionBriefingDialog(int a1, int flags);
void d2_ShowMissionForEntity(int key);
void d2_ShowMissionSpecDialog(int a1, int flags);
int d2_ShowNetworkLoadDialog(void);
void d2_ShowNetworkLoadStatus(unsigned int message);
int d2_ShowObjectTooltip(int itemId);
void d2_ShowOfficeApplicationDialog(void);
void d2_ShowPlayerObjektCounts(void);
void d2_ShowPrivilegMessage(char* x, int mode, int y);
void d2_ShowProductionSelection(char* a);
void d2_ShowRenovationDialog(unsigned char* eArg);
void d2_ShowScriptMemory(void);
int d2_ShowServerBrowser(int a0);
void d2_ShowSmapDiagnostics(void);
void d2_ShowSoundOptions(void);
void d2_ShowSpielerInfoDialog(void* raw_person, int read_only);
void d2_ShowTaxStatistics(void);
void d2_ShowTutorialInlineForm(void);
int d2_ShowTutorialPage(void);
void d2_ShowTutorialStepMessage(void);
void d2_ShowUseObjDialog(char* text);
void d2_ShutdownOverlayState(void);
void d2_ShutdownTutorial(void);
void d2_StartGrabpflege(int a);
int d2_StartLocalSessionSetup(void);
void d2_StartRaubzugTargetSelect(char* building);
int d2_StartSinglePlayerChooseCity(void);
extern int d2_SuppressOverlay;
void d2_ToggleActionPopupBar(int a);
void d2_ToggleMessageFilterFlag(int id, int on);
void d2_ToggleMouseClipBounds(int save);
extern int d2_TutorialActive;
int d2_TutorialAllowsFlag(int a1);
extern int d2_TutorialPaused;
extern int d2_TutorialSampleBanks[6];
extern float d2_UiScale;
void d2_UpdateAllRoutePointImages(void);
void d2_UpdateAllScreenFades(void);
void d2_UpdateAnimations(void);
void d2_UpdateBuildingWorkerSlots(char* building);
void d2_UpdateCardGameBetGauge(int show);
void d2_UpdateCombatUnitHud(void);
void d2_UpdateDealSummaryLog(char* w);
void d2_UpdateGauge(int eArg, int gArg, int full);
void d2_UpdateHudVisibility(int show);
void d2_UpdateKanoneCamera(char* o, float dt);
void d2_UpdateMouseCursorOffset(void);
void d2_UpdateMouseHoverAndScroll(void);
int d2_UpdateProgressBar(int h, int total, int reset);
void d2_UpdateProgressOverlay(int phase, int cur, int max);
int d2_UpdateRentGraveOptions(char* building, int unlockedCount, int unused, int* controlIds, int* selectedIndex);
void d2_UpdateScrollPerga(void);
int d2_UpdateSelectedControlDrag(void);
void d2_UpdateSelectionPanel(void);
void d2_UpdateSelectionPanels(void);
void d2_UpdateTutorialArrow(int a0);
void d2_UpdateTutorialProgress(void);
void d2_UpdateViewportCenter(int flags);
void d2_UpdateVoteTallyIcons(int a1, int reset, int row);
void d2_UpdateWindowScroll(int win);
void d2_UpdateWorkerOverlaySlots(int panelState, int ownerName);
extern char d2_WindowActiveView[];
extern int d2_WorkerOverlayCartCount;
void d2_WritePixelRgb(char* pixel, char r, char g, char b);
extern int d3_ActiveCameraAnimation;
extern char d2_HoverTextBuffer[];
extern unsigned char gm_EntityBlockedField[];
extern short io_CursorXGold;
extern short io_CursorYGold;
extern short io_PolledCursorX;
extern char s_67d8b0[];
extern unsigned short shp_HalfPixelMask16;
int shp_InitRenderState(int suppressDraw, int blendMode);
extern unsigned char shp_KeyColorBlue[3];
extern unsigned int shp_KeyColorRedMask;
extern int shp_ShapeBlendMode;
extern int shp_SuppressDraw;
void shp_WriteFrameOffsets(const void* src, char* hdr);
extern char str_dollar_C[];
extern volatile int tb_TimerPaused;
extern volatile int tb_TimerTicks;
extern int * tp_d3_SceneState;
void vfs_ResourceShutdownNoop(void);
#endif


#ifndef REBREW_SERVER
int __cdecl ConfirmProductionSelection(int unused, char* a);
int __cdecl CountDisplayCounters(void);
extern int CursorOsBypass;
extern short CursorY1;
void __cdecl ResetDisplayCounters(void);
extern unsigned char _dpad_6a2938[224];
extern unsigned char _dpad_6a2a88[224];
void __cdecl d2_AcceptLoanOffer(char* building, char* offer);
void __cdecl d2_AddCouncilSeatMarker(int a1, void* ctx);
int __cdecl d2_AddMainMenuButton(int a1, int a2, int a3);
int __cdecl d2_AddMenuOptionButton(int a, int b, int c);
void __cdecl d2_AddSlotDirtyRect(int x, int y, int w, int h);
void __cdecl d2_AddToRadioGroup(int g, int id);
int __cdecl d2_AddWindowChild(int id, int win);
void __cdecl d2_AddWindowFrame(int layer, int id);
int __cdecl d2_AddWindowImage(int x, int y, int image, int window_id, int context);
int __cdecl d2_AddWindowInputIcon(int x, int y, int width, int height, int flags, int win);
void __cdecl d2_AddWindowScrollButtons(int x, int y, int win, int target, int id);
int __cdecl d2_AllocGuiElement(void);
int __cdecl d2_AllocHudRectSlot(int a, int b, int c, int d, int e);
int __cdecl d2_AllocateElement(void);
extern int d2_AlternLassenTitleTextId;
void __cdecl d2_AppendFormattedText61166c(int arg, int textBuf);
void __cdecl d2_AppendPendingPlayerNames(unsigned char* ctx);
int __cdecl d2_AppendWindowText(int x, int y, char* text, int win);
void __cdecl d2_ApplyElementEnabled(int id, int flag);
void __cdecl d2_BindQuadVertexBuffer(void);
int __cdecl d2_BindTutorialAction(int action);
void __cdecl d2_BringFormToFront(int k);
void __cdecl d2_BringWindowToFront(int win);
void __cdecl d2_BroadcastCutscene0xa2(char* p);
int __cdecl d2_BuildDependencyDiagram(unsigned char* a0, unsigned short* a1, int width, int height);
void __cdecl d2_BuildRadioGroupFromSlots(void);
float __cdecl d2_CalcKanoneProgress(float* a);
int __cdecl d2_CalculateDependencyDepth(int i);
void __cdecl d2_CaptureFormPageTextures(int slot, char* upper, char* lower);
void __cdecl d2_CenterElement(int slot);
void __cdecl d2_CenterTopLevelWindows(int k);
void __cdecl d2_CenterWindow(int idx, unsigned char flags);
void __cdecl d2_CenterWindowAxes(int index, unsigned char flags);
extern int d2_CenterX;
int __cdecl d2_CheckTutMsg1aNotCat12Node74(int* msg);
int __cdecl d2_CheckTutorialCueClicked(void);
unsigned int __cdecl d2_ChooseCharacterModel(int jobCode);
int __cdecl d2_ChooseMission(int missionKey);
void __cdecl d2_ChooseNewLoan(char* p);
int __cdecl d2_ChoosePlayerCount(void);
int __cdecl d2_ChooseProfession(int a1);
int __cdecl d2_ChooseTutorial(void);
void __cdecl d2_ChooseWappen(void);
void __cdecl d2_ClearActionPopupSlots(void);
void __cdecl d2_ClearAnimationSlot(int i);
void __cdecl d2_ClearBookmarkSlot(char* p);
void __cdecl d2_ClearCombatHudSlots(void);
void __cdecl d2_ClearOverlaySprites(void);
void __cdecl d2_ClearPaintbox(void);
void __cdecl d2_ClearPaintboxRect(int a, int b, int c, int d);
void __cdecl d2_ClearPreviewTexture(void);
void __cdecl d2_ClearRadioGroup(int i);
void __cdecl d2_ClearRouteMarkerGroup(void);
void __cdecl d2_ClearRouteMarkerSlot(int index);
void __cdecl d2_ClearRoutePointSlot(int index);
void __cdecl d2_ClearScreen(void);
void __cdecl d2_ClearSelectedControl(void);
void __cdecl d2_ClearStatusTextSlots(void);
void __cdecl d2_ClearTabGroups(void);
int __cdecl d2_ClearTutorialText(void);
extern int d2_ClipBottom;
extern int d2_ClipLeft;
extern int d2_ClipRight;
extern int d2_ClipTop;
void __cdecl d2_CloseActionPopup(char* obj);
void __cdecl d2_CloseAllEntityStatusPopups(void);
void __cdecl d2_CloseDependencyDiagram(void);
void __cdecl d2_CloseInventoryPanel(void);
void __cdecl d2_CloseTutorialProgress(void);
int __cdecl d2_CompareRgb(char* left, char* right);
int __cdecl d2_ComputeShapeSheetSizes(int shapeCount, int cellW, int cellH, int* countOut, int* sizesOut, int allowSplit);
int __cdecl d2_ConfirmExchangeGoods(char* who, int n, int w, unsigned char k);
int __cdecl d2_ConfirmFireAlchemist(char* a, int* unused);
void __cdecl d2_ConfirmMeisterbrief(unsigned char* obj, int mode);
int __cdecl d2_ConfirmRentAGrave(char* who, int k);
int __cdecl d2_CreateElementAt(short x, short y, int type);
void __cdecl d2_CreateEventBar(void);
int __cdecl d2_CreateGebaeudeListPanel(void);
int __cdecl d2_CreateGebaeudeTooltip(int i);
int __cdecl d2_CreateItemRowControls(int row, int id, int* out, int layer);
int __cdecl d2_CreateRentAGraveDialog(int* s, int a2);
void __cdecl d2_CreateRightAlignedText(int text, int b, int c, int d, int e);
int __cdecl d2_CreateRouteWareSlot(unsigned short* a1, int a2, int a3, int col, int x, int y, int layer, int* out);
int __cdecl d2_CreateScrollPerga(void);
int __cdecl d2_CreateShowTxtElement(int xpos, int ypos, char* name);
int __cdecl d2_CreateTextButton(int x, int y, int a3, int a4);
int __cdecl d2_CreateValueGauge(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags);
int __cdecl d2_CreateWindowTextButton(int a, int b, int c);
extern int d2_CurrentElementId;
extern int d2_CurrentFont;
extern int d2_CurrentValueBar;
extern int d2_CurrentWindowId;
void __cdecl d2_DecrementRefcount(int i);
extern int d2_DefaultFont;
extern int d2_DefaultFontId;
void __cdecl d2_DestroyCardGameForm(void);
void __cdecl d2_DestroyCombatHud(void);
void __cdecl d2_DestroyElementTriple(int* p);
void __cdecl d2_DestroyGuiElement(int index);
void __cdecl d2_DestroyHudForm(void);
void __cdecl d2_DestroyHudOverlay(void);
void __cdecl d2_DestroyMapDialog(int* obj);
void __cdecl d2_DestroyScrollPerga(void);
void __cdecl d2_DestroySelectionPanel(void);
int __cdecl d2_DestroyWindow(int win);
extern int d2_DialogButtonAction;
extern int d2_DialogCenterY;
extern int d2_DialogCloseRequested;
extern int d2_DirtyMaxX;
extern int d2_DirtyMinY;
extern void * d2_DirtyRectBuffers[2];
int __cdecl d2_DispatchLawTargetDialog(char* s, int a2, int a3, int a4);
int __cdecl d2_DispatchTutorialEvent(int a, int b, int c, int d);
void __cdecl d2_DrawAllSprites(void);
void __cdecl d2_DrawAnimSlotFrame(int slot, int dst);
void __cdecl d2_DrawAnimationSlot(int i, int tex);
void __cdecl d2_DrawBitmapElement(int slot, int surface);
void __cdecl d2_DrawCityCoatOfArms(void);
void __cdecl d2_DrawCombatParticipants(char* ids, int originX, int originY);
void __cdecl d2_DrawDependencyLine(int x0, int y0, int x1, int y1);
extern int d2_DrawDepthIndex;
void __cdecl d2_DrawElementTooltip(char* e);
void __cdecl d2_DrawField(int idx, int surf);
void __cdecl d2_DrawFieldSliderPopup(char* f, int surf);
int __cdecl d2_DrawMouseCursor(int x, int y);
void __cdecl d2_DrawNetLobbyPlayerInfo(void);
int __cdecl d2_DrawOrMeasureSpriteFrame(int x, int y, char* context, char* h, unsigned char idx, char scale, int alt);
int __cdecl d2_DrawPartyStoreItems(int x, int y, int mode);
int __cdecl d2_DrawPricedItemSlot(int x, int y, int layer, int itemId, int a5);
int __cdecl d2_DrawResource(int x, int y, int idx, int surface);
int __cdecl d2_DrawScaledSpriteQuad(int x, int y, int surf, void* shapeBank, int idx, float scale, int tint);
void __cdecl d2_DrawSegmentedBar(int x0, int y, int len, int t);
int __cdecl d2_DrawShapeFrameDispatch(int x, int y, void* surf, void* bank, unsigned int frameIdx);
void __cdecl d2_DrawSkillBar(int x, int y, char* entity, int skillIndex, int bar);
void __cdecl d2_DrawTextButton(int slotIndex, int surface);
void __cdecl d2_DrawTexturedQuad(int a1, int a2, int a3, int a4, int tex, float alpha);
void __cdecl d2_DrawValueGauge(int slotIndex, int surfaceArg);
void __cdecl d2_DrawWindowFrame(int wnd, int page, int icon);
void __cdecl d2_DrawWrappedText(int slot, int n, char* out);
int __cdecl d2_EditSlotTextInput(int a, int b, char* text);
void __cdecl d2_EvalCubicBezier2D(float* a, float* b, float* c, float* d, float t, float* out);
int __cdecl d2_FindFreeElementSlot(void);
int __cdecl d2_FindLinkedRecordIndex(char* p, char* target);
void __cdecl d2_FocusBookmarkSlot(void);
extern int d2_FontHeight;
void __cdecl d2_FormatCandidateRolePair(char* o, char* buf);
void __cdecl d2_FormatPriceText(int a1, int output);
void __cdecl d2_FormatWorkerFullName(void* record, void* output);
extern char d2_FormsPath[256];
void __cdecl d2_FreeAllSprites(void);
void __cdecl d2_FreeAnimationSlot(int index);
void __cdecl d2_FreeHudRectSlot(int i);
void __cdecl d2_FreeOverlaySprite(void* node);
void __cdecl d2_FreeSpriteRemapLut(void);
void __cdecl d2_FreeWindowSlot(int index);
unsigned short __cdecl d2_GetBardPoemTextId(unsigned short a0, unsigned short a1);
char* __cdecl d2_GetCurrentTextLogRecord(void);
int __cdecl d2_GetEntityGearIcons(char* entity, int* out);
int __cdecl d2_GetHudThemeResourceId(void);
int __cdecl d2_GetRadioGroupSelection(int a);
char* __cdecl d2_GetShapeListEntry(char* p, int i);
void __cdecl d2_GetValueGaugeStepLabel(int slot, int n, char* out);
extern int d2_GrabpflegeTitleId;
void __cdecl d2_HandleEntityChooser(void);
void __cdecl d2_HandleErnten(char* building, int plant_table);
void __cdecl d2_HandleMarketSquareObjects(int arg);
void __cdecl d2_HandleSliderDrag(void);
void __cdecl d2_HandleSliderInput(void);
void __cdecl d2_HandleTextInput(void);
void __cdecl d2_HideTutorialHint(void);
void __cdecl d2_HideTutorialPrompt(void);
int __cdecl d2_HitTestGui(int x, int y);
extern int d2_HoveredWindow;
void __cdecl d2_InitCombatUnitCards(void);
void __cdecl d2_InitDefaultBookmarks(void);
void __cdecl d2_InitDefaultMenueProfile(void);
void __cdecl d2_InitNetLobbyButtons(void);
void __cdecl d2_InitOverlayState(void);
void __cdecl d2_InitWorkerOverlaySlots(char* windowContext, char* entityName);
int __cdecl d2_IsTutorialActionAllowed(int mask);
int __cdecl d2_IsTutorialInactive(void);
extern char d2_KanoneHitTable[];
void __cdecl d2_LoadBackgroundTexture(char* name, int index);
void __cdecl d2_LoadBuildingGroundplan(void);
void __cdecl d2_LoadingScreenTimerCallback(void);
void __cdecl d2_MarkDialogFormControls(int mark);
extern int d2_MouseBottomBoundary;
extern int d2_MouseRightBoundary;
extern int d2_MouseTopBoundary;
extern int d2_MouseX;
extern int d2_MouseY;
int __cdecl d2_NextPowerOfTwo(int n);
char* __cdecl d2_NextTextLogRecord(void);
int __cdecl d2_NoopTargetPickerCallback(void);
void __cdecl d2_NormalizeWindowButtonWidths(int win);
void __cdecl d2_OnLostRenderToSurface(void);
int __cdecl d2_Open(int a0, int a1, int screenHeight, char* a3, char* a4);
void __cdecl d2_OpenBuildingInfoPanel(void);
void __cdecl d2_OpenContactEinkaufPanel(char* e);
void __cdecl d2_OpenDuelTargetPicker(int enabled);
void __cdecl d2_OpenDunkleEcke(char* building, char* context);
void __cdecl d2_OpenFriedhofFogDialog(int building);
void __cdecl d2_OpenMarktstandPanel(int buildingArg, int queryTypeId);
int __cdecl d2_OpenObjektUpgradeTooltip(int id);
void __cdecl d2_OpenPersonInfoPanel(char* e);
void __cdecl d2_OpenRathausGebInfo(void);
void __cdecl d2_OpenRaubzugDialog(int unused, char* e);
void __cdecl d2_OpenRazziaDialog(int e);
void __cdecl d2_OpenRentAGraveDialog(unsigned char* a0Arg);
void __cdecl d2_OpenStammtischDialog(char* building, char* room);
void __cdecl d2_OpenTagesordnungDialog(void);
void __cdecl d2_OpenTransporterInfoPanel(unsigned short* e);
int __cdecl d2_OpenTutorialMainDialog(void);
void __cdecl d2_OpenTutorialProgress(void);
void __cdecl d2_OpenUeberfallDialog(char* a);
extern char * d2_OverlaySprites[];
unsigned int __cdecl d2_PackColorForPixelFormat(int r, int g, unsigned char b);
void __cdecl d2_PauseTutorialUpdates(void);
extern int d2_PlayerStatsActiveTab;
extern unsigned char d2_PlotRadius;
void __cdecl d2_PollRadioSlotControl(int* p);
void __cdecl d2_PollRadioSlots(void);
int __cdecl d2_PollTutorialVoiceDone(void);
void __cdecl d2_PopulateBookActionGauge(int eArg, int gArg, int a3, int a4);
void __cdecl d2_PopulateDealSummaryList(int win, int sub, int idx, int unused);
void __cdecl d2_PopulateHireCandidateRows(unsigned int a0, unsigned int* a1, int a2, int a3);
void __cdecl d2_PopulateProdSettingBars(int dlg, int* rawList, int* bars, int* icons);
void __cdecl d2_PositionFormWindows(int groupIndex, int a1);
void __cdecl d2_ProjectMapCoordToScreen(char* obj, int offsetX, int offsetY);
int __cdecl d2_PromptNetworkHost(void);
int __cdecl d2_PromptSoeldnerAmountDialog(void);
void __cdecl d2_PruneBookmarkSlots(void);
int __cdecl d2_QueryElementResourceSize(int id, int* out, int* out2);
int __cdecl d2_QuerySurfaceDesc(char *parent, int *out);
extern int d2_QueuedQuadCount;
extern int d2_QuickChatLastTick;
extern char d2_RadioGroups[];
int __cdecl d2_ReadBmp24Dimensions(const char* name);
void __cdecl d2_RebuildQuadVertexBuffer(void);
void __cdecl d2_RefreshNetLobbyChatLog(void);
void __cdecl d2_RefreshRentAGraveOptions(char* a, int dlg, int mode, int* ids, int* sel);
int __cdecl d2_ReleaseQuadVertexBuffer(void);
void __cdecl d2_ReleaseRenderToSurface(void);
void __cdecl d2_RemoveElement(int slot);
void __cdecl d2_RenderAllElements(int clearAll);
void __cdecl d2_RenderAndPresentFrame(void);
void __cdecl d2_RenderCandidateStatCards(int* ctx);
void __cdecl d2_RenderDialogIconsAndText(int a);
void __cdecl d2_RenderDiceRollIcons(int a, unsigned char* p);
void __cdecl d2_RenderFormToTextures(int slot);
void __cdecl d2_RenderMarkupLine(int unused, int y, int surf, int win, int flag, int newflags, int xstart, int xlimit);
void __cdecl d2_RenderMarkupText(int a0, int a1);
void __cdecl d2_RenderPlayerDiceIcons(int text, unsigned char* player);
void __cdecl d2_RenderProduktionStockRows(int windowId, int formId, int rowCount, int filterId, int mode);
extern int d2_RenderSurfaceWidth;
extern void * d2_RenderToSurface;
void __cdecl d2_ReorderControlStack(int slot);
void __cdecl d2_ResetBookmarkSlots(void);
void __cdecl d2_ResetDirtyRectOwner(char *p);
int __cdecl d2_ResetDisplaySurface(void);
void __cdecl d2_ResetElementTriple(char* obj);
void __cdecl d2_ResetFormBackground(int form_idx);
void __cdecl d2_ResetKanoneHitTable(void);
void __cdecl d2_ResetQuadDeviceState(void);
void __cdecl d2_ResetRenderToSurface(void);
void __cdecl d2_ResetRouteRadioGroup(void);
void __cdecl d2_ResetSelectedControl(void);
void __cdecl d2_ResetSelectionAndInput(void);
void __cdecl d2_ResetTutorialStep(void);
void __cdecl d2_ResetUiInputAndBounds(void);
void __cdecl d2_ResizeWindow(int w, int h, int win);
void __cdecl d2_RestoreFormPageTextures(int slot);
void __cdecl d2_RestoreHudAfterDialog(void);
void __cdecl d2_RestoreHudAfterPause(void);
void __cdecl d2_RestoreHudPanels(void);
void __cdecl d2_ResumeTutorialUpdates(void);
void __cdecl d2_RollSeanceAudioPairs(int n, int* a, int* b, int base);
extern int d2_RouteRadioGroupId;
void __cdecl d2_RunAblassDialog(int churchBuilding, int message);
void __cdecl d2_RunAdvancedGfxOptionsDialog(void);
void __cdecl d2_RunAlchemistryWorkshopDialog(char* e);
void __cdecl d2_RunAlchemyDialog(char* a0);
void __cdecl d2_RunAmtCandidatesMenu(void);
void __cdecl d2_RunAmtChamberMenu(void* cb, int textId, int enableFirst);
int __cdecl d2_RunBeatupDialog(unsigned short* entity);
int __cdecl d2_RunBeweiseDetailsTrialDialog(char* actor, char* target);
int __cdecl d2_RunBeweiseSichtenDialog(char* e, char* a2);
int __cdecl d2_RunBonusAmountDialog(void);
void __cdecl d2_RunBorrowerKrediteDialog(char* owner, int id);
int __cdecl d2_RunCardGameDialog(void);
void __cdecl d2_RunChatConsole(void);
int __cdecl d2_RunChooseCityDialog(int unused, int network);
int __cdecl d2_RunChooseHistoryDialog(void);
int __cdecl d2_RunChooseHistoryLevelDialog(int n);
int __cdecl d2_RunChooseIntroMenu(void);
int __cdecl d2_RunChooseMissionDialog(void);
void __cdecl d2_RunChooseOpponentsDialog(int n);
int __cdecl d2_RunChoosePlayerDialog(int a0, int a1);
int __cdecl d2_RunChooseTalentDialog(void);
void __cdecl d2_RunChurchSermonDialog(char* building);
void __cdecl d2_RunContactMenu(void *a);
int __cdecl d2_RunCourtshipDialog(int entity, int* request);
int __cdecl d2_RunDomizilSkillConfirmDialog(char* entity, int* who, int kind);
int __cdecl d2_RunDomizilSkillDialog(char* e, int* unused);
void __cdecl d2_RunDuellPromptDialog(void);
void __cdecl d2_RunDunkleEckeOwnerDialog(char* building, char* context, char* entry);
int __cdecl d2_RunErpressungDialog(void* entity, void* request);
void __cdecl d2_RunFriedhofActions(int arg);
void __cdecl d2_RunGebHotkeysDialog(void);
void __cdecl d2_RunGelageDialog(char* a);
int __cdecl d2_RunGeldInfoDialog(void);
void __cdecl d2_RunGeldleiheWechselDialog(char* obj);
void __cdecl d2_RunGesetzbuchDialog(int cmd);
void __cdecl d2_RunGesetzbuchInfoDialog(int textId, int value);
void __cdecl d2_RunHandelSuchenDialog(int gebaeude, int a1);
void __cdecl d2_RunHighOfficePrivilegeDialog(void);
void __cdecl d2_RunKerkermeisterBribeDialog(char* building);
void __cdecl d2_RunKerkerplanDialog(int obj);
void __cdecl d2_RunKircheSpendenDialog(char* gebaeude);
void __cdecl d2_RunKontorTradeHud(int a);
void __cdecl d2_RunKreditFreigabeDialog(char* o);
void __cdecl d2_RunKreditGeberDialog(char* building);
void __cdecl d2_RunLiegeplanDialog(int p);
int __cdecl d2_RunLoadNetworkGameDialog(void);
int __cdecl d2_RunMeisterListeDialog(void);
int __cdecl d2_RunNetLobbySetup(void);
void __cdecl d2_RunOfficeDiscordDialog(int officeKind);
int __cdecl d2_RunOfficeDismissalDialog(unsigned short* target);
void __cdecl d2_RunOfficeFeudDialog(int a1);
void __cdecl d2_RunOwnBeweiseSichtenDialog(char* unused);
void __cdecl d2_RunPersonalbuchDialog(char* building, char* winCtx);
int __cdecl d2_RunPlayerEditorDialog(int msg, int param);
void __cdecl d2_RunProdSettingsDialog(int building, unsigned short* actor);
int __cdecl d2_RunRaeuberlagerTargetDialog(int unusedFlags, char* object);
void __cdecl d2_RunRoomUpgradeDialog(unsigned char* productionBuilding);
void __cdecl d2_RunRoundSummaryDialog(void);
void __cdecl d2_RunSchleichendeLaehmungDialog(int gebaeudeArg);
void __cdecl d2_RunSchwarzesBrettDialog(void);
char* __cdecl d2_RunSeance(char* a1, char* scriptSubjectArg);
void __cdecl d2_RunSeanceDialog(char* e, char* res);
void __cdecl d2_RunSeanceItemsDialog(char* e, char* res);
int __cdecl d2_RunSeanceMenu(int entity, char* s, int resultOut);
void __cdecl d2_RunSeanceTreasureDialog(char* e, char* res);
void __cdecl d2_RunSpecialMissionDialog(int flags);
void __cdecl d2_RunSpyCabinetDialog(int a0);
void __cdecl d2_RunStammbaumDialog(int a0, int a1, int a2, int a3);
void __cdecl d2_RunTaufeDialog(char* e, int unused);
void __cdecl d2_RunTheatreCutscenePicker(void);
int __cdecl d2_RunTradeInventoryPanel(int buildingArg, int modeFlags);
int __cdecl d2_RunUnterschlagungDialog(char* entity, int* request);
void __cdecl d2_RunWechselGebuehrenDialog(char* o);
void __cdecl d2_RunWeinkellerDialog(void);
int __cdecl d2_RunWerbungDialog(unsigned short* target);
void __cdecl d2_RunWorldHudLoop(void);
void __cdecl d2_RunZigeunerBlutracheDialog(void *arg);
void __cdecl d2_RunZigeunerInteriorHud(int a);
void __cdecl d2_RunZunftLevel2Menu(int a);
void __cdecl d2_RunZunftPreismanipulationDialog(int menu);
void __cdecl d2_SaveBookmarkSlot(int index);
void __cdecl d2_SaveScreenshot(void);
extern int d2_ScreenSurface;
int __cdecl d2_ScrollMapViewport(char* w);
int __cdecl d2_ScrollMinimapViewport(char* widget);
extern int d2_ScrollPergaBottomElem;
extern int d2_ScrollPergaTopElem;
void __cdecl d2_ScrollWindow(int delta, int step, int k);
void __cdecl d2_SelectClickedCombatWorker(void);
void __cdecl d2_SelectRadioGroup(int g, int sel);
void __cdecl d2_SelectSchutzgeldTarget(char* building);
int __cdecl d2_SendAlchemyResearch(char* e, int* list);
void __cdecl d2_SetActiveTextColor(unsigned char r, unsigned char g, unsigned char b);
void __cdecl d2_SetClipRect(int x, int y, int w, int h);
void __cdecl d2_SetDisplayCounter(int id, int val);
void __cdecl d2_SetElementPipeStrings(int index, int count, ...);
void __cdecl d2_SetElementScale(int id, int scale);
void __cdecl d2_SetElementWidth(int index, int width);
void __cdecl d2_SetEventLeisteVisibility(int a1);
void __cdecl d2_SetFieldEntryText(int index, int text_index);
void __cdecl d2_SetFieldTextId(int fld, int str);
void __cdecl d2_SetFormVisibilityIfAllowed(int k, int flag);
void __cdecl d2_SetFormVisible(int k, int flag);
void __cdecl d2_SetGroupVisibility(int k, int flag);
void __cdecl d2_SetProgressPercent(int a, int pct);
void __cdecl d2_SetSurfaceClipRect(int x, int y, int w, int h, char* surf);
void __cdecl d2_SetTextColor(unsigned char r, unsigned char g, unsigned char b);
void __cdecl d2_SetTooltipPanelVisible(int visible);
void __cdecl d2_SetValueGaugeFlags(int i, int v);
void __cdecl d2_ShowAmountDialog(void);
void __cdecl d2_ShowAnschwaerzenDialog(int selected_obj);
void __cdecl d2_ShowBardPoemDialog(void);
int __cdecl d2_ShowBecircenDialog(unsigned short* target);
void __cdecl d2_ShowBeweiseDetails(unsigned short* who, unsigned short* e);
void __cdecl d2_ShowBuildingInfoPanel(unsigned char* building);
void __cdecl d2_ShowBuildingMenu(void);
void __cdecl d2_ShowCharacterActionDebug(void);
int __cdecl d2_ShowChooseNetworkDialog(void);
int __cdecl d2_ShowChooseProfessionDialog2(void* actor, void* request);
int __cdecl d2_ShowDuelChallengeDialog(unsigned char* e);
void __cdecl d2_ShowDunkleEcke(char* building, char* a1);
void __cdecl d2_ShowFestInvitation(int a0,int a1);
void __cdecl d2_ShowGameOptions(void);
void __cdecl d2_ShowGebaeudeItemInfoPanel(unsigned short* item);
int __cdecl d2_ShowGesetzDialog(char* entity, int* request);
void __cdecl d2_ShowGraphicsOptions(void);
int __cdecl d2_ShowIncitingHatredDialog(char* actor, char* request);
void __cdecl d2_ShowKircheTop5(void);
void __cdecl d2_ShowLagerInventoryDebug(void);
int __cdecl d2_ShowLoadGameMenu(void);
void __cdecl d2_ShowLoadingScreen(void);
void __cdecl d2_ShowLoanDialog(char* p);
void __cdecl d2_ShowMeisterbriefPendingDialog(void);
void __cdecl d2_ShowMemoryStats(void);
int __cdecl d2_ShowMessageBox(char *text, unsigned int flags);
int __cdecl d2_ShowMissionBriefingDialog(int a1, int flags);
void __cdecl d2_ShowMissionForEntity(int key);
void __cdecl d2_ShowMissionSpecDialog(int a1, int flags);
int __cdecl d2_ShowNetworkLoadDialog(void);
void __cdecl d2_ShowNetworkLoadStatus(unsigned int message);
int __cdecl d2_ShowObjectTooltip(int itemId);
void __cdecl d2_ShowOfficeApplicationDialog(void);
void __cdecl d2_ShowPlayerObjektCounts(void);
void __cdecl d2_ShowPrivilegMessage(char* x, int mode, int y);
void __cdecl d2_ShowProductionSelection(char* a);
void __cdecl d2_ShowRenovationDialog(unsigned char* eArg);
void __cdecl d2_ShowScriptMemory(void);
int __cdecl d2_ShowServerBrowser(int a0);
void __cdecl d2_ShowSmapDiagnostics(void);
void __cdecl d2_ShowSoundOptions(void);
void __cdecl d2_ShowSpielerInfoDialog(void* raw_person, int read_only);
void __cdecl d2_ShowTaxStatistics(void);
void __cdecl d2_ShowTutorialInlineForm(void);
int __cdecl d2_ShowTutorialPage(void);
void __cdecl d2_ShowTutorialStepMessage(void);
void __cdecl d2_ShowUseObjDialog(char* text);
void __cdecl d2_ShutdownOverlayState(void);
void __cdecl d2_ShutdownTutorial(void);
void __cdecl d2_StartGrabpflege(int a);
int __cdecl d2_StartLocalSessionSetup(void);
void __cdecl d2_StartRaubzugTargetSelect(char* building);
int __cdecl d2_StartSinglePlayerChooseCity(void);
extern int d2_SuppressOverlay;
void __cdecl d2_ToggleActionPopupBar(int a);
void __cdecl d2_ToggleMessageFilterFlag(int id, int on);
void __cdecl d2_ToggleMouseClipBounds(int save);
extern int d2_TutorialActive;
int __cdecl d2_TutorialAllowsFlag(int a1);
extern int d2_TutorialPaused;
extern int d2_TutorialSampleBanks[6];
extern float d2_UiScale;
void __cdecl d2_UpdateAllRoutePointImages(void);
void __cdecl d2_UpdateAllScreenFades(void);
void __cdecl d2_UpdateAnimations(void);
void __cdecl d2_UpdateBuildingWorkerSlots(char* building);
void __cdecl d2_UpdateCardGameBetGauge(int show);
void __cdecl d2_UpdateCombatUnitHud(void);
void __cdecl d2_UpdateDealSummaryLog(char* w);
void __cdecl d2_UpdateGauge(int eArg, int gArg, int full);
void __cdecl d2_UpdateHudVisibility(int show);
void __cdecl d2_UpdateKanoneCamera(char* o, float dt);
void __cdecl d2_UpdateMouseCursorOffset(void);
void __cdecl d2_UpdateMouseHoverAndScroll(void);
int __cdecl d2_UpdateProgressBar(int h, int total, int reset);
void __cdecl d2_UpdateProgressOverlay(int phase, int cur, int max);
int __cdecl d2_UpdateRentGraveOptions(char* building, int unlockedCount, int unused, int* controlIds, int* selectedIndex);
void __cdecl d2_UpdateScrollPerga(void);
int __cdecl d2_UpdateSelectedControl(void);
int __cdecl d2_UpdateSelectedControlDrag(void);
void __cdecl d2_UpdateSelectionPanel(void);
void __cdecl d2_UpdateSelectionPanels(void);
void __cdecl d2_UpdateTutorialArrow(int a0);
void __cdecl d2_UpdateTutorialProgress(void);
void __cdecl d2_UpdateViewportCenter(int flags);
void __cdecl d2_UpdateVoteTallyIcons(int a1, int reset, int row);
void __cdecl d2_UpdateWindowScroll(int win);
void __cdecl d2_UpdateWorkerOverlaySlots(int panelState, int ownerName);
extern char d2_WindowActiveView[];
extern int d2_WorkerOverlayCartCount;
void __cdecl d2_WritePixelRgb(char* pixel, char r, char g, char b);
extern int d3_ActiveCameraAnimation;
extern char g_f8aae0[];
extern unsigned char gm_EntityBlockedField[];
extern short io_CursorXGold;
extern short io_CursorYGold;
extern short io_PolledCursorX;
extern char s_67d8b0[];
extern unsigned short shp_HalfPixelMask16;
int __cdecl shp_InitRenderState(int suppressDraw, int blendMode);
extern unsigned char shp_KeyColorBlue[3];
extern unsigned int shp_KeyColorRedMask;
extern int shp_ShapeBlendMode;
extern int shp_SuppressDraw;
void __cdecl shp_WriteFrameOffsets(const void* src, char* hdr);
extern char str_dollar_C[];
extern volatile int tb_TimerPaused;
extern volatile int tb_TimerTicks;
extern int * tp_d3_SceneState;
void __cdecl vfs_ResourceShutdownNoop(void);
#endif

#endif
