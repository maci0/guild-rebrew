#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/DieGildeAddOn/game/script_flags.h"
#include "Develop/DieGildeAddOn/game/script_token_kinds.h"

#include <stdio.h>
#include <string.h>

/* SIZE 0x64 */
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
extern char* evt_MemberScopeScript;
extern char evt_StringResult[];

int evt_EvaluateExpression(char* pEnd);
char* evt_FindLogicalOp(char* s, int unused, char* end);
void evt_ReadToken(char* s, struct tok_428800* t);
int evt_ExecuteCommand(void* cmd);
void evt_LogScriptError(char* g, int pos, const char* msg);
void evt_RequestScriptExit(char* g);

/* Evaluates one script expression from the lexer position, stopping at the
 * expression end ("," , ";" or the pEnd bound) or at a ")" / "]" token. */
/* ADDRESS: GOLDTL 0x00428800 */
/* ADDRESS: GOLDDETL 0x00423220 */
/* ADDRESS: GOLD 0x00429f30 */
/* ADDRESS: GOLDDE 0x00429f30 */
int evt_EvaluateExpression(char* pEnd)
{
	struct tok_428800 t;
	char msg[0x200];
	char* end;
	char* g;
	char* p;
	int n;
	int value;
	int level;
	int op;

	g = evt_CurrentScript;
	level = 2;
	op = 2;
	n = 0;
	value = 0;
	while ((*(unsigned char*) (g + 0x124) & evt_SCRIPT_RUNNING) != 0) {
		end = pEnd;
		{
			if (((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.p >= end - 1 && end != 0) {
				break;
			}
			if (level == 0xb || level == 0xa) {
				break;
			}
			if (end != 0) {
				p = evt_FindLogicalOp(((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.p, (int) "&&", end);
				if (p != 0 && p < end) {
					value = n = evt_EvaluateExpression(p);
					g = evt_CurrentScript;
				}
			}
			else {
				p = evt_FindLogicalOp(
					((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.p,
					(int) "&&",
					((EVT_SCRIPT_RECORD*) (g))->skript_text_basis.p + ((EVT_SCRIPT_RECORD*) (g))->skript_text_laenge
				);
				if (p != 0) {
					value = n = evt_EvaluateExpression(p);
					g = evt_CurrentScript;
				}
			}
			evt_ReadToken(((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.p, &t);
			level = 0;
			if (t.type == evt_TOKEN_DELIMITER) {
				*&evt_MemberScopeScript = 0;
				level = t.u.num;
			}
			else if (t.type == evt_TOKEN_COMMAND) {
				n = evt_ExecuteCommand(t.u.sym);
			}
			if (t.type == evt_TOKEN_SYMBOL) {
				struct sym_428800* sym = t.u.sym;
				int pos = (int) ((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p;
				int index;

				evt_ReadToken(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p, &t);
				if (t.type == evt_TOKEN_DELIMITER && t.u.num == 0x1b) {
					index = evt_EvaluateExpression(0);
				}
				else {
					(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.s32) = pos;
					index = 0;
				}
				if (index > sym->count - 1 || index < 0) {
					sprintf(msg, "Array index out of bounce: '%s'", (char*) sym + 4);
					evt_LogScriptError(
						evt_CurrentScript,
						(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.s32),
						msg
					);
					evt_RequestScriptExit(evt_CurrentScript);
					return 0;
				}
				switch (sym->kind) {
				case 1:
					n = ((int*) sym->data)[index];
					break;
				case 2:
					n = (signed char) sym->data[index];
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
					n = (int) (sym->data + index * 0x60);
					{
						char* src = sym->data + index * 0x60;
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
				default:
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
				{
					int i = 0;
					do {
						evt_StringResult[i] = t.u.text[i];
					} while (t.u.text[i++]);
					n = (int) evt_StringResult;
				}
			}
			else if (t.type == evt_TOKEN_TEXT) {
				sprintf(msg, "Unknown symbol: '%s'", t.u.text);
				evt_LogScriptError(
					evt_CurrentScript,
					(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.s32),
					msg
				);
				evt_RequestScriptExit(evt_CurrentScript);
				return 0;
			}
			else if (t.type == evt_TOKEN_CHILD_SCRIPT) {
				*&evt_MemberScopeScript = (char*) t.u.num;
				(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.s32) =
					(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.s32) + 1;
				level = 2;
				op = 2;
			}
			switch (level) {
			case 0xc:
				n = evt_EvaluateExpression(end);
				break;
			case 0xd:
			case 0x1c:
				return value;
			case 0x11:
				return value < evt_EvaluateExpression(end);
			case 0x13:
				return value > evt_EvaluateExpression(end);
			case 1:
				return value == evt_EvaluateExpression(end);
			case 7:
				return value != evt_EvaluateExpression(end);
			case 0x10:
				return value <= evt_EvaluateExpression(end);
			case 0x12:
				return value >= evt_EvaluateExpression(end);
			case 0x17:
				return evt_EvaluateExpression(end) & value;
			case 0x16:
				return evt_EvaluateExpression(end) | value;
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
				g = evt_CurrentScript;
				break;
			}
			g = evt_CurrentScript;
		}
	}
	if (level == 0xa) {
		struct frame_428800* fr = *(struct frame_428800**) (g + 0xc28);
		n = fr->count;
		if (n > 1 && fr->loop[n - 1].pos != 0 && fr->loop[n - 1].skip != 0) {
			fr->count = n - 1;
			fr = *(struct frame_428800**) (evt_CurrentScript + 0xc28);
			if (fr->loop[fr->count].active == 1) {
				(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.s32) = fr->loop[fr->count].pos;
			}
		}
	}
	*&evt_MemberScopeScript = 0;
	return value;
}
