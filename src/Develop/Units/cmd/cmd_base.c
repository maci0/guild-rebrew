/* clang-format off */
#include <stdlib.h>
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/client_timer.h"
#include "Develop/DieGildeAddOn/game/spiel.h"
/* clang-format on */

#define VA_40C630 ((int) ecmd_Sleep)

EVT_SCRIPT_RECORD* evt_LoadGfxScript(int);
void evt_CallScriptFunction(char* o, int n, ...);
int evt_RequestScriptExit(int);
extern int ecmd_Sleep(int* ticks);
int evt_FindScriptByName(int id);

#if defined(REBREW_GOLDDETL)
int CheckGameDisc();
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
int ecmd_Dummy();
#endif

#if !defined(REBREW_GOLD)
int evt_PrintStub();
int PrintInt();
int ecmd_PrintFloat();
#endif
int ecmd_Rnd();
int GetTime();
int KillLocalScripts();

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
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
int ecmd_Rnd(int* max_ptr)
{
	if (*max_ptr == 0) {
		return 0;
	}
	return rand() % *max_ptr;
}

/* ADDRESS: GOLDDETL 0x0040b2d0 */
/* ADDRESS: GOLDDE 0x0040b5a0 */
int GetTime(void)
{
	return gm_GameTicks * tb_TimerDelay;
}

/* ADDRESS: GOLDDETL 0x0040b2e0 */
/* ADDRESS: GOLDDE 0x0040b5b0 */
char* RunScript(int* scriptName)
{
	EVT_SCRIPT_RECORD* p;

	p = evt_LoadGfxScript(*scriptName);
	if (p == 0) {
		return 0;
	}
	p->f_104 = *(int*) (evt_CurrentScript + 0x104);
	p->f_c8c = *(int*) (evt_CurrentScript + 0xc8c);
	p->f_c90 = *(int*) (evt_CurrentScript + 0xc90);
	evt_RunScript((char*) p);
	return (char*) p;
}

#if defined(REBREW_GOLD)
/* ADDRESS: GOLDDE 0x0040b610 */
char* RunScriptInt2(int* a, int* b, int* c)
{
	EVT_SCRIPT_RECORD* o;

	o = evt_LoadGfxScript(*a);
	if (o == 0) {
		return 0;
	}
	o->f_104 = *(int*) (evt_CurrentScript + 0x104);
	o->f_c8c = *(int*) (evt_CurrentScript + 0xc8c);
	o->f_c90 = *(int*) (evt_CurrentScript + 0xc90);
	evt_CallScriptFunction((char*) o, 2, *b, *c);
	return (char*) o;
}

/* ADDRESS: GOLD 0x0040b680 */
/* ADDRESS: GOLDDE 0x0040b680 */
char* ecmd_RunScriptInt(int* script_name, int* argument)
{
	EVT_SCRIPT_RECORD* script;

	script = evt_LoadGfxScript(*script_name);
	if (script == 0) {
		return 0;
	}
	script->f_104 = *(int*) (evt_CurrentScript + 0x104);
	script->f_c8c = *(int*) (evt_CurrentScript + 0xc8c);
	script->f_c90 = *(int*) (evt_CurrentScript + 0xc90);
	evt_CallScriptFunction((char*) script, 1, *argument);
	return (char*) script;
}
#else
/* ADDRESS: GOLDTL 0x0040c4c0 */
/* ADDRESS: GOLDDETL 0x0040b340 */
char* ecmd_RunScriptInt(int* script_name, int* argument)
{
	EVT_SCRIPT_RECORD* script;

	script = evt_LoadGfxScript(*script_name);
	if (script == 0) {
		return 0;
	}
	script->f_104 = *(int*) (evt_CurrentScript + 0x104);
	script->f_c8c = *(int*) (evt_CurrentScript + 0xc8c);
	script->f_c90 = *(int*) (evt_CurrentScript + 0xc90);
	evt_CallScriptFunction((char*) script, 1, *argument);
	return (char*) script;
}

/* ADDRESS: GOLDDETL 0x0040b3b0 */
char* RunScriptInt2(int* a, int* b, int* c)
{
	EVT_SCRIPT_RECORD* o;

	o = evt_LoadGfxScript(*a);
	if (o == 0) {
		return 0;
	}
	o->f_104 = *(int*) (evt_CurrentScript + 0x104);
	o->f_c8c = *(int*) (evt_CurrentScript + 0xc8c);
	o->f_c90 = *(int*) (evt_CurrentScript + 0xc90);
	evt_CallScriptFunction((char*) o, 2, *b, *c);
	return (char*) o;
}
#endif

#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
char* RunScriptString(int* a, int* b)
{
	EVT_SCRIPT_RECORD* o;

	o = evt_LoadGfxScript(*a);
	if (o == 0) {
		return 0;
	}
	o->f_104 = *(int*) (evt_CurrentScript + 0x104);
	o->f_c8c = *(int*) (evt_CurrentScript + 0xc8c);
	o->f_c90 = *(int*) (evt_CurrentScript + 0xc90);
	evt_CallScriptFunction((char*) o, 1, *b);
	return (char*) o;
}

#endif
/* ADDRESS: GOLDTL 0x0040c610 */
/* ADDRESS: GOLDDETL 0x0040b420 */
/* ADDRESS: GOLD 0x0040b6f0 */
/* ADDRESS: GOLDDE 0x0040b6f0 */
int StopScript(int* p)
{
	evt_RequestScriptExit(*p);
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
int FindScript(int* a)
{
	return evt_FindScriptByName(*a);
}

/* Iterate the 128 0xc98-byte records behind g_6b7e94 and call evt_RequestScriptExit
 * for each active record whose owner differs from g_6b7e98's record. */
/* ADDRESS: GOLDTL 0x0040c6d0 */
/* ADDRESS: GOLDDETL 0x0040b4e0 */
/* ADDRESS: GOLDDE 0x0040b7b0 */
/* ADDRESS: GOLD 0x0040b7b0 */
int KillLocalScripts(void)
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
		if (*(int*) (obj + 0x104) != *(int*) (evt_CurrentScript + 0x104)) {
			continue;
		}
		if (id == *(int*) (evt_CurrentScript + 0x100)) {
			continue;
		}
		evt_RequestScriptExit(obj);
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
		evt_LogScriptError(g, *(int*) ((char*) g + 0x118), "CallUserFunction(): Invalid userfunction");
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
		evt_LogScriptError(g, *(int*) ((char*) g + 0x118), "CallUserFunctionExtended(): Invalid userfunction");
		return 0;
	}
	((int (*)(int*, int*)) *pp)(*pp2, *pp3);
	return 1;
}

#if defined(REBREW_GOLD)
/* The Gold linker folded equal functions. */
#define ecmd_Dummy ai_PrivilegeAction33AlwaysAllowed
#endif
#if defined(REBREW_GOLD)
#define evt_PrintStub am_RunBuergermeisterUpgrade
#endif
#if defined(REBREW_GOLD)
#define PrintInt am_RunBuergermeisterUpgrade
#endif
#if defined(REBREW_GOLD)
#define ecmd_PrintFloat am_RunBuergermeisterUpgrade
#endif
#if defined(REBREW_GOLD)
#define RunScriptString ecmd_RunScriptInt
#endif
#if defined(REBREW_GOLDDETL)
#define ecmd_Dummy CheckGameDisc
#endif
#if defined(REBREW_GOLDDETL)
#define RunScriptString ecmd_RunScriptInt
#endif
#if defined(REBREW_GOLD)
#define ecmd_RunScriptInt ((int (*)()) ecmd_RunScriptInt)
#endif
#if defined(REBREW_GOLDDETL)
#define ecmd_RunScriptInt ((int (*)()) ecmd_RunScriptInt)
#endif
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define RunScriptString ((int (*)()) RunScriptString)
#endif
#define ai_PrivilegeAction33AlwaysAllowed ((int (*)()) ai_PrivilegeAction33AlwaysAllowed)
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#define ecmd_Dummy ((int (*)()) ecmd_Dummy)
#endif
#define am_RunBuergermeisterUpgrade ((int (*)()) am_RunBuergermeisterUpgrade)
#if !defined(REBREW_GOLD)
#define evt_PrintStub ((int (*)()) evt_PrintStub)
#endif
#if !defined(REBREW_GOLD)
#define PrintInt ((int (*)()) PrintInt)
#endif
#if !defined(REBREW_GOLD)
#define ecmd_PrintFloat ((int (*)()) ecmd_PrintFloat)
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
#if !defined(REBREW_GOLD)
#undef ecmd_PrintFloat
#endif
#if !defined(REBREW_GOLD)
#undef PrintInt
#endif
#if !defined(REBREW_GOLD)
#undef evt_PrintStub
#endif
#undef am_RunBuergermeisterUpgrade
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef ecmd_Dummy
#endif
#undef ai_PrivilegeAction33AlwaysAllowed
#if !defined(REBREW_GOLD) && !defined(REBREW_GOLDDETL)
#undef RunScriptString
#endif
#if defined(REBREW_GOLDDETL)
#undef ecmd_RunScriptInt
#endif
#if defined(REBREW_GOLD)
#undef ecmd_RunScriptInt
#endif
#if defined(REBREW_GOLDDETL)
#undef RunScriptString
#endif
#if defined(REBREW_GOLDDETL)
#undef ecmd_Dummy
#endif
#if defined(REBREW_GOLD)
#undef RunScriptString
#endif
#if defined(REBREW_GOLD)
#undef ecmd_PrintFloat
#endif
#if defined(REBREW_GOLD)
#undef PrintInt
#endif
#if defined(REBREW_GOLD)
#undef evt_PrintStub
#endif
#if defined(REBREW_GOLD)
#undef ecmd_Dummy
#endif
