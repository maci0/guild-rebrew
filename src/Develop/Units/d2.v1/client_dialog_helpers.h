/* Declarations shared by the reconstructed TL client dialog and graph
 * helpers. Each entry names the source of its evidence. Sibling functions
 * are reconstructed and RELOC on Europa1400Gold_TL.exe; entries marked
 * "inferred" come from call sites inside one large row and still need
 * body-level confirmation.
 *
 * Conflicting declarations found while collecting this list:
 *  - Historical formatter conflict: an old GOLD stub had no parameters.
 *    io_FormatTextBuffer is now shared by GOLDTL and GOLD in
 *    game/GOLDTL.io_FormatTextBuffer.c, with buffer, id and format arguments.
 *    The removed stub is not a current declaration context.
 *  - d2_GetControlValue appears with one argument in several files and with
 *    two in d2_RunKreditFreigabeDialog.c. The two-argument form is kept and marked
 *    inferred.
 *  - cm_RequestTransferCurrencyNoKill is declared returning int in some files and void in
 *    others; int is kept.
 *  - gm_GetSeasonTreasury is defined as (char* entity, char season) in
 *    GOLDTL.gm_GetSeasonTreasury.c:7 and declared (char*, char) in
 *    GOLDTL.PrepareBuergerrecht.c:3 and GOLDTL.he_BuyTransportCargoAtStop.c:21, but
 *    call sites treat the entity as a short* record and the season as
 *    an unsigned char (GOLDTL.fcn_004976e0.c:6, GOLDTL.ai_StartAblassKaufen.c:11).
 *    The short pointer form with unsigned char is kept.
 *  - ai_StartKreditNehmen (GoldTL 0x0049e900) is defined (int, short*, char*, char*, char*) in
 *    GOLDTL.fcn_0049e900.c:10 and declared with other shapes at
 *    GOLDTL.ai_StartDomizil.c:11, GOLDTL.ai_StartWohnsitzKaufen.c:15,
 *    GOLDTL.ai_StartSculpture.c:7, and with no arguments in
 *    GOLDTL.am_RegisterGameMethods.c:124. The definition is kept.
 *  - ai_PrepareBuildSite is defined (char*, char*, char*, char*, char*, int) in
 *    GOLDTL.ai_PrepareBuildSite.c:18 and declared with Cmd pointers, Blk24
 *    pointers, or int pointers at GOLDTL.ai_StartBaumeister.c:26,
 *    GOLDTL.ai_StartDomizil.c:10 and GOLDTL.ai_StartSculpture.c:6. The Cmd
 *    pointer form matches the row 0x00498670 call sites and is kept;
 *    the middle argument may be an int mode.
 *  - ai_StartWohnsitzBauen is defined (int, short*, int, Cmd*, Cmd*) in
 *    GOLDTL.ai_StartWohnsitzBauen.c:22 and declared (void) in
 *    GOLDTL.am_RegisterGameMethods.c:42. The definition is kept.
 *  - g_868050 and g_90e094 appear as both char* and unsigned char*
 *    across files. unsigned char* is the majority form and is kept.
 *
 * client_types.h defines Sample_99ec20; users declare g_99ec20[16].
 */
#ifndef CLIENT_DIALOG_HELPERS_H
#define CLIENT_DIALOG_HELPERS_H

/* Graph value passed by value to the graph drawers, SIZE 0x28.
 * Matched siblings 0x005d3980, 0x005d3ad0 and 0x005d3c20. */
typedef struct {
	int id;
	float a;
	float b;
	float c;
	char pad10[0x18];
} GRAPH_VALUE;

/* Action packet passed between the AI selectors and the action runners,
 * SIZE 0x18. Same layout in GOLDTL.ai_StartWohnsitzBauen.c, GOLDTL.fcn_0049e900.c
 * and GOLDTL.ai_PrepareBuildSite.c (there called Blk24). */
typedef struct Cmd {
	char kind;
	int f1;
	int f2;
	int f3;
	int f4;
	int f5;
} Cmd;

/* Lowest value drawn by the graph helpers, CLAMP0 bound.
 * Matched siblings 0x005d3ad0 and 0x005d3c20. */
extern double dbl_0_0;

/* Initial maximum for the graph scaling loop.
 * Matched sibling 0x005d3c20. */
extern float g_662a94;

/* Current screen or menu mode, compared against 0x15..0x18. */
extern int d3_RenderPixelFormat;

/* Dialog busy flag written while a modal dialog runs.
 * Used by d2_RunKreditFreigabeDialog and row 0x00589d00. */
#include "Develop/Units/d2.v1/client_dialog_state.h"

/* Active player or team index byte. */
extern unsigned char gm_ActiveTownIndex;

/* Entity table base, walked with a 0x21c stride. */
extern char gm_EntitySlotTable[];

/* Current cursor or selection triple. Seen in row 0x00589d00. */
extern int gm_GameTime;
extern int gm_GameTimeHour;
extern int gm_GameTimeSliceDword;

/* Unit type table, indexed by the type byte of an entity record and
 * walked with a 0x24d stride. GOLDTL.ai_PrepareBuildSite.c. */
#if defined(REBREW_GOLD)
extern unsigned char* lpGebaeudePROT;
#else
extern unsigned char* lpGebaeudePROT;
#endif

/* Entity record array walked with a 0xa9 stride (0xa900 bytes total).
 * GOLDTL.ai_StartWohnsitzKaufen.c and row 0x00498670. */
extern unsigned char* lpGebaeudeINST;

/* Graph and frame drawing. d2_DrawLine draws one line segment.
 * Matched sibling 0x005d3c20. */
void __cdecl d2_DrawLine(int x0, int y0, int x1, int y1, int r, int g, int b);

/* Graph drawers, all matched RELOC. */
void __cdecl d2_DrawYellowHistoryGraph(GRAPH_VALUE cur, int w, int h);
void __cdecl d2_DrawMagentaHistoryGraph(GRAPH_VALUE cur, int w, int h);
void __cdecl d2_DrawRedHistoryGraph(GRAPH_VALUE cur, int w, int h);

/* Panel begin and window selection. */
void __cdecl d2_ClearPaintbox(void);
int __cdecl d2_ClearWindowChildren(int win, int keep);

/* Dialog construction, from d2_RunKreditFreigabeDialog. */
void* __cdecl d2_LoadForm(short a, short b, char* name);
void __cdecl d2_SetForm(int dlg, int stage);
int __cdecl d2_GetWindowListItem(int dlg, int a, int b);
void __cdecl d2_CreateGuiWindow(int a, int b, int c, int d, int e);
int __cdecl io_AppendText(char*, ...);
int __cdecl main_RunFrameLoop(void* fn, int message);
void __cdecl d2_DestroyForm(int handle);
/* inferred: two-argument form from d2_RunKreditFreigabeDialog */
int __cdecl d2_GetControlValue(int handle, int player);

/* Entity value accessors. cm_RequestTransferCurrencyNoKill additionally returns int. */
void __cdecl cm_BeginPacketFieldDelta(char* base, int entity_id);
void __cdecl cm_AppendPacketFieldDelta(int a, int b, int off, void* value);
void __cdecl cm_AppendPacketFieldValue(int a, int b, int off, void* value);
void __cdecl cm_RequestChangeAttribute(void);
void __cdecl cm_RequestCopyEntityData(int a, int b, int value, int flag);
int __cdecl cm_RequestTransferCurrencyNoKill(int a, int b, unsigned char kind, int amount);

/* Dialog text output. Variadic at every TL call site; see the conflict
 * note above. */
void __cdecl io_FormatTextBuffer(char* out, int id, ...);

/* inferred: seven stack arguments counted at row 0x00549c50 */
void __cdecl fcn_00545e80(int handle, int arg, char* text, int a, int b,
    int c, int d);

/* Dialog line with two text slots. */
int __cdecl he_PostEntityMessage(int id, int arg, char* text1, int flags, int value,
    char* text2);

/* Entity float value. */
float __cdecl gm_GetSeasonPrice(int id, unsigned char kind);

/* AI action selection and scoring. ai_StartWohnsitzBauen picks the records for one
 * action code; ai_StartKreditNehmen (GoldTL 0x0049e900) rates them and fills the two action packets;
 * ai_PrepareBuildSite checks whether the unit can start the action. Types and
 * argument shapes come from their own definitions; see conflicts above. */
int __cdecl ai_StartWohnsitzBauen(int action, short* target, int a2, Cmd* out1,
    Cmd* out2);
int __cdecl ai_StartKreditNehmen(int code, short* target, char* ent, char* out1,
    char* out2);
int __cdecl ai_PrepareBuildSite(int action, short* ent, int mode, Cmd* cmd,
    Cmd* out, int want);

/* Entity season/kind value. The entity is a short* record and the second
 * argument is the active player byte. */
int __cdecl gm_GetSeasonTreasury(short* ent, unsigned char player);

#ifndef REBREW_SERVER
int __cdecl d2_CheckTutCh5Msg29Node155Gate(int* msg);
#endif

#ifndef REBREW_SERVER
int __cdecl d2_ConfirmUeberfall(char* name);
#endif

#ifndef REBREW_SERVER
int __cdecl d2_GetTutCh5SubStep(void);
#endif

#ifndef REBREW_SERVER
void __cdecl d2_GrantTutorialCh5Reward(int a);
#endif

#ifndef REBREW_SERVER
int __cdecl d2_CheckTutCh4Cat12Action0cGate(int* m);
#endif

#ifndef REBREW_SERVER
int __cdecl d2_OpenTaschendiebstahlDialog(int unused, char* e);
#endif

#ifndef REBREW_SERVER
void __cdecl d2_PromptDuellAcceptDialog(char* state);
#endif

#ifndef REBREW_SERVER
int __cdecl d2_RunBeweiseSichtenAltDialog(char* e, char* request);
#endif

#ifndef REBREW_SERVER
int __cdecl d2_ConfirmGrabpflege(char* who, char* request);
#endif

#ifndef REBREW_SERVER
int __cdecl d2_DestroyQuadVertexBuffer(void);
#endif

#ifndef REBREW_SERVER
void __cdecl d2_OpenFriedhofGehilfenDialog(char* e);
#endif

#ifndef REBREW_SERVER
int __cdecl d2_ReadBmpDimensions(const char* name);
#endif

#ifndef REBREW_SERVER
int __cdecl d2_ReleaseQuadVertexBufferThunk(void);
#endif

#ifndef REBREW_SERVER
void __cdecl d2_ShowGildenkasseDialog(char* e);
int __cdecl gm_HandleDrainTargetAP(unsigned char* actor, unsigned char* action);
void __cdecl he_HandleDeathPactPrompt(char* u);
void __cdecl he_RunDuellIntro(char* o);
#endif
void __cdecl he_RunMeisterpruefung(char* a);
void __cdecl he_RunMeisterpruefungNoticePrompt(char* u);
void __cdecl he_RunSchutzgeldDialog(int dlg, int a1, int a2);

int __cdecl d2_CheckTutCh4Cat12Action78Gate(int* m);
int __cdecl d2_ConfirmPatrol(int unused, char* str);
#ifndef REBREW_SERVER
int __cdecl d2_DrawBankSpriteScaled(int x, int y, int unused, void* bank, int idx, float scale);
#endif

#ifndef REBREW_SERVER
void __cdecl d2_HandleTalentLevelDialog(void* p);
#endif

#ifndef REBREW_SERVER
void __cdecl d2_UpdateRoutePointImage(void* r);
#endif

void __cdecl d2_InitTutCh2RathausStep(void* mode);
void __cdecl d2_ResetTextLog(void);
int __cdecl d2_RunMeisterpruefungDialog(void);
int __cdecl d2_RunStadtwacheDispatchDialog(int unused, char* param);
int __cdecl d2_UpdateTutCh2Action110Step(int* msg);
int __cdecl d2_UpdateTutCh4Cat02Msg10Step(int* ev);
int __cdecl gm_HandleAbbitte(char* e, char* o);
#endif /* CLIENT_DIALOG_HELPERS_H */
