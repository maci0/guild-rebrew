/* clang-format off */
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
/* clang-format on */

int ecmd_Dummy();
int evt_PrintStub();
int PrintInt();
int ecmd_PrintFloat();
int ecmd_Rnd();
int GetTime();
int RunScriptString();
int StopScript();
int ecmd_Sleep();
/* clang-format off */
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */
int KillLocalScripts();

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
#define ecmd_Dummy ai_PrivilegeAction33AlwaysAllowed
#define evt_PrintStub am_RunBuergermeisterUpgrade
#define PrintInt am_RunBuergermeisterUpgrade
#define ecmd_PrintFloat am_RunBuergermeisterUpgrade
#define RunScriptString ecmd_RunScriptInt
#elif defined(REBREW_GOLDDETL)
int CheckGameDisc();
#define ecmd_Dummy CheckGameDisc
#define RunScriptString ecmd_RunScriptInt
#endif

/* Registers the core script commands. */
/* ADDRESS: GOLDTL 0x0040c7c0 */
/* ADDRESS: GOLDDETL 0x0040b5d0 */
/* ADDRESS: GOLDDE 0x0040b8a0 */
void evt_RegisterCoreCommands(void)
{
	evt_ImportCommand("ecmd_Dummy", ecmd_Dummy, 5, 0);
	evt_ImportCommand("Print", evt_PrintStub, 5, 1, 6);
	evt_ImportCommand("PrintInt", PrintInt, 5, 1, 1);
	evt_ImportCommand("PrintFloat", ecmd_PrintFloat, 5, 1, 7);
	evt_ImportCommand("rnd", ecmd_Rnd, 1, 1, 1);
	evt_ImportCommand("GetTime", GetTime, 1, 0);
	evt_ImportCommand("RunScript", RunScript, 1, 1, 6);
	evt_ImportCommand("RunScriptInt", ecmd_RunScriptInt, 1, 2, 6, 1);
	evt_ImportCommand("RunScriptInt2", RunScriptInt2, 1, 3, 6, 1, 1);
	evt_ImportCommand("RunScriptString", RunScriptString, 1, 2, 6, 6);
	evt_ImportCommand("StopScript", StopScript, 5, 1, 1);
	evt_ImportCommand("Sleep", ecmd_Sleep, 5, 1, 1);
	evt_ImportCommand("FindScript", FindScript, 1, 1, 6);
	evt_ImportCommand("KillLocalScripts", KillLocalScripts, 1, 0);
	evt_ImportCommand("CallUserFunction", CallUserFunction, 1, 2, 1, 1);
	evt_ImportCommand("CallUserFunctionExtended", CallUserFunctionExtended, 1, 3, 1, 1, 1);
}
