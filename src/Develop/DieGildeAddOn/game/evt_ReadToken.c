#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/DieGildeAddOn/game/script_token_kinds.h"

#include <stdlib.h>
#include <string.h>
extern char evt_KeywordWhile[];
extern int crt_MbCurMax, crt_CtypeTablePtr;
extern char* evt_CurrentScript;
extern int evt_LastTokenKind;
extern int evt_BraceDepth;
#define LEX_426680 (((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p)

/* SIZE 0x64 */
struct tok_426680 {
	int type;
	union {
		char text[0x60];
		void* sym;
		int num;
		float fnum;
	} u;
};

int _isctype(int, int);
int evt_ClassifyScriptType(char*);
void* evt_FindDefinition(char*, char*);
void* evt_FindCommand(char*);
void* evt_FindChildScript(char*, char*);

/* Lexes the next token of the script text at s. */
/* ADDRESS: GOLDTL 0x00426680 */
/* ADDRESS: GOLDDE 0x00421150 */
void evt_ReadToken(char* s, void* t_arg)
{
	struct tok_426680* t = t_arg;
	char buf[0x100];
	char found;
	char c;
	char* p;
	char* q;
	int i;
	int j;
	int len;
	int start;
	int r;

	q = LEX_426680;
	found = 0;
	if (q[0] == 0 || q[1] == 0) {
		t->type = evt_TOKEN_END;
		return;
	}
	t->type = evt_TOKEN_TEXT;
	start = 0;
	while (s[start] == ' ' && start < strlen(s)) {
		start++;
	}
	i = start;
	len = strlen(s);
	do {
		if (i >= len) {
			break;
		}
		for (j = 1; j < 0x1e; j++) {
			if (s[i] == *(char*) (((int) &evt_KeywordWhile + 0x490) + j * 5)) {
				if (j == 0x1d) {
					if (crt_MbCurMax > 1) {
						r = _isctype(s[i - 1], 4);
					}
					else {
						r = *((unsigned char*) crt_CtypeTablePtr + s[i - 1] * 2) & 4;
					}
					if (r != 0) {
						continue;
					}
				}
				if (i - start == 0) {
					for (j = 1; j < 0x1e; j++) {
						if (evt_MatchTokenPrefix(s + i, (char*) (((int) &evt_KeywordWhile + 0x490) + j * 5))) {
							i += (int) strlen((char*) (((int) &evt_KeywordWhile + 0x490) + j * 5));
							break;
						}
					}
				}
				found = 1;
				memcpy(buf, s + start, i - start);
				buf[i - start] = 0;
				LEX_426680 = s + start + strlen(buf);
				break;
			}
		}
		i++;
	} while (found == 0);

	c = buf[0];
	for (j = 1; j < 9; j++) {
		if (c == *(evt_KeywordWhile + (j - 1) * 0x10) &&
			evt_MatchTokenPrefix(buf, (evt_KeywordWhile + (j - 1) * 0x10)) != 0) {
			t->type = evt_TOKEN_KEYWORD;
			t->u.num = j;
			return;
		}
	}
	for (j = 1; j < 0x1e; j++) {
		if (c == *(char*) (((int) &evt_KeywordWhile + 0x490) + j * 5) &&
			evt_MatchTokenPrefix(buf, (char*) (((int) &evt_KeywordWhile + 0x490) + j * 5)) != 0) {
			t->type = evt_TOKEN_DELIMITER;
			t->u.num = j;
			if (j == 0xe) {
				q = strchr(LEX_426680, '"');
				if (q != 0) {
					memcpy(t->u.text, LEX_426680, q - LEX_426680);
					t->u.text[q - LEX_426680] = 0;
				}
				t->type = evt_TOKEN_STRING;
				LEX_426680 = q + 1;
			}
			evt_LastTokenKind = j;
			if (j == 0xc) {
				evt_BraceDepth += 1;
				return;
			}
			if (j == 0xd) {
				evt_BraceDepth -= 1;
				return;
			}
			return;
		}
	}
	if (crt_MbCurMax > 1) {
		r = _isctype(c, 4);
	}
	else {
		r = *((unsigned char*) crt_CtypeTablePtr + c * 2) & 4;
	}
	if (r != 0) {
		if (strchr(buf, '.')) {
			t->type = evt_TOKEN_FLOAT;
			t->u.fnum = atof(buf);
		}
		else {
			t->type = evt_TOKEN_INTEGER;
			t->u.num = atoi(buf);
		}
	}
	else {
		if ((p = evt_FindSymbol(evt_CurrentScript, buf)) != 0) {
			t->type = evt_TOKEN_SYMBOL;
			t->u.sym = p;
			return;
		}
		if ((r = evt_ClassifyScriptType(buf)) != 0) {
			t->type = evt_TOKEN_SCRIPT_TYPE;
			t->u.num = r;
			return;
		}
		if ((p = evt_FindDefinition(evt_CurrentScript, buf)) != 0) {
			t->type = evt_TOKEN_DEFINITION;
			t->u.sym = p;
			return;
		}
		if ((p = evt_FindCommand(buf)) != 0) {
			t->type = evt_TOKEN_COMMAND;
			t->u.sym = p;
			return;
		}
		if ((p = evt_FindChildScript(evt_CurrentScript, buf)) != 0) {
			t->type = evt_TOKEN_CHILD_SCRIPT;
			t->u.sym = p;
			return;
		}
	}
	if (t->type != evt_TOKEN_TEXT) {
		return;
	}
	strcpy(t->u.text, buf);
}

void evt_LogScriptError(char* script, unsigned int position, const char* message);

struct tok_427280 {
	int type;
	union {
		char text[0x60];
		int num;
	} u;
};
/* SIZE 0x64 */

struct loop_427280 {
	int pos;
	int cond;
	int active;
	char skip;
	char padd[3];
};
/* SIZE 0x10 */

struct frame_427280 {
	char pad0[8];
	int level;
	char padc[0x24];
	struct loop_427280 loop[8];
};
/* SIZE 0xb0 */

extern char evt_KeywordIf[];

int evt_EvaluateExpression(int a);
int evt_SeekSemicolon(void);

#define FRAME_427280 (*(struct frame_427280**) (evt_CurrentScript + 0xc28))
#define LEX_427280 ((((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.s32))

#if defined(REBREW_GOLD)
int evt_EvaluateScriptExpression(int a);
#define evt_KeywordIf ((char*) 0x1460280)
#define evt_EvaluateExpression evt_EvaluateScriptExpression
#endif

/* Parses an if head: evaluates the condition and pushes a block level. */
/* ADDRESS: GOLDTL 0x00427280 */
/* ADDRESS: GOLDDE 0x00421ce0 */
int evt_ParseIfHead(void)
{
	struct tok_427280 t;
	int pos;
	int cond;
	int type;
	int num;

	pos = LEX_427280 - strlen(evt_KeywordIf);
	evt_ReadToken(LEX_427280, (void*) &t);
	if (t.type != evt_TOKEN_DELIMITER || t.u.num != 0xc) {
		evt_LogScriptError(evt_CurrentScript, LEX_427280, "Syntax error: '(' missing!");
		return 0;
	}
	cond = evt_EvaluateExpression(0);
	memset(&FRAME_427280->loop[FRAME_427280->level], 0, sizeof(struct loop_427280));
	FRAME_427280->loop[FRAME_427280->level].active = 2;
	FRAME_427280->loop[FRAME_427280->level].pos = pos;
	FRAME_427280->loop[FRAME_427280->level].cond = cond;
	pos = LEX_427280;
	evt_ReadToken(pos, (void*) &t);
	type = t.type;
	num = t.u.num;
	if (type == 1 && num == 8) {
		FRAME_427280->loop[FRAME_427280->level].skip = 0;
	}
	else {
		FRAME_427280->loop[FRAME_427280->level].skip = 1;
		LEX_427280 = pos;
	}
	FRAME_427280->level++;
	if (FRAME_427280->level > 8) {
		evt_LogScriptError(evt_CurrentScript, LEX_427280, "Too many looplevel...");
		FRAME_427280->level--;
	}
	if (cond == 0) {
		if (type == 1) {
			if (num != 8) {
				return 0;
			}
			LEX_427280 = pos;
			evt_SkipBlock(type);
			LEX_427280--;
			return 0;
		}
		if (evt_SeekSemicolon() == 0) {
			evt_LogScriptError(evt_CurrentScript, LEX_427280, "Syntax error: ';' missing!");
			return 0;
		}
		LEX_427280--;
	}
	return 0;
}
#if defined(REBREW_GOLD)
#undef evt_KeywordIf
#undef evt_EvaluateExpression
#endif

extern char str_Dublicate_symbolname[22];
extern char str_Missing_operand[17];

typedef struct {
	int type;
	union {
		char text[0x60];
		char* sym;
		int num;
	} u;
} EVT_TOKEN;

void evt_LogScriptError(char* script, unsigned int position, const char* message);
void evt_RequestScriptExit(char* c);

/* ADDRESS: GOLDTL 0x00427600 */
/* ADDRESS: GOLDDE 0x00422060 */
int evt_ParseFunctionArgs(char* g, int arg)
{
	char* e;
	EVT_TOKEN t;
	char* d;

	e = *(char**) (g + 0x10c) + *(int*) (g + 0x110) * 0x14c;
	e[0x24] = 0;
	memset(&t, 0, sizeof(t));
	for (;;) {
		evt_ReadToken(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p, &t);
		if (t.type == evt_TOKEN_SCRIPT_TYPE && ((t.u.num >= 1 && t.u.num <= 2) || t.u.num == 6)) {
			*(int*) (e + 0x28 + e[0x24] * 4) = t.u.num;
			evt_ReadToken(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p, &t);
			if (t.type != evt_TOKEN_TEXT) {
				if (t.type == evt_TOKEN_SYMBOL) {
					evt_LogScriptError(
						g,
						(((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.s32),
						str_Dublicate_symbolname
					);
					evt_RequestScriptExit(g);
					return 0;
				}
				evt_LogScriptError(g, (((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.s32), str_Missing_operand);
				evt_RequestScriptExit(g);
				return 0;
			}
			d = e + 0x48 + e[0x24] * 0x20;
			strcpy(d, t.u.text);
			e[0x24]++;
		}
		evt_ReadToken(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p, &t);
		if (t.type == evt_TOKEN_DELIMITER && t.u.num == 0xd) {
			break;
		}
	}
	(*(int*) (g + 0x110))++;
	return arg;
}
