/* clang-format off */
#include <stdlib.h>
#include <string.h>

#include "Develop/DieGildeAddOn/game/script_value_types.h"
/* clang-format on */
typedef int (*ScriptFn)();

typedef struct Cmd {
	char name[0x20];
	int argc;
	int types[8];
	ScriptFn fn;
	int ret;
} Cmd;
/* SIZE 0x48 */

typedef struct Vm {
	char pad0[0x118];
	int line;
	char pad11c[0xc5c - 0x11c];
	Cmd* cmd;
	ScriptFn wait;
	int args[8];
	int waiting;
} Vm;
/* SIZE 0xc88 */

extern char* evt_CurrentScript;
extern int evt_LastTokenKind;
extern char evt_StringResult[];
extern int evt_NativeMathResultBits;

int evt_EvaluateExpression(int);
void evt_LogScriptError(Vm* g, int h, const char* msg);
void evt_RequestScriptExit(Vm*);
int ecmd_Sleep();

/* ADDRESS: GOLDDETL 0x00423910 */
/* ADDRESS: GOLDDE 0x0042a620 */
int evt_ExecuteCommand(Cmd* c)
{
	int result;
	int args[8];
	union {
		char c;
		int i;
	} u;
	char strs[8][0x60];
	char* d;
	char* s;
	int v;
	int i;
	char ch;

	((Vm*) evt_CurrentScript)->line++;
	result = -99;
	for (i = 0; i < c->argc; i++) {
		v = evt_EvaluateExpression(0);
		result = v;
		/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
		if (c->types[i] == evt_TYPE_FLOAT) {
			args[i] = v;
		}
		else if (c->types[i] == evt_TYPE_INT) {
			args[i] = v;
		}
		else if (c->types[i] == evt_TYPE_BYTE) {
			u.c = v;
			args[i] = u.i;
		}
		else if (c->types[i] == evt_TYPE_STRING) {
			strcpy(strs[i], evt_StringResult);
			args[i] = (int) strs[i];
		}
	}
	if (c->argc != 0 && evt_LastTokenKind != 0xd) {
		evt_LogScriptError(
			(Vm*) evt_CurrentScript,
			((Vm*) evt_CurrentScript)->line,
			"Expecting ')'...possible wrong parameter-count"
		);
		evt_RequestScriptExit((Vm*) evt_CurrentScript);
		return 0;
	}
	if (c->argc == 0) {
		((Vm*) evt_CurrentScript)->line++;
	}
	switch (c->argc) {
	case 0:
		result = c->fn();
		break;
	case 1:
		result = c->fn(&args[0]);
		break;
	case 2:
		result = c->fn(&args[0], &args[1]);
		break;
	case 3:
		result = c->fn(&args[0], &args[1], &args[2]);
		break;
	case 4:
		result = c->fn(&args[0], &args[1], &args[2], &args[3]);
		break;
	case 5:
		result = c->fn(&args[0], &args[1], &args[2], &args[3], &args[4]);
		break;
	case 6:
		result = c->fn(&args[0], &args[1], &args[2], &args[3], &args[4], &args[5]);
		break;
	case 7:
		result = c->fn(&args[0], &args[1], &args[2], &args[3], &args[4], &args[5], &args[6]);
		break;
	}
	if (c->ret == 7) {
		result = evt_NativeMathResultBits;
	}
	if ((((Vm*) evt_CurrentScript)->waiting == 1 && ((Vm*) evt_CurrentScript)->wait != 0) ||
		((Vm*) evt_CurrentScript)->wait == ecmd_Sleep) {
		for (i = 0; i < c->argc; i++) {
			((Vm*) evt_CurrentScript)->args[i] = args[i];
			if (c->types[i] == evt_TYPE_STRING) {
				((Vm*) evt_CurrentScript)->args[i] = (int) malloc(0x60);
				s = strs[i];
				d = (char*) ((Vm*) evt_CurrentScript)->args[i];
				do {
					ch = *s++;
					*d++ = ch;
				} while (ch != 0);
			}
		}
		((Vm*) evt_CurrentScript)->cmd = c;
	}
	return result;
}
