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

/* Lexes the next token of the script text at source_text. */
/* ADDRESS: GOLDTL 0x00426680 */
/* ADDRESS: GOLDDETL 0x00421150 */
void evt_ReadToken(char* source_text, void* token_out)
{
	struct tok_426680* token = token_out;
	char token_text[0x100];
	char boundary_found;
	char first_char;
	char* resolved_entry;
	char* text_cursor;
	int scan_offset;
	int table_index;
	int source_length;
	int token_start;
	int r;

	text_cursor = LEX_426680;
	boundary_found = 0;
	if (text_cursor[0] == 0 || text_cursor[1] == 0) {
		token->type = evt_TOKEN_END;
		return;
	}
	token->type = evt_TOKEN_TEXT;
	token_start = 0;
	while (source_text[token_start] == ' ' && token_start < strlen(source_text)) {
		token_start++;
	}
	scan_offset = token_start;
	source_length = strlen(source_text);
	do {
		if (scan_offset >= source_length) {
			break;
		}
		for (table_index = 1; table_index < 0x1e; table_index++) {
			if (source_text[scan_offset] == *(char*) (((int) &evt_KeywordWhile + 0x490) + table_index * 5)) {
				if (table_index == 0x1d) {
					if (crt_MbCurMax > 1) {
						r = _isctype(source_text[scan_offset - 1], 4);
					}
					else {
						r = *((unsigned char*) crt_CtypeTablePtr + source_text[scan_offset - 1] * 2) & 4;
					}
					if (r != 0) {
						continue;
					}
				}
				if (scan_offset - token_start == 0) {
					for (table_index = 1; table_index < 0x1e; table_index++) {
						if (evt_MatchTokenPrefix(
								source_text + scan_offset,
								(char*) (((int) &evt_KeywordWhile + 0x490) + table_index * 5)
							)) {
							scan_offset += (int) strlen((char*) (((int) &evt_KeywordWhile + 0x490) + table_index * 5));
							break;
						}
					}
				}
				boundary_found = 1;
				memcpy(token_text, source_text + token_start, scan_offset - token_start);
				token_text[scan_offset - token_start] = 0;
				LEX_426680 = source_text + token_start + strlen(token_text);
				break;
			}
		}
		scan_offset++;
	} while (boundary_found == 0);

	first_char = token_text[0];
	for (table_index = 1; table_index < 9; table_index++) {
		if (first_char == *(evt_KeywordWhile + (table_index - 1) * 0x10) &&
			evt_MatchTokenPrefix(token_text, (evt_KeywordWhile + (table_index - 1) * 0x10)) != 0) {
			token->type = evt_TOKEN_KEYWORD;
			token->u.num = table_index;
			return;
		}
	}
	for (table_index = 1; table_index < 0x1e; table_index++) {
		if (first_char == *(char*) (((int) &evt_KeywordWhile + 0x490) + table_index * 5) &&
			evt_MatchTokenPrefix(token_text, (char*) (((int) &evt_KeywordWhile + 0x490) + table_index * 5)) != 0) {
			token->type = evt_TOKEN_DELIMITER;
			token->u.num = table_index;
			if (table_index == 0xe) {
				text_cursor = strchr(LEX_426680, '"');
				if (text_cursor != 0) {
					memcpy(token->u.text, LEX_426680, text_cursor - LEX_426680);
					token->u.text[text_cursor - LEX_426680] = 0;
				}
				token->type = evt_TOKEN_STRING;
				LEX_426680 = text_cursor + 1;
			}
			evt_LastTokenKind = table_index;
			if (table_index == 0xc) {
				evt_BraceDepth += 1;
				return;
			}
			if (table_index == 0xd) {
				evt_BraceDepth -= 1;
				return;
			}
			return;
		}
	}
	if (crt_MbCurMax > 1) {
		r = _isctype(first_char, 4);
	}
	else {
		r = *((unsigned char*) crt_CtypeTablePtr + first_char * 2) & 4;
	}
	if (r != 0) {
		if (strchr(token_text, '.')) {
			token->type = evt_TOKEN_FLOAT;
			token->u.fnum = atof(token_text);
		}
		else {
			token->type = evt_TOKEN_INTEGER;
			token->u.num = atoi(token_text);
		}
	}
	else {
		if ((resolved_entry = evt_FindSymbol(evt_CurrentScript, token_text)) != 0) {
			token->type = evt_TOKEN_SYMBOL;
			token->u.sym = resolved_entry;
			return;
		}
		if ((r = evt_ClassifyScriptType(token_text)) != 0) {
			token->type = evt_TOKEN_SCRIPT_TYPE;
			token->u.num = r;
			return;
		}
		if ((resolved_entry = evt_FindDefinition(evt_CurrentScript, token_text)) != 0) {
			token->type = evt_TOKEN_DEFINITION;
			token->u.sym = resolved_entry;
			return;
		}
		if ((resolved_entry = evt_FindCommand(token_text)) != 0) {
			token->type = evt_TOKEN_COMMAND;
			token->u.sym = resolved_entry;
			return;
		}
		if ((resolved_entry = evt_FindChildScript(evt_CurrentScript, token_text)) != 0) {
			token->type = evt_TOKEN_CHILD_SCRIPT;
			token->u.sym = resolved_entry;
			return;
		}
	}
	if (token->type != evt_TOKEN_TEXT) {
		return;
	}
	strcpy(token->u.text, token_text);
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
/* ADDRESS: GOLDDETL 0x00421ce0 */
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
/* ADDRESS: GOLDDETL 0x00422060 */
int evt_ParseFunctionArgs(char* script, int result_on_success)
{
	char* function_entry;
	EVT_TOKEN token;
	char* parameter_name_dest;

	function_entry = *(char**) (script + 0x10c) + *(int*) (script + 0x110) * 0x14c;
	function_entry[0x24] = 0;
	memset(&token, 0, sizeof(token));
	for (;;) {
		evt_ReadToken(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p, &token);
		if (token.type == evt_TOKEN_SCRIPT_TYPE && ((token.u.num >= 1 && token.u.num <= 2) || token.u.num == 6)) {
			*(int*) (function_entry + 0x28 + function_entry[0x24] * 4) = token.u.num;
			evt_ReadToken(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p, &token);
			if (token.type != evt_TOKEN_TEXT) {
				if (token.type == evt_TOKEN_SYMBOL) {
					evt_LogScriptError(
						script,
						(((EVT_SCRIPT_RECORD*) (script))->skript_text_zeiger.s32),
						str_Dublicate_symbolname
					);
					evt_RequestScriptExit(script);
					return 0;
				}
				evt_LogScriptError(
					script,
					(((EVT_SCRIPT_RECORD*) (script))->skript_text_zeiger.s32),
					str_Missing_operand
				);
				evt_RequestScriptExit(script);
				return 0;
			}
			parameter_name_dest = function_entry + 0x48 + function_entry[0x24] * 0x20;
			strcpy(parameter_name_dest, token.u.text);
			function_entry[0x24]++;
		}
		evt_ReadToken(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p, &token);
		if (token.type == evt_TOKEN_DELIMITER && token.u.num == 0xd) {
			break;
		}
	}
	(*(int*) (script + 0x110))++;
	return result_on_success;
}
