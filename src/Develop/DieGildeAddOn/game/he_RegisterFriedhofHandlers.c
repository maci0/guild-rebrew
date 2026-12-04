


int he_RegisterHandler(int, void (*)(char*), void (*)(char*));
int he_RegisterActionMeta(int, char*, int, int, int);
void he_StartAction0x88(void);
void he_RunHeimsuchung(void);
void he_RunHauchDesVerfalls(void);
void he_StartRohstoffsuchen(void);
void he_RunRohstoffsuchen(void);
void he_RunGrabpflege(char* a0);
void he_StartDeathPact(void);
void he_RunDeathPact(void);
void he_StartDeathPactPrompt(void);
void he_StartAction0x8e(void);
void he_RunDeathPactCollection(void);
void he_StartUpgraden(void);
#include "Develop/DieGildeAddOn/game/he_action.h"
void he_UpdateNecromancerFog(void);
void he_RunAction0x93(void);
void he_StartFriedhofStealAction(char*);
void he_RunFriedhofStealAction(char*);
void he_StartMeisterpruefung(void);
#include "Develop/Units/d2.v1/client_dialog_helpers.h"

/* ADDRESS: GOLDDE 0x0055df80 */
int he_RegisterFriedhofHandlers(void)
{
	if (he_RegisterHandler(0x88, he_StartAction0x88, he_RunHeimsuchung) || he_RegisterHandler(0x89, he_StartHauchDesVerfalls, he_RunHauchDesVerfalls)
	    || he_RegisterHandler(0x8c, he_StartRohstoffsuchen, he_RunRohstoffsuchen) || he_RegisterHandler(0x8d, he_StartGrabpflege, he_RunGrabpflege)
	    || he_RegisterHandler(0x8a, he_StartDeathPact, he_RunDeathPact) || he_RegisterHandler(0x8b, he_StartDeathPactPrompt, he_HandleDeathPactPrompt)
	    || he_RegisterHandler(0x8d, he_StartGrabpflege, he_RunGrabpflege) || he_RegisterHandler(0x8e, he_StartAction0x8e, he_RunDeathPactCollection)
	    || he_RegisterHandler(0x8f, he_StartUpgraden, he_RunUpgraden) || he_RegisterHandler(0x90, he_StartAction0x90, he_RunAction0x90)
	    || he_RegisterHandler(0x91, he_StartNecromancerFog, he_UpdateNecromancerFog) || he_RegisterHandler(0x93, he_StartAction0x93, he_RunAction0x93)
	    || he_RegisterHandler(0x94, he_StartFriedhofStealAction, he_RunFriedhofStealAction) || he_RegisterHandler(0x92, he_StartMeisterpruefung, he_RunMeisterpruefung)) {
		return 1;
	}
	he_RegisterActionMeta(0x8d, "grabpflege", 1, 0x513, -1);
	he_RegisterActionMeta(0x8c, "Rohstoffsuchen", 1, 0x500, 0xac);
	he_RegisterActionMeta(0x8f, "Upgraden", 0, 0x512, -1);
	he_RegisterActionMeta(0x8a, 0, 0, 0x514, -1);
	he_RegisterActionMeta(0x88, 0, 0, 0x511, -1);
	return 0;
}
