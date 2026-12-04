#include <stdio.h>
#include <string.h>

/* SIZE 0x64 */
#include "Develop/DieGildeAddOn/game/script_flags.h"
#include "Develop/DieGildeAddOn/game/script_token_kinds.h"
struct tok_428800 {
	int type;
	union {
		char text[0x60];
		void* sym;
		int num;
		float fnum;
	} u;
};

/* SIZE 0x10 */
struct loop_428800 {
	int pos;
	int cond;
	int active;
	char skip;
	char pad[3];
};

/* SIZE 0xb0 */
struct frame_428800 {
	char pad0[8];
	int count;
	char padc[0x24];
	struct loop_428800 loop[8];
};

/* SIZE 0x30 */
struct sym_428800 {
	int kind : 4;
	int pad0 : 4;
	char pad1[0x1b];
	char tag;
	char pad2[3];
	int count; char pad28[4];
	char* data;
};

extern char* evt_CurrentScript;
extern char* evt_MemberScopeScript;
extern char g_14cb440[];

int __cdecl evt_EvaluateScriptExpression(char* pEnd);
char* __cdecl evt_FindLogicalOp(char* s, int unused, char* end);
void __cdecl evt_ReadToken(char* s, struct tok_428800* t);
int __cdecl evt_ExecuteCommand(void* cmd);
void __cdecl evt_LogScriptError(char* g, int pos, const char* msg);
void __cdecl evt_RequestScriptExit(char* g);


/* Inferred Gold evaluator; native string buffer and command/scanner entries. */
#define g_14cb440 ((char *)0x1460300)
#define evt_FindLogicalOp ((char *(__cdecl *)(char *, int, char *))0x427e00)
#define evt_ExecuteCommand ((int (__cdecl *)(void *))0x42a620)

/* Evaluates one script expression from the lexer position, stopping at the
 * expression end ("," , ";" or the pEnd bound) or at a ")" / "]" token. */
int __cdecl evt_EvaluateScriptExpression(char* pEnd)
{
	struct tok_428800 t;
	char msg[0x200];
	int value;
	int level;
	int op;
	int n;
	char* g;
	char* p;

	g = evt_CurrentScript;
	value = 0; n = 0;
	level = 2;
	op = 2;
	if ((*(unsigned char*) (evt_CurrentScript + 0x124) & evt_SCRIPT_RUNNING) != 0) {
		for (;;) {
			if (pEnd != 0 && *(char**) (evt_CurrentScript + 0x118) >= pEnd - 1) {
				break;
			}
			if (level == 0xb) {
				break;
			}
			if (level == 0xa) {
				break;
			}
			if (pEnd != 0) {
				p = evt_FindLogicalOp(*(char**) (evt_CurrentScript + 0x118), 0x5f88c8, pEnd);
				if (p != 0 && p < pEnd) {
					value = n = evt_EvaluateScriptExpression(p);
				}
			} else {
				p = evt_FindLogicalOp(*(char**) (evt_CurrentScript + 0x118), 0x5f88c8,
						*(char**) (evt_CurrentScript + 0x11c) + *(int*) (evt_CurrentScript + 0x120));
				if (p != 0) {
					value = n = evt_EvaluateScriptExpression(p);
				}
			}
			evt_ReadToken(*(char**) (evt_CurrentScript + 0x118), &t);
			level = 0;
			if (t.type == evt_TOKEN_DELIMITER) {
				*(char**) 0x6332d8 = 0;
				level = t.u.num;
			} else if (t.type == evt_TOKEN_COMMAND) {
				n = evt_ExecuteCommand(t.u.sym);
			}
			if (t.type == evt_TOKEN_SYMBOL) {
				struct sym_428800* sym = t.u.sym;
				int pos = (int) *(char**) (evt_CurrentScript + 0x118);
				int index;

				evt_ReadToken(*(char**) (evt_CurrentScript + 0x118), &t);
				if (t.type == evt_TOKEN_DELIMITER && t.u.num == 0x1b) {
					index = evt_EvaluateScriptExpression(0);
				} else {
					*(int*) (evt_CurrentScript + 0x118) = pos;
					index = 0;
				}
				if (index > sym->count - 1 || index < 0) {
					sprintf(msg, "Array index out of bounce: '%s'", (char*) sym + 4);
					evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), msg);
					evt_RequestScriptExit(evt_CurrentScript);
					return 0;
				}
				switch (sym->kind) {
				case 1:
					n = ((int*) sym->data)[index];
					break;
				case 2:
					n = (sym->data)[index];
					break;
				case 6:
					n = (int) (sym->data + index * 0x60);
					{ char* src = (char*) n; char* dst = g_14cb440; char c; do { c = *src++; *dst++ = c; } while (c); }
					break;
				case 7:
					break;
				}
			} else if (t.type == evt_TOKEN_INTEGER) {
				n = t.u.num;
			} else if (t.type == evt_TOKEN_FLOAT) {
				/* float literals are not evaluated here */
			} else if (t.type == evt_TOKEN_STRING) {
				{ int i = 0; do { g_14cb440[i] = t.u.text[i]; } while (t.u.text[i++]); n = (int) g_14cb440; }
			} else if (t.type == evt_TOKEN_TEXT) {
				sprintf(msg, "Unknown symbol: '%s'", t.u.text);
				evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), msg);
				evt_RequestScriptExit(evt_CurrentScript);
				return 0;
			} else if (t.type == evt_TOKEN_CHILD_SCRIPT) {
				*(char**) 0x6332d8 = (char*) t.u.num;
				level = 2;
				op = 2;
				(*(char**) (evt_CurrentScript + 0x118))++;
			}
			switch (level) {
			case 1:
				return value == evt_EvaluateScriptExpression(pEnd);
			case 7:
				return value != evt_EvaluateScriptExpression(pEnd);
			case 0xc:
				n = evt_EvaluateScriptExpression(pEnd);
				break;
			case 0xd:
			case 0x1c:
				return value;
			case 0x10:
				return value <= evt_EvaluateScriptExpression(pEnd);
			case 0x11:
				return value < evt_EvaluateScriptExpression(pEnd);
			case 0x12:
				return value >= evt_EvaluateScriptExpression(pEnd);
			case 0x13:
				return value > evt_EvaluateScriptExpression(pEnd);
			case 0x16:
				return evt_EvaluateScriptExpression(pEnd) | value;
			case 0x17:
				return evt_EvaluateScriptExpression(pEnd) & value;
			}
			switch (op) {
			case 2:
				value = n;
				break;
			case 4:
				value = value + n;
				break;
			case 6:
				value = value - n;
				break;
			case 0x14:
				value = value / n;
				break;
			case 0x15:
				value = value * n;
				break;
			case 0x18:
				value = value | n;
				break;
			case 0x19:
				value = value & n;
				break;
			}
			op = level;
			if (t.type == evt_TOKEN_END) {
				break;
			}
			if ((*(unsigned char*) (evt_CurrentScript + 0x124) & evt_SCRIPT_RUNNING) == 0) {
				break;
			}
		}
	}
	if (level == 0xa) {
		struct frame_428800* fr = *(struct frame_428800**) (evt_CurrentScript + 0xc28);
		n = fr->count;
		if (n > 1 && fr->loop[n - 1].pos != 0 && fr->loop[n - 1].skip != 0) {
			fr->count = n - 1;
			fr = *(struct frame_428800**) (evt_CurrentScript + 0xc28);
			if (fr->loop[fr->count].active == 1) {
				*(int*) (evt_CurrentScript + 0x118) = fr->loop[fr->count].pos;
			}
		}
	}
	*(char**) 0x6332d8 = 0;
	return value;
}
