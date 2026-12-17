/* clang-format off */
#include <stdio.h>
#include <string.h>
/* clang-format on */

/* SIZE 0x64 */
/* clang-format off */
#include "Develop/DieGildeAddOn/game/script_flags.h"
#include "Develop/DieGildeAddOn/game/script_token_kinds.h"
/* clang-format on */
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
	int count;
	char pad28[4];
	char* data;
};

extern char* evt_CurrentScript;
extern char evt_StringResult[];

int evt_EvaluateScriptExpression(char* pEnd);
char* evt_FindLogicalOp(char* s, int unused, char* end);
void evt_ReadToken(char* s, struct tok_428800* t);
int evt_ExecuteCommand(void* cmd);
void evt_LogScriptError(char* g, int pos, const char* msg);
void evt_RequestScriptExit(char* g);

/* Inferred Gold evaluator; native string buffer and command/scanner entries. */
#define evt_StringResult ((char*) 0x1460300)
#define evt_FindLogicalOp ((char* (*)(char*, int, char*) ) 0x427e00)
#define evt_ExecuteCommand ((int (*)(void*)) 0x42a620)

/* Evaluates one script expression from the lexer position, stopping at the
 * expression end ("," , ";" or the pEnd bound) or at a ")" / "]" token. */
int evt_EvaluateScriptExpression(char* pEnd)
{
	struct tok_428800 t;
	char msg[0x200];
	int value;
	int level;
	int op;
	int n;
	char* p;
	char* g;

	g = evt_CurrentScript;
	level = 2;
	n = 0;
	op = level;
	value = n;
	if ((*(unsigned char*) (g + 0x124) & evt_SCRIPT_RUNNING) != 0) {
		for (;;) {
			if (*(char**) (g + 0x118) >= pEnd - 1 && pEnd != 0) {
				break;
			}
			if (level == 0xb || level == 0xa) {
				break;
			}
			if (pEnd != 0) {
				p = evt_FindLogicalOp(*(char**) (g + 0x118), 0x5f88c8, pEnd);
				if (p != 0 && p < pEnd) {
					value = n = evt_EvaluateScriptExpression(p);
					g = evt_CurrentScript;
				}
			}
			else {
				p = evt_FindLogicalOp(*(char**) (g + 0x118), 0x5f88c8, *(char**) (g + 0x11c) + *(int*) (g + 0x120));
				if (p != 0) {
					value = n = evt_EvaluateScriptExpression(p);
					g = evt_CurrentScript;
				}
			}
			evt_ReadToken(*(char**) (g + 0x118), &t);
			level = 0;
			if (t.type == evt_TOKEN_DELIMITER) {
				*(char**) 0x6332d8 = 0;
				level = t.u.num;
			}
			else if (t.type == evt_TOKEN_COMMAND) {
				n = evt_ExecuteCommand(t.u.sym);
			}
			else if (t.type == evt_TOKEN_SYMBOL) {
				struct sym_428800* sym = t.u.sym;
				int pos = (int) *(char**) (evt_CurrentScript + 0x118);
				int index;

				evt_ReadToken(*(char**) (evt_CurrentScript + 0x118), &t);
				if (t.type == evt_TOKEN_DELIMITER && t.u.num == 0x1b) {
					index = evt_EvaluateScriptExpression(0);
				}
				else {
					index = 0;
					*(int*) (evt_CurrentScript + 0x118) = pos;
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
				case 3:
					n = n;
					break;
				case 4:
					n = n;
					break;
				case 5:
					n = n;
					break;
				case 6:
					n = index * 0x60 + (int) sym->data;
					{
						char* src = (char*) ((int) sym->data + index * 0x60);
						char* dst = evt_StringResult;
						char c;
						do {
							c = *src++;
							*dst++ = c;
						} while (c);
					}
					break;
				case 7:
					n = n;
					break;
				}
			}
			else if (t.type == evt_TOKEN_INTEGER) {
				n = t.u.num;
			}
			else if (t.type == evt_TOKEN_FLOAT) {
				/* float literals are not evaluated here */
			}
			else if (t.type == evt_TOKEN_STRING) {
				int i;
				char c;

				i = 0;
				do {
					c = t.u.text[i];
					evt_StringResult[i] = c;
					i++;
				} while (c != 0);
				n = (int) evt_StringResult;
			}
			else if (t.type == evt_TOKEN_TEXT) {
				sprintf(msg, "Unknown symbol: '%s'", t.u.text);
				evt_LogScriptError(evt_CurrentScript, *(int*) (evt_CurrentScript + 0x118), msg);
				evt_RequestScriptExit(evt_CurrentScript);
				return 0;
			}
			else if (t.type == evt_TOKEN_CHILD_SCRIPT) {
				char* q;
				*(char**) 0x6332d8 = (char*) t.u.num;
				level = 2;
				op = 2;
				q = *(char**) (evt_CurrentScript + 0x118);
				*(char**) (evt_CurrentScript + 0x118) = q + 1;
			}
			switch (level) {
			case 0xc:
				n = evt_EvaluateScriptExpression(pEnd);
				break;
			case 0xd:
			case 0x1c:
				return value;
			case 0x11:
				return value < evt_EvaluateScriptExpression(pEnd);
			case 0x13:
				return value > evt_EvaluateScriptExpression(pEnd);
			case 1:
				return value == evt_EvaluateScriptExpression(pEnd);
			case 7:
				return value != evt_EvaluateScriptExpression(pEnd);
			case 0x10:
				return value <= evt_EvaluateScriptExpression(pEnd);
			case 0x12:
				return value >= evt_EvaluateScriptExpression(pEnd);
			case 0x17:
				return evt_EvaluateScriptExpression(pEnd) & value;
			case 0x16:
				return evt_EvaluateScriptExpression(pEnd) | value;
			}
			switch (op - 2) {
			case 0:
				value = n;
				break;
			case 2:
				value = value + n;
				break;
			case 4:
				value = value - n;
				break;
			case 0x12:
				value = value / n;
				break;
			case 0x13:
				value = value * n;
				break;
			case 0x16:
				value = value | n;
				break;
			case 0x17:
				value = value & n;
				break;
			}
			op = level;
			g = evt_CurrentScript;
			if (t.type != evt_TOKEN_END) {
				if ((*(unsigned char*) (g + 0x124) & evt_SCRIPT_RUNNING) != 0) {
					continue;
				}
			}
			break;
		}
	}
	if (level == 0xa) {
		struct frame_428800* fr = *(struct frame_428800**) (g + 0xc28);
		if (fr->count > 1 && fr->loop[fr->count - 1].pos != 0 && fr->loop[fr->count - 1].skip != 0) {
			fr->count--;
			fr = *(struct frame_428800**) (evt_CurrentScript + 0xc28);
			if (fr->loop[fr->count].active == 1) {
				*(int*) (evt_CurrentScript + 0x118) = fr->loop[fr->count].pos;
			}
		}
	}
	*(char**) 0x6332d8 = 0;
	return value;
}
