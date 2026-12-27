/* clang-format off */
#define evt_ParseVariableAssignment evt_ParseVariableAssignment_in_header
#define evt_PopCallFrame evt_PopCallFrame_in_header
#include <stdarg.h>
#include "Units/units_storage.h"
#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/game_structs.h"
#include "Develop/Units/Error/error.h"
#include <stdio.h>
#include <string.h>
#include "Develop/DieGildeAddOn/game/evt_script_record.h"
#include "Develop/Units/m_alloc/m_alloc.h"
#include "Develop/DieGildeAddOn/game/client_script_runtime.h"
#include "Develop/DieGildeAddOn/game/game_data.h"
#include "Develop/Units/Error/error_message.h"
#include "Develop/Units/vfs/vfs.h"
#include "Develop/DieGildeAddOn/game/script_flags.h"
#include "Develop/DieGildeAddOn/game/script_token_kinds.h"
#include <ctype.h>
#include <stdlib.h>
#include <windows.h>
#include "Develop/DieGildeAddOn/game/script_value_types.h"
#include "Develop/rebrew_types.h"
#include "Develop/rebrew_globals.h"
#include "Develop/DieGildeAddOn/game/entity.h"
#undef evt_ParseVariableAssignment
#undef evt_PopCallFrame
/* clang-format on */

/* The text of the running script: read position, start and length. */
#define POS (((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p)
#define LEX (((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.s32)
#define BASE (((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_basis.p)
#define LEN (((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_laenge)
#define FRAME (*(EVT_CALL_FRAME**) (evt_CurrentScript + 0xc28))
#define EVT_SCRIPT_COUNT 0x80
#define EVT_COMMAND_COUNT 0x100

/* Line of the error log. SIZE 0x84 */
typedef struct {
	int line;
	char text[0x80];
} EVT_LOG_LINE;

/* One token of the lexer. SIZE 0x64 */
typedef struct {
	int type;
	union {
		char text[0x60];
		char* sym;
		int num;
		float fnum;
	} u;
} EVT_TOKEN;

/* Script variable: global, member of a script or local of a call. SIZE 0x30 */
typedef struct EVT_VARIABLE {
	signed int type : 4;
	unsigned int unknown_bits : 28;
	char name[0x20];
	int count; /* elements of an array, 1 for a plain variable */
	int flags;
	char* data;
} EVT_VARIABLE;

/* The global variables, which the program registers. SIZE 0xc */
typedef struct EVT_VARIABLE_TABLE {
	void* variables;
	int count;
	unsigned int capacity;
} EVT_VARIABLE_TABLE;

/* Function a script defines. SIZE 0x14c */
typedef struct {
	char name[0x20];
	char* body;
	char argc;
	char pad_25[3];
	int types[8];
	char params[8][0x20];
	int f_148;
} EVT_FUNCTION;

typedef int (*EVT_COMMAND_FUNCTION)();

/* Command the program registers for scripts. SIZE 0x4c */
typedef struct {
	char name[0x20];
	int argc;
	int types[8];
	EVT_COMMAND_FUNCTION fn;
	int return_type;
} EVT_COMMAND;

/* Open while or if block. SIZE 0x10 */
typedef struct {
	int pos;
	int cond;
	int active; /* 1 while, 2 if */
	char skip;  /* single statement without braces */
	char pad_d[3];
} EVT_LOOP;

/* Call of a script function. SIZE 0xb0 */
typedef struct {
	EVT_FUNCTION* function;
	char* pos;
	int level;
	char* stack_top;
	EVT_VARIABLE* locals[8];
	EVT_LOOP loop[8];
} EVT_CALL_FRAME;

/* A loaded script. EVT_SCRIPT_RECORD is the view other units have. SIZE 0xc98 */
typedef struct script_427b40 {
	char name[0x100];
	int id;
	int context;
	EVT_VARIABLE* variablen;
	EVT_FUNCTION* funktionsadresse;
	int anzahl_funktionen;
	int anzahl_variablen;
	char* skript_text_zeiger;
	char* skript_text_basis;
	int skript_text_laenge;
	unsigned int flags;
	EVT_CALL_FRAME frames[16];
	EVT_CALL_FRAME* frame;
	int line_count;
	int* line_offsets;
	char* stack;
	char* stack_top;
	struct script_427b40* children[8];
	EVT_COMMAND* waiting_command;
	EVT_COMMAND_FUNCTION wait;
	int args[8];
	int flow_state;
	int f_c88;
	int f_c8c;
	int scene_context;
	void* owner;
} EVT_SCRIPT;

char* evt_AllocateLocalVariable(char* obj, int mode, int size, char* name);
int evt_ClassifyScriptType(const char* s);
int vfs_ReadData(char* buf, int size, int count, char* stream);
int evt_RequestScriptExit(char* c);
int evt_EvaluateExpression(char* pEnd);
unsigned int evt_ParseVarDecl(char* script, unsigned int kind);
void evt_RunGfxScript(char* c);
int ecmd_Sleep();
void d3_SelectSceneContext(int, int);
int evt_ExecuteCommand(EVT_COMMAND* c);
EVT_COMMAND* evt_FindCommand(const char* name);
int evt_PopCallFrame(EVT_SCRIPT* s);

/* The variables of this unit, in native order. */
char evt_ScriptPath[256] = "x:\\engine\\gfx\\scripts\\";
int evt_ActiveContextId = -1;
int evt_NextScriptId = 1;
int evt_LastGfxScriptId = -1;
char* evt_ScriptSlots = 0;
char* evt_CurrentScript = 0;
void* evt_CommandEntryTable = 0;
int* evt_CommandLineArgs = 0;
void* evt_ConsoleBuffer = 0;
/* 8 bytes no function names in any client: size and split are not known */
int evt_Unused1 = 0;
int evt_Unused2 = 0;
int evt_ScriptErrorCount = 0;
int evt_LastTokenKind = 0;
char* evt_MemberScopeScript = 0;
char* evt_WaitingScriptTask = 0;
int evt_ReturnValue = 0;
int evt_BraceDepth = 0;
int evt_GfxScriptStackDepth = 0;
/* COMMON: LINK places these by the hash of their names. */
char* evt_GfxScriptStack[32];
SCRIPT_STORAGE script_Storage;
/* the lexer counts from 1 */

/* Reports a script error: logs the message with its source line. */
/* ADDRESS: GOLDTL 0x00425bf0 */
/* ADDRESS: GOLDDETL 0x004206c0 */
/* ADDRESS: GOLDDE 0x004273d0 */
void evt_LogScriptError(char* s, unsigned int pos, const char* msg)
{
	int line;
	char buf[0x200];

	line = 0;
	if (s == 0) {
		s = evt_CurrentScript;
		pos = *(unsigned int*) &(((EVT_SCRIPT_RECORD*) (s))->skript_text_zeiger.p);
	}
	if (evt_CurrentScript != 0) {
		if (*(int*) &(((EVT_SCRIPT_RECORD*) (s))->skript_text_basis.p) != 0) {
			for (line = 0; line < *(int*) (s + 0xc2c); line++) {
				if ((*(unsigned int**) (s + 0xc30))[line] + *(int*) &(((EVT_SCRIPT_RECORD*) (s))->skript_text_basis.p) >
					pos) {
					break;
				}
			}
			if (line != 0) {
				sprintf(buf, "Line %i:%s", line, msg);
				goto log;
			}
		}
		sprintf(buf, "%s", msg);
	log:
		strncpy(((EVT_LOG_LINE*) script_Storage.evt_ScriptErrorLog)[evt_ScriptErrorCount].text, buf, 0x7f);
		((EVT_LOG_LINE*) script_Storage.evt_ScriptErrorLog)[evt_ScriptErrorCount].line = line;
		evt_ScriptErrorCount++;
		if (evt_ScriptErrorCount > 0x1e) {
			evt_ScriptErrorCount = 0;
		}
		sprintf(buf, "\"%s\" %s in Line: %i", evt_CurrentScript, msg, line);
	}
	else {
		sprintf(buf, "%s", msg);
		strncpy(((EVT_LOG_LINE*) script_Storage.evt_ScriptErrorLog)[evt_ScriptErrorCount].text, buf, 0x7f);
		((EVT_LOG_LINE*) script_Storage.evt_ScriptErrorLog)[evt_ScriptErrorCount].line = 0;
		evt_ScriptErrorCount++;
		if (evt_ScriptErrorCount > 0x1e) {
			evt_ScriptErrorCount = 0;
		}
		sprintf(buf, "%s in Line: %i", msg, 0);
	}
}

/* Registers a named script variable bound to a C variable. */
/* ADDRESS: GOLD 0x00427570 */
/* ADDRESS: GOLDTL 0x00425d90 */
/* ADDRESS: GOLDDETL 0x00420860 */
/* ADDRESS: GOLDDE 0x00427570 */
EVT_VARIABLE* evt_RegisterVariable(char* name, void* ptr, int type)
{
	EVT_VARIABLE* vars;

	if ((*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)).capacity <
		(unsigned int) ((*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)).count + 0x30)) {
		vars = m_alloc(
			((*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)).count + 0x10) * sizeof(EVT_VARIABLE),
			"evt:t"
		);
		if (((EVT_VARIABLE*) (*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)).variables) != 0) {
			memcpy(
				vars,
				((EVT_VARIABLE*) (*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)).variables),
				(*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)).count * sizeof(EVT_VARIABLE)
			);
			m_FreeTracked(
				((EVT_VARIABLE*) (*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)).variables)
			);
		}
		(*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)).variables = vars;
		(*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)).capacity += 0x300;
	}
	strcpy(
		(
			(EVT_VARIABLE*) (*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)).variables
		)[(*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)).count]
			.name,
		name
	);
	((EVT_VARIABLE*) (*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables))
		 .variables)[(*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)).count]
		.type = type;
	((EVT_VARIABLE*) (*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables))
		 .variables)[(*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)).count]
		.flags = 0;
	((EVT_VARIABLE*) (*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables))
		 .variables)[(*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)).count]
		.data = ptr;
	((EVT_VARIABLE*) (*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables))
		 .variables)[(*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)).count]
		.count = 1;
	(*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)).count++;
	return &(
		(EVT_VARIABLE*) (*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)).variables
	)[(*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)).count - 1];
}

/* ADDRESS: GOLDTL 0x00425ec0 */
/* ADDRESS: GOLD 0x004276a0 */
/* ADDRESS: GOLDDETL 0x00420990 */
/* ADDRESS: GOLDDE 0x004276a0 */
char* evt_AllocateLocalVariable(char* obj, int mode, int size, char* name)
{
	int* slot;
	char* rec;
	int i;
	int sz;
	int hdr;

	i = 0;
	sz = 0;
	rec = 0;
	slot = (int*) (*(char**) (obj + 0xc28) + 0x10);
	do {
		if (*slot == 0) {
			goto found;
		}
		i++;
		slot++;
	} while (i < 8);
	evt_LogScriptError(obj, *(int*) &(((EVT_SCRIPT_RECORD*) (obj))->skript_text_zeiger.p) - 1, "Too many locals!");
	goto done;
found:
	/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
	if (mode == 1) {
		sz = 4;
	}
	else if (mode == 2) {
		sz = 1;
	}
	else if (mode == 7) {
		sz = 4;
	}
	else if (mode == 6) {
		sz = 0x60;
	}
	else {
#ifdef NOASM
		{
			__declspec(dllimport) void __stdcall DebugBreak(void);

			DebugBreak();
		}
#else
		/* Debugger breakpoint on a failed pointer check; no registers used. Asm
		 * because MSVC 6 has no breakpoint intrinsic. */
		/* clang-format off */
		__asm {
			int 3 ; breakpoint trap
		}
		/* clang-format on */
#endif
	}
	rec = *(char**) (obj + 0xc38);
	*(int*) (rec + 0x24) = size;
	hdr = *(int*) rec;
	*(int*) (rec + 0x28) = 1;
	*(int*) rec = (hdr ^ mode) & 0xf ^ hdr;
	*(char**) (rec + 0x2c) = rec + 0x30;
	strcpy(rec + 4, name);
	sz = sz * size + 0x30;
	*(int*) (obj + 0xc38) += sz;
	if (*(unsigned int*) (obj + 0xc38) > *(unsigned int*) (obj + 0xc34) + 0x400) {
		evt_LogScriptError(obj, *(int*) &(((EVT_SCRIPT_RECORD*) (obj))->skript_text_zeiger.p), "Stack Overflow!");
		evt_RequestScriptExit(obj);
	}
	*(char**) (*(char**) (obj + 0xc28) + 0x10 + i * 4) = rec;
done:
	return rec;
}

/* ADDRESS: GOLD 0x004277c0 */
/* ADDRESS: GOLDTL 0x00425fe0 */
/* ADDRESS: GOLDDETL 0x00420ab0 */
/* ADDRESS: GOLDDE 0x004277c0 */
int evt_ParseSymbolDeclaration(char* g, int arg)
{
	EVT_TOKEN t;
	char name[0x20];
	int kind;
	int r;

	kind = 1;
	r = 0;
	evt_ReadToken(((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.p, &t);
	if (t.type != evt_TOKEN_TEXT && (t.type != evt_TOKEN_SYMBOL || *(int*) (t.u.sym + 0x28) != 0)) {
		if (t.type == evt_TOKEN_SYMBOL) {
			evt_LogScriptError(
				g,
				(((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.s32),
				"Syntax error: Propably duplicate symbol..."
			);
		}
		else {
			evt_LogScriptError(g, (((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.s32), "Syntax error: unknown");
		}
		evt_RequestScriptExit(g);
	}
	else {
		if (t.type == evt_TOKEN_TEXT) {
			strcpy(name, t.u.text);
		}
		else {
			strcpy(name, t.u.sym + 4);
		}
		evt_ReadToken(((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.p, &t);
		if (t.type == evt_TOKEN_DELIMITER && t.u.num == 0x1b) {
			evt_ReadToken(((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.p, &t);
			if (t.type == evt_TOKEN_INTEGER) {
				kind = t.u.num;
			}
		}
		r = (int) evt_AllocateLocalVariable(g, arg, kind, name);
	}
	return r;
}

/* ADDRESS: GOLDTL 0x004260f0 */
/* ADDRESS: GOLDDETL 0x00420bc0 */
/* ADDRESS: GOLDDE 0x004278d0 */
void* evt_FindSymbol(char* ctx, char* name)
{
	char* scope;
	char** locals;
	int i;

	scope = evt_MemberScopeScript != 0 ? evt_MemberScopeScript : ctx;
	i = 0;
	locals = *(char***) (ctx + 0xc28);
	if (locals != 0) {
		while (1) {
			if (i >= 8) {
				break;
			}
			if (locals[i + 4] != 0 && strcmp(locals[i + 4] + 4, name) == 0) {
				return locals[i + 4];
			}
			i++;
		}
	}
	for (i = 0; i < *(int*) (scope + 0x114); i++) {
		if (strcmp((*(EVT_VARIABLE**) (scope + 0x108))[i].name, name) == 0) {
			return &(*(EVT_VARIABLE**) (scope + 0x108))[i];
		}
	}
	for (i = 0; i < (*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)).count; i++) {
		if (strcmp(
				((EVT_VARIABLE*) (*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)).variables)[i]
					.name,
				name
			) == 0) {
			return &(
				(EVT_VARIABLE*) (*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)).variables
			)[i];
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x00420d10 */
/* ADDRESS: GOLDDE 0x00427a20 */
char* evt_FindChildScript(char* o, const char* name)
{
	int i;
	char** p;

	i = 0;
	for (p = (char**) (o + 0xc3c); i < 8; i++, p++) {
		if (*p != 0 && strcmp(*p, name) == 0) {
			return ((char**) (o + 0xc3c))[i];
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x00420d80 */
/* ADDRESS: GOLDDE 0x00427a90 */
EVT_FUNCTION* evt_FindDefinition(EVT_SCRIPT* s, const char* name)
{
	EVT_SCRIPT* o;
	EVT_FUNCTION* defs;
	EVT_FUNCTION* p;
	int i;
	int n;

	o = ((EVT_SCRIPT*) evt_MemberScopeScript);
	if (o == 0) {
		o = s;
	}
	if (s->funktionsadresse != 0) {
		n = o->anzahl_funktionen;
		i = 0;
		if (n > 0) {
			defs = o->funktionsadresse;
			p = defs;
			do {
				if (strcmp(p->name, name) == 0) {
					return &defs[i];
				}
				i++;
				p++;
			} while (i < n);
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x00420e10 */
/* ADDRESS: GOLDDE 0x00427b20 */
int evt_SeekSemicolon(void)
{
	while (((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p <
		   (char*) (((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_laenge +
					(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_basis.s32))) {
		if (*((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p == ';') {
			(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p)++;
			return 1;
		}
		(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p)++;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x00420e80 */
/* ADDRESS: GOLDDE 0x00427b90 */
int evt_SkipBlock(char dir)
{
	int depth;

	depth = 0;
	if (dir == 1) {
		while (POS < BASE + LEN) {
			if (*POS == '{') {
				depth++;
			}
			else if (*POS == '}') {
				depth--;
				if (depth <= 0) {
					POS++;
					return 1;
				}
			}
			POS++;
		}
	}
	else if (dir == 2) {
		while (POS >= BASE) {
			if (*POS == '{') {
				depth--;
				if (depth <= 0) {
					return 1;
				}
				depth--;
			}
			else if (*POS == '}') {
				depth++;
			}
			POS--;
		}
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x00426490 */
/* ADDRESS: GOLDDETL 0x00420f60 */
/* ADDRESS: GOLDDE 0x00427c70 */
int evt_ClassifyScriptType(const char* s)
{
	char* p;
	int type;
	char buf[0x200];

	strcpy(buf, s);
	p = strchr(buf, ' ');
	if (p == 0) {
		p = strchr(buf, ')');
	}
	if (p != 0) {
		*p = 0;
	}
	if (strcmp(buf, "int") == 0) {
		type = evt_TYPE_INT;
	}
	else if (strcmp(buf, "float") == 0) {
		type = evt_TYPE_FLOAT;
	}
	else if (strcmp(buf, "void") == 0) {
		type = evt_TYPE_VOID;
	}
	else if (strcmp(buf, "string") == 0) {
		type = evt_TYPE_STRING;
	}
	else if (strcmp(buf, "{") == 0) {
		type = evt_TYPE_BLOCK_BEGIN;
	}
	else if (strcmp(buf, "}") == 0) {
		type = evt_TYPE_BLOCK_END;
	}
	else if (strcmp(buf, "byte") == 0 || strcmp(buf, "char") == 0) {
		type = evt_TYPE_BYTE;
	}
	else {
		type = evt_TYPE_UNKNOWN;
	}
	return type;
}

/* ADDRESS: GOLDTL 0x004265f0 */
/* ADDRESS: GOLDDETL 0x004210c0 */
/* ADDRESS: GOLDDE 0x00427dd0 */
int evt_MatchTokenPrefix(char* a, char* b)
{
	int i;

	i = 0;
	do {
		if (b[i] == 0) {
			break;
		}
		if (a[i] != b[i]) {
			return 0;
		}
		i++;
	} while (i < 0x80);
	return i;
}

/* ADDRESS: GOLDTL 0x00426620 */
/* ADDRESS: GOLDDETL 0x004210f0 */
/* ADDRESS: GOLDDE 0x00427e00 */
char* evt_FindLogicalOp(char* s, int unused, char* end)
{
	int i;
	char* p;
	char c;

	i = 0;
	if (s[0] == '&' || s[1] == '&' || s[0] == '|' || s[1] == '|') {
		return 0;
	}
	if (s < end) {
		p = s;
		do {
			c = *p;
			if (c == ')' || c == ';' || c == '(' || c == '{') {
				return 0;
			}
			if (*p == '&' && p[1] == *p) {
				return s + i;
			}
			if (c == '|' && p[1] == '|') {
				return s + i;
			}
			i++;
			p++;
		} while (p < end);
	}
	return 0;
}

/* Lexes the next token of the script text at source_text. */
/* ADDRESS: GOLDTL 0x00426680 */
/* ADDRESS: GOLDDETL 0x00421150 */
/* ADDRESS: GOLDDE 0x00427e60 */
void evt_ReadToken(char* source_text, void* token_out)
{
	EVT_TOKEN* token = token_out;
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

	text_cursor = POS;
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
			if (source_text[scan_offset] == script_Storage.evt_Delimiters[table_index][0]) {
				if (table_index == 0x1d) {
					if (isdigit(source_text[scan_offset - 1])) {
						continue;
					}
				}
				if (scan_offset - token_start == 0) {
					for (table_index = 1; table_index < 0x1e; table_index++) {
						if (evt_MatchTokenPrefix(
								source_text + scan_offset,
								script_Storage.evt_Delimiters[table_index]
							)) {
							scan_offset += (int) strlen(script_Storage.evt_Delimiters[table_index]);
							break;
						}
					}
				}
				boundary_found = 1;
				memcpy(token_text, source_text + token_start, scan_offset - token_start);
				token_text[scan_offset - token_start] = 0;
				POS = source_text + token_start + strlen(token_text);
				break;
			}
		}
		scan_offset++;
	} while (boundary_found == 0);

	first_char = token_text[0];
	for (table_index = 1; table_index < 9; table_index++) {
		if (first_char == script_Storage.evt_Keywords[table_index][0] &&
			evt_MatchTokenPrefix(token_text, script_Storage.evt_Keywords[table_index]) != 0) {
			token->type = evt_TOKEN_KEYWORD;
			token->u.num = table_index;
			return;
		}
	}
	for (table_index = 1; table_index < 0x1e; table_index++) {
		if (first_char == script_Storage.evt_Delimiters[table_index][0] &&
			evt_MatchTokenPrefix(token_text, script_Storage.evt_Delimiters[table_index]) != 0) {
			token->type = evt_TOKEN_DELIMITER;
			token->u.num = table_index;
			if (table_index == 0xe) {
				text_cursor = strchr(POS, '"');
				if (text_cursor != 0) {
					memcpy(token->u.text, POS, text_cursor - POS);
					token->u.text[text_cursor - POS] = 0;
				}
				token->type = evt_TOKEN_STRING;
				POS = text_cursor + 1;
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
	if (isdigit(first_char)) {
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
		if ((resolved_entry = (char*) evt_FindDefinition((EVT_SCRIPT*) evt_CurrentScript, token_text)) != 0) {
			token->type = evt_TOKEN_DEFINITION;
			token->u.sym = resolved_entry;
			return;
		}
		if ((resolved_entry = (char*) evt_FindCommand(token_text)) != 0) {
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

/* ADDRESS: GOLD 0x004282a0 */
/* ADDRESS: GOLDTL 0x00426ac0 */
/* ADDRESS: GOLDDETL 0x00421590 */
/* ADDRESS: GOLDDE 0x004282a0 */
int evt_NormalizeScriptSource(char* src, char* dst, int* lines)
{
	char* q;
	int i;
	int j;
	int n;
	int run;
	int k;

	n = 0;
	strcpy(dst, src);
	if (lines != 0) {
		*lines = 0;
	}
	for (i = 0; i < strlen(dst); i++) {
		switch (dst[i]) {
		case 9:
			dst[i] = ' ';
			break;
		case 10:
		case 13:
		case 16:
			if (lines != 0 && dst[i] == '\n') {
				n++;
				lines[n] = i + 1;
			}
			dst[i] = ' ';
			break;
		case '/':
			if (dst[i + 1] == '*') {
				q = strstr(dst + i + 1, "*/");
				if (q != 0) {
					memset(dst + i, ' ', q - (dst + i) + 2);
				}
			}
			break;
		}
	}
	for (i = 0; i < strlen(dst); i++) {
		if (dst[i] == ' ') {
			run = 1;
			while (dst[i + run] == ' ') {
				run++;
			}
			if (lines != 0 && run > 1) {
				memmove(dst + i + 1, dst + i + run, strlen(dst + i + run) + 1);
				for (j = 0; j < n; j++) {
					k = lines[j];
					if (k >= i) {
						k = k - run + 1;
						lines[j] = k;
						if (lines[j] < i) {
							lines[j] = i;
						}
						if (lines[j] < 0) {
							lines[j] = 0;
						}
					}
				}
			}
		}
	}
	lines[n] = -1;
	return strlen(dst);
}

/* ADDRESS: GOLD 0x004284a0 */
/* ADDRESS: GOLDTL 0x00426cc0 */
/* ADDRESS: GOLDDETL 0x00421790 */
/* ADDRESS: GOLDDE 0x004284a0 */
void* evt_FindScriptById(int recordId)
{
	int i;
	char* base;
	char* p;

	if (recordId == -1) {
		return 0;
	}
	base = evt_ScriptSlots;
	for (i = 0, p = base + 0x100; i < 0x80; i++, p += 0xc98) {
		if (*(int*) p == recordId) {
			return (void*) ((int) base + i * 3224);
		}
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x004217d0 */
/* ADDRESS: GOLDDE 0x004284e0 */
EVT_SCRIPT* evt_FindScriptByName(char* name)
{
	int i;

	for (i = 0; i < 0x80; i++) {
		if (strcmpi(((EVT_SCRIPT*) evt_ScriptSlots)[i].name, name) == 0) {
			return &((EVT_SCRIPT*) evt_ScriptSlots)[i];
		}
	}
	return 0;
}

/* Inferred name: loads and normalizes a VFS script resource. */
/* ADDRESS: GOLDTL 0x00426d50 */
/* ADDRESS: GOLDDETL 0x00421820 */
/* ADDRESS: GOLD 0x00428530 */
/* ADDRESS: GOLDDE 0x00428530 */
EVT_SCRIPT* evt_LoadScript(char* name)
{
	void* f;
	char* out;
	char msg[0x200];
	EVT_SCRIPT* sc;
	char* tmp;
	int len;
	int i;

	f = vfs_Tfopen(name, "rb", vfs_RootDir);
	if (f == 0) {
		sprintf(msg, "evt_LoadScript: Could not open t_vfs_file: %s!", name);
		ReportMessage(msg);
		return 0;
	}
	sc = (EVT_SCRIPT*) evt_ScriptSlots;
	for (i = 0; i < EVT_SCRIPT_COUNT; i++) {
		if (sc[i].name[0] == 0) {
			break;
		}
	}
	if (i >= EVT_SCRIPT_COUNT) {
		sprintf(
			msg,
			"evt_LoadScript: Could not load script %s, because too many scripts are currently in memory!",
			name
		);
		CloseVfsStream(f);
		return 0;
	}
	script_Storage.evt_LoadedScriptLen = i;
	sc = &sc[i];
	tmp = m_alloc(0xfa01, "ect_LoadScript:tmp");
	out = m_alloc(0xfa01, "ect_LoadScript:output");
	memset(out, 0, 0xfa01);
	memset(tmp, 0, 0xfa01);
	vfs_ReadData(tmp, 0xfa00, 1, f);
	CloseVfsStream(f);
	len = evt_NormalizeScriptSource(tmp, out, script_Storage.evt_NormalizeDebugOffsets);
	for (sc->line_count = 0; sc->line_count < 0x800; sc->line_count++) {
		if (script_Storage.evt_NormalizeDebugOffsets[sc->line_count] == -1) {
			break;
		}
	}
	sc->line_offsets = (int*) m_alloc(sc->line_count * 4, "evt:debuginfo");
	memcpy(sc->line_offsets, script_Storage.evt_NormalizeDebugOffsets, sc->line_count * 4);
	sc->skript_text_basis = m_alloc(len + 1, "evt_LoadScript:sc->SourceCode");
	sc->skript_text_laenge = len + 1;
	sc->anzahl_variablen = 0;
	sc->anzahl_funktionen = 0;
	sc->frame = 0;
	strcpy(sc->skript_text_basis, out);
	strcpy(sc->name, name + strlen(evt_ScriptPath));
	memset(sc->frames, 0, sizeof(sc->frames));
	if (tmp != 0) {
		m_FreeTracked(tmp);
	}
	if (out != 0) {
		m_FreeTracked(out);
	}
	sc->stack_top = sc->stack = m_alloc(0x400, "evt:stack");
	sc->scene_context = d3_CurrentContextIndex;
	sc->context = evt_ActiveContextId;
	sc->wait = 0;
	sc->waiting_command = 0;
	sc->id = evt_NextScriptId;
	evt_NextScriptId++;
	return sc;
}

/* ADDRESS: GOLDDETL 0x00421aa0 */
/* ADDRESS: GOLDDE 0x004287b0 */
EVT_SCRIPT* evt_LoadGfxScript(const char* name)
{
	char path[0x100];

	sprintf(path, "%s%s", evt_ScriptPath, name);
	return evt_LoadScript(path);
}

/* ADDRESS: GOLDTL 0x00427000 */
int evt_ProcessString(char* msg, char* src, char* dst)
{
	char* quote;
	char* semi;
	unsigned int n;

	quote = strchr(src, 0x22);
	semi = strchr(src, 0x3b);
	if (quote != 0) {
		if ((unsigned int) semi < (unsigned int) quote) {
			evt_LogScriptError(msg, 0, "evt_ProcessString: Missing \"");
			return 0;
		}
	}
	n = (quote - src);
	strncpy(dst, src, n);
	dst[n] = 0;
	return (int) (quote + 1);
}

/* ADDRESS: GOLDTL 0x00427060 */
int evt_GetDefaultParseResult(void)
{
	return 0;
}

/* Parses a while head: evaluates the condition and pushes a loop level. */
/* ADDRESS: GOLD 0x004287e0 */
/* ADDRESS: GOLDTL 0x00427070 */
/* ADDRESS: GOLDDETL 0x00421ad0 */
/* ADDRESS: GOLDDE 0x004287e0 */
int evt_ParseWhile(void)
{
	EVT_TOKEN t;
	char* pos;
	int cond;

	pos = POS - strlen(script_Storage.evt_Keywords[1]);
	evt_ReadToken(POS, &t);
	if (t.type != evt_TOKEN_DELIMITER || t.u.num != 0xc) {
		evt_LogScriptError(evt_CurrentScript, LEX, "Syntax error: '(' missing!");
		return 0;
	}
	cond = evt_EvaluateExpression(0);
	FRAME->loop[FRAME->level].cond = cond;
	if (cond == 0) {
		evt_ReadToken(POS, &t);
		if (t.type == evt_TOKEN_DELIMITER) {
			if (t.u.num == 8) {
				POS = pos;
				evt_SkipBlock(1);
			}
		}
		else if (evt_SeekSemicolon() == 0) {
			evt_LogScriptError(evt_CurrentScript, LEX, "Syntax error: ';' missing!");
		}
		return 0;
	}
	memset(&FRAME->loop[FRAME->level], 0, sizeof(EVT_LOOP));
	FRAME->loop[FRAME->level].active = 1;
	FRAME->loop[FRAME->level].pos = (int) pos;
	pos = POS;
	evt_ReadToken(pos, &t);
	if (t.type == evt_TOKEN_DELIMITER && t.u.num == 8) {
		FRAME->loop[FRAME->level].skip = 0;
	}
	else {
		FRAME->loop[FRAME->level].skip = 1;
		POS = pos;
	}
	FRAME->level++;
	if (FRAME->level > 8) {
		evt_LogScriptError(evt_CurrentScript, LEX, "Too many looplevel...");
		FRAME->level--;
	}
	return 0;
}

/* Parses an if head: evaluates the condition and pushes a block level. */
/* ADDRESS: GOLDTL 0x00427280 */
/* ADDRESS: GOLDDETL 0x00421ce0 */
/* ADDRESS: GOLDDE 0x004289f0 */
int evt_ParseIfHead(void)
{
	EVT_TOKEN t;
	char* pos;
	int cond;
	int type;
	int num;

	pos = POS - strlen(script_Storage.evt_Keywords[2]);
	evt_ReadToken(POS, (void*) &t);
	if (t.type != evt_TOKEN_DELIMITER || t.u.num != 0xc) {
		evt_LogScriptError(evt_CurrentScript, LEX, "Syntax error: '(' missing!");
		return 0;
	}
	cond = evt_EvaluateExpression(0);
	memset(&FRAME->loop[FRAME->level], 0, sizeof(EVT_LOOP));
	FRAME->loop[FRAME->level].active = 2;
	FRAME->loop[FRAME->level].pos = (int) pos;
	FRAME->loop[FRAME->level].cond = cond;
	pos = POS;
	evt_ReadToken(pos, (void*) &t);
	type = t.type;
	num = t.u.num;
	if (type == 1 && num == 8) {
		FRAME->loop[FRAME->level].skip = 0;
	}
	else {
		FRAME->loop[FRAME->level].skip = 1;
		POS = pos;
	}
	FRAME->level++;
	if (FRAME->level > 8) {
		evt_LogScriptError(evt_CurrentScript, LEX, "Too many looplevel...");
		FRAME->level--;
	}
	if (cond == 0) {
		if (type == 1) {
			if (num != 8) {
				return 0;
			}
			POS = pos;
			evt_SkipBlock(type);
			LEX--;
			return 0;
		}
		if (evt_SeekSemicolon() == 0) {
			evt_LogScriptError(evt_CurrentScript, LEX, "Syntax error: ';' missing!");
			return 0;
		}
		LEX--;
	}
	return 0;
}

/* ADDRESS: GOLDDETL 0x00421ee0 */
/* ADDRESS: GOLDDE 0x00428bf0 */
void evt_IncludeScript(void)
{
	EVT_TOKEN tok;
	char* s;
	int i;

	evt_ReadToken(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p, &tok);
	if (tok.type == evt_TOKEN_STRING) {
		s = (char*) evt_LoadGfxScript(tok.u.text);
		if (s != 0) {
			evt_ParseScript(s);
			for (i = 0; i < 8; i++) {
				if (((char**) (evt_CurrentScript + 0xc3c))[i] == 0) {
					((char**) (evt_CurrentScript + 0xc3c))[i] = s;
					return;
				}
			}
			return;
		}
		evt_LogScriptError(evt_CurrentScript, LEX, "Error including the script!");
		evt_RequestScriptExit(evt_CurrentScript);
		return;
	}
	evt_LogScriptError(evt_CurrentScript, LEX, "Wrong include parameter!");
	evt_RequestScriptExit(evt_CurrentScript);
}

/* ADDRESS: GOLDDETL 0x00421f90 */
/* ADDRESS: GOLDDE 0x00428ca0 */
void evt_ReturnFromFunction(void)
{
	int x;

	x = evt_EvaluateExpression(0);
	if (evt_PopCallFrame((EVT_SCRIPT*) evt_CurrentScript) == 0) {
		evt_RequestScriptExit(evt_CurrentScript);
	}
	evt_ReturnValue = x;
}

/* ADDRESS: GOLDDETL 0x00421fd0 */
/* ADDRESS: GOLDDE 0x00428ce0 */
void evt_SetScriptFlowState1(void)
{
	*(int*) (evt_CurrentScript + 0xc84) = 1;
}

/* ADDRESS: GOLDTL 0x00427580 */
/* ADDRESS: GOLDDETL 0x00421fe0 */
/* ADDRESS: GOLDDE 0x00428cf0 */
void evt_SetScriptFlowState2(void)
{
	*(int*) (evt_CurrentScript + 0xc84) = 2;
}

/* ADDRESS: GOLD 0x00428d00 */
/* ADDRESS: GOLDTL 0x00427590 */
/* ADDRESS: GOLDDETL 0x00421ff0 */
/* ADDRESS: GOLDDE 0x00428d00 */
void evt_ClearScriptFlowState(void)
{
	*(int*) (evt_CurrentScript + 0xc84) = 0;
}

/* ADDRESS: GOLDDETL 0x00422000 */
/* ADDRESS: GOLDDE 0x00428d10 */
int evt_TrySkipIfFalseBlock(void)
{
	int buf[0x19];
	char* g;
	char* x;

	g = evt_CurrentScript;
	x = *(char**) (g + 0xc28);
	if (*(int*) (x + *(int*) (x + 8) * 16 + 0x44) != 0) {
		evt_ReadToken(((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.p, buf);
		if (buf[0] == 0xa && buf[1] == 4) {
			evt_SkipBlock(1);
			return 0;
		}
		evt_SeekSemicolon();
	}
	return 0;
}

/* ADDRESS: GOLDTL 0x00427600 */
/* ADDRESS: GOLDDETL 0x00422060 */
/* ADDRESS: GOLDDE 0x00428d70 */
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
						"Dublicate symbolname!"
					);
					evt_RequestScriptExit(script);
					return 0;
				}
				evt_LogScriptError(
					script,
					(((EVT_SCRIPT_RECORD*) (script))->skript_text_zeiger.s32),
					"Missing operand!"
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

/* ADDRESS: GOLD 0x00428eb0 */
/* ADDRESS: GOLDTL 0x00427740 */
/* ADDRESS: GOLDDETL 0x004221a0 */
/* ADDRESS: GOLDDE 0x00428eb0 */
int evt_AllocVariable(char* obj, int type, int count)
{
	int size;

	size = 0;
	/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
	if (type == 1) {
		size = 4;
	}
	else if (type == 2) {
		size = 1;
	}
	else if (type == 6) {
		size = 0x60;
	}
	else if (type == 7) {
		size = 4;
	}
	else {
#ifdef NOASM
		{
			__declspec(dllimport) void __stdcall DebugBreak(void);

			DebugBreak();
		}
#else
		/* Debugger breakpoint on an unknown variable type; no registers
		 * used. Asm because MSVC 6 has no breakpoint intrinsic. */
		/* clang-format off */
		__asm {
			int 3 ; breakpoint trap
		}
		/* clang-format on */
#endif
	}
	((EVT_VARIABLE*) (*(int*) (obj + 0x114) * 0x30 + *(int*) (obj + 0x108)))->type = type;
	((EVT_VARIABLE*) (*(int*) (obj + 0x114) * 0x30 + *(int*) (obj + 0x108)))->data = m_alloc(size * count, "evt:var");
	memset(((EVT_VARIABLE*) (*(int*) (obj + 0x114) * 0x30 + *(int*) (obj + 0x108)))->data, 0, size * count);
	((EVT_VARIABLE*) (*(int*) (obj + 0x114) * 0x30 + *(int*) (obj + 0x108)))->count = count;
	return (*(int*) (obj + 0x114))++ * 0x30 + *(int*) (obj + 0x108);
}

/* ADDRESS: GOLDTL 0x00427830 */
/* ADDRESS: GOLDDETL 0x00422290 */
/* ADDRESS: GOLDDE 0x00428fa0 */
unsigned int evt_ParseVarDecl(char* script, unsigned int kind)
{
	char name[32];
	struct {
		int status;
		int data[24];
	} tok;
	int idxOrScript;
	int symbol;
	char* savedTextCursor;
	char* openingBrace;
	char* nameDest;
	char* nameCursor;
	char copiedChar;
	char* q;
	int record;

	evt_ReadToken(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p, &tok.status);
	if (tok.status) {
		return 1;
	}
	idxOrScript = 0;
	do {
		copiedChar = ((char*) tok.data)[idxOrScript];
		name[idxOrScript] = copiedChar;
		idxOrScript++;
	} while (copiedChar);
	evt_ReadToken(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p, &tok.status);
	idxOrScript = (int) script;
	if (tok.status != 1) {
		return 1;
	}
	if (tok.data[0] == 10) {
		symbol = (int) evt_FindSymbol(script, name);
		if (symbol) {
			return 1;
		}
		q = (char*) (evt_AllocVariable((char*) idxOrScript, kind, 1) + 4);
		strcpy(q, name);
		return 1;
	}
	if (tok.data[0] == 2) {
		symbol = (int) evt_FindSymbol(script, name);
		if (!symbol) {
			record = evt_AllocVariable((char*) idxOrScript, kind, 1);
			q = (char*) (record + 4);
			strcpy(q, name);
		}
		else {
#ifdef NOASM
			{
				__declspec(dllimport) void __stdcall DebugBreak(void);

				DebugBreak();
			}
#else
			/* Debugger breakpoint on a failed pointer check; no registers used. Asm
			 * because MSVC 6 has no breakpoint intrinsic. */
			/* clang-format off */
			__asm {
				int 3 ; breakpoint trap
			}
			/* clang-format on */
#endif
		}
		evt_ReadToken(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p, &tok.status);
		if (tok.status != 5) {
			return 1;
		}
		**(int**) (record + 0x2c) = tok.data[0];
		return 1;
	}
	if (tok.data[0] == 0xc) {
		savedTextCursor = ((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p;
		symbol = evt_ParseFunctionArgs(script, (int) tok.data);
		if (!symbol) {
			return 0;
		}
		openingBrace = strchr(savedTextCursor, 0x7b);
		*(char**) (*(int*) (idxOrScript + 0x10c) - 300 + *(int*) (idxOrScript + 0x110) * 0x14c) = openingBrace;
		nameCursor = name;
		nameDest = (char*) (*(int*) (idxOrScript + 0x10c) - 0x14c + *(int*) (idxOrScript + 0x110) * 0x14c);
		do {
			copiedChar = *nameCursor;
			nameCursor++;
			*nameDest = copiedChar;
			nameDest++;
		} while (copiedChar);
		((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p = savedTextCursor;
		return 1;
	}
	if (tok.data[0] != 0x1b) {
		return 1;
	}
	evt_ReadToken(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p, &tok.status);
	idxOrScript = (int) script;
	if (tok.status == 5) {
		symbol = tok.data[0];
	}
	else {
		symbol = 1;
		evt_LogScriptError(
			script,
			*(unsigned int*) &(((EVT_SCRIPT_RECORD*) (script))->skript_text_zeiger.p),
			"Illegal array size..."
		);
	}
	if (!evt_FindSymbol((char*) idxOrScript, name)) {
		symbol = evt_AllocVariable((char*) idxOrScript, kind, symbol);
		q = (char*) (symbol + 4);
		strcpy(q, name);
	}
	evt_ReadToken(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p, &tok.status);
	if (tok.data[0] != 0x1c) {
		evt_LogScriptError(
			(char*) idxOrScript,
			*(unsigned int*) &(((EVT_SCRIPT_RECORD*) (idxOrScript))->skript_text_zeiger.p),
			"Missing ']'!"
		);
	}
	evt_ReadToken(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p, &tok.status);
	if (tok.data[0] == 10) {
		return 1;
	}
	evt_LogScriptError(
		(char*) idxOrScript,
		*(unsigned int*) &(((EVT_SCRIPT_RECORD*) (idxOrScript))->skript_text_zeiger.p),
		"Expecting ';'"
	);
	return 1;
}

/* Returns from the current script function to its caller frame; returns 0
 * when the outermost frame ended. */
/* ADDRESS: GOLDTL 0x00427b40 */
/* ADDRESS: GOLDDETL 0x004225a0 */
/* ADDRESS: GOLDDE 0x004292b0 */
int evt_PopCallFrame(EVT_SCRIPT* s)
{
	int i;
	int k;

	if (strcmp(s->frame->function->name, "exit") == 0) {
		return 0;
	}
	for (i = 15; i >= 0; i--) {
		if (s->frames[i].function != 0) {
			break;
		}
	}
	if (i < 0) {
		return 0;
	}
	if (i >= 1) {
		for (k = 0; k < 8; k++) {
			s->frame->locals[k] = 0;
		}
		s->stack_top = s->frame->stack_top;
		s->frame = &s->frames[i - 1];
		s->skript_text_zeiger = s->frame->pos;
		s->frames[i].function = 0;
		s->frames[i].pos = 0;
		return 1;
	}
	for (k = 0; k < 8; k++) {
		s->frame->locals[k] = 0;
	}
	s->stack_top = s->frame->stack_top;
	s->frame = 0;
	s->flags &= ~evt_SCRIPT_RUNNING;
	s->frames[i].function = 0;
	s->frames[i].pos = 0;
	return 0;
}

/* ADDRESS: GOLDTL 0x00427c40 */
/* ADDRESS: GOLDDETL 0x004226a0 */
/* ADDRESS: GOLD 0x004293b0 */
/* ADDRESS: GOLDDE 0x004293b0 */
void evt_EnterFunction(EVT_SCRIPT* context, EVT_FUNCTION* script_function)
{
	int frameIndex;
	int args[8];
	char storage[8][0x60];
	int argumentIndex;
	int expression;
	EVT_VARIABLE* symbol;

	frameIndex = 0;
	if (script_function == 0) {
		evt_LogScriptError(
			(char*) context,
			(unsigned int) context->skript_text_zeiger,
			"evt_EnterFunction: Unknown function..."
		);
		return;
	}
	while (frameIndex < 16) {
		if (context->frames[frameIndex].function == 0) {
			break;
		}
		frameIndex++;
	}
	if (frameIndex >= 16) {
		evt_LogScriptError(
			(char*) context,
			(unsigned int) context->skript_text_zeiger,
			"evt_EnterFunction: Callstack overflow..."
		);
		return;
	}
	if (frameIndex > 0) {
		context->skript_text_zeiger = context->skript_text_zeiger + 1;
		for (argumentIndex = 0; argumentIndex < script_function->argc; argumentIndex++) {
			expression = evt_EvaluateExpression(0);
			if (script_function->types[argumentIndex] == 6) {
				strcpy(storage[argumentIndex], (char*) expression);
			}
			else {
				args[argumentIndex] = expression;
			}
		}
		if (script_function->argc == 0) {
			context->skript_text_zeiger = context->skript_text_zeiger + 1;
		}
		context->frame->pos = context->skript_text_zeiger;
	}
	else {
		for (argumentIndex = 0; argumentIndex < script_function->argc; argumentIndex++) {
			if (script_function->types[argumentIndex] == 6) {
				strcpy(storage[argumentIndex], script_Storage.evt_StringArguments[argumentIndex]);
			}
			else {
				args[argumentIndex] = evt_CommandLineArgs[argumentIndex];
			}
		}
	}
	context->frame = &context->frames[frameIndex];
	context->frames[frameIndex].stack_top = context->stack_top;
	context->frames[frameIndex].function = script_function;
	for (argumentIndex = 0; argumentIndex < script_function->argc; argumentIndex++) {
		symbol = (EVT_VARIABLE*) evt_AllocateLocalVariable(
			(char*) context,
			script_function->types[argumentIndex],
			1,
			script_function->params[argumentIndex]
		);
		if (symbol == 0) {
			evt_LogScriptError(
				(char*) context,
				(unsigned int) context->skript_text_zeiger,
				"Could not allocate symbol...out of memory!"
			);
			evt_RequestScriptExit((char*) context);
			return;
		}
		switch (symbol->type) {
		case 2:
			*(char*) (symbol->data) = (char) args[argumentIndex];
			break;
		case 1:
			*(int*) (symbol->data) = args[argumentIndex];
			break;
		case 7:
			*(float*) (symbol->data) = (float) args[argumentIndex];
			break;
		case 6:
			strcpy(symbol->data, storage[argumentIndex]);
			break;
		default:
			break;
		}
	}
	context->skript_text_zeiger = script_function->body;
	context->frame->pos = script_function->body;
	context->frame->level = 0;
}

/* ADDRESS: GOLDDETL 0x00422960 */
/* ADDRESS: GOLD 0x00429670 */
/* ADDRESS: GOLDDE 0x00429670 */
int evt_ParseScript(char* script)
{
	int token_words[0x19];
	int* temporary_functions;
	int* temporary_variables;
	char* saved_current_script;
	int brace_depth;

	brace_depth = 0;
	temporary_functions = m_alloc(0x5300, "evt_t:funcs");
	temporary_variables = m_alloc(0x1800, "evt_t:vars");
	*temporary_functions = 0;
	*temporary_variables = 0;
	*(void**) (script + 0x108) = m_alloc(0x1800, "evt_t:vars");
	*(void**) (script + 0x10c) = m_alloc(0x5300, "evt_t:funcs");
	saved_current_script = evt_CurrentScript;
	evt_CurrentScript = script;
	(((EVT_SCRIPT_RECORD*) (script))->skript_text_zeiger.s32) =
		(((EVT_SCRIPT_RECORD*) (script))->skript_text_basis.s32);
	for (;;) {
		evt_ReadToken(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p, token_words);
		if (token_words[0] == 8 && brace_depth == 0) {
			if (evt_ParseVarDecl(script, token_words[1]) == 0) {
				m_FreeTracked(temporary_functions);
				m_FreeTracked(temporary_variables);
				m_FreeTracked(*(void**) (script + 0x108));
				*(void**) (script + 0x108) = 0;
				m_FreeTracked(*(void**) (script + 0x10c));
				*(void**) (script + 0x10c) = 0;
				return 0;
			}
			continue;
		}
		if (token_words[0] == 1) {
			if (token_words[1] == 8) {
				brace_depth++;
			}
			else if (token_words[1] == 9) {
				brace_depth--;
			}
		}
		if (brace_depth < 0) {
			evt_LogScriptError(
				script,
				(((EVT_SCRIPT_RECORD*) (script))->skript_text_zeiger.s32),
				"Syntax Error: too many '}'..."
			);
			m_FreeTracked(temporary_functions);
			m_FreeTracked(temporary_variables);
			m_FreeTracked(*(void**) (script + 0x108));
			*(void**) (script + 0x108) = 0;
			m_FreeTracked(*(void**) (script + 0x10c));
			*(void**) (script + 0x10c) = 0;
			return 0;
		}
		if (token_words[0] == 0xa) {
			if (token_words[1] == 5) {
				evt_IncludeScript();
			}
		}
		else if (token_words[0] == 0xc) {
			break;
		}
	}
	if (brace_depth != 0) {
		evt_LogScriptError(script, 0, "Syntax Error: Wrong braces-count...");
		m_FreeTracked(temporary_functions);
		m_FreeTracked(temporary_variables);
		m_FreeTracked(*(void**) (script + 0x108));
		*(void**) (script + 0x108) = 0;
		m_FreeTracked(*(void**) (script + 0x10c));
		*(void**) (script + 0x10c) = 0;
		return 0;
	}
	if (*(int*) (script + 0x114) != 0) {
		memcpy(temporary_variables, *(void**) (script + 0x108), *(int*) (script + 0x114) * 0x30);
		m_FreeTracked(*(void**) (script + 0x108));
		*(void**) (script + 0x108) = 0;
		*(void**) (script + 0x108) = m_alloc(*(int*) (script + 0x114) * 0x30, "evt:sc->Vars");
		memcpy(*(void**) (script + 0x108), temporary_variables, *(int*) (script + 0x114) * 0x30);
	}
	else {
		m_FreeTracked(*(void**) (script + 0x108));
		*(void**) (script + 0x108) = 0;
	}
	if (*(int*) (script + 0x110) != 0) {
		memcpy(temporary_functions, *(void**) (script + 0x10c), *(int*) (script + 0x110) * 0x14c);
		m_FreeTracked(*(void**) (script + 0x10c));
		*(void**) (script + 0x10c) = 0;
		*(void**) (script + 0x10c) = m_alloc(*(int*) (script + 0x110) * 0x14c, "evt:sc->Functions");
		memcpy(*(void**) (script + 0x10c), temporary_functions, *(int*) (script + 0x110) * 0x14c);
	}
	else {
		m_FreeTracked(*(void**) (script + 0x10c));
		*(void**) (script + 0x10c) = 0;
	}
	evt_CurrentScript = saved_current_script;
	m_FreeTracked(temporary_functions);
	m_FreeTracked(temporary_variables);
	return 1;
}

/* Starts a loaded script at its main entry point and logs the start. */
/* ADDRESS: GOLD 0x004299a0 */
/* ADDRESS: GOLDTL 0x00428230 */
/* ADDRESS: GOLDDETL 0x00422c90 */
/* ADDRESS: GOLDDE 0x004299a0 */
int evt_RunScript(char* script)
{
	EVT_FUNCTION* entry;
	char msg[0x200];

	if (script == 0) {
		return 0;
	}
	if (evt_ParseScript(script) == 0) {
		evt_FreeScript(script);
		return 0;
	}
	entry = evt_FindDefinition((EVT_SCRIPT*) script, "main");
	if (entry == 0) {
		evt_LogScriptError(script, (unsigned int) entry, "evt_RunScript:No entrypoint(main) found in script...");
		return 0;
	}
	evt_EnterFunction((EVT_SCRIPT*) script, entry);
	*(int*) (script + 0x124) |= evt_SCRIPT_RUNNING;
	*(int*) (script + 0xc84) = 0;
	*(char**) (script + 0xc28) = script + 0x128;
	sprintf(msg, "Run script: %s", script);
	strncpy(((EVT_LOG_LINE*) script_Storage.evt_ScriptErrorLog)[evt_ScriptErrorCount].text, msg, 0x7f);
	((EVT_LOG_LINE*) script_Storage.evt_ScriptErrorLog)[evt_ScriptErrorCount].line = 0;
	evt_ScriptErrorCount++;
	if (evt_ScriptErrorCount > 0x1e) {
		evt_ScriptErrorCount = 0;
	}
	return 1;
}

/* ADDRESS: GOLD 0x00429ab0 */
/* ADDRESS: GOLDDE 0x00429ab0 */
/* ADDRESS: GOLDTL 0x00428340 */
/* ADDRESS: GOLDDETL 0x00422da0 */
int evt_CallScriptFunction(char* scriptCtx, int argCount, ...)
{
	int obj;
	int i;
	int* argp;
	int logIndex;
	int flags;

	if (scriptCtx == 0) {
		return 0;
	}
	if (evt_ParseScript(scriptCtx) == 0) {
		return 0;
	}
	obj = (int) evt_FindDefinition((EVT_SCRIPT*) scriptCtx, "main");
	if (obj == 0) {
		evt_LogScriptError(scriptCtx, 0, "evt_RunScript:No entrypoint(main) found in script...");
		return 0;
	}
	if (argCount != *(char*) (obj + 0x24)) {
		evt_LogScriptError(scriptCtx, 0, "evt_RunScript:Wrong parameter count...");
		evt_RequestScriptExit(scriptCtx);
		return 0;
	}
	i = 0;
	if (i < *(char*) (obj + 0x24)) {
		argp = &argCount;
		for (; i < *(char*) (obj + 0x24); i++) {
			if (((int*) (obj + 0x28))[i] == 6) {
				strcpy(script_Storage.evt_StringArguments[i], (char*) *++argp);
			}
			else if (((int*) (obj + 0x28))[i] == 1) {
				evt_CommandLineArgs[i] = *++argp;
			}
			else if (((int*) (obj + 0x28))[i] == 2) {
				evt_CommandLineArgs[i] = *(char*) ++argp;
			}
		}
	}
	evt_EnterFunction((EVT_SCRIPT*) scriptCtx, (EVT_FUNCTION*) obj);
	flags = *(int*) (scriptCtx + 0x124);
	flags |= evt_SCRIPT_RUNNING;
	*(int*) (scriptCtx + 0x124) = flags;
	*(int*) (scriptCtx + 0xc28) = (int) scriptCtx + 0x128;
	logIndex = (evt_ScriptErrorCount << 5) + evt_ScriptErrorCount;
	sprintf(
		(char*) ((char*) (*(int**) &script_Storage.evt_ScriptErrorLog) + (logIndex << 2)) + 4,
		"Run script: %s",
		scriptCtx
	);
	logIndex = (evt_ScriptErrorCount << 5) + evt_ScriptErrorCount;
	*(int*) ((char*) (*(int**) &script_Storage.evt_ScriptErrorLog) + (logIndex << 2)) = 0;
	evt_ScriptErrorCount = evt_ScriptErrorCount + 1;
	if (evt_ScriptErrorCount > 0x1e) {
		evt_ScriptErrorCount = 0;
	}
	return 1;
}

/* Splits a script call line on spaces and runs the script with up to seven
 * arguments; numeric tokens are converted, other tokens pass as text. */
/* ADDRESS: GOLDTL 0x004284d0 */
/* ADDRESS: GOLDDETL 0x00422f30 */
/* ADDRESS: GOLD 0x00429c40 */
/* ADDRESS: GOLDDE 0x00429c40 */
void evt_RunScriptLine(char* o, char* line)
{
	char delim[2];
	unsigned int values[16];
	char buf[256];
	char tokens[0x400];
	char* p;
	char* q;
	char* d;
	char* s;
	char c;
	int count;
	int i;

	strcpy(delim, " ");
	count = 0;
	strcpy(buf, line);
	p = strtok(buf, delim);
	if (p != 0) {
		q = tokens;
		do {
			d = q;
			count++;
			s = p;
			q += 0x40;
			do {
				c = *s++;
				*d++ = c;
			} while (c != 0);
			p = strtok(0, delim);
		} while (p != 0);
	}
	for (i = 0; i < count; i++) {
		p = tokens + i * 0x40;
		if (isdigit(*p)) {
			values[i] = atoi(p);
		}
		else {
			values[i] = (unsigned int) (tokens + i * 0x40);
		}
	}
	switch (count) {
	case 0:
		evt_RunScript(o);
		return;
	case 1:
		evt_CallScriptFunction(o, 1, values[0]);
		return;
	case 2:
		evt_CallScriptFunction(o, 2, values[0], values[1]);
		return;
	case 3:
		evt_CallScriptFunction(o, 3, values[0], values[1], values[2]);
		return;
	case 4:
		evt_CallScriptFunction(o, 4, values[0], values[1], values[2], values[3]);
		return;
	case 5:
		evt_CallScriptFunction(o, 5, values[0], values[1], values[2], values[3], values[4]);
		return;
	case 6:
		evt_CallScriptFunction(o, 6, values[0], values[1], values[2], values[3], values[4], values[5]);
		return;
	case 7:
		evt_CallScriptFunction(o, 7, values[0], values[1], values[2], values[3], values[4], values[5], values[6]);
		return;
	default:
		return;
	}
}

/* ADDRESS: GOLDDETL 0x00423180 */
/* ADDRESS: GOLDDE 0x00429e90 */
int evt_RequestScriptExit(char* c)
{
	unsigned int flags;
	EVT_FUNCTION* d;
	char* t;

	if (c == 0) {
		return 0;
	}
	flags = *(unsigned int*) (c + 0x124);
	*(int*) (c + 0xc5c) = 0;
	*(int*) (c + 0xc60) = 0;
	if ((flags & evt_SCRIPT_EXIT_REQUESTED) == 0) {
		d = evt_FindDefinition((EVT_SCRIPT*) c, "exit");
		if (d != 0) {
			*(unsigned int*) (c + 0x124) = flags | evt_SCRIPT_RUNNING_EXIT_REQUESTED;
			evt_EnterFunction((EVT_SCRIPT*) c, d);
			*(int*) (c + 0xc84) = 2;
			evt_RunGfxScript(c);
			return 0;
		}
	}
	t = *(char**) (c + 0xc94);
	*(int*) (c + 0x100) = 0;
	*(int*) (c + 0x124) = evt_SCRIPT_NO_FLAGS;
	if (t != 0) {
		*(int*) (t + 0x28) = -1;
	}
	evt_LogScriptError(c, 0, "Script done...");
	evt_FreeScript(c);
	return 1;
}

/* ADDRESS: GOLDTL 0x004287c0 */
void evt_RequestAllScriptsExit(void)
{
	int i;
	char* p;

	for (i = 0; i < 0x64c00; i += 0xc98) {
		p = evt_ScriptSlots + i;
		if (*(unsigned char*) p != 0 || *(int*) (p + 0x100) != -1) {
			evt_RequestScriptExit(p);
		}
	}
}

/* Evaluates one script expression from the lexer position, stopping at the
 * expression end ("," , ";" or the pEnd bound) or at a ")" / "]" token. */
/* ADDRESS: GOLDTL 0x00428800 */
/* ADDRESS: GOLDDETL 0x00423220 */
/* ADDRESS: GOLD 0x00429f30 */
/* ADDRESS: GOLDDE 0x00429f30 */
int evt_EvaluateExpression(char* pEnd)
{
	EVT_TOKEN t;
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
				n = evt_ExecuteCommand((EVT_COMMAND*) t.u.sym);
			}
			if (t.type == evt_TOKEN_SYMBOL) {
				EVT_VARIABLE* sym = (EVT_VARIABLE*) t.u.sym;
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
					sprintf(msg, "Array index out of bounce: '%s'", sym->name);
					evt_LogScriptError(
						evt_CurrentScript,
						(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.s32),
						msg
					);
					evt_RequestScriptExit(evt_CurrentScript);
					return 0;
				}
				switch (sym->type) {
				case 1:
					n = ((int*) sym->data)[index];
					break;
				case 2:
					n = (signed char) sym->data[index];
					break;
				/* NOLINTNEXTLINE(bugprone-branch-clone): identical branches reproduce the native code */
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
						char* dst = script_Storage.evt_StringResult;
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
						script_Storage.evt_StringResult[i] = t.u.text[i];
					} while (t.u.text[i++]);
					n = (int) script_Storage.evt_StringResult;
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
		EVT_CALL_FRAME* fr = *(EVT_CALL_FRAME**) (g + 0xc28);
		n = fr->level;
		if (n > 1 && fr->loop[n - 1].pos != 0 && fr->loop[n - 1].skip != 0) {
			fr->level = n - 1;
			fr = *(EVT_CALL_FRAME**) (evt_CurrentScript + 0xc28);
			if (fr->loop[fr->level].active == 1) {
				(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.s32) = fr->loop[fr->level].pos;
			}
		}
	}
	*&evt_MemberScopeScript = 0;
	return value;
}

/* Parses an assignment, increment or decrement on a script variable. */
/* ADDRESS: GOLD 0x0042a480 */
/* ADDRESS: GOLDTL 0x00428d50 */
/* ADDRESS: GOLDDETL 0x00423770 */
/* ADDRESS: GOLDDE 0x0042a480 */
int evt_ParseVariableAssignment(EVT_VARIABLE* v)
{
	EVT_TOKEN t;
	int idx;

	idx = 0;
	evt_ReadToken(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p, &t);
	if (t.type != evt_TOKEN_DELIMITER) {
		goto done;
	}
	if (t.u.num == 0x1b) {
		idx = evt_EvaluateExpression((char*) idx);
		evt_ReadToken(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p, &t);
	}
	switch (t.u.num) {
	case 2:
		if (v->type == evt_TYPE_INT) {
			((int*) v->data)[idx] = evt_EvaluateExpression(0);
		}
		else if (v->type == evt_TYPE_BYTE) {
			v->data[idx] = evt_EvaluateExpression(0);
		}
		else if (v->type == evt_TYPE_FLOAT) {
			((float*) v->data)[idx] = evt_EvaluateExpression(0);
		}
		else if (v->type == evt_TYPE_STRING) {
			if (evt_EvaluateExpression(0) != 0) {
				strcpy(v->data + idx * 0x60, script_Storage.evt_StringResult);
			}
		}
		break;
	case 3:
		if (v->type == evt_TYPE_INT) {
			((int*) v->data)[idx]++;
		}
		else if (v->type == evt_TYPE_BYTE) {
			v->data[idx]++;
		}
		break;
	case 5:
		if (v->type == evt_TYPE_INT) {
			((int*) v->data)[idx]--;
		}
		else if (v->type == evt_TYPE_BYTE) {
			v->data[idx]--;
		}
		break;
	}
done:
	return 0;
}

/* ADDRESS: GOLDDETL 0x00423910 */
/* ADDRESS: GOLDDE 0x0042a620 */
int evt_ExecuteCommand(EVT_COMMAND* c)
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

	((EVT_SCRIPT*) evt_CurrentScript)->skript_text_zeiger++;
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
			strcpy(strs[i], script_Storage.evt_StringResult);
			args[i] = (int) strs[i];
		}
	}
	if (c->argc != 0 && evt_LastTokenKind != 0xd) {
		evt_LogScriptError(
			evt_CurrentScript,
			(unsigned int) ((EVT_SCRIPT*) evt_CurrentScript)->skript_text_zeiger,
			"Expecting ')'...possible wrong parameter-count"
		);
		evt_RequestScriptExit(evt_CurrentScript);
		return 0;
	}
	if (c->argc == 0) {
		((EVT_SCRIPT*) evt_CurrentScript)->skript_text_zeiger++;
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
	if (c->return_type == 7) {
		result = script_Storage.evt_NativeMathResultBits;
	}
	if ((((EVT_SCRIPT*) evt_CurrentScript)->flow_state == 1 && ((EVT_SCRIPT*) evt_CurrentScript)->wait != 0) ||
		((EVT_SCRIPT*) evt_CurrentScript)->wait == ecmd_Sleep) {
		for (i = 0; i < c->argc; i++) {
			((EVT_SCRIPT*) evt_CurrentScript)->args[i] = args[i];
			if (c->types[i] == evt_TYPE_STRING) {
				((EVT_SCRIPT*) evt_CurrentScript)->args[i] = (int) malloc(0x60);
				s = strs[i];
				d = (char*) ((EVT_SCRIPT*) evt_CurrentScript)->args[i];
				do {
					ch = *s++;
					*d++ = ch;
				} while (ch != 0);
			}
		}
		((EVT_SCRIPT*) evt_CurrentScript)->waiting_command = c;
	}
	return result;
}

/* Runs script statements until a block end (keyword 10), token type 12, or
 * the running flag at g+0x124 clears. */
/* ADDRESS: GOLDTL 0x004291c0 */
/* ADDRESS: GOLDDETL 0x00423be0 */
/* ADDRESS: GOLDDE 0x0042a8f0 */
int evt_ExecuteStatements(char* g)
{
	EVT_TOKEN t;
	char msg[0x100];
	char msg2[0x100];
	EVT_CALL_FRAME* s;
	int n;

	evt_BraceDepth = 0;
	do {
		evt_ReadToken(((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.p, &t);
		if (t.type == evt_TOKEN_DELIMITER) {
			(*(int*) &evt_MemberScopeScript) = 0;
			if (t.u.num == 9) {
				s = *(EVT_CALL_FRAME**) (g + 0xc28);
				if (s->level > 0) {
					s->level--;
					s = *(EVT_CALL_FRAME**) (g + 0xc28);
					if (s->loop[s->level].pos != 0 && s->loop[s->level].active == 1) {
						(((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.s32) = s->loop[s->level].pos;
					}
					return 0;
				}
				if (evt_PopCallFrame((EVT_SCRIPT*) g) == 0) {
					evt_RequestScriptExit(g);
				}
				return 0;
			}
		}
		else if (t.type == evt_TOKEN_KEYWORD) {
			(*(int*) &evt_MemberScopeScript) = 0;
			switch (t.u.num) {
			case 1:
				evt_ParseWhile();
				break;
			case 2:
				evt_ParseIfHead();
				break;
			case 4:
				evt_TrySkipIfFalseBlock();
				break;
			case 5:
				evt_IncludeScript();
				break;
			case 6:
				evt_SetScriptFlowState1();
				break;
			case 8:
				evt_SetScriptFlowState2();
				break;
			case 7:
				evt_ClearScriptFlowState();
				break;
			case 3:
				evt_ReturnFromFunction();
				break;
			default:
				sprintf(msg2, "Keyword is not surported!");
				evt_LogScriptError(g, (((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.s32), msg2);
				evt_RequestScriptExit(g);
				return 0;
			}
		}
		else if (t.type == evt_TOKEN_COMMAND) {
			evt_ExecuteCommand((EVT_COMMAND*) t.u.num);
		}
		else if (t.type == evt_TOKEN_SYMBOL) {
			evt_ParseVariableAssignment((EVT_VARIABLE*) t.u.num);
		}
		else if (t.type == evt_TOKEN_DEFINITION) {
			evt_EnterFunction((EVT_SCRIPT*) g, (EVT_FUNCTION*) t.u.num);
		}
		else if (t.type == evt_TOKEN_SCRIPT_TYPE) {
			evt_ParseSymbolDeclaration(g, t.u.num);
		}
		else if (t.type == evt_TOKEN_CHILD_SCRIPT) {
			(*(int*) &evt_MemberScopeScript) = t.u.num;
			((((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.s32))++;
		}
		else if (t.type != evt_TOKEN_END) {
			sprintf(msg, "Unknown symbol : '%s'", t.u.text);
			evt_LogScriptError(g, (((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.s32), msg);
			evt_RequestScriptExit(g);
		}
	} while ((*(unsigned char*) (g + 0x124) & evt_SCRIPT_RUNNING) && t.type != evt_TOKEN_END &&
			 !(t.type == evt_TOKEN_DELIMITER && t.u.num == 10));
	if (t.type == evt_TOKEN_DELIMITER && t.u.num == 10) {
		s = *(EVT_CALL_FRAME**) (g + 0xc28);
		n = s->level;
		if (n > 1 && s->loop[n - 1].pos != 0 && s->loop[n - 1].skip != 0) {
			s->level = n - 1;
			s = *(EVT_CALL_FRAME**) (g + 0xc28);
			if (s->loop[s->level].active == 1) {
				(((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.s32) = s->loop[s->level].pos;
			}
		}
	}
	if (t.type == evt_TOKEN_END) {
		*(int*) (g + 0x124) &= ~evt_SCRIPT_RUNNING;
	}
	return 0;
}

/* ADDRESS: GOLD 0x0042abc0 */
/* ADDRESS: GOLDTL 0x00429490 */
/* ADDRESS: GOLDDETL 0x00423eb0 */
/* ADDRESS: GOLDDE 0x0042abc0 */
int evt_InvokeExternalCommand(char* ctx)
{
	char* cb;
	int result;
	int i;

	cb = *(char**) (ctx + 0xc5c);
	*(char**) &evt_WaitingScriptTask = cb;
	*(int*) (ctx + 0xc5c) = 0;
	*(int*) (*(char**) &evt_CurrentScript + 0xc60) = 0;
	switch (*(int*) (cb + 0x20)) {
	case 0:
		result = ((int (*)(void)) * (void**) (cb + 0x44))();
		break;
	case 1:
		result = ((int (*)(void*)) * (void**) (cb + 0x44))(ctx + 0xc64);
		break;
	case 2:
		result = ((int (*)(void*, void*)) * (void**) (cb + 0x44))(ctx + 0xc64, ctx + 0xc68);
		break;
	case 3:
		result = ((int (*)(void*, void*, void*)) * (void**) (cb + 0x44))(ctx + 0xc64, ctx + 0xc68, ctx + 0xc6c);
		break;
	case 4:
		result =
			((int (*)(void*, void*, void*, void*)) *
			 (void**) (cb + 0x44))(ctx + 0xc64, ctx + 0xc68, ctx + 0xc6c, ctx + 0xc70);
		break;
	case 5:
		result =
			((int (*)(void*, void*, void*, void*, void*)) *
			 (void**) (cb + 0x44))(ctx + 0xc64, ctx + 0xc68, ctx + 0xc6c, ctx + 0xc70, ctx + 0xc74);
		break;
	case 6:
		result =
			((int (*)(void*, void*, void*, void*, void*, void*)) *
			 (void**) (cb + 0x44))(ctx + 0xc64, ctx + 0xc68, ctx + 0xc6c, ctx + 0xc70, ctx + 0xc74, ctx + 0xc78);
		break;
	case 7:
		result = ((int (*)(void*, void*, void*, void*, void*, void*, void*)) * (void**) (cb + 0x44))(
			ctx + 0xc64,
			ctx + 0xc68,
			ctx + 0xc6c,
			ctx + 0xc70,
			ctx + 0xc74,
			ctx + 0xc78,
			ctx + 0xc7c
		);
		break;
	default:
		goto done;
	}
done:
	if (*(int*) (ctx + 0xc60) == 0) {
		*(int*) (ctx + 0xc5c) = 0;
		*(int*) &evt_WaitingScriptTask = 0;
		for (i = 0; i < *(int*) (cb + 0x20); i++) {
			if (*(int*) (cb + 0x24 + i * 4) == 6) {
				free(*(void**) (ctx + 0xc64 + i * 4));
			}
			*(int*) (ctx + 0xc64 + i * 4) = 0;
		}
	}
	else {
		*(char**) (ctx + 0xc5c) = cb;
	}
	*(int*) &evt_WaitingScriptTask = 0;
	return result;
}

/* Runs a script until it blocks, with the script pushed as the current one
 * for the duration. */
/* ADDRESS: GOLDTL 0x00429670 */
/* ADDRESS: GOLDDETL 0x00424090 */
/* ADDRESS: GOLDDE 0x0042ada0 */
void evt_RunGfxScript(char* s)
{
	int saved;
	char* c;

	saved = -1;
	evt_LastGfxScriptId = -1;
	if (evt_GfxScriptStackDepth < 0x20) {
		evt_GfxScriptStack[evt_GfxScriptStackDepth] = evt_CurrentScript;
		evt_GfxScriptStackDepth++;
	}
	evt_CurrentScript = s;
	if (*(int*) (s + 0x104) == -1 || *(int*) (s + 0x104) == evt_ActiveContextId || *(int*) (s + 0xc8c) != 0 ||
		(s[0x124] & evt_SCRIPT_EXIT_REQUESTED) || *(int*) &(((EVT_SCRIPT_RECORD*) (s))->skript_text_zeiger.p) == 0) {
		c = *(char**) (s + 0xc94);
		if (c != 0 && *(int*) (c + 0x30) != *(int*) (s + 0x104) && *(int*) (c + 0x2c) != *(int*) (s + 0x104)) {
			if (evt_GfxScriptStackDepth > 0) {
				evt_CurrentScript = evt_GfxScriptStack[--evt_GfxScriptStackDepth];
				evt_GfxScriptStack[evt_GfxScriptStackDepth] = 0;
			}
			return;
		}
		if (*(int*) (s + 0xc8c) != 0 || (s[0x124] & evt_SCRIPT_EXIT_REQUESTED)) {
			saved = d3_CurrentContextIndex;
			d3_SelectSceneContext(*(int*) (s + 0xc90), 1);
		}
		if (*(int*) (s + 0xc60) != 0) {
			evt_InvokeExternalCommand(s);
		}
		if (*(int*) (s + 0xc60) == 0) {
			do {
				evt_ExecuteStatements(s);
			} while (*(int*) (s + 0xc84) == 2 && (s[0x124] & evt_SCRIPT_RUNNING));
		}
		if (saved != -1) {
			d3_SelectSceneContext(saved, 1);
		}
	}
	if (evt_GfxScriptStackDepth > 0) {
		evt_CurrentScript = evt_GfxScriptStack[--evt_GfxScriptStackDepth];
		evt_GfxScriptStack[evt_GfxScriptStackDepth] = 0;
	}
}

/* ADDRESS: GOLDDETL 0x004241e0 */
/* ADDRESS: GOLDDE 0x0042aef0 */
void ProcessActiveContexts(void)
{
	int i;
	unsigned char* e;
	for (i = 0; i < 0x64c00; i += 0xc98) {
		e = ((unsigned char*) evt_ScriptSlots) + i;
		if (e[0x124] & 1) {
			(*(unsigned char**) &evt_CurrentScript) = e;
			evt_RunGfxScript(e);
		}
	}
	(*(unsigned char**) &evt_CurrentScript) = 0;
}

/* ADDRESS: GOLDDETL 0x00424220 */
/* ADDRESS: GOLDDE 0x0042af30 */
void evt_ShutdownScripts(void)
{
	int i;

	for (i = 0; i < 0x80; i++) {
		if ((*(EVT_SCRIPT**) &evt_ScriptSlots)[i].name[0] != 0) {
			evt_FreeScript((char*) &(*(EVT_SCRIPT**) &evt_ScriptSlots)[i]);
		}
	}
	for (i = 0; i < 0x100; i++) {
		(*(EVT_COMMAND**) &evt_CommandEntryTable)[i].name[0] = 0;
	}
	if ((*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)).variables != 0) {
		m_FreeTracked((*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)).variables);
		(*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)).variables = 0;
	}
	if ((*(EVT_COMMAND**) &evt_CommandEntryTable) != 0) {
		m_FreeTracked((*(EVT_COMMAND**) &evt_CommandEntryTable));
		(*(EVT_COMMAND**) &evt_CommandEntryTable) = 0;
	}
	if (evt_CommandLineArgs != 0) {
		m_FreeTracked(evt_CommandLineArgs);
		evt_CommandLineArgs = 0;
	}
	if (evt_ConsoleBuffer != 0) {
		m_FreeTracked(evt_ConsoleBuffer);
		evt_ConsoleBuffer = 0;
	}
	if (script_Storage.evt_ScriptErrorLog != 0) {
		m_FreeTracked(script_Storage.evt_ScriptErrorLog);
		script_Storage.evt_ScriptErrorLog = 0;
	}
	if ((*(EVT_SCRIPT**) &evt_ScriptSlots) != 0) {
		m_FreeTracked((*(EVT_SCRIPT**) &evt_ScriptSlots));
		(*(EVT_SCRIPT**) &evt_ScriptSlots) = 0;
	}
}

/* ADDRESS: GOLDDETL 0x00424300 */
/* ADDRESS: GOLDDE 0x0042b010 */
void evt_CloseAllScripts(void)
{
	int o;
	char* p;

	for (o = 0; o < 0x64c00; o += 0xc98) {
		p = (char*) (*(int*) ((char*) &evt_ScriptSlots) + o);
		if (*(unsigned char*) p != 0 || *(int*) (p + 0x100) != -1) {
			evt_FreeScript(p);
		}
	}
}

/* ADDRESS: GOLDTL 0x00429920 */
/* ADDRESS: GOLDDETL 0x00424340 */
/* ADDRESS: GOLD 0x0042b050 */
/* ADDRESS: GOLDDE 0x0042b050 */
int evt_InitScriptEngine(void)
{
	unsigned long* p;
	int i;
	int n;

	evt_CommandEntryTable = m_alloc(0x4c00, "evt:command_entry");
	evt_CommandLineArgs = m_alloc(0x20, "evt:commandLine");
	evt_ConsoleBuffer = m_alloc(0x400, "evt:console");
	script_Storage.evt_ScriptErrorLog = m_alloc(0x1080, "evt:errorline");
	*(void**) &evt_ScriptSlots = m_alloc(0x64c00, "evt:script");
	p = *(unsigned long**) &evt_ScriptSlots;
	memset(p, 0, 0x19300 * 4);
	n = 0xffffffff;
	for (i = 0; i < 0x80; i++) {
		*(int*) (evt_ScriptSlots + i * 0xc98 + 0x100) = n;
	}
	*(unsigned long*) evt_CommandEntryTable = 0;
	strcpy(script_Storage.evt_Delimiters[26], " ");
	strcpy(script_Storage.evt_Delimiters[29], ".");
	strcpy(script_Storage.evt_Delimiters[6], "-");
	strcpy(script_Storage.evt_Delimiters[4], "+");
	strcpy(script_Storage.evt_Delimiters[5], "--");
	strcpy(script_Storage.evt_Delimiters[3], "++");
	strcpy(script_Storage.evt_Delimiters[2], "=");
	strcpy(script_Storage.evt_Delimiters[1], "==");
	strcpy(script_Storage.evt_Delimiters[7], "!=");
	strcpy(script_Storage.evt_Delimiters[8], "{");
	strcpy(script_Storage.evt_Delimiters[9], "}");
	strcpy(script_Storage.evt_Delimiters[27], "[");
	strcpy(script_Storage.evt_Delimiters[28], "]");
	strcpy(script_Storage.evt_Delimiters[12], "(");
	strcpy(script_Storage.evt_Delimiters[13], ")");
	strcpy(script_Storage.evt_Delimiters[14], "\"");
	strcpy(script_Storage.evt_Delimiters[10], ";");
	strcpy(script_Storage.evt_Delimiters[11], ",");
	strcpy(script_Storage.evt_Delimiters[15], "//");
	strcpy(script_Storage.evt_Delimiters[17], "<");
	strcpy(script_Storage.evt_Delimiters[24], "|");
	strcpy(script_Storage.evt_Delimiters[25], "&");
	strcpy(script_Storage.evt_Delimiters[22], "||");
	strcpy(script_Storage.evt_Delimiters[23], "&&");
	strcpy(script_Storage.evt_Delimiters[16], "<=");
	strcpy(script_Storage.evt_Delimiters[19], ">");
	strcpy(script_Storage.evt_Delimiters[18], ">=");
	strcpy(script_Storage.evt_Delimiters[20], "/");
	strcpy(script_Storage.evt_Delimiters[21], "*");
	strcpy(script_Storage.evt_Keywords[1], "while");
	strcpy(script_Storage.evt_Keywords[0], "do");
	strcpy(script_Storage.evt_Keywords[2], "if");
	strcpy(script_Storage.evt_Keywords[3], "return");
	strcpy(script_Storage.evt_Keywords[4], "else");
	strcpy(script_Storage.evt_Keywords[5], "#include");
	strcpy(script_Storage.evt_Keywords[6], "#singlestep");
	strcpy(script_Storage.evt_Keywords[7], "#normalstep");
	strcpy(script_Storage.evt_Keywords[8], "#multistep");
	memset(
		&(*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)),
		0,
		sizeof((*(struct EVT_VARIABLE_TABLE*) (&script_Storage.evt_GlobalVariables)))
	);
	return 1;
}

int evt_CalcScriptMemSize(void* script)
{
	EVT_SCRIPT* s = script;
	int size_bytes;
	int i;

	size_bytes = s->anzahl_funktionen * 0x14c + s->anzahl_variablen * 0x30 + s->skript_text_laenge + 0xc98;
	for (i = 0; i < s->anzahl_variablen; i++) {
		size_bytes += s->variablen[i].count * 4;
	}
	return size_bytes;
}

/* Frees a script with its symbol data, child scripts and buffers. */
/* ADDRESS: GOLDTL 0x00429d30 */
/* ADDRESS: GOLDDETL 0x00424700 */
/* ADDRESS: GOLDDE 0x0042b410 */
int evt_FreeScript(char* script)
{
	int i;
	char** child;

	if (script == 0) {
		return 0;
	}
	if (*(EVT_VARIABLE**) (script + 0x108) != 0) {
		for (i = 0; i < *(int*) (script + 0x114); i++) {
			if ((*(EVT_VARIABLE**) (script + 0x108))[i].data != 0) {
				m_FreeTracked((*(EVT_VARIABLE**) (script + 0x108))[i].data);
				(*(EVT_VARIABLE**) (script + 0x108))[i].data = 0;
				(*(EVT_VARIABLE**) (script + 0x108))[i].data = 0;
			}
		}
	}
	child = (char**) (script + 0xc3c);
	for (i = 8; i != 0; i--) {
		if (*child != 0) {
			evt_FreeScript(*child);
			*child = 0;
		}
		child++;
	}
	if (*(void**) (script + 0x108) != 0) {
		m_FreeTracked(*(void**) (script + 0x108));
		*(void**) (script + 0x108) = 0;
	}
	if (*(void**) (script + 0x10c) != 0) {
		m_FreeTracked(*(void**) (script + 0x10c));
		*(void**) (script + 0x10c) = 0;
	}
	if (((EVT_SCRIPT_RECORD*) (script))->skript_text_basis.p != 0) {
		m_FreeTracked(((EVT_SCRIPT_RECORD*) (script))->skript_text_basis.p);
		((EVT_SCRIPT_RECORD*) (script))->skript_text_basis.p = 0;
	}
	if (*(void**) (script + 0xc30) != 0) {
		m_FreeTracked(*(void**) (script + 0xc30));
		*(void**) (script + 0xc30) = 0;
	}
	if (*(void**) (script + 0xc34) != 0) {
		m_FreeTracked(*(void**) (script + 0xc34));
		*(void**) (script + 0xc34) = 0;
	}
	memset(script, 0, 0xc98);
	*(int*) (script + 0x100) = -1;
	return 1;
}

/* ADDRESS: GOLDDETL 0x00424830 */
/* ADDRESS: GOLDDE 0x0042b540 */
EVT_COMMAND* evt_FindCommand(const char* name)
{
	int i;
	EVT_COMMAND* p;

	i = 0;
	for (p = (evt_CommandEntryTable); i < 0x100; i++, p++) {
		if (strcmp(p->name, name) == 0) {
			break;
		}
	}
	if (i < 0x100) {
		return &((EVT_COMMAND*) evt_CommandEntryTable)[i];
	}
	return 0;
}

/* evt_ImportCommand: registers a script command with its argument types. */
/* ADDRESS: GOLDTL 0x00429ed0 */
/* ADDRESS: GOLDDETL 0x004248a0 */
/* ADDRESS: GOLDDE 0x0042b5b0 */
int evt_ImportCommand(const char* name, void* callback, int flags, int nargs, ...)
{
	int i;
	int k;
	va_list ap;

	i = 0;
	if (strlen(name) > 0x1f) {
		ReportMessage("evt_ImportCommand: Commandnamelength is invalid...");
		return 0;
	}
	if (evt_FindCommand(name)) {
		ReportMessage("evt_ImportCommand: Commandname already exists...");
		return 0;
	}
	for (; i < 0x100; i++) {
		if (((EVT_COMMAND*) evt_CommandEntryTable)[i].fn == 0) {
			break;
		}
	}
	if (i >= 0x100) {
		ReportMessage("evt_ImportCommand: Too many commands!");
		return 0;
	}
	((EVT_COMMAND*) evt_CommandEntryTable)[i].fn = callback;
	((EVT_COMMAND*) evt_CommandEntryTable)[i].argc = nargs;
	((EVT_COMMAND*) evt_CommandEntryTable)[i].return_type = flags;
	va_start(ap, nargs);
	for (k = 0; k < nargs; k++) {
		((EVT_COMMAND*) evt_CommandEntryTable)[i].types[k] = va_arg(ap, int);
	}
	va_end(ap);
	strcpy(((EVT_COMMAND*) evt_CommandEntryTable)[i].name, name);
	return 1;
}

/* ADDRESS: GOLDDETL 0x004249b0 */
/* ADDRESS: GOLDDE 0x0042b6c0 */
int evt_LoadAndRunGfxScript(int unused1, int unused2, int script_name)
{
	int result;
	EVT_SCRIPT_RECORD* script;

	(void) unused1;
	(void) unused2;

	script = (EVT_SCRIPT_RECORD*) evt_LoadGfxScript((char*) script_name);
	if (script != 0) {
		evt_RunScript((void*) script);
		result = script->f_100;
		evt_LastGfxScriptId = result;
		return result;
	}
	evt_LastGfxScriptId = -1;
	return -1;
}

/* ADDRESS: GOLDTL 0x0042a020 */
/* ADDRESS: GOLD 0x0042b700 */
/* ADDRESS: GOLDDE 0x0042b700 */
/* ADDRESS: GOLDDETL 0x004249f0 */
int evt_GetLoadAndRunGfxScriptFunc(void)
{
	return (int) evt_LoadAndRunGfxScript;
}

int evt_CountActiveScripts(void)
{
	int n;
	int i;
	EVT_SCRIPT* e;

	n = 0;
	e = ((EVT_SCRIPT*) evt_ScriptSlots);
	for (i = 0; i < 0x80; i++) {
		if ((e[i].name[0] != 0 && e[i].id != -1) || (e[i].flags & evt_SCRIPT_RUNNING)) {
			n++;
		}
	}
	return n;
}

/* ADDRESS: GOLDTL 0x0042a070 */
/* ADDRESS: GOLDDETL 0x00424a00 */
/* ADDRESS: GOLDDE 0x0042b710 */
void evt_ResetCurrentContextId(void)
{
	evt_ActiveContextId = -1;
}
