/* Action packet used by the client AI selectors.
 * Other translation units define a different local Cmd layout.
 * client_dialog_helpers.h includes one part at the original declaration sites.
 */

#if !defined(REBREW_AI_CMD_PART)
#ifndef AI_ACTION_CMD_H
#define AI_ACTION_CMD_H
#define REBREW_AI_CMD_EMIT_ALL
#endif
#endif

#if defined(REBREW_AI_CMD_EMIT_ALL) || REBREW_AI_CMD_PART == 1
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
#endif

#if defined(REBREW_AI_CMD_EMIT_ALL) || REBREW_AI_CMD_PART == 2
/* AI action selection and scoring. ai_StartWohnsitzBauen picks the records for one
 * action code; ai_StartKreditNehmen (GoldTL 0x0049e900) rates them and fills the two action packets;
 * ai_PrepareBuildSite checks whether the unit can start the action. Types and
 * argument shapes come from their own definitions. */
int ai_StartWohnsitzBauen(int action, short* target, int a2, Cmd* out1, Cmd* out2);
int ai_StartKreditNehmen(int code, short* target, char* ent, char* out1, char* out2);
int ai_PrepareBuildSite(int action, short* ent, int mode, Cmd* cmd, Cmd* out, int want);
#endif

#if defined(REBREW_AI_CMD_EMIT_ALL)
#undef REBREW_AI_CMD_EMIT_ALL
#endif
