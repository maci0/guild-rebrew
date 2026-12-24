
typedef void (*handler)(char*);

int he_RegisterHandler(int, handler, handler);
void he_RegisterActionMeta(int, char*, int, int, int);
void he_StartAbbau(char*);
void he_RunAbbau(char*);
void he_AllocProduktion(char*);
void he_RunProduktion(char*);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/he_action.h"
extern void d2_NoOp(void);
/* clang-format on */
void he_RunFreieArbeit(char*);
void he_StartSuchen(char*);
void he_RunSuchen(char*);
void he_StartResourceSuchen(char*);
void he_RunResourceSuchen(char*);
void he_RunNeueVorkommenSuchen(char*);
void he_StartHandelsrouteTrade(char*);
void he_RunHandelsrouteTrade(char*);
void he_StartAction0x0c(char*);
void he_RunAction0x0c(char*);
void he_AllocGebaeudeBauen(char*);
void gm_HandleHausbau(char*);
void he_StartGebaeudeBauen(char*);
void he_RunGebaeudeBauen(char*);
void he_StartMissionCheck(char*);
void he_RunMissionCheck(char*);
void he_FreeActionHandlerThunk(char*);

/* 1-byte ret no-op handler pushed at +0x1a8; Gold and GoldDETL fold it into a shared no-op. */
#if defined(REBREW_GOLD)
#define HE_NOOP_RUN_HANDLER ((handler) d2_NoOp)
#elif defined(REBREW_GOLDDETL)
void vfs_ResourceShutdownNoop(void);
#define HE_NOOP_RUN_HANDLER ((handler) vfs_ResourceShutdownNoop)
#else
void he_RunAction0x4dNoop(char*);
#define HE_NOOP_RUN_HANDLER he_RunAction0x4dNoop
#endif

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
#define he_RunFreieArbeit ((handler) d2_NoOp)
#define he_FreeActionThunk he_RunFreeAction
#define he_StartVorkommenGefundenMsg ((handler) d2_NoOp)
#define he_RunGebaeudeBauen ((handler) d2_NoOp)
#define he_StartGebaeudeBauen ((handler) d2_NoOp)
#define he_FreeActionHandlerThunk he_RunFreeAction
#elif defined(REBREW_GOLDDETL)
#define he_FreeActionThunk he_FreeActionHandlerThunk
#endif

/* ADDRESS: GOLDDETL 0x0055b660 */
/* ADDRESS: GOLDDE 0x0056d050 */
int he_RegisterCoreActionHandlers(void)
{
	if (he_RegisterHandler(3, he_StartAbbau, he_RunAbbau) != 0) {
		return 1;
	}
	he_RegisterActionMeta(3, "Abbau", 1, 0x501, 0xac);
	if (he_RegisterHandler(4, he_AllocProduktion, he_RunProduktion) != 0) {
		return 1;
	}
	he_RegisterActionMeta(4, "Produktion", 1, 0x4ff, 0xac);
	if (he_RegisterHandler(5, he_FreeActionThunk, he_RunFreieArbeit) != 0) {
		return 1;
	}
	if (he_RegisterHandler(8, he_StartSuchen, he_RunSuchen) != 0) {
		return 1;
	}
	he_RegisterActionMeta(8, "Suchen", 1, 0x500, 0xac);
	if (he_RegisterHandler(9, he_StartResourceSuchen, he_RunResourceSuchen) != 0) {
		return 1;
	}
	he_RegisterActionMeta(9, "Suchen", 1, 0x500, -1);
	if (he_RegisterHandler(0xa, he_StartVorkommenGefundenMsg, he_RunNeueVorkommenSuchen) != 0) {
		return 1;
	}
	if (he_RegisterHandler(0xb, he_StartHandelsrouteTrade, he_RunHandelsrouteTrade) != 0) {
		return 1;
	}
	if (he_RegisterHandler(0xc, he_StartAction0x0c, he_RunAction0x0c) != 0) {
		return 1;
	}
	if (he_RegisterHandler(0xd, he_AllocGebaeudeBauen, gm_HandleHausbau) != 0) {
		return 1;
	}
	if (he_RegisterHandler(0xe, he_StartGebaeudeBauen, he_RunGebaeudeBauen) != 0) {
		return 1;
	}
	if (he_RegisterHandler(0x4c, he_StartMissionCheck, he_RunMissionCheck) != 0) {
		return 1;
	}
	return he_RegisterHandler(0x4d, he_FreeActionHandlerThunk, HE_NOOP_RUN_HANDLER) != 0;
}
