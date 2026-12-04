
#include "Develop/DieGildeAddOn/game/script_flags.h"
extern void* evt_CommandLineArgs;
extern int* evt_ScriptErrorLog;
extern int evt_ScriptErrorCount;

int __cdecl evt_ParseScript(int a0);
int __cdecl evt_FindDefinition(int a0, char* a1);
void __cdecl evt_LogScriptError(int a0, int a1, char* a2);
void __cdecl evt_RequestScriptExit(int a0);
void __cdecl evt_EnterFunction(int a0, int a1);
int __cdecl sprintf(char* a0, const char* a1, ...);
char* __cdecl strcpy(char* a0, const char* a1);

extern char str_Run_script_s[15];
extern char str_evt_RunScript_No_entrypoint_main_found_in_script[53];
extern char str_evt_RunScript_Wrong_parameter_count[39];
extern char str_main[5];
#if defined(REBREW_GOLDDE) /* German twin GOLDDE 0x422da0: addresses read from its body (D18) */
#define ADDR_14CB540 0x14704c0
#else
#define ADDR_14CB540 0x14cb540
#endif
/* ADDRESS: GOLDTL 0x00428340 */
/* ADDRESS: GOLDDE 0x00422da0 */
int __cdecl evt_CallScriptFunction(char* scriptCtx, int argCount, ...)
{
	int obj;
	int i;
	int kind; int* kinds; char* text;
	int* argp;

	if (scriptCtx == 0) {
		return 0;
	}
	if (evt_ParseScript((int) scriptCtx) == 0) {
		return 0;
	}
	obj = evt_FindDefinition((int) scriptCtx, str_main);
	if (obj == 0) {
		evt_LogScriptError((int) scriptCtx, 0, str_evt_RunScript_No_entrypoint_main_found_in_script);
		return 0;
	}
	if (argCount != *(char*) (obj + 0x24)) {
		evt_LogScriptError((int) scriptCtx, 0, str_evt_RunScript_Wrong_parameter_count);
		evt_RequestScriptExit((int) scriptCtx);
		return 0;
	}
	argp = &argCount;
	kinds = (int*) (obj + 0x28);
	text = (char*) ADDR_14CB540;
	for (i = 0; i < *(char*) (obj + 0x24); i++) {
		kind = *kinds;
		if (kind == 6) {
			strcpy(text, (char*) *(argp + 1));
			argp++;
		} else if (kind == 1) {
			((int*) evt_CommandLineArgs)[kinds - (int*) (obj + 0x28)] = *(argp + 1);
			argp++;
		} else if (kind == 2) {
			((int*) evt_CommandLineArgs)[kinds - (int*) (obj + 0x28)] = *(char*) (argp + 1);
			argp++;
		}
		kinds++;
		text += 0x60;
	}
	evt_EnterFunction((int) scriptCtx, obj);
	*(int*) (scriptCtx + 0x124) = *(int*) (scriptCtx + 0x124) | evt_SCRIPT_RUNNING;
	*(int*) (scriptCtx + 0xc28) = (int) scriptCtx + 0x128;
	sprintf((char*) &evt_ScriptErrorLog[evt_ScriptErrorCount * 0x21 + 1], str_Run_script_s, scriptCtx);
	evt_ScriptErrorLog[evt_ScriptErrorCount * 0x21] = 0;
	evt_ScriptErrorCount = evt_ScriptErrorCount + 1;
	if (evt_ScriptErrorCount > 0x1e) {
		evt_ScriptErrorCount = 0;
	}
	return 1;
}
