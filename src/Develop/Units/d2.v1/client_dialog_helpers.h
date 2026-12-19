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
 *    an unsigned char (GOLDTL.ai_StartRepairBuilding.c:6 (0x004976e0), GOLDTL.ai_StartAblassKaufen.c:11).
 *    The short pointer form with unsigned char is kept.
 *  - ai_StartKreditNehmen (GoldTL 0x0049e900) is defined (int, short*, char*, char*, char*) in
 *    GOLDTL.ai_StartKreditNehmen.c:10 (0x0049e900) and declared with other shapes at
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
#ifndef CLIENT_DIALOG_HELPERS_H_INCLUDED
#define CLIENT_DIALOG_HELPERS_H_INCLUDED

#include "Develop/Units/d2.v1/d2_radio_slot.h"
#include "Develop/client_types.h"

#define REBREW_D2_GRAPH_PART 1
#include "Develop/Units/d2.v1/d2_history_graph.h"
#undef REBREW_D2_GRAPH_PART

#define REBREW_AI_CMD_PART 1
#include "Develop/DieGildeAddOn/game/ai_action_cmd.h"
#undef REBREW_AI_CMD_PART

#define REBREW_D2_GRAPH_PART 2
#include "Develop/Units/d2.v1/d2_history_graph.h"
#undef REBREW_D2_GRAPH_PART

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

#define REBREW_D2_GRAPH_PART 3
#include "Develop/Units/d2.v1/d2_history_graph.h"
#undef REBREW_D2_GRAPH_PART

/* Panel begin and window selection. */
void d2_ClearPaintbox(void);
int d2_ClearWindowChildren(int win, int keep);

/* Dialog construction, from d2_RunKreditFreigabeDialog. */
void* d2_LoadForm(short a, short b, char* name);
void d2_SetForm(int dlg, int stage);
int d2_GetWindowListItem(int dlg, int a, int b);
void d2_CreateGuiWindow(int a, int b, int c, int d, int e);
#define REBREW_CLIENT_IO_PART 1
#include "Develop/client_io.h"
#undef REBREW_CLIENT_IO_PART
#include "Develop/main_frame.h"
void d2_DestroyForm(int handle);
/* inferred: two-argument form from d2_RunKreditFreigabeDialog */
int d2_GetControlValue(int handle, int player);

#include "Develop/DieGildeAddOn/command/client_packet_delta.h"

#define REBREW_CLIENT_IO_PART 2
#include "Develop/client_io.h"
#undef REBREW_CLIENT_IO_PART

/* inferred: seven stack arguments counted at row 0x00549c50 */
void he_MessageBoxQuickjump(int handle, int arg, char* text, int a, int b, int c, int d);

/* Dialog line with two text slots. */
int he_PostEntityMessage(int id, int arg, char* text1, int flags, int value, char* text2);

/* Entity float value. */
float gm_GetSeasonPrice(int id, unsigned char kind);

#define REBREW_AI_CMD_PART 2
#include "Develop/DieGildeAddOn/game/ai_action_cmd.h"
#undef REBREW_AI_CMD_PART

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
void d2_ResetTextLog(void);
int d2_RunMeisterpruefungDialog(void);
int d2_RunStadtwacheDispatchDialog(int unused, char* param);
int d2_UpdateTutCh2Action110Step(int* msg);
int d2_UpdateTutCh4Cat02Msg10Step(int* ev);
int gm_HandleAbbitte(char* e, char* o);
#endif /* CLIENT_DIALOG_HELPERS_H_INCLUDED */
