extern char str_Illegal_array_size[];
extern char str_Missing_rbracket[];
extern char str_Expecting_semicolon[];
#include "Develop/DieGildeAddOn/game/ch_motion.h"
#include "Develop/DieGildeAddOn/game/evt_script_record.h"

#include <string.h>
extern void evt_ReadToken(int stream, void* out);
extern int evt_FindSymbol(int ctx, char* text);
extern int evt_AllocVariable(int script, unsigned int type, int count);
extern void evt_LogScriptError(int script, int pos, char* text);
extern int evt_ParseFunctionArgs(int script, void* rec);

/* ADDRESS: GOLDTL 0x00427830 */
/* ADDRESS: GOLDDETL 0x00422290 */
/* ADDRESS: GOLDDE 0x00428fa0 */
unsigned int evt_ParseVarDecl(int script, unsigned int kind)
{
	char name[32];
	struct {
		int status;
		int data[24];
	} tok;
	int v2;
	int v3;
	char* savedTextCursor;
	char* openingBrace;
	char* nameDest;
	char* nameCursor;
	char copiedChar;
	char* q;
	int record;

	evt_ReadToken(*(unsigned int*) &(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p), &tok.status);
	if (tok.status) {
		return 1;
	}
	v2 = 0;
	do {
		copiedChar = ((char*) tok.data)[v2];
		name[v2] = copiedChar;
		v2++;
	} while (copiedChar);
	evt_ReadToken(*(unsigned int*) &(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p), &tok.status);
	v2 = script;
	if (tok.status != 1) {
		return 1;
	}
	if (tok.data[0] == 10) {
		v3 = evt_FindSymbol(script, name);
		if (v3) {
			return 1;
		}
		q = (char*) (evt_AllocVariable(v2, kind, 1) + 4);
		strcpy(q, name);
		return 1;
	}
	if (tok.data[0] == 2) {
		v3 = evt_FindSymbol(script, name);
		if (!v3) {
			record = evt_AllocVariable(v2, kind, 1);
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
		evt_ReadToken(
			*(unsigned int*) &(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p),
			&tok.status
		);
		if (tok.status != 5) {
			return 1;
		}
		**(int**) (record + 0x2c) = tok.data[0];
		return 1;
	}
	if (tok.data[0] == 0xc) {
		savedTextCursor = ((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p;
		v3 = evt_ParseFunctionArgs(script, tok.data);
		if (!v3) {
			return 0;
		}
		openingBrace = strchr(savedTextCursor, 0x7b);
		*(char**) (*(int*) (v2 + 0x10c) - 300 + *(int*) (v2 + 0x110) * 0x14c) = openingBrace;
		nameCursor = name;
		nameDest = (char*) (*(int*) (v2 + 0x10c) - 0x14c + *(int*) (v2 + 0x110) * 0x14c);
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
	evt_ReadToken(*(unsigned int*) &(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p), &tok.status);
	v2 = script;
	if (tok.status == 5) {
		v3 = tok.data[0];
	}
	else {
		v3 = 1;
		evt_LogScriptError(
			script,
			*(unsigned int*) &(((EVT_SCRIPT_RECORD*) (script))->skript_text_zeiger.p),
			(char*) &str_Illegal_array_size
		);
	}
	if (!evt_FindSymbol(v2, name)) {
		v3 = evt_AllocVariable(v2, kind, v3);
		q = (char*) (v3 + 4);
		strcpy(q, name);
	}
	evt_ReadToken(*(unsigned int*) &(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p), &tok.status);
	if (tok.data[0] != 0x1c) {
		evt_LogScriptError(
			v2,
			*(unsigned int*) &(((EVT_SCRIPT_RECORD*) (v2))->skript_text_zeiger.p),
			(char*) &str_Missing_rbracket
		);
	}
	evt_ReadToken(*(unsigned int*) &(((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.p), &tok.status);
	if (tok.data[0] == 10) {
		return 1;
	}
	evt_LogScriptError(
		v2,
		*(unsigned int*) &(((EVT_SCRIPT_RECORD*) (v2))->skript_text_zeiger.p),
		(char*) &str_Expecting_semicolon
	);
	return 1;
}
