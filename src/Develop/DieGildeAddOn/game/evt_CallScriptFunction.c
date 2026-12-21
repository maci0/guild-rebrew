#include "Develop/DieGildeAddOn/game/script_flags.h"
extern int* evt_CommandLineArgs;
extern int* evt_ScriptErrorLog;
extern int evt_ScriptErrorCount;

int evt_ParseScript(int script);
int evt_FindDefinition(int script, char* name);
void evt_LogScriptError(int script, int pos, char* msg);
void evt_RequestScriptExit(int script);
void evt_EnterFunction(int context, int script_function);
int sprintf(char* a0, const char* a1, ...);
char* strcpy(char* a0, const char* a1);

extern char str_Run_script_s[15];
extern char str_evt_RunScript_No_entrypoint_main_found_in_script[53];
extern char str_evt_RunScript_Wrong_parameter_count[39];
extern char str_main[5];
#if defined(REBREW_GOLDDETL) /* German twin GOLDDETL 0x422da0: addresses read from its body (D18) */
#define ADDR_14CB540 0x14704c0
#else
#define ADDR_14CB540 0x14cb540
#endif
#if defined(REBREW_GOLD)
/* ADDRESS: GOLD 0x00429ab0 */
/* ADDRESS: GOLDDE 0x00429ab0 */
int evt_CallScriptFunction(char* scriptCtx, int argCount, ...)
{
	int obj;
	int i;
	int kind;
	int* kinds;
	int* argp;
	int logIndex;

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
	for (i = 0; i < *(char*) (obj + 0x24); i++) {
		kind = *kinds;
		if (kind == 6) {
			strcpy((char*) (0x1460400 + i * 0x60), (char*) *++argp);
		}
		else if (kind == 1) {
			*(int*) ((char*) evt_CommandLineArgs + ((int) kinds - obj - 0x28)) = *++argp;
		}
		else if (kind == 2) {
			*(int*) ((char*) evt_CommandLineArgs + ((int) kinds - obj - 0x28)) = *(char*) ++argp;
		}
		kinds++;
	}
	evt_EnterFunction((int) scriptCtx, obj);
	*(int*) (scriptCtx + 0x124) |= evt_SCRIPT_RUNNING;
	*(int*) (scriptCtx + 0xc28) = (int) scriptCtx + 0x128;
	logIndex = (evt_ScriptErrorCount << 5) + evt_ScriptErrorCount;
	sprintf((char*) ((char*) evt_ScriptErrorLog + (logIndex << 2)) + 4, str_Run_script_s, scriptCtx);
	logIndex = (evt_ScriptErrorCount << 5) + evt_ScriptErrorCount;
	*(int*) ((char*) evt_ScriptErrorLog + (logIndex << 2)) = 0;
	evt_ScriptErrorCount = evt_ScriptErrorCount + 1;
	if (evt_ScriptErrorCount > 0x1e) {
		evt_ScriptErrorCount = 0;
	}
	return 1;
}
#else
/* ADDRESS: GOLDTL 0x00428340 */
/* ADDRESS: GOLDDETL 0x00422da0 */
int evt_CallScriptFunction(char* scriptCtx, int argCount, ...)
{
	int obj;
	int i;
	int kind;
	int* kinds;
	int* argp;
	int logIndex;
	int flags;
	int stackSlots[2];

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
	stackSlots[0] = 0;
	i = 0;
	if (i < *(char*) (obj + 0x24)) {
		stackSlots[1] = ADDR_14CB540;
		while (i < *(char*) (obj + 0x24)) {
			kind = *kinds;
			if (kind == 6) {
				strcpy((char*) stackSlots[1], (char*) *(argp + 1));
				argp++;
			}
			else if (kind == 1) {
				*(int*) ((char*) evt_CommandLineArgs + ((int) kinds - obj - 0x28)) = *(argp + 1);
				argp++;
			}
			else if (kind == 2) {
				*(int*) ((char*) evt_CommandLineArgs + ((int) kinds - obj - 0x28)) = *(char*) (argp + 1);
				argp++;
			}
			kinds++;
			i++;
			stackSlots[1] += 0x60;
		}
	}
	stackSlots[0] = i;
	evt_EnterFunction((int) scriptCtx, obj);
	flags = *(int*) (scriptCtx + 0x124);
	flags |= evt_SCRIPT_RUNNING;
	*(int*) (scriptCtx + 0x124) = flags;
	*(int*) (scriptCtx + 0xc28) = (int) scriptCtx + 0x128;
	logIndex = (evt_ScriptErrorCount << 5) + evt_ScriptErrorCount;
	sprintf((char*) ((char*) evt_ScriptErrorLog + (logIndex << 2)) + 4, str_Run_script_s, scriptCtx);
	logIndex = (evt_ScriptErrorCount << 5) + evt_ScriptErrorCount;
	*(int*) ((char*) evt_ScriptErrorLog + (logIndex << 2)) = 0;
	evt_ScriptErrorCount = evt_ScriptErrorCount + 1;
	if (evt_ScriptErrorCount > 0x1e) {
		evt_ScriptErrorCount = 0;
	}
	return 1;
}
#endif
