/* Draft header: included by Gold and GoldTL; D2_CONTROL_TL is GoldTL only. Intended to replace
 * GoldTL control table local views, including D2_TEXT_ENTRY in d2_ShowTxt.c and the Slot/array-cast
 * views documented in t2f4-struct.md. D2_GUI_ITEM and the char-pointer declaration remain pending
 * reconciliation. Payload and mixed-width views are provisional; strings have no proven bound.
 *
 * Resolved (lane 21 review):
 * - Gold keeps GuiEnt and g_00f8f080; the TL view is in the non-Gold branch.
 * - D2_GUI_ITEM, its caller member names, and char *g_1015ea0 remain unchanged; the new type is an
 *   alternate view of the same records, not another object.
 * - D2_TEXT_ENTRY remains local: w/f16/f1c/f1e/f20/f22/f24/f40/bild_offset correspond to
 *   width/height/mode/clip_left/clip_right/clip_top/clip_bottom/
 *   owner_form/value_088. Preserve its typed parent and char *data casts when migrating; no typedef
 *   or pointer-type substitution is implied here.
 * - The payload byte/int overlap and low-byte flags views remain intact; no universal string
 *   capacity or cross-target pointer correspondence is claimed. Migrating any existing declaration
 *   or local view first requires further caller/type-binding reconciliation and target builds. */
#ifndef D2_GUI_H
#define D2_GUI_H

typedef struct D2_BILD_GROESSE {
	char pad00[0x50];
	short breite;
	short hoehe;
} D2_BILD_GROESSE;

#ifdef REBREW_GOLD
#include "Develop/Units/d2.v1/d2_gui_legacy.h"
typedef GuiEnt D2_GUI_ITEM;
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

#else
/* SIZE 0x2f4 */
typedef struct D2_CONTROL_TL {
	int id;          /* 0x000, 4 byte(s): allocation/index field; address and whole-record views also occur */
	int used;        /* 0x004, 4 byte(s): used state in some views */
	int resource_id; /* 0x008, 4 byte(s): element id or value */
	void* data;      /* 0x00c, 4 byte(s): type-specific data pointer; some sources use an integer view */
	int x;           /* 0x010, 4 byte(s): x coordinate */
	int y;           /* 0x014, 4 byte(s): y coordinate */
	int width;       /* 0x018, 4 byte(s): width */
	int height;      /* 0x01c, 4 byte(s): height */
	int kind;        /* 0x020, 4 byte(s): element type */
	int mode;        /* 0x024, 4 byte(s): element mode */
	int clip_left;   /* 0x028, 4 byte(s): left clip bound */
	int clip_right;  /* 0x02c, 4 byte(s): right clip bound */
	int clip_top;    /* 0x030, 4 byte(s): top clip bound */
	int clip_bottom; /* 0x034, 4 byte(s): bottom clip bound */
	int focused;     /* 0x038, 4 byte(s): selection or text value */
	int highlighted; /* 0x03c, 4 byte(s): selection state */
	void* parent;    /* 0x040, 4 byte(s): parent window view; some sources use integer */
	unsigned char unk_044[0x4]; /* 0x044..0x047 */
	int invisible;              /* 0x048, 4 byte(s): visibility or inherited value */
	int disabled;               /* 0x04c, 4 byte(s): disabled state in some users */
	int owner_form;             /* 0x050, 4 byte(s): window/context value; pointer view also used */
	int drop_shadow;            /* 0x054, 4 byte(s): display setting */
	int value_058;              /* 0x058, 4 byte(s): display or dirty state */
	int value_05c;              /* 0x05c, 4 byte(s): visibility or display flag */
	int dimmed;                 /* 0x060, 4 byte(s): display state */
	int value_064;              /* 0x064, 4 byte(s): element state */
	int grayed;                 /* 0x068, 4 byte(s): element state */
	int centered;               /* 0x06c, 4 byte(s): center/alignment flag */
	int right_aligned;          /* 0x070, 4 byte(s): display state */
	int show_value_label;       /* 0x074, 4 byte(s): dirty state */
	int text_hidden;            /* 0x078, 4 byte(s): element flag */
	unsigned char value_07c;    /* 0x07c, 1 byte(s): byte setting */
	unsigned char value_07d;    /* 0x07d, 1 byte(s): byte setting */
	unsigned char unk_07e[0x2]; /* 0x07e..0x07f */
	int scale;                  /* 0x080, 4 byte(s): scale or integer field */
	int font;                   /* 0x084, 4 byte(s): font id or control setting */
	int value_088;              /* 0x088, 4 byte(s): type-dependent value, including stored pointer views */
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
			unsigned char value_0a8;     /* 0x0a8, 1 byte(s): first byte of text in some users */
			unsigned char unk_0a9[0x23]; /* 0x0a9..0x0cb */
			unsigned char value_0cc;     /* 0x0cc, 1 byte(s): first byte of inline text in some users */
			unsigned char unk_0cd[0x3];  /* 0x0cd..0x0cf */
			int value_0d0;               /* 0x0d0, 4 byte(s): integer/text-length view overlapping text */
			unsigned char unk_0d4[0x14]; /* 0x0d4..0x0e7 */
			unsigned char value_0e8;     /* 0x0e8, 1 byte(s): text byte in some users */
			unsigned char unk_0e9[0xe3]; /* 0x0e9..0x1cb */
		} fields;
		unsigned char bytes[0x140]; /* 0x08c..0x1cb */
	} payload;                      /* 0x08c */
	int value_1cc;                  /* 0x1cc, 4 byte(s): text color or display parameter */
	/* Byte operations on the low byte must retain their original width. */
	int flags_1d0;                  /* 0x1d0, 4 byte(s): style flags; low-byte accesses also reported */
	int value_1d4;                  /* 0x1d4, 4 byte(s): integer field */
	int value_1d8;                  /* 0x1d8, 4 byte(s): integer field */
	int label_offset_x;             /* 0x1dc, 4 byte(s): display parameter */
	int label_offset_y;             /* 0x1e0, 4 byte(s): display parameter */
	int overlay_sprite_resource_id; /* 0x1e4, 4 byte(s): image/resource or display value */
	int overlay_sprite_offset_x;    /* 0x1e8, 4 byte(s): display parameter */
	int overlay_sprite_offset_y;    /* 0x1ec, 4 byte(s): display parameter */
	int value_1f0;                  /* 0x1f0, 4 byte(s): window or other integer field */
	union {
		float real;
		int bits;
	} progress;                  /* 0x1f4, 4 byte(s): float progress or integer bit-pattern view */
	unsigned char unk_1f8[0xf4]; /* 0x1f8..0x2eb */
	unsigned char value_2ec;     /* 0x2ec, 1 byte(s): interaction byte */
	unsigned char value_2ed;     /* 0x2ed, 1 byte(s): interaction byte */
	unsigned char unk_2ee[0x2];  /* 0x2ee..0x2ef */
	void* associated_object;     /* 0x2f0, 4 byte(s): associated object pointer; integer views also occur */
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
#include "Develop/Units/d2.v1/d2_screen_dimensions.h"

#endif

extern char* d2_FileObjTable;
extern int d2_ResourceOffset;
/* Liegeplan status text id (inferred role). */
extern int g_14b5730;

/* Inferred argument-slot view; complete backing allocation and owner unknown. */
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
#ifdef REBREW_GOLD
int d2_HitTestWindow(short x, short y);
#else
int d2_HitTestWindow(int x, int y);
#endif
#endif

void shp_ShowShapeBit16(int x, int y, int dst_bits, int sprite);
void shp_ShowShapeBit8OnBit16(void);
int d2_ConfirmEinbruch(int unused, char* e);
int ob_UseInventory(unsigned short* item);
int d2_CreateRenderToSurface(void);
int d2_FindRadioSlotByValue(int a);
int opt_OpenFileSelector(int wait, int mode, int title, int dir, int ext, char* out);
int d2_RunPaymentTargetDialog(char* entity);
int d2_RunSpionageDialog(char* rec);
void ob_RenderTagesordnung(int officeKind, int unused, int level);
int d2_SelectBetriebsPruefungTarget(int unused, char* e);
void d2_SelectPlauschTarget(void);
void d2_SetHoverTooltip(char* obj, int text_id, char* name);
int d2_CheckTutCh4Cat02ActionGate(int* m);
void d2_RunAlternLassenDialog(const unsigned char* entity);
void d2_RunDeathPactDialog(char* gebaeude);
void d2_ShowCityTradeInfoDialog(char* building);

#ifndef REBREW_SERVER
void d2_RunGraveyardDialog(unsigned char* input);
#endif

int d2_ShowGraveyardConfirm(int building, int itemId, unsigned char slotIndex);
void d2_ShowMeisterbriefDialog(void);
void ob_HandelTransportKarrenBauen(int sourceObj);
void d2_ShowTaschendiebstahlDialog(char* obj);
#if defined(REBREW_GOLD)
#define d2_DrawSpriteFromSet shp_ShowShapeFromBank
void shp_ShowShape16BitNoRS(int x, int y, int surf, short* shape);
#else
void d2_BlitRawShape16(int x, int y, int surf, short* shape);
#endif
int d2_UpdateTutCh1Cat0aStep(int* ev);
int d2_UpdateTutCh2Node13Step(int* m);
int d2_UpdateTutCh4Cat12Msg11Step(int* ev);

#ifndef REBREW_SERVER
int d2_RunTaschendiebstahlDialog(int unused, char* param);
#endif

#ifndef REBREW_SERVER
char misc_FindDummy(int value);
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
void d2_ShowHauntingDialog(char* subject);
void d2_ShowWeinkellerDialog(void);
#endif

#ifndef REBREW_SERVER
int opt_SaveGameNetwork(const char* preview);
#endif

#ifndef REBREW_SERVER
void d2_StartZollkasseTargetSelect(int building);
#endif

#ifndef REBREW_SERVER
void d2_UpdateEntityOverlays(int context);
#endif
int shp_ConvertShape(char* p, int mode);
int d2_OpenInputIcon(int x, int y, int w, int h, unsigned char flags);
void d2_SetEditControlText(int slot, char* text);
void d2_ShowAlchemyFormulaBook(int alchemyObjectArg);
int d2_ShowProductionDialog(char* building);
void d2_StartThievesGuildSpyPicker(unsigned char* building);
void d2_RunRohstoffsuchenDialog(unsigned char* gebaeude);
void d2_ShowGeliebteDialog(char* building);
void d2_ClearGauge(void* gauge);
void d2_RunDiebesgildeInfoDialog(char* p);
void d2_RefreshTownView(unsigned char refreshFlags, int groundplanId);
void d2_DrawProduktionSlotGrid(int win, int form, int refreshCounters, int extra, short* modePtr);

#ifndef REBREW_SERVER
int d2_DrawPersonTile(int x, int y, int win, void* selection);
#endif

#ifndef REBREW_SERVER
void d2_SetQuadAlpha(void* verts, unsigned char alpha);
void lc_KircheBeichte(unsigned char* e);
#endif
int opt_MessageBox(int arg, unsigned int flags);
void d2_DrawLawCandidateStatus(int* o);
void io_SetCurrentInput(int slot);
void d2_SetBildArgument(int i, int v);

#ifndef REBREW_SERVER
int ConfirmProductionSelection(int unused, char* a);
int CountDisplayCounters(void);
extern int CursorOsBypass;
extern short CursorY1;
void ResetDisplayCounters(void);
extern unsigned char d3_DayLightVectors[224];
extern unsigned char d3_NightLightVectors[224];
void d2_AcceptLoanOffer(char* building, char* offer);
void d2_AddCouncilSeatMarker(int unused, void* ctx);
int d2_AddMainMenuButton(int index, int text, int windowId);
int d2_AddMenuOptionButton(int menu_option_index, int text_resource_id, int window_id);
#ifdef REBREW_GOLD
void d2_AddDirtyRect(int x, int y, int w, int h);
#else
void d2_AddDirtyRect(int x, int y, int w, int h, char* owner);
#endif
void d2_AddToRadioGroup(int g, int id);
int d2_AddWindowChild(int id, int win);
void d2_AddWindowFrame(int layer, int id);
/* A control coordinate: the Gold clients pass words, the T&L clients ints. */
#ifdef REBREW_GOLD
#define D2_GUI_COORD short
#else
#define D2_GUI_COORD int
#endif
int d2_AddWindowImage(D2_GUI_COORD x, D2_GUI_COORD y, int image, int window_id, int context);
int d2_AddWindowInputIcon(int x, int y, int width, int height, unsigned char flags, int win);
void d2_AddWindowScrollButtons(int x, int y, int win, int target, int id);
int d2_AllocGuiElement(void);
int io_OpenMouseWatch(int a, int b, int c, int d, int e);
int d2_AllocateElement(void);
/* Text table names below are unused. Their number decides operand order in d2_CreateTutorialChapter2. */
extern int d2_AlternLassenTitleTextId;
void d2_FormatCityScrollEntryText(int arg, int textBuf);
void d2_AppendPendingPlayerNames(unsigned char* ctx);
int d2_AppendWindowText(int x, int y, char* text, int win);
void d2_SetSlotVisibility(int id, int flag);
void d2_BindQuadVertexBuffer(void);
int d2_BindTutorialAction(int action);
void d2_BringFormToFront(int k);
void d2_BringWindowToFront(int win);
void d2_BroadcastCutscene0xa2(char* p);
int d2_BuildDependencyDiagram(unsigned char* building, unsigned short* target_item, int width, int height);
void d2_BuildRadioGroupFromSlots(void);
float d2_CalcKanoneProgress(float* a);
int d2_CalculateDependencyDepth(int i);
void d2_CaptureFormPageTextures(int slot, char* upper, char* lower);
void d2_CenterElement(int slot);
void d2_CenterDialogWindows(int k);
void d2_CenterWindow(int idx, int flags);
void d2_CenterWindowAxes(int index, unsigned char flags);
int d2_CheckTutMsg1aNotCat12Node74(int* msg);
int d2_CheckTutorialCueClicked(void);
unsigned int d2_ChooseCharacterModel(int jobCode);
int mis_ChooseMission(int missionKey);
void d2_ChooseNewLoan(char* p);
int main_ChoosePlayerCount(void);
int d2_ChooseProfession(int flags);
int d2_ChooseTutorial(void);
void ob_ChooseWappenInGame(void);
void d2_ClearActionPopupSlots(void);
void shp_CloseAnimation(int i);
void d2_ClearBookmarkSlot(char* p);
void d2_ClearCombatHudSlots(void);
#if defined(REBREW_GOLD)
void d2_DestroyAllFades(void);
#else
void d2_ClearOverlaySprites(void);
#endif
void d2_ClearPaintbox(void);
void d2_ClearPaintboxRect(int x, int y, int width, int height);
void d2_ClearPreviewTexture(void);
void d2_ClearRadioGroup(int i);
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
void he_CloseForm(char* obj);
void d2_CloseAllEntityStatusPopups(void);
void d2_CloseDependencyDiagram(void);
void d2_CloseInventoryPanel(void);
void d2_CloseTutorialProgress(void);
int gfx_CompareRGBPixel(char* left, char* right);
int d2_ComputeShapeSheetSizes(int shapeCount, int cellW, int cellH, int* countOut, int* sizesOut, int allowSplit);
int d2_ConfirmExchangeGoods(char* who, int n, int w, unsigned char k);
int d2_ConfirmFireAlchemist(char* a, int* unused);
void d2_ConfirmMeisterbrief(unsigned char* obj, int mode);
int d2_ConfirmRentAGrave(char* who, int k);
#ifndef REBREW_GOLD
int d2_CreateElement(int x, int y, int resourceId);
#endif
void he_OpenEventBar(void);
int ob_PlayerStatsGebOpen(void);
int hlp_Gebaeude(int i);
int d2_CreateItemRowControls(int row, int id, int* out, int layer);
int d2_CreateRentAGraveDialog(int* s, int locationText);
void d2_CreateRightAlignedText(int text, int b, int c, int d, int e);
int d2_CreateRouteWareSlot(
	unsigned short* cart,
	int slot_count,
	int ware_id,
	int col,
	int x,
	int y,
	int layer,
	int* out
);
int sv_OpenScrollPerga(void);
int d2_CreateShowTxtElement(D2_GUI_COORD xpos, D2_GUI_COORD ypos, char* name);
int d2_CreateButton(int x, int y, int resourceId, int text);
int d2_OpenSlider(int x, int y, int barLength, int value, int maxValue, int resourceId, int flags);
int d2_CreateWindowTextButton(int a, int b, int c);
extern int d2_CurrentElementId;
extern int d2_CurrentFont;
extern int d2_CurrentValueBar;
extern int d2_CurrentWindowId;
extern int d2_VoteRow0Count;
extern int d2_VoteRow1Count;
extern int d2_VoteRow2Count;
void d2_SubRefcount(int i);
extern int d2_DefaultFontId;
void d2_DestroyCardGameForm(void);
void d2_DestroyCombatHud(void);
void d2_DestroyElementTriple(int* p);
void d2_DestroyElement(int index);
void d2_DestroyHudForm(void);
void d2_DestroyHudOverlay(void);
void d2_DestroyMapDialog(int* obj);
void sv_CloseScrollPerga(void);
void sv_CloseInfoForm(void);
int d2_DestroyWindow(int win);
extern int d2_DialogCloseRequested;
int d2_DispatchLawTargetDialog(char* s, int filter, int titleTextId, int callback);
int d2_DispatchTutorialEvent(int a, int b, int c, int d);
#if defined(REBREW_GOLD)
void d2_UpdateAllFades(void);
#else
void d2_DrawAllSprites(void);
#endif
void shp_UpdateAnimation(int slot, int dst);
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
#if defined(REBREW_GOLD)
int shp_ShowShapeScaled(int x, int y, char* context, char* h, unsigned char idx, char scale, int alt);
#else
int d2_DrawOrMeasureSpriteFrame(int x, int y, char* context, char* h, unsigned char idx, char scale, int alt);
#endif
int d2_DrawPartyStoreItems(int x, int y, int mode);
int d2_DrawPricedItemSlot(int x, int y, int layer, int itemId, int priceMode);
#if defined(REBREW_GOLD)
void d2_DrawResource(short x, short y, int idx, int surface);
#else
int d2_DrawResource(int x, int y, int idx, int surface);
#endif
int d2_DrawScaledSpriteQuad(int x, int y, int surf, void* shapeBank, int idx, float scale, int tint);
void d2_DrawSegmentedBar(int x0, int y, int len, int t);
#if defined(REBREW_GOLD)
int shp_ShowShapeFromBankGrayed(int x, int y, void* surf, void* bank, unsigned int frameIdx);
#else
int d2_DrawShapeFrameDispatch(int x, int y, void* surf, void* bank, unsigned int frameIdx);
#endif
void d2_DrawSkillBar(int x, int y, char* entity, int skillIndex, int bar);
void d2_UpdateButton(int slotIndex, int surface);
void d2_DrawTexturedQuad(int x, int y, int w, int h, int tex, float alpha);
void d2_DrawValueGauge(int slotIndex, int surfaceArg);
void d2_DrawPanelFrame(int wnd, int page, int icon);
void d2_DrawWrappedText(int slot, int n, char* out);
int opt_EnterSaveGameName(int a, int b, char* text);
void d2_EvalCubicBezier2D(float* a, float* b, float* c, float* d, float t, float* out);
int d2_FindFreeElementSlot(void);
int d2_FindLinkedRecordIndex(char* p, char* target);
void htk_CheckForQJ(void);
void d2_FormatCandidateRolePair(char* o, char* buf);
void d2_FormatPriceText(int price, int output);
void d2_FormatWorkerFullName(void* record, void* output);
extern char d2_FormsPath[256];
#if defined(REBREW_GOLD)
void d2_FreeAllSprites(void);
#else
void d2_DestroyAllFades(void);
#endif
void shp_CloseAnimation(int index);
void io_CloseMouseWatch(int i);
void d2_DestroyFade(void* node);
void shp_Close(void);
void d2_DestroyForm(int index);
unsigned short lr_ResolveRandomLabel(unsigned short bardEventId, unsigned short poemVariant);
char* lb_GetFirstChatRecord(void);
int d2_GetEntityGearIcons(char* entity, int* out);
int d2_GetHudThemeResourceId(void);
int d2_GetRadioGroupSelection(int a);
#if defined(REBREW_GOLD)
char* d2_GetShapeListEntry(char* p, int i);
#else
char* shp_GetShapePointer(char* p, int i);
#endif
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
void d2_InitCombatUnitCards(void);
void htk_SetPreSettings(void);
void d2_InitDefaultMenueProfile(void);
void d2_InitNetLobbyButtons(void);
void io_Open(void);
void d2_InitWorkerOverlaySlots(char* window_context, char* building);
int d2_IsTutorialActionAllowed(int mask);
int d2_IsTutorialInactive(void);
void d2_SetBackgroundTexture(char* name, int index);
void d2_LoadBuildingGroundplan(void);
void d2_LoadingScreenTimerCallback(void);
void d2_MarkDialogFormControls(int mark);
extern int io_MouseBottomBound;
extern int io_MouseRightBound;
extern int io_MouseTopBound;
extern int d2_NetLobbyForm;
int d2_NextPowerOfTwo(int n);
char* lb_GetNextChatRecord(void);
int d2_NoopTargetPickerCallback(void);
void d2_NormalizeWindowButtonWidths(int win);
void d2_OnLostRenderToSurface(void);
int d2_Open(int windowHandle, int screenWidth, int screenHeight, char* projectName, char* resourceSubpath);
void sv_InfopanelStandard(void);
void lc_HandleEinkauf(char* e);
void d2_OpenDuelTargetPicker(int enabled);
void d2_OpenDunkleEcke(char* building, char* context);
void d2_OpenFriedhofFogDialog(int building);
void d2_OpenMarktstandPanel(int buildingArg, int queryTypeId);
int hlp_ObjekteUpgrades(int id);
void sv_InfopanelPersonen(char* e);
void d2_OpenRathausGebInfo(void);
void d2_OpenRaubzugDialog(int unused, char* e);
void d2_OpenRazziaDialog(int e);
void d2_OpenRentAGraveDialog(unsigned char* a0Arg);
void d2_OpenStammtischDialog(char* building, char* room);
void ob_Tagesordnung_Overwiev(void);
void sv_InfopanelTransporter(unsigned short* e);
int d2_OpenTutorialMainDialog(void);
void d2_OpenTutorialProgress(void);
void d2_OpenUeberfallDialog(char* a);
void d2_PauseTutorialUpdates(void);
extern int d2_PlayerStatsActiveTab;
#include "d2_plot_radius.h"
void d2_Plot(int x, int y, unsigned char r, unsigned char g, unsigned char b);
void d2_PollRadioSlotControl(int* p);
void d2_PollRadioSlots(void);
int d2_PollTutorialVoiceDone(void);
void d2_PopulateBookActionGauge(char* e, void* g, int action_type, int field_index);
void d2_PopulateDealSummaryList(int win, int sub, int idx, int unused);
void d2_PopulateHireCandidateRows(
	unsigned int unused_graveyard,
	unsigned int* dialog_state,
	int previous_group_index,
	int picker_mode
);
void d2_PopulateProdSettingBars(int dlg, int* rawList, int* bars, int* icons);
void d2_PositionFormWindows(int groupIndex, int center);
void d2_ProjectMapCoordToScreen(char* obj, int offsetX, int offsetY);
int main_JoinNetworkGame(void);
int d2_PromptSoeldnerAmountDialog(void);
void htk_ValidateGebKeys(void);
int d2_QueryElementResourceSize(int id, int* out, int* out2);
int gfx_GetSurfaceInfo(char* parent, int* out);
extern int d2_QueuedQuadCount;
extern int d2_QuickChatLastTick;
int gfx_GetBMP24Size(const char* name);
void d2_RebuildQuadVertexBuffer(void);
void d2_RefreshNetLobbyChatLog(void);
void d2_RefreshRentAGraveOptions(char* a, int dlg, int mode, int* ids, int* sel);
int d2_ReleaseQuadVertexBuffer(void);
void d2_ReleaseRenderToSurface(void);
void d2_RemoveElement(int slot);
#if defined(REBREW_GOLD)
void d2_RenderAllElements(void);
#else
void d2_RenderAllElements(int clearAll);
#endif
void d2_RenderAndPresentFrame(void);
void d2_RenderCandidateStatCards(int* ctx);
void d2_RenderDialogIconsAndText(int a);
void d2_RenderDiceRollIcons(int a, unsigned char* p);
void d2_RenderFormToTextures(int slot);
void d2_RenderMarkupLine(int unused, int y, int surf, int win, char flag, int newflags, int xstart, int xlimit);
void d2_TextOut(int surface, int window);
void d2_RenderPlayerDiceIcons(int text, unsigned char* player);
void lc_DrawProdSlotInfo(int windowId, int formId, int rowCount, int filterId, int mode);
extern int d2_RenderSurfaceWidth;
extern void* d2_RenderToSurface;
void d2_ReorderControlStack(int slot);
void htk_Init(void);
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
void opt_ReleaseOptionBackground(void);
void d2_RestoreHudPanels(void);
void d2_ResumeTutorialUpdates(void);
void d2_RollSeanceAudioPairs(int n, int* a, int* b, int base);
#include "Develop/Units/d2.v1/d2_route_state.h"
void lc_KircheAblass(int churchBuilding, int message);
void d2_RunAdvancedGfxOptionsDialog(void);
void d2_RunAlchemistryWorkshopDialog(char* e);
void d2_RunAlchemyDialog(char* building);
void ob_AmtInfoMain(void);
void ob_SelectKammer(void* cb, int textId, int enableFirst);
int d2_RunBeatupDialog(unsigned short* entity);
int d2_RunBeweiseDetailsTrialDialog(char* actor, char* target);
int d2_RunBeweiseSichtenDialog(char* e, char* targetEntity);
int ob_PersonalbuchBonus(void);
void d2_RunBorrowerKrediteDialog(char* owner, int id);
int d2_RunCardGameDialog(void);
void d2_RunChatConsole(void);
int main_ChooseCity(int unused, int network);
int main_ChooseHistory(void);
int mis_ChooseMissionContinueLevel(int n);
int d2_RunChooseIntroMenu(void);
int mis_ChooseMissionLevel(void);
void main_ChooseDifficulty(int n);
int main_ChoosePlayerSlow(int flags, int is_mission);
int main_ChooseCharacterTalentInfo(void);
void lc_KirchePredigtInit(char* building);
void d2_RunContactMenu(void* a);
int ob_Werbung(int entity, int* request);
int d2_RunDomizilSkillConfirmDialog(char* entity, int* who, int kind);
int d2_RunDomizilSkillDialog(char* e, int* unused);
void cut_RoundDuell(void);
void d2_RunDunkleEckeOwnerDialog(char* building, char* context, char* entry);
int d2_RunErpressungDialog(void* entity, void* request);
void d2_RunFriedhofActions(int arg);
void htk_Show(void);
void ob_Gelage(char* a);
int ob_PlayerStatsGeldOpen(void);
void d2_RunGeldleiheWechselDialog(char* obj);
void d2_RunGesetzbuchDialog(int cmd);
void d2_RunGesetzbuchInfoDialog(int textId, int value);
void d2_RunHandelSuchenDialog(int gebaeude, int searchMsg);
void d2_RunHighOfficePrivilegeDialog(void);
void d2_RunKerkermeisterBribeDialog(char* building);
void d2_RunKerkerplanDialog(int obj);
void lc_KircheSpenden(char* gebaeude);
void d2_RunKontorTradeHud(int a);
void d2_RunKreditFreigabeDialog(char* o);
void d2_RunKreditGeberDialog(char* building);
void d2_RunLiegeplanDialog(int p);
int opt_LoadGameNetwork(void);
int ob_PlayerStatsMeisterOpen(void);
int d2_RunNetLobbySetup(void);
void d2_RunOfficeDiscordDialog(int officeKind);
int d2_RunOfficeDismissalDialog(unsigned short* target);
void d2_RunOfficeFeudDialog(int officeEntity);
void d2_RunOwnBeweiseSichtenDialog(char* unused);
void d2_RunPersonalbuchDialog(char* building, char* winCtx);
int d2_RunPlayerEditorDialog(int msg, int param);
void d2_RunProdSettingsDialog(int building, unsigned short* actor);
int d2_RunRaeuberlagerTargetDialog(int unusedFlags, char* object);
void ob_GebaeudeRaumErweitern(unsigned char* productionBuilding);
void main_RundenEndeSpieler(void);
void d2_RunSchleichendeLaehmungDialog(int gebaeudeArg);
void ob_PamphletBrett(void);
char* d2_RunSeance(char* unused, char* scriptSubjectArg);
void d2_RunSeanceDialog(char* e, char* res);
void d2_RunSeanceItemsDialog(char* e, char* res);
int d2_RunSeanceMenu(int entity, char* s, int resultOut);
void d2_RunSeanceTreasureDialog(char* e, char* res);
void mis_ShowContinueNoMission(int flags);
void d2_RunSpyCabinetDialog(int building);
void d2_RunStammbaumDialog(int wurzel_entity_id, int baum_anzeige_flags, int titel_text_token, int frame_loop_flags);
void lc_KircheTaufe(char* e, int unused);
void misc_Theatre(void);
int ob_Transport(int buildingArg, int modeFlags);
int d2_RunUnterschlagungDialog(char* entity, int* request);
void d2_RunWechselGebuehrenDialog(char* o);
void d2_RunWeinkellerDialog(void);
int ob_WerbungChoosePartnerAction(unsigned short* target);
void d2_RunWorldHudLoop(void);
void d2_RunZigeunerBlutracheDialog(void* arg);
void d2_RunZigeunerInteriorHud(int a);
void d2_RunZunftLevel2Menu(int a);
void d2_RunZunftPreismanipulationDialog(int menu);
void htk_SetGebKey(int index);
void htk_GrabScreen(void);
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
void shp_SetShapeColor(unsigned char r, unsigned char g, unsigned char b);
void d2_SetDisplayCounter(int id, int val);
void d2_SetValueGaugeStepLabels(int index, int count, ...);
void d2_SetElementScale(int id, int scale);
void d2_SetElementWidth(int index, int width);
void he_EventBarSetVisible(int visible);
void d2_EqualizeWindowButtonWidths(int win);
void d2_SetFieldEntryText(int index, int text_index);
void d2_SetFormVisibilityIfAllowed(int k, int flag);
void d2_SetFormControlsEnabled(int k, int flag);
void main_UpdateLoadingForm(int a, int pct);
void gfx_SetClipping(int x, int y, int w, int h, char* surf);
#ifdef REBREW_GOLD
void d2_SetValueGaugeFlags(int i, volatile int v);
#else
void d2_SetValueGaugeFlags(int i, int v);
#endif
void d2_ShowAmountDialog(void);
void d2_ShowAnschwaerzenDialog(int selected_obj);
void ob_Tribuene(void);
int d2_ShowBecircenDialog(unsigned short* target);
void d2_ShowBeweiseDetails(unsigned short* who, unsigned short* e);
void sv_InfopanelGebaeude(unsigned char* building);
void d2_ShowBuildingMenu(void);
void misc_ShowPlayer(void);
int main_ChooseNetwork(void);
int d2_ShowChooseProfessionDialog2(void* actor, void* request);
int d2_ShowDuelChallengeDialog(unsigned char* e);
void d2_ShowDunkleEcke(char* building, char* state);
void ob_Fest(int venue_record, int invitation_record);
void opt_GameOptions(void);
void sv_InfopanelObjekte(unsigned short* item);
int d2_ShowGesetzDialog(char* entity, int* request);
void opt_GfxOptions(void);
int d2_ShowIncitingHatredDialog(char* actor, char* request);
void lc_KircheTop5(void);
void misc_MarketCheck(void);
int opt_LoadGame(void);
void main_LoadingFormAppears(void);
void d2_ShowLoanDialog(char* p);
void d2_ShowMeisterbriefPendingDialog(void);
void misc_MemoryCheck(void);
int d2_ShowMessageBox(char* text, unsigned int flags);
int mis_PreviewMission(int mission, int flags);
void mis_ShowMissionForPlayer(int key);
void mis_ShowMission(int mission, int flags);
int main_ContinueNetworkGame(void);
void init_UpdateNetworkInit(unsigned int message);
int hlp_ObjekteHandelsgut(int itemId);
void d2_ShowOfficeApplicationDialog(void);
void d2_ShowPlayerObjektCounts(void);
void prv_Panel(char* x, int mode, int y);
void d2_ShowProductionSelection(char* a);
void ob_GebaeudeRenovieren(unsigned char* eArg);
void misc_CheckScripts(void);
int main_SearchNetworkGame(int load_saved_game);
void misc_CheckDummies(void);
void opt_SfxOptions(void);
void d2_ShowSpielerInfoDialog(void* raw_person, int read_only);
void sim_ViewTaxes(void);
void d2_ShowTutorialInlineForm(void);
int d2_ShowTutorialPage(void);
void d2_ShowTutorialStepMessage(void);
void obj_ShowObjFeedback(char* text);
void io_Close(void);
void d2_ShutdownTutorial(void);
void d2_StartGrabpflege(int a);
int main_NewNetworkGame(void);
void d2_StartRaubzugTargetSelect(char* building);
int main_ChooseGame(void);
extern int d2_SuppressOverlay;
void d2_ToggleActionPopupBar(int a);
void d2_ToggleMessageFilterFlag(int id, int on);
void ctr_LimitMouse(int save);
extern int d2_TutorialActive;
int d2_TutorialAllowsFlag(int mask);
extern int d2_TutorialPaused;
extern int d2_TutorialSampleBanks[6];
extern float d2_UiCenterScale;
void d2_UpdateAllRoutePointImages(void);
#if defined(REBREW_GOLD)
void d2_UpdateAllScreenFades(void);
#else
void d2_UpdateAllFades(void);
#endif
void shp_Timer(void);
void d2_UpdateBuildingWorkerSlots(char* building);
void d2_UpdateCardGameBetGauge(int show);
void d2_UpdateCombatUnitHud(void);
void d2_UpdateDealSummaryLog(char* w);
void d2_UpdateGauge(unsigned char* e, void* g, int full);
void d2_UpdateHudVisibility(int show);
void d2_UpdateKanoneCamera(char* o, float dt);
void d2_UpdateMouseCursorOffset(void);
void io_WindowHandler(void);
int d2_UpdateProgressBar(int h, int total, int reset);
void sv_HandleLoadingProgress(int phase, int cur, int max);
int d2_UpdateRentGraveOptions(char* building, int unlockedCount, int unused, int* controlIds, int* selectedIndex);
void sv_UpdateScrollPerga(void);
int d2_UpdateSelectedControlDrag(void);
void sv_UpdateInfoForm(void);
void sv_HandleInfoForm(void);
void d2_UpdateTutorialArrow(int mode);
void d2_UpdateTutorialProgress(void);
void d2_UpdateViewportCenter(int flags);
void d2_UpdateVoteTallyIcons(int unused, int reset, int row);
void d2_UpdateWindowScroll(int win);
void d2_UpdateWorkerOverlaySlots(int book_window, int current_building);
extern int d2_WorkerOverlayCartCount;
void gfx_SetRGBPixel(char* pixel, char r, char g, char b);
extern int d3_ActiveCameraAnimation;
extern short io_CursorXGold;
extern short io_CursorYGold;
extern short io_PolledCursorX;
extern char str_d2_fadeinfo[];
int shp_Init(int suppressDraw, int blendMode);
extern unsigned char shp_KeyColorBlue[3];
extern unsigned int shp_KeyColorRedMask;
extern int shp_SuppressDraw;
void shp_WriteFrameOffsets(const void* src, char* hdr);
#ifdef str_dollar_C
#undef str_dollar_C
#endif
extern char str_dollar_C[];
#define str_dollar_C "$C"
extern volatile int tb_TimerPaused;
extern volatile int tb_TimerTicks;
extern int* tp_d3_SceneState;
void vfs_ResourceShutdownNoop(void);
int CloseVideo(int id);
char* FindVideoById(int id);
int OpenMovieWindow(char* name, void* hwnd, void* inst, int x, int y, int w, int h, int flags);
int PlayVideo(int id);
long PollVideoEvents(int id, long* p1, long* p2);
void ReleaseVideoInterfaces(char* video);
void ShutdownVideo(void);
int d2_DrawShapeFrameHighlighted(int a, int b, int c, char* p, unsigned char index);
void d2_SetBackdropResource(int arg);
int d2_GetFormWindow(int a, int b);
void d2_RunFortuneTellerHud(int a);
void d2_SetElementEnabled(int idx, int flag);
void d2_RenderAndPresentFrame(void);
void d2_InitWindowBounds(int index);
void main_Menue(void);
int shp_InitLightTable(signed char bias);
#endif

#endif
