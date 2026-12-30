/* clang-format off */
#include <stdlib.h>
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/client_timer.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

EVT_SCRIPT_RECORD* evt_OpenScript(int);
void evt_RunScriptWithCommandline(char* o, int n, ...);
int evt_ExitScript(int);
extern int ecmd_Sleep(int* ticks);
int evt_FindScript(int id);

#if defined(REBREW_GOLDDETL)
int gm_AlwaysAllowSpecialObjectUse();
#endif

#if !defined(REBREW_GOLD)
/* ADDRESS: GOLDTL 0x0040c3f0 */
int ecmd_Dummy(void)
{
	return 1;
}

/* ADDRESS: GOLDTL 0x0040c400 */
int evt_PrintStub(void)
{
	return 0;
}

/* ADDRESS: GOLDTL 0x0040c410 */
int PrintInt(void)
{
	return 0;
}

/* ADDRESS: GOLDTL 0x0040c420 */
int ecmd_PrintFloat(void)
{
	return 0;
}

#endif
/* ADDRESS: GOLDDETL 0x0040b2b0 */
/* ADDRESS: GOLDDE 0x0040b580 */
int ecmd_Random(int* max_ptr)
{
	if (*max_ptr == 0) {
		return 0;
	}
	return rand() % *max_ptr;
}

/* ADDRESS: GOLDDETL 0x0040b2d0 */
/* ADDRESS: GOLDDE 0x0040b5a0 */
int ecmd_GetTime(void)
{
	return gm_GameTicks * tb_Period;
}

/* ADDRESS: GOLDDETL 0x0040b2e0 */
/* ADDRESS: GOLDDE 0x0040b5b0 */
char* RunScript(int* script_name)
{
	EVT_SCRIPT_RECORD* script;

	script = evt_OpenScript(*script_name);
	if (script == 0) {
		return 0;
	}
	script->context = ((EVT_SCRIPT_RECORD*) evt_CurrentScript)->context;
	script->f_c8c = ((EVT_SCRIPT_RECORD*) evt_CurrentScript)->f_c8c;
	script->scene_context = ((EVT_SCRIPT_RECORD*) evt_CurrentScript)->scene_context;
	evt_RunScript((char*) script);
	return (char*) script;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x0040b610 */
/* ADDRESS: GOLDDE 0x0040b610 */
char* RunScriptInt2(int* script_name, int* first, int* second)
{
	EVT_SCRIPT_RECORD* script;

	script = evt_OpenScript(*script_name);
	if (script == 0) {
		return 0;
	}
	script->context = ((EVT_SCRIPT_RECORD*) evt_CurrentScript)->context;
	script->f_c8c = ((EVT_SCRIPT_RECORD*) evt_CurrentScript)->f_c8c;
	script->scene_context = ((EVT_SCRIPT_RECORD*) evt_CurrentScript)->scene_context;
	evt_RunScriptWithCommandline((char*) script, 2, *first, *second);
	return (char*) script;
}

/* ADDRESS: GOLD 0x0040b680 */
/* ADDRESS: GOLDDE 0x0040b680 */
char* RunScriptInt(int* script_name, int* argument)
{
	EVT_SCRIPT_RECORD* script;

	script = evt_OpenScript(*script_name);
	if (script == 0) {
		return 0;
	}
	script->context = ((EVT_SCRIPT_RECORD*) evt_CurrentScript)->context;
	script->f_c8c = ((EVT_SCRIPT_RECORD*) evt_CurrentScript)->f_c8c;
	script->scene_context = ((EVT_SCRIPT_RECORD*) evt_CurrentScript)->scene_context;
	evt_RunScriptWithCommandline((char*) script, 1, *argument);
	return (char*) script;
}
#else
/* ADDRESS: GOLDTL 0x0040c4c0 */
/* ADDRESS: GOLDDETL 0x0040b340 */
char* RunScriptInt(int* script_name, int* argument)
{
	EVT_SCRIPT_RECORD* script;

	script = evt_OpenScript(*script_name);
	if (script == 0) {
		return 0;
	}
	script->context = ((EVT_SCRIPT_RECORD*) evt_CurrentScript)->context;
	script->f_c8c = ((EVT_SCRIPT_RECORD*) evt_CurrentScript)->f_c8c;
	script->scene_context = ((EVT_SCRIPT_RECORD*) evt_CurrentScript)->scene_context;
	evt_RunScriptWithCommandline((char*) script, 1, *argument);
	return (char*) script;
}

/* ADDRESS: GOLDTL 0x0040c530 */
/* ADDRESS: GOLDDETL 0x0040b3b0 */
char* RunScriptInt2(int* script_name, int* first, int* second)
{
	EVT_SCRIPT_RECORD* script;

	script = evt_OpenScript(*script_name);
	if (script == 0) {
		return 0;
	}
	script->context = ((EVT_SCRIPT_RECORD*) evt_CurrentScript)->context;
	script->f_c8c = ((EVT_SCRIPT_RECORD*) evt_CurrentScript)->f_c8c;
	script->scene_context = ((EVT_SCRIPT_RECORD*) evt_CurrentScript)->scene_context;
	evt_RunScriptWithCommandline((char*) script, 2, *first, *second);
	return (char*) script;
}
#endif

#if !defined(REBREW_GOLD)
char* RunScriptString(int* a, int* b)
{
	EVT_SCRIPT_RECORD* o;

	o = evt_OpenScript(*a);
	if (o == 0) {
		return 0;
	}
	o->context = ((EVT_SCRIPT_RECORD*) evt_CurrentScript)->context;
	o->f_c8c = ((EVT_SCRIPT_RECORD*) evt_CurrentScript)->f_c8c;
	o->scene_context = ((EVT_SCRIPT_RECORD*) evt_CurrentScript)->scene_context;
	evt_RunScriptWithCommandline((char*) o, 1, *b);
	return (char*) o;
}

#endif
/* ADDRESS: GOLDTL 0x0040c610 */
/* ADDRESS: GOLDDETL 0x0040b420 */
/* ADDRESS: GOLD 0x0040b6f0 */
/* ADDRESS: GOLDDE 0x0040b6f0 */
int StopScript(int* p)
{
	evt_ExitScript(*p);
	return 0;
}

/* Sleep. While this command is in progress, wait until the clock reaches the stored base plus the
 * tick count divided by 14. A count of -1 waits forever. The first entry records the clock. */
/* ADDRESS: GOLD 0x0040b710 */
/* ADDRESS: GOLDTL 0x0040c630 */
/* ADDRESS: GOLDDETL 0x0040b440 */
/* ADDRESS: GOLDDE 0x0040b710 */
int ecmd_Sleep(int* ticks)
{
	char* vm;
	int n;

	if (evt_WaitingScriptTask != 0 && *(void**) (evt_WaitingScriptTask + 0x44) == (void*) ecmd_Sleep) {
		vm = evt_CurrentScript;
		n = *ticks;
		if (n != -1 && (unsigned) gm_GameTicks >= (unsigned) (n / 14 + *(int*) (vm + 0xc88))) {
			return 0;
		}
		*(void**) (vm + 0xc60) = (void*) ecmd_Sleep;
		return 0;
	}
	*(void**) (evt_CurrentScript + 0xc60) = (void*) ecmd_Sleep;
	*(int*) (evt_CurrentScript + 0xc88) = gm_GameTicks;
	return 1;
}

/* ADDRESS: GOLDDETL 0x0040b4d0 */
/* ADDRESS: GOLDDE 0x0040b7a0 */
int ecmd_FindScript(int* a)
{
	return evt_FindScript(*a);
}

/* Iterate the 128 0xc98-byte records behind g_6b7e94 and call evt_RequestScriptExit
 * for each active record whose owner differs from g_6b7e98's record. */
/* ADDRESS: GOLDTL 0x0040c6d0 */
/* ADDRESS: GOLDDETL 0x0040b4e0 */
/* ADDRESS: GOLDDE 0x0040b7b0 */
/* ADDRESS: GOLD 0x0040b7b0 */
int ecmd_KillAllLocalScripts(void)
{
	int i;
	int id;
	char* obj;

	for (i = 0; i < 128; i++) {
		obj = *(char**) &evt_ScriptSlots + i * 0xc98;
		id = *(int*) (obj + 0x100);
		if (id == -1) {
			continue;
		}
		if ((*(unsigned char*) (obj + 0x124) & 1) == 0) {
			continue;
		}
		if (*(int*) (obj + 0x104) != ((EVT_SCRIPT_RECORD*) evt_CurrentScript)->context) {
			continue;
		}
		if (id == *(int*) (evt_CurrentScript + 0x100)) {
			continue;
		}
		evt_ExitScript((int) obj);
	}
	return 0;
}

/* ADDRESS: GOLD 0x0040b820 */
/* ADDRESS: GOLDTL 0x0040c740 */
/* ADDRESS: GOLDDETL 0x0040b550 */
/* ADDRESS: GOLDDE 0x0040b820 */
int CallUserFunction(int** pp, int** pp2)
{
	void* g;

	if (*pp == 0) {
		g = evt_CurrentScript;
		evt_ScriptError(g, *(int*) ((char*) g + 0x118), "CallUserFunction(): Invalid userfunction");
		return 0;
	}
	((int (*)(int*)) *pp)(*pp2);
	return 1;
}

/* ADDRESS: GOLD 0x0040b860 */
/* ADDRESS: GOLDTL 0x0040c780 */
/* ADDRESS: GOLDDETL 0x0040b590 */
/* ADDRESS: GOLDDE 0x0040b860 */
int CallUserFunctionExtended(int** pp, int** pp2, int** pp3)
{
	void* g;

	if (*pp == 0) {
		g = evt_CurrentScript;
		evt_ScriptError(g, *(int*) ((char*) g + 0x118), "CallUserFunctionExtended(): Invalid userfunction");
		return 0;
	}
	((int (*)(int*, int*)) *pp)(*pp2, *pp3);
	return 1;
}

/* Registers the core script commands. */
/* ADDRESS: GOLDTL 0x0040c7c0 */
/* ADDRESS: GOLDDETL 0x0040b5d0 */
/* ADDRESS: GOLDDE 0x0040b8a0 */
void ecmd_sc_Open(void)
{
#if defined(REBREW_GOLD)
	/* The Gold linker folded equal functions. */
	evt_ImportCommand("ecmd_Dummy", (int (*)()) ai_PrivilegeAction33AlwaysAllowed, 5, 0);
	evt_ImportCommand("Print", (int (*)()) am_RunBuergermeisterUpgrade, 5, 1, 6);
	evt_ImportCommand("PrintInt", (int (*)()) am_RunBuergermeisterUpgrade, 5, 1, 1);
	evt_ImportCommand("PrintFloat", (int (*)()) am_RunBuergermeisterUpgrade, 5, 1, 7);
#elif defined(REBREW_GOLDDETL)
	evt_ImportCommand("ecmd_Dummy", (int (*)()) gm_AlwaysAllowSpecialObjectUse, 5, 0);
	evt_ImportCommand("Print", (int (*)()) evt_PrintStub, 5, 1, 6);
	evt_ImportCommand("PrintInt", (int (*)()) PrintInt, 5, 1, 1);
	evt_ImportCommand("PrintFloat", (int (*)()) ecmd_PrintFloat, 5, 1, 7);
#else
	evt_ImportCommand("ecmd_Dummy", (int (*)()) ecmd_Dummy, 5, 0);
	evt_ImportCommand("Print", (int (*)()) evt_PrintStub, 5, 1, 6);
	evt_ImportCommand("PrintInt", (int (*)()) PrintInt, 5, 1, 1);
	evt_ImportCommand("PrintFloat", (int (*)()) ecmd_PrintFloat, 5, 1, 7);
#endif
	evt_ImportCommand("rnd", ecmd_Random, 1, 1, 1);
	evt_ImportCommand("GetTime", ecmd_GetTime, 1, 0);
	evt_ImportCommand("RunScript", RunScript, 1, 1, 6);
	evt_ImportCommand("RunScriptInt", (int (*)()) RunScriptInt, 1, 2, 6, 1);
	evt_ImportCommand("RunScriptInt2", RunScriptInt2, 1, 3, 6, 1, 1);
#if defined(REBREW_GOLD) || defined(REBREW_GOLDDETL)
	evt_ImportCommand("RunScriptString", (int (*)()) RunScriptInt, 1, 2, 6, 6);
#else
	evt_ImportCommand("RunScriptString", (int (*)()) RunScriptString, 1, 2, 6, 6);
#endif
	evt_ImportCommand("StopScript", StopScript, 5, 1, 1);
	evt_ImportCommand("Sleep", ecmd_Sleep, 5, 1, 1);
	evt_ImportCommand("FindScript", ecmd_FindScript, 1, 1, 6);
	evt_ImportCommand("KillLocalScripts", ecmd_KillAllLocalScripts, 1, 0);
	evt_ImportCommand("CallUserFunction", CallUserFunction, 1, 2, 1, 1);
	evt_ImportCommand("CallUserFunctionExtended", CallUserFunctionExtended, 1, 3, 1, 1, 1);
}
