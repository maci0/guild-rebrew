#include "Develop/DieGildeAddOn/game/evt_script_record.h"

#include <string.h>

extern char* evt_CurrentScript;
extern char str_evt_t_funcs[];
extern char str_evt_t_vars[];
extern char str_Syntax_Error_Wrong_braces_count[];
extern char str_Syntax_Error_too_many[];
extern char str_evt_sc_Vars[];
extern char str_evt_sc_Functions[];

void* m_alloc(int size, char* tag);
void m_FreeTracked(void* p);
void evt_ReadToken(int, int*);
unsigned int evt_ParseVarDecl(int script, unsigned int kind);
void evt_IncludeScript(void);
void evt_LogScriptError(char* g, int h, const char* msg);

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
	temporary_functions = m_alloc(0x5300, str_evt_t_funcs);
	temporary_variables = m_alloc(0x1800, str_evt_t_vars);
	*temporary_functions = 0;
	*temporary_variables = 0;
	*(void**) (script + 0x108) = m_alloc(0x1800, str_evt_t_vars);
	*(void**) (script + 0x10c) = m_alloc(0x5300, str_evt_t_funcs);
	saved_current_script = evt_CurrentScript;
	evt_CurrentScript = script;
	(((EVT_SCRIPT_RECORD*) (script))->skript_text_zeiger.s32) =
		(((EVT_SCRIPT_RECORD*) (script))->skript_text_basis.s32);
	for (;;) {
		evt_ReadToken((((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.s32), token_words);
		if (token_words[0] == 8 && brace_depth == 0) {
			if (((int (*)(char* script, int v)) evt_ParseVarDecl)(script, token_words[1]) == 0) {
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
				str_Syntax_Error_too_many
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
		evt_LogScriptError(script, 0, str_Syntax_Error_Wrong_braces_count);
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
		*(void**) (script + 0x108) = m_alloc(*(int*) (script + 0x114) * 0x30, str_evt_sc_Vars);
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
		*(void**) (script + 0x10c) = m_alloc(*(int*) (script + 0x110) * 0x14c, str_evt_sc_Functions);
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
