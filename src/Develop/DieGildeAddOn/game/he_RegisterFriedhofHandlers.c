int he_RegisterHandler(int, void (*)(char*), void (*)(char*));
int he_RegisterActionMeta(int, char*, int, int, int);
void he_StartAction0x88(void);
void he_RunHeimsuchung(char* obj);
void he_RunHauchDesVerfalls(void);
void he_StartRohstoffsuchen(void);
void he_RunRohstoffsuchen(char* event);
void he_RunGrabpflege(char* a0);
void he_StartDeathPact(char* action);
void he_RunDeathPact(char* event);
void he_StartDeathPactPrompt(void);
void he_StartAction0x8e(void);
void he_RunDeathPactCollection();
void he_StartUpgraden(void);
/* clang-format off */
#include "Develop/DieGildeAddOn/game/he_action.h"
/* clang-format on */
void he_UpdateNecromancerFog(void);
void he_RunAction0x93(char* e);
void he_StartFriedhofStealAction(char*);
void he_RunFriedhofStealAction(char*);
void he_StartMeisterpruefung(void);
/* clang-format off */
#include "Develop/Units/d2.v1/client_dialog_helpers.h"
/* clang-format on */

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
void he_ResetActionEndTime(char*);
#define he_StartFriedhofStealAction he_ResetActionEndTime
#define he_StartMeisterpruefung he_StartDeathPactPrompt
#endif

/* ADDRESS: GOLDDETL 0x0055df80 */
/* ADDRESS: GOLDDE 0x0056f980 */
int he_RegisterFriedhofHandlers(void)
{
	if (he_RegisterHandler(0x88, (void (*)(char*)) he_StartAction0x88, (void (*)(char*)) he_RunHeimsuchung) ||
		he_RegisterHandler(
			0x89,
			(void (*)(char*)) he_StartHauchDesVerfalls,
			(void (*)(char*)) he_RunHauchDesVerfalls
		) ||
		he_RegisterHandler(0x8c, (void (*)(char*)) he_StartRohstoffsuchen, (void (*)(char*)) he_RunRohstoffsuchen) ||
		he_RegisterHandler(0x8d, (void (*)(char*)) he_StartGrabpflege, (void (*)(char*)) he_RunGrabpflege) ||
		he_RegisterHandler(0x8a, (void (*)(char*)) he_StartDeathPact, (void (*)(char*)) he_RunDeathPact) ||
		he_RegisterHandler(
			0x8b,
			(void (*)(char*)) he_StartDeathPactPrompt,
			(void (*)(char*)) he_HandleDeathPactPrompt
		) ||
		he_RegisterHandler(0x8d, (void (*)(char*)) he_StartGrabpflege, (void (*)(char*)) he_RunGrabpflege) ||
		he_RegisterHandler(0x8e, (void (*)(char*)) he_StartAction0x8e, (void (*)(char*)) he_RunDeathPactCollection) ||
		he_RegisterHandler(0x8f, (void (*)(char*)) he_StartUpgraden, (void (*)(char*)) he_RunUpgraden) ||
		he_RegisterHandler(0x90, (void (*)(char*)) he_StartAction0x90, (void (*)(char*)) he_RunAction0x90) ||
		he_RegisterHandler(0x91, (void (*)(char*)) he_StartNecromancerFog, (void (*)(char*)) he_UpdateNecromancerFog) ||
		he_RegisterHandler(0x93, (void (*)(char*)) he_StartAction0x93, (void (*)(char*)) he_RunAction0x93) ||
		he_RegisterHandler(
			0x94,
			(void (*)(char*)) he_StartFriedhofStealAction,
			(void (*)(char*)) he_RunFriedhofStealAction
		) ||
		he_RegisterHandler(0x92, (void (*)(char*)) he_StartMeisterpruefung, (void (*)(char*)) he_RunMeisterpruefung)) {
		return 1;
	}
	he_RegisterActionMeta(0x8d, "grabpflege", 1, 0x513, -1);
	he_RegisterActionMeta(0x8c, "Rohstoffsuchen", 1, 0x500, 0xac);
	he_RegisterActionMeta(0x8f, "Upgraden", 0, 0x512, -1);
	he_RegisterActionMeta(0x8a, 0, 0, 0x514, -1);
	he_RegisterActionMeta(0x88, 0, 0, 0x511, -1);
	return 0;
}
