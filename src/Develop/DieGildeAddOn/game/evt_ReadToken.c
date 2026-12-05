#include "Develop/DieGildeAddOn/game/game_data.h"
#include <string.h>
#include <stdlib.h>
#include "Develop/DieGildeAddOn/game/script_token_kinds.h"
extern char evt_KeywordWhile[]; extern int crt_MbCurMax, crt_CtypeTablePtr;
extern char* evt_CurrentScript;
extern int evt_LastTokenKind;
extern int evt_BraceDepth;
#define LEX_426680 (*(char**) (evt_CurrentScript + 0x118))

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
					} else {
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
		if (c == *(evt_KeywordWhile + (j - 1) * 0x10) && evt_MatchTokenPrefix(buf, (evt_KeywordWhile + (j - 1) * 0x10)) != 0) {
			t->type = evt_TOKEN_KEYWORD;
			t->u.num = j;
			return;
		}
	}
	for (j = 1; j < 0x1e; j++) {
		if (c == *(char*) (((int) &evt_KeywordWhile + 0x490) + j * 5) && evt_MatchTokenPrefix(buf, (char*) (((int) &evt_KeywordWhile + 0x490) + j * 5)) != 0) {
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
	} else {
		r = *((unsigned char*) crt_CtypeTablePtr + c * 2) & 4;
	}
	if (r != 0) {
		if (strchr(buf, '.')) {
			t->type = evt_TOKEN_FLOAT;
			t->u.fnum = atof(buf);
		} else {
			t->type = evt_TOKEN_INTEGER;
			t->u.num = atoi(buf);
		}
	} else {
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
