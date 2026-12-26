/* Shared declarations for reconstructed TL client dialog/graph helpers.
 * Siblings are RELOC on Europa1400Gold_TL.exe; "inferred" entries come from
 * call sites and still need body confirmation.
 *
 * Resolved declaration conflicts:
 * - io_FormatTextBuffer: shared GOLDTL/GOLD (buffer, id, format) in game/GOLDTL.io_FormatTextBuffer.c.
 * - d2_GetControlValue: 2-arg form (d2_RunKreditFreigabeDialog.c) kept, inferred.
 * - cm_RequestTransferCurrencyNoKill: int return kept (vs void elsewhere).
 * - gm_GetSeasonTreasury: (short*, unsigned char) call-site form kept (defined char*, char in spiel.c).
 * - ai_StartKreditNehmen (0x0049e900): definition (int, short*, char*, char*, char*) kept.
 * - ai_PrepareBuildSite: Cmd* form kept (matches 0x00498670 call sites; defined char*x5, int).
 * - ai_StartWohnsitzBauen: definition (int, short*, int, Cmd*, Cmd*) kept.
 * - g_868050, g_90e094: unsigned char* majority form kept.
 * client_types.h defines Sample_99ec20; callers declare g_99ec20[16].
 */
#ifndef CLIENT_DIALOG_HELPERS_H_INCLUDED
#define CLIENT_DIALOG_HELPERS_H_INCLUDED

#include "Develop/Units/d2.v1/d2_radio_slot.h"
#include "Develop/client_types.h"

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
 * SIZE 0x18. Same layout in GOLDTL.ai_StartWohnsitzBauen.c, GOLDTL.ai_StartKreditNehmen.c (0x0049e900)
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
extern float k_neg_one_f;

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
extern pos14_7f4c00 gm_GameTime;
extern unsigned short gm_GameTimeHour;
extern int gm_GameTimeSliceDword;

/* Unit type table, indexed by the type byte of an entity record and
 * walked with a 0x24d stride. GOLDTL.ai_PrepareBuildSite.c. */
extern unsigned char* lpGebaeudePROT;

/* Entity record array walked with a 0xa9 stride (0xa900 bytes total).
 * GOLDTL.ai_StartWohnsitzKaufen.c and row 0x00498670. */
extern unsigned char* lpGebaeudeINST;

/* Graph and frame drawing. d2_DrawLine draws one line segment.
 * Matched sibling 0x005d3c20. */
void d2_DrawLine(int x0, int y0, int x1, int y1, unsigned char r, unsigned char g, unsigned char b);

/* Graph drawers, all matched RELOC. */
void d2_DrawYellowHistoryGraph(GRAPH_VALUE cur, int w, int h);
void d2_DrawMagentaHistoryGraph(GRAPH_VALUE cur, int w, int h);
void d2_DrawRedHistoryGraph(GRAPH_VALUE cur, int w, int h);

/* Panel begin and window selection. */
void d2_ClearPaintbox(void);
int d2_ClearWindowChildren(int win, int keep);

/* Dialog construction, from d2_RunKreditFreigabeDialog. */
#if defined(REBREW_GOLD)
int d2_LoadForm(short a, short b, char* name);
#else
int d2_LoadForm(int a, int b, char* name);
#endif
int d2_SetForm(int dlg, int stage);
int d2_GetWindowListItem(int dlg, int a, int b);
#if defined(REBREW_GOLD)
int d2_CreateWindow(short a, short b, short c, int d, unsigned int e);
#else
int d2_CreateWindow(unsigned int a, unsigned int b, unsigned int c, int d, unsigned int e);
#endif
int io_AppendText(char*, ...);
int main_RunFrameLoop(int handler_fn, unsigned int flags);
void d2_DestroyForm(int handle);
int d2_GetControlValue(int handle);

/* Entity value accessors. cm_RequestTransferCurrencyNoKill also returns int. */
void cm_BeginPacketFieldDelta(char* base, int entity_id);
int cm_AppendPacketFieldDelta(int a, int b, int off, void* value);
int cm_AppendPacketFieldValue(int a, int b, int off, void* value);
void cm_RequestChangeAttribute(void);
void cm_RequestCopyEntityData(int a, int b, int value, int flag);
int cm_RequestTransferCurrencyNoKill(int a, int b, unsigned char kind, int amount);

/* Dialog text output. Variadic at every TL call site; see the conflict
 * note above. */
void io_FormatTextBuffer(char* out, int id, ...);

/* inferred: seven stack arguments counted at row 0x00549c50 */
int he_MessageBoxQuickjump(
	int id,
	int arg,
	char* text1,
	unsigned char flags,
	int value,
	int x,
	int y,
	char* name,
	char* text2
);

/* Dialog line with two text slots. */
int he_PostEntityMessage(int id, int arg, char* text1, int flags, int value, char* text2);

/* Entity float value. */
float gm_GetSeasonPrice(int id, unsigned char kind);

/* AI action selection and scoring. ai_StartWohnsitzBauen picks the records for one
 * action code; ai_StartKreditNehmen (GoldTL 0x0049e900) rates them and fills the two action packets;
 * ai_PrepareBuildSite checks whether the unit can start the action. Types and
 * argument shapes come from their own definitions; see conflicts above. */
int ai_StartWohnsitzBauen(int action, short* target, int a2, Cmd* out1, Cmd* out2);
int ai_StartKreditNehmen(int code, short* target, char* ent, char* out1, char* out2);
int ai_PrepareBuildSite(int action, short* ent, int mode, Cmd* cmd, Cmd* out, int want);

/* Entity season/kind value. The entity is a short* record and the second
 * argument is the active player byte. */
int gm_GetSeasonTreasury(short* ent, unsigned char player);

#ifndef REBREW_SERVER
int d2_CheckTutCh5Msg29Node155Gate(int* msg);
#endif

#ifndef REBREW_SERVER
int d2_ConfirmUeberfall(char* name);
#endif

#ifndef REBREW_SERVER
int d2_GetTutCh5SubStep(void);
#endif

#ifndef REBREW_SERVER
void d2_GrantTutorialCh5Reward(int a);
#endif

#ifndef REBREW_SERVER
int d2_CheckTutCh4Cat12Action0cGate(int* m);
#endif

#ifndef REBREW_SERVER
int d2_OpenTaschendiebstahlDialog(int unused, char* e);
#endif

#ifndef REBREW_SERVER
void d2_PromptDuellAcceptDialog(char* state);
#endif

#ifndef REBREW_SERVER
int d2_RunBeweiseSichtenAltDialog(char* e, char* request);
#endif

#ifndef REBREW_SERVER
int d2_ConfirmGrabpflege(char* who, char* request);
#endif

#ifndef REBREW_SERVER
int d2_DestroyQuadVertexBuffer(void);
#endif

#ifndef REBREW_SERVER
void d2_OpenFriedhofGehilfenDialog(char* e);
#endif

#ifndef REBREW_SERVER
int d2_ReadBmpDimensions(const char* name);
#endif

#ifndef REBREW_SERVER
int d2_ReleaseQuadVertexBufferThunk(void);
#endif

#ifndef REBREW_SERVER
void d2_ShowGildenkasseDialog(char* e);
int gm_HandleDrainTargetAP(unsigned char* actor, unsigned char* action);
void he_HandleDeathPactPrompt(char* u);
void he_RunDuellIntro(char* o);
#endif
void he_RunMeisterpruefung(char* a);
void he_RunMeisterpruefungNoticePrompt(char* u);
void he_RunSchutzgeldDialog(int dlg, int a1, int a2);

int d2_CheckTutCh4Cat12Action78Gate(int* m);
int d2_ConfirmPatrol(int unused, char* str);
#ifndef REBREW_SERVER
int d2_DrawBankSpriteScaled(int x, int y, int unused, void* bank, int idx, float scale);
void d2_SetQuadVertexColor(int* v, unsigned char r, unsigned char g, unsigned char b);
#endif

#ifndef REBREW_SERVER
void d2_HandleTalentLevelDialog(void* p);
#endif

#ifndef REBREW_SERVER
void d2_UpdateRoutePointImage(D2_RADIO_SLOT* slot);
#endif

void d2_InitTutCh2RathausStep(void* mode);
void lb_ResetChatLog(void);
void d2_RunMeisterpruefungDialog(void);
int d2_RunStadtwacheDispatchDialog(int unused, char* param);
int d2_UpdateTutCh2Action110Step(int* msg);
int d2_UpdateTutCh4Cat02Msg10Step(int* ev);
int gm_HandleAbbitte(char* e, char* o);
#endif /* CLIENT_DIALOG_HELPERS_H_INCLUDED */
