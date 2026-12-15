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

/* ADDRESS: GOLDDE 0x00422960 */
/* ADDRESS: GOLD 0x00429670 */
int evt_ParseScript(char* g)
{
	int tok[0x19];
	int* a;
	int* b;
	char* saved;
	int depth;

	depth = 0;
	a = m_alloc(0x5300, str_evt_t_funcs);
	b = m_alloc(0x1800, str_evt_t_vars);
	*a = 0;
	*b = 0;
	*(void**) (g + 0x108) = m_alloc(0x1800, str_evt_t_vars);
	*(void**) (g + 0x10c) = m_alloc(0x5300, str_evt_t_funcs);
	saved = evt_CurrentScript;
	evt_CurrentScript = g;
	(((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.s32) = (((EVT_SCRIPT_RECORD*) (g))->skript_text_basis.s32);
	for (;;) {
		evt_ReadToken((((EVT_SCRIPT_RECORD*) (evt_CurrentScript))->skript_text_zeiger.s32), tok);
		if (tok[0] == 8 && depth == 0) {
			if (((int (*)(char* g, int v)) evt_ParseVarDecl)(g, tok[1]) == 0) {
				m_FreeTracked(a);
				m_FreeTracked(b);
				m_FreeTracked(*(void**) (g + 0x108));
				*(void**) (g + 0x108) = 0;
				m_FreeTracked(*(void**) (g + 0x10c));
				*(void**) (g + 0x10c) = 0;
				return 0;
			}
			continue;
		}
		if (tok[0] == 1) {
			if (tok[1] == 8) {
				depth++;
			}
			else if (tok[1] == 9) {
				depth--;
			}
		}
		if (depth < 0) {
			evt_LogScriptError(g, (((EVT_SCRIPT_RECORD*) (g))->skript_text_zeiger.s32), str_Syntax_Error_too_many);
			m_FreeTracked(a);
			m_FreeTracked(b);
			m_FreeTracked(*(void**) (g + 0x108));
			*(void**) (g + 0x108) = 0;
			m_FreeTracked(*(void**) (g + 0x10c));
			*(void**) (g + 0x10c) = 0;
			return 0;
		}
		if (tok[0] == 0xa) {
			if (tok[1] == 5) {
				evt_IncludeScript();
			}
		}
		else if (tok[0] == 0xc) {
			break;
		}
	}
	if (depth != 0) {
		evt_LogScriptError(g, 0, str_Syntax_Error_Wrong_braces_count);
		m_FreeTracked(a);
		m_FreeTracked(b);
		m_FreeTracked(*(void**) (g + 0x108));
		*(void**) (g + 0x108) = 0;
		m_FreeTracked(*(void**) (g + 0x10c));
		*(void**) (g + 0x10c) = 0;
		return 0;
	}
	if (*(int*) (g + 0x114) != 0) {
		memcpy(b, *(void**) (g + 0x108), *(int*) (g + 0x114) * 0x30);
		m_FreeTracked(*(void**) (g + 0x108));
		*(void**) (g + 0x108) = 0;
		*(void**) (g + 0x108) = m_alloc(*(int*) (g + 0x114) * 0x30, str_evt_sc_Vars);
		memcpy(*(void**) (g + 0x108), b, *(int*) (g + 0x114) * 0x30);
	}
	else {
		m_FreeTracked(*(void**) (g + 0x108));
		*(void**) (g + 0x108) = 0;
	}
	if (*(int*) (g + 0x110) != 0) {
		memcpy(a, *(void**) (g + 0x10c), *(int*) (g + 0x110) * 0x14c);
		m_FreeTracked(*(void**) (g + 0x10c));
		*(void**) (g + 0x10c) = 0;
		*(void**) (g + 0x10c) = m_alloc(*(int*) (g + 0x110) * 0x14c, str_evt_sc_Functions);
		memcpy(*(void**) (g + 0x10c), a, *(int*) (g + 0x110) * 0x14c);
	}
	else {
		m_FreeTracked(*(void**) (g + 0x10c));
		*(void**) (g + 0x10c) = 0;
	}
	evt_CurrentScript = saved;
	m_FreeTracked(a);
	m_FreeTracked(b);
	return 1;
}
